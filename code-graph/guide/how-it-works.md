---
type: Document
title: How the code graph works
---

# How the code graph works

## TL;DR

The code graph is built in two phases: a **program** reads the code and writes, for each source file, a list of
symbols and relations, with the line and with how sure it is of each one; then **Mark**, the AI agent, reasons on that graph and,
if you ask it, writes what each file and each symbol is for, and corrects it when you tell it that it is wrong.
Nothing is invented: what is in the graph was read in the code, and every fact says where it comes from.

- The graph is **deterministic**: same code, same graph. AI comes in only where reasoning is needed.
- The source of truth is **text files in the project** (`.mde-code/`), which travel with Git; the graph database is an index.
- Every relation has a **degree of confidence**: certain, inferred or ambiguous. Mark says so when it answers.

## Two phases: the parser and Mark

```plantuml
@startuml
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "Source code\n(«program» folder)" as src
rectangle "Extractor\nRoslyn (C#, VB), PowerShell\nor tree-sitter" as ext
file "Graph files .ast.ttl\none per source" as scripts
database "Graph database\none graph per folder" as db
rectangle "Graph view\nReport" as view
rectangle "Mark\n20 tools" as mark
file "Descriptions\n.doc.ttl" as doc

src --> ext : reads
ext --> scripts : writes
scripts --> db : loaded
db --> view
db --> mark : queries
mark --> doc : «Describe with Mark»\ncode_set_description
doc --> db : loaded
@enduml
```

1. **The parser.** When a folder is marked as a «Development environment» and has a language chosen, MdExplorer
   reads the files of that language with an extractor: **Roslyn** for C# and Visual Basic .NET (the compiler itself,
   which MdExplorer carries with it: no SDK to install; from the project file, `.csproj` or `.vbproj`, it takes the
   namespace, the options and the referenced libraries), the **official PowerShell parser** for `.ps1` scripts, also in the
   package, **tree-sitter** for TypeScript, JavaScript, Python and Java, with one grammar per language downloaded at
   first use. The extractor writes one **graph file** per source, in **Turtle** (the standard format of RDF graphs): the
   symbols (classes, interfaces, methods, properties, fields, with their parameters), the relations between them and the line where they are.
2. **The graph database.** The graph files are loaded into the **graph database** (Apache Jena Fuseki), which
   MdExplorer starts by itself, on your computer, without you seeing anything. Each «program» folder has its own graph. From there the
   «Code graph» page, the report and Mark's tools read.
3. **Mark.** In the «Mark Agent» tab the agent has about twenty tools for the graph: ten to read it and write the
   descriptions (find a symbol, describe it, the outline of a file, the neighbours, the impact, the path, the overview,
   the inventory, where the code is, correct a description), the others to understand how it is made and improve it (see
   [How Mark checks the graph](how-mark-checks-the-graph.md)). It uses them by itself when the question is about the code; from the graph page you ask it with a
   right-click. With «Describe with Mark» it reads the code and writes what the file is for and, for each symbol,
   a **description** with the meaning of the parameters and of the return value: they end up in a second graph file next to the first,
   and in the graph.

## What is in the graph

| Nodes | Relations | Confidence |
|---|---|---|
| file, class, interface, record, struct, enum, method, constructor, property, field, event, parameter | `contains` (the file contains the class, the class the method) · `inherits` · `implements` · `references` (the type of a field, of a parameter, of a return value) · `calls` · `instantiates` · `imports` · `reads` and `writes` (the tables of the SQL written in the code) | **extracted**: read in the code, no doubts · **inferred**: deduced, for example the call on an interface towards every class that implements it · **ambiguous**: several candidates and syntax alone cannot choose · **rule**: added by a rule you approved |

A symbol that is not in the folder, like `Console` or `Dictionary`, becomes an **external symbol** with its name:
the graph knows it is used, but does not describe it. The same goes for the tables and procedures named by the SQL.

In C# and Visual Basic there are also:

- **events**: whoever raises an event calls it, the event calls its handlers (`Handles`, `AddHandler`, `+=`); in VB
  the `WithEvents` field too, that is the control of a form or a page, leads to its handler;
- **SQL written in strings**: the method that writes a query reads (`reads`) the tables of `FROM` and `JOIN`, writes
  (`writes`) those of `INSERT`, `UPDATE`, `DELETE`, `MERGE`, calls the procedures of `BEGIN … END;`, `CALL`, `EXEC`. What counts is
  where the statement is written, even in pieces, not where it is run; if the table name comes from a variable, the
  target is the external symbol `?`. You try it in [trial 6](../trials/06-visual-basic-and-sql.md);
- **names in strings**, as facts for the rules: a name assigned to a property (`cmd.CommandText = "PKG.PROC"`),
  passed to a constructor, kept in a constant.

When the graph also has the database, read by a language package that declares itself `database: true` (the PL/SQL
of [trial 8](../trials/08-the-code-and-the-database.md)), the relations of the SQL in the code do not stay on the names: they go to the
real tables and procedures. MdExplorer relinks them by itself every time the graph files change (after a code analysis,
when the project opens, after a pull), in whatever order the folders are analysed, and says so.

Pages with a code-behind (ASP.NET Web Forms, [trial 9](../trials/09-the-web-pages.md)) are related to their C#
or Visual Basic class: the class `renders` the page, the control `calls` the method written in its `OnClick=`, the page
`calls` its `Page_Load`. The folder must be marked with both languages.

### Why confidence matters

Take `ServizioAssistente.Gestisci` in the [example program](../example/README.md): it calls `_motore.Proponi(ticket)`
on an interface, `IMotoreRisposte`, which has two implementations. Which one really runs is decided by whoever builds the
service, and the code of the method does not say. The graph does not choose: it marks **two** `calls` relations, one per implementation,
both **inferred**. When Mark answers «only `Gestisci` calls it, but which engine runs depends on the constructor»,
it is reading exactly that.

## Where things are

| What | Where | Does it go to Git? |
|---|---|---|
| the choice of languages per folder | `.development.yml`, `folders` entry | yes: it applies to the whole team |
| the extractor's graph files | `.mde-code/<folder>/<file>.ast.ttl` | yes: whoever does `git pull` has the graph without analysing again |
| the descriptions written by Mark | `.mde-code/<folder>/<file>.doc.ttl` | yes, as above |
| the report | `.md/codegraph/report.md` | no: it is regenerated |
| the graph database | in MdExplorer's data folder, outside the project | no: it is an index, rebuilt from the graph files |

The graph files are the **truth**: the database can be deleted and rebuilt from them. That is also why they must be
committed: a colleague who downloads the project finds the graph ready, and whoever does not use MdExplorer still finds a
readable text file for each source, which any RDF tool (Apache Jena, another RDF database) can load.

## What is read again, and when

The analysis never starts from scratch. If the folder is in a Git repository, MdExplorer asks Git **which files have
changed** since the last analysis and analyses only those again; outside Git it compares the hash of each file. A deleted
source takes away its graph file and its rows in the graph. A new extractor, that is a new version of MdExplorer
that reads better, does not silently redo the graph files: the graph page and the «Development environment» window say
how many files were read with the previous version, and «Analyse the code» analyses them again.

Mark's descriptions follow the same rule: «Describe with Mark» asks the AI only for the symbols **without a
description, with a changed signature or with a changed body**, and what the file is for only when it is missing. Renaming a
parameter makes Mark rewrite the description of that method, not of the other hundred.

The order comes from the graph: first the functions that call nothing in the program, then those that call only functions
already described, and so on up to the top. This way Mark describes a function knowing what the functions it calls do. If a
request to the LLM fails, whatever depends on it does not start, and the run says so; «Resume» redoes only those. When the
description of a called function changes, its callers become **«To review»**: they are not redone by themselves, you decide with
«Also review the N to review».

## Descriptions: who writes them and who corrects them

| What | Who writes it | Where you see it |
|---|---|---|
| what a **file** is for, in one or two sentences | Mark, with «Describe with Mark» or from the right-click on the file | under the file in the graph page («Purpose of the files»), in the report, in the `code_outline` and `code_overview` tools |
| what a **symbol** does, what it returns, the remarks | Mark, as above, or from the right-click on the symbol | in the symbol card, in `code_describe`, in the text search |
| what each **parameter** represents | Mark, as above | in `code_describe` |
| the parameters a **script** is launched with (the PowerShell `param()`) | Mark, as above; the script itself has no description of its own: it is the file's | in the script card, under «Details», and in `code_describe` |

A wrong or incomplete description is **corrected by Mark while talking with you**: «the description of `Gestisci` does not say
that…, fix it». Mark reads the source again and uses `code_set_description`; MdExplorer checks the request (a parameter
that does not exist, an old signature: rejected, with the reason), updates the `.doc.ttl` graph file and the graph. Nobody
writes the graph files by hand: they are regenerated, and a manual change would be lost at the next analysis.

Every description says who wrote it (`writtenBy`: the instructions, the engine and the model, or
`code_set_description` for a correction) and for which signature, which body and which context (`signatureHash`,
`bodyHash`, `contextHash`). The full history, with the previous versions, is kept by Git.

## What the graph does not know, today

- **The meaning, by itself.** The graph says *that* `Gestisci` calls `Scala`, not *why*. The why is added by Mark
  with the descriptions, or read in the source when it answers.
- **The reads of a field inside a method.** `SogliaFiducia` is used in `Gestisci`, but the relation is not there: the graph
  records the types of the fields, not who reads them. Mark makes up for it by opening the file (you see it in [trial 3](../trials/03-ask-mark.md)).
- **Languages without an extractor** (Go and Rust are coming) and external dependencies (NuGet, npm packages): they stay
  external symbols, without structure. A language MdExplorer does not know can be added with a package (see
  [How Mark checks the graph](how-mark-checks-the-graph.md#the-added-languages-with-their-tbox)).
- **SQL outside the code** (XML files, configuration, the database itself) and the database schema: the tables are
  names, without columns.
- **Which relations matter.** On a big project (PlantUML: 3,662 Java files) one third of the relations is ambiguous and the
  shortest path between two distant classes can go through a common `import`, which says nothing. Deciding what
  is knowledge and what is noise is MdExplorer's next step.

[Back to the section](../README.md)
