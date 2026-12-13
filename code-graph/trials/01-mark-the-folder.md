---
type: Document
title: "Trial 1: mark the folder"
---

# Trial 1: mark the folder

## TL;DR

A folder becomes a «development environment» with one menu item. MdExplorer recognises the languages inside it,
you choose which ones to read, and «Analyse the code» does it: in a few seconds the example program is a graph.

- One gesture: right-click the `example` folder, «Mark as development environment».
- The «Development environment» window says what it found (C#, 15 files) and what it will do.
- «Analyse the code» writes the graph files in `.mde-code/` and loads them into the graph database. No AI: the description is step 2, in trial 4.

## What to do

1. In the document tree open `code-graph` and **right-click** `example`.
2. In the menu choose **«Mark as development environment»**. The folder changes icon, and the
   **«Development environment»** window opens.

   ![The Development environment window: C#, 15 files, ready](assets/schermate/ambiente-di-sviluppo.png)

3. Read the window. Under «Detected languages» there is **C# · 15 files · ready**: *ready* means the extractor is
   already there (for C# it is Roslyn, inside MdExplorer; for PowerShell it is the language's official parser). For a
   TypeScript, Python or Java project you would see a «Download the grammar» button instead: only once, from 0.5 to 1.5 MB.
   The line «Changes are read from Git» says how MdExplorer will know, next time, what to re-analyse.
4. Under **«Code description with the LLM»** choose **«Only on request»**. The other option, «Describe everything, in
   the background», starts Mark by itself after every reading of the code: handy in everyday work, but here you want
   to see one step at a time. You can change the choice whenever you like, in the same window.
5. Look at the two steps at the bottom. **«1 · Code analysis»**, «Analyse the code»: it reads the code with the parser,
   classes, functions and who calls whom, with no AI. **«2 · Description»**, «Describe with Mark»: for now it is off,
   with the text «The code analysis must be run first (step 1).»
6. Press **«Analyse the code»**.

## What happens

In a couple of seconds the window shows **«Code analysis completed»**:

![Code analysis completed: 15 files in scope, 15 re-analysed, 15 graph files loaded, 0 failed](assets/schermate/analisi-completata.png)

- **15 files in scope (mode git)**: the C# files of the folder, read from Git's list.
- **15 candidates, 15 re-analysed**: the first time everything is read. If you run it again without touching the code, you will see «0 re-analysed».
- **15 graph files loaded into the database, 0 failed**: how many graph files ended up in the graph database.

Now «Describe with Mark» is on. At the bottom there are **«Open the graph»** ([trial 2](02-look-at-the-graph.md)) and
**«Open the report»**.

Under «Describe with Mark» there is the estimate for step 2, which you do in [trial 4](04-analyse-the-code.md): a table
that says «not computed yet». The figures are computed on command, because the calculation re-reads all the graph files
of the folder. Press **«Recompute»**: in a few seconds the table says **56 symbols to describe in 15 files** and **34
requests to the LLM** over 5 levels, and the line «Descriptions and triples computed on …» says when. If the table is not
there, close the window and open it again (right-click `example` → **«Development environment…»**): with versions of
MdExplorer before 2026.12.04.2 it only appears this way.

![The table after «Recompute»: 56 symbols to describe in 15 files, 34 requests to the LLM over 5 levels](assets/schermate/tabella-descrizione.png)

For now press **«Open the graph»**.

From this moment Mark has the graph tools: MdExplorer turns them on by itself after «Analyse the code». With Claude
Code they work in the conversation that is already open too; with GitHub Copilot and opencode, from a new conversation.

## What changed in the project

Open the **«Changes»** tab at the bottom of the left panel: there are new files.

| File | What it is |
|---|---|
| `.development.yml` | the `example` folder with the `program` tag and `codeGraph.languages: [csharp]` |
| `.mde-code/code-graph/example/**/*.ast.ttl` | one graph file per source: the symbols and the relations the extractor read |

Open a graph file, for example `.mde-code/code-graph/example/Assistente/ServizioAssistente.cs.ast.ttl`: it is a text
file in **Turtle**, the standard format of RDF graphs, one line per fact. In it you find the file, the class, its methods
with their parameters, and the relations, each with its type, its confidence and its line:

```turtle
<urn:mde:edge:86360773…:contains:a6549e2e…:14> a code:Edge ;
    code:relation "contains" ; code:confidence "extracted" ; code:line 14 .
```

This is what goes to Git, in [trial 5](05-the-graph-goes-to-git.md). Since it is Turtle, people who do not use
MdExplorer can read it too: any Apache Jena tool, or another RDF database.

## If something goes wrong

- **The `example` folder is not visible**: the tree shows the folders that contain a markdown document; `example` has a
  README on purpose. In your own project, put a README in the program folder.
- **After a tree refresh the folder has lost its icon** and the menu no longer shows «Code graph»: open the project
  again from the projects page. The tag is saved; it is the tree that has not read it again.
- **«N files analyzed with an earlier version of the extractor»**, in orange at the top of the window: after an
  update, MdExplorer reads the code better than before, but it does not redo the graph files by itself. Press **«Analyse
  the code»**: it re-analyses those files. If you press «Describe with Mark» without doing it, the window asks you first:
  Mark would describe the old graph.
- **«No file of a known language in this folder.»**: the folder contains no sources in the languages MdExplorer can
  read (C#, PowerShell, TypeScript, JavaScript, Python, Java).

[Trial 2: look at the graph →](02-look-at-the-graph.md) · [Back to the section](../README.md)
