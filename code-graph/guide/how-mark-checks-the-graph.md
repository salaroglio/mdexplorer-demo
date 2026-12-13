---
type: Document
title: How Mark checks the graph
---

# How Mark checks the graph

## TL;DR

The code graph is as useful as it is true. Mark has the tools to know **how it is made** (the TBox, `code_ontology`),
to **compare it with the source** on a precise question (the `mde-code-check` skill) and to **correct** what
can be corrected in the project: the rules that add the relations the parser does not see, and the packages of the added languages.

- The TBox gives the classes, properties and relations of the graph; for each language, what its parser has actually produced.
- A correction never gets in by itself: you approve rules and languages, and a wrong rule is withdrawn with your agreement.
- What only MdExplorer can correct goes back to those who maintain it as a **finding**, without the names of your code.

## The TBox: how the graph is made

Every parser (Roslyn for C# and Visual Basic, tree-sitter for TypeScript, Python and Java, the declarative packages) writes
the same types of nodes. The **TBox**, the part of the schema that describes the classes and the properties, lists them in Turtle
(OWL), with a meaning for each:

| Class | What it is |
|---|---|
| `File` | a source read by a parser |
| `Symbol` | a class, a method, a field, a control of a page; or, with type `external`, something used but declared elsewhere (a library class, a table, a procedure) |
| `Parameter` | a parameter, in order |
| `Edge` | a relation between two symbols, with the line, the confidence and the rule that produced it |
| `CallSite`, `StringArgument`, `TypeArgument` | the **facts for the rules**: where a name is called with strings or types among the arguments |
| `Annotation`, `AnnotationArgument` | the attributes and annotations written on a symbol |
| `RuleSet`, `LinkDescription` | an applied rule, and the answer to its `describe` request for each point it relates |
| `Description`, `ParameterDescription`, `FileDescription`, `DescriptionSet` | the descriptions written by Mark |
| `CallResolution` | the LLM's choice among the candidates of an ambiguous call |

The schema of the classes, with the main properties and the relations between them. The structure of the code is in the middle; above,
the facts the parser records for the rules; below, what Mark and the approved rules write. The relations between
symbols (`calls`, `reads`, `writes`…) are not drawn one by one: they are all an `Edge`, with the name in the
`relation` field.

```plantuml
@startuml
!theme plain
hide empty members
hide circle
skinparam classAttributeIconSize 0
skinparam ClassBackgroundColor #F1F3F4
skinparam ClassBorderColor #5F6368
skinparam ArrowColor #5F6368
skinparam PackageBorderColor #5F6368
skinparam class {
  BackgroundColor<<fatto>> #E4F7FB
  BorderColor<<fatto>> #12B5CB
  BackgroundColor<<scritto>> #F3E8FD
  BorderColor<<scritto>> #9334E6
}
hide stereotype

package "The facts for the rules · written by the parser" {
  class CallSite <<fatto>> {
    callee
    receiver
    path · line
  }
  class StringArgument <<fatto>> {
    position
    value
  }
  class TypeArgument <<fatto>> {
    position
    typeName
  }
  class Annotation <<fatto>> {
    name
    typeName
    line
  }
  class AnnotationArgument <<fatto>> {
    element
    value
    typeName
  }
}

package "The structure · written by the parser" {
  class File {
    path
    language
    extractor
    extractorVersion
    contentHash
  }
  class Symbol {
    kind
    name
    qualifiedName
    language
    path
    lineStart · lineEnd
    signature
    visibility
    bodyHash
    guard
  }
  class Parameter {
    position
    name
    type
    direction
  }
  class Edge {
    relation
    confidence
    path · line
    guard
  }
}

package "Written by Mark and by the rules" {
  class RuleSet <<scritto>> {
    ruleId
    description
    writtenBy
  }
  class LinkDescription <<scritto>> {
    path · line
    summary
  }
  class DescriptionSet <<scritto>> {
    path
    writtenBy
  }
  class Description <<scritto>> {
    summary
    returnsDescription
    remarks
    signatureHash · bodyHash
    writtenBy
  }
  class ParameterDescription <<scritto>> {
    parameterName
    description
  }
  class FileDescription <<scritto>> {
    summary
    writtenBy
  }
  class CallResolution <<scritto>> {
    line
  }
}

Symbol "0..*" -down- "0..1" File : inFile >
Symbol "0..*" -- "0..1" Symbol : parent >
Parameter "0..*" -right- "1" Symbol : parameterOf >
Edge "0..*" -left- "1" Symbol : source >
Edge "0..*" -left- "1" Symbol : target >
Edge "0..*" -down- "0..1" RuleSet : rule >

CallSite "0..*" -down- "1" Symbol : caller >
CallSite "0..1" -- "0..1" CallSite : receiverSite >
StringArgument "0..*" -down- "1" CallSite : argumentOf >
TypeArgument "0..*" -down- "1" CallSite : argumentOf >
Annotation "0..*" -down- "1" Symbol : annotationOf >
AnnotationArgument "0..*" -down- "1" Annotation : argumentOf >

LinkDescription "0..*" -left- "1" RuleSet : rule >
Description "0..*" -up- "1" Symbol : describes >
ParameterDescription "0..*" -up- "1" Symbol : describes >
FileDescription "0..1" -up- "1" File : describes >
CallResolution "0..*" -up- "1" Edge : chooses >
CallResolution "0..*" -up- "0..*" Edge : rejects >

note right of Edge
  **relation**: contains, imports, inherits, implements,
  references, calls, instantiates, jumps, dispatches,
  includes, renders, resolvesTo, reads, writes
  **confidence**: extracted, inferred, ambiguous,
  llm-resolved, rule
  Every relation is also the direct triple
  <source> code:<relation> <target>.
end note


note bottom of DescriptionSet
  one per described source:
  the .doc.ttl graph file
end note

legend right
  grey = the structure of the code, written by the parser
  <color:#12B5CB>cyan</color> = the facts the rules read, written by the parser
  <color:#9334E6>purple</color> = written by Mark (descriptions) and by the approved rules
  A Symbol with kind = external is declared outside the code read
  (a library, a table, a procedure): only the name, no file and no lines.
endlegend
@enduml
```

`code_ontology` returns the TBox and, for each language of the project, the profile of its parser: name, version, files
read, symbol types and relations produced, with the numbers. The graph skill asks Mark to read it **once,
at the start**: this way it does not look for what the graph does not record and does not overlook what it records (the confidence of a relation,
the line, the `guard` condition of a control).

The TBox is generated from the same tables MdExplorer uses to read the graph files: it cannot fall behind
MdExplorer's code.

## The check: the method of the `mde-code-check` skill

| Step | What Mark does |
|---|---|
| 0 · the structure | `code_ontology`, if it has not read it yet: which relations that language produces |
| 1 · the statement | in one line, what is being checked; the relations from the graph with confidence and line |
| 2 · the sample | at least ten scattered points, half from the graph (for false relations) and half from the source (for missing ones) |
| 3 · the source | it opens each point: right, wrong, or not decidable from the code |
| 4 · who produced it | parser, rule, package or description: it decides what can be done |
| 5 · the answer | first from the source, then the numbers («9 out of 10 checked»), never a made-up percentage on the whole program |

The skill also lists the points to check first in C# and Visual Basic, those MdExplorer has been reading only recently: the
references between projects, the .NET Framework types, the events, the forms specific to VB, the names in strings, the SQL
in strings, dependency injection.

## The rules: the relations the parser does not see

Sometimes the relation is there, but it is in a string or in a registration: `cmd.CommandText = "PKG_RAPPORTI.ELENCO"`,
`services.AddScoped<IRapporto, RapportoSettimanale>()`. The parser records the **fact** (who, where, with which string or
which type); a **rule** says what it means, and MdExplorer applies it to all the points.

1. Mark writes the rule and tries it dry (`code_rule_try`): MdExplorer says how many points it relates and which not, and why.
2. It opens in the source the example points MdExplorer gives back.
3. It proposes it (`code_rule_propose`): in Mark's tab «Improve the graph» appears, with the problem, the numbers and a yes or a no.

Rules are of two kinds. **Dispatch**: a string names the method that runs (relation `dispatches`), or a
symbol of **another language**, like the database procedure called by the code. **Registration**: an abstraction
resolves to the implementation registered elsewhere (relation `resolvesTo`): a dependency injection container, an
`[Export]` attribute.

When the target is not in the graph, because the database code has not been analysed yet, the relation is
made all the same towards an **external symbol** with the name written in the code; when those sources arrive, the rule is
applied again and the relation moves to the real symbol. A rule that relates less than 60% of the expected points
is rejected: targets outside the graph do not count against it.

A rule that was approved and then found wrong is corrected by proposing it again with the same name. If no rule can be
right, Mark withdraws it (`code_rule_remove`), with all its relations, **after you agree**: the reason stays
in the log, and the rule stays in the Git history.

## The added languages, with their TBox

A language MdExplorer does not know is added with a **package**: a `.mde-languages/<id>/` folder with the
rules (`language.yml`), the prompt for the descriptions, the skills for the agents, the findings. Mark tries it dry
(`code_language_try`) and proposes it (`code_language_propose`); it is carried from one project to another with «Export…»
and «Import language…» in the «Development environment» window.

Every package has its own **`tbox.ttl`**: which symbol types and which relations its rules produce, each with
the rule of `language.yml` it comes from. MdExplorer writes it from the rules, when you approve the proposal, at import and
at export, so the zip always has the one matching the rules of that moment. It is not written by hand: you change the rules, and
it follows them. `code_ontology` returns it for each package of the project.

## The findings: what only MdExplorer can correct

If the wrong relation comes from MdExplorer's parser, neither Mark nor you can change it. Mark writes a
**finding**, `.mde-code/_findings/rilevazione-YYYY-MM-DD.md`: the **forms** of the code (a skeleton with made-up
names, a regular expression) and the **numbers**, never the code, the names of classes, tables or servers.
The findings of the language packages are in the package, in `findings/`.

The findings reach those who maintain MdExplorer with **«Send diagnostics»**, in the projects list: you tick
«Attach MarkAgent's findings», look at the preview, send. Without a network, «Save the zip».

## The tools

| Tool | What it does |
|---|---|
| `code_ontology` | the TBox of the graph and, per language, what its parser has produced; the TBoxes of the packages |
| `code_schema` | the content of this project's graph: the numbers per type and relation, the facts for the rules, the active rules, the ready-made queries |
| `code_query` | a ready-made query, by name: what the code uses and the graph knows only by name, where in the repository what is missing lives, the files not analysed, the entry points, the flow from a symbol |
| `code_rules` | the active rules and the proposed analyses |
| `code_rule_try` · `code_rule_propose` · `code_rule_remove` | trial, proposal and withdrawal of a rule |
| `code_language_try` · `code_language_propose` | trial and proposal of a language |
| `code_analysis_propose` | proposes the files to add to the graph when the answer is in code not analysed yet |

[Back to the section](../README.md)
