---
type: Document
title: The questions Mark can answer
---

# The questions Mark can answer

## TL;DR

When a folder has a graph, Mark receives the graph **tools** (MCP tools of the `code` group): here are the ten to
read it and correct the descriptions; those to understand how it is made and improve it are in [How Mark checks the graph](how-mark-checks-the-graph.md#the-tools). It chooses them by itself based on the question; you do not have to name them. This page says what
each one does and a question that triggers it, so you know what to expect and what to ask; and which questions you can ask without
writing, from the graph.

- They all start from a **symbol**: an id, a qualified name, or a text search (`code_find_symbol`).
- An ambiguous name is not guessed: Mark offers you the ids to choose from.
- The answers quote file, line and **confidence** of the relation; where the graph is silent, Mark reads the source and says so.
- Mark does not write queries to the graph database: it asks MdExplorer, which runs them on its behalf and answers with the facts.

## The tools to read the graph

| Tool | What it does | A question that triggers it |
|---|---|---|
| `code_find_symbol` | finds symbols by qualified name, simple name or **free text** (names, signatures and descriptions, with the full-text index) | «Which method computes the share of tickets closed at the first contact?» |
| `code_describe` | card of a symbol: kind, signature, file and line, parameters with type, direction and description, whether the description needs review | «Describe `ServizioAssistente.Conferma` to me with its parameters» |
| `code_outline` | what a file is for and its symbols, in the order they appear | «What is in `Conoscenza/CatalogoFaq.cs`?» |
| `code_neighbors` | the neighbours of a symbol: outgoing or incoming, by relation, up to five hops | «Who implements `IMotoreRisposte`?» · «Who calls `Proponi`?» |
| `code_impact` | everything that, going backwards, depends on a symbol (who calls it, who calls whoever calls it…) | «What breaks if I change the signature of `INotifica.Invia`?» |
| `code_path` | the shortest path between two symbols | «How do you get from `Program.Main` to `TassoPrimoContatto`?» |
| `code_overview` | the overview of the folder: how many symbols per type, how many relations, the most connected, the biggest files with their purpose | «Give me an overview of the help desk program» |
| `code_inventory` | what is in the graph, folder by folder: languages, files and symbols read, how many already have a description, the last description run and those in progress | «How far along is the description of the program? Is it finished?» |
| `code_roots` | where the code is on this computer: the project folders and the external roots (code that lives outside, with an alias) | «Where is the backend code on this computer?» |
| `code_set_description` | **writes**: corrects or completes a description, of the file or of a symbol with return value, remarks and parameters; MdExplorer checks it and updates the `.doc.ttl` graph file | «The description of `Gestisci` does not say that the ticket is stored before the proposal: add it» |

They all want the **project name**, which Mark takes from `get_projects`: that is why in the first answer you see it
call that one too.

`code_set_description` is the only one that writes, and it writes only descriptions: the facts read by the parser (who calls whom, the
lines) are not touched, and Mark never writes the graph files in `.mde-code/` by hand. You try it in
[trial 4](../trials/04-analyse-the-code.md).

## From the graph, without writing

In the «Code graph» page the right-click asks the question for you. The answer arrives in Mark's window,
in the same conversation as the tab, and you can go on asking from there.

| Right-click on | Item | What it asks Mark |
|---|---|---|
| a symbol | «Ask MarkAgent about «X»» | to explain it: what it is for, what it receives and returns, who calls it, what it calls, the effects, the delicate points |
| a file | «Ask MarkAgent to explain «X» and its relations» | what the file is for and why it has relations with the others, those drawn |
| a relation | «Ask MarkAgent: what does «A → B» mean?» | to read the points of the code the relation comes from and say whether it is certain, inferred or ambiguous |
| a symbol | «Describe with Mark» · «Describe with Mark again» | to write, or rewrite, the description of that one symbol: this is not a question, it updates the graph file |
| a file | «Describe the file with Mark» · «Describe the file with Mark again» | the same, for what the file is for |

## How to read an answer

An answer from Mark about the graph has three ingredients, and it is worth recognising them:

1. **The fact, with the line.** «`Proponi` is called by `ServizioAssistente.Gestisci`, in `Assistente/ServizioAssistente.cs`,
   line 32.» It comes from the graph: you can open the file and check.
2. **The confidence.** «The call towards the two concrete classes is *inferred*.» The graph tells what it has read apart from what
   it has deduced, and Mark reports it. An *ambiguous* relation is called such.
3. **The limit.** «`code_impact` on the threshold finds only who builds the class: not enough, I am reading the source.» When
   the graph does not cover the question, Mark does not fill the gap with a guess: it opens the file, and says so.

If an answer has none of the three, Mark probably did not use the graph: the conversation started before
the folder was marked (with Copilot or opencode). «New chat session» and try again.

## Questions the graph cannot handle today

- **«Who reads `SogliaFiducia`?»** The reads of a field inside a method are not relations. Mark makes up for it with the source.
- **«Why does `Scala` send a message to the second level?»** The graph has no whys; Mark's descriptions
  ([trial 4](../trials/04-analyse-the-code.md)) do, if you had the code described.
- **The descriptions just written, during a long run.** While «Describe with Mark» works, the descriptions enter
  the database in batches, every 200 requests or every five minutes: Mark may not see the latest ones yet.
- **«What does the template of this Angular component do?»** HTML templates are not in the graph.
- **«What is the path between two distant classes in a huge project?»** It can go through a common `import`, which
  says nothing: weighing the relations is MdExplorer's next step.

## What they cost

The graph tools weigh about **2,500 tokens** of description per conversation and answer in tens of
milliseconds; the cost of an answer is that of Mark's reasoning, in our trials between two and eleven cents.
The `code` group is on by default when a folder has a language chosen; it can be turned off in the project
settings, under «MCP tools in the context».

[Back to the section](../README.md)
