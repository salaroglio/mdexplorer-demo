---
type: Document
title: "Trial 5: the graph goes to Git"
---

# Trial 5: the graph goes to Git

## TL;DR

The graph does not live in the graph database of whoever made it: it lives in the **graph files** written in the
project, one per source, and those go to Git like a document. Whoever downloads the project has the graph ready, with
the descriptions, without re-analysing and without spending one AI call.

- In the «Changes» tab there are `.development.yml` and the `.mde-code/` folder: you commit them like everything else.
- A colleague who opens the project finds the graph loaded at the first opening; only what changes afterwards is re-analysed.
- The graph database can be deleted: it is rebuilt from the graph files.

## What to do

1. Open the **«Changes»** tab at the bottom of the left panel.

   ![The Changes tab: .development.yml modified and the new graph files of .mde-code](assets/schermate/differenze.png)

   If you see only `.development.yml`, press the button to read again from Git, at the top right of the tab: the new
   files appear.

2. Read the list. `.development.yml` is **modified** (the `example` folder with the tag and the language); under
   `.mde-code/code-graph/example/` there are the **new** files: one `.ast.ttl` and one `.doc.ttl` per source, 30 in
   all.
3. Commit as you do for a document ([trial 6 of the tour](../../tour/06-git.md) says how). A message that tells
   the truth: «code graph of the help desk, with the descriptions».

## What a colleague finds

When a colleague pulls and opens the project in MdExplorer:

- the tree shows `example` already marked as a development environment, because the tag is in `.development.yml`;
- at opening, MdExplorer loads the graph files of `.mde-code/` into **their** graph database (Fuseki): the graph is
  there, with the descriptions, before they even open the «Development environment» window;
- in the Mark Agent tab the graph tools are on, because the folder has a chosen language;
- if they touch a source, the next analysis re-analyses **only that one**, and if a signature changes the report tells
  them the description is to review.

Whoever does not use MdExplorer still finds, next to each source, a readable text file that says what is inside and
what it is for. It is the outcome of the code analysis, delivered with the code, in **Turtle**: a standard format,
which loads into any RDF database and can be queried in SPARQL even without MdExplorer.

## Why the graph files and not the database

| | Graph files in `.mde-code/` | Graph database |
|---|---|---|
| where it is | in the project, on Git | on the computer of whoever uses it |
| who writes it | the extractor; Mark, with the descriptions and the fixes | MdExplorer, from the graph files |
| if it is lost | the code analysis is redone (and the descriptions are redone with Mark, at a cost) | it is rebuilt from the graph files, for free |
| what it is for | truth, history, review | fast queries, search, view |

Git history works for the graph too: a `git diff` on a graph file says which symbols and which relations a commit
added or removed, and `git blame` on a `.doc.ttl` says when a description was written, or fixed.
The graph file says who wrote each description today ([trial 4](04-analyse-the-code.md)); Git also remembers the
earlier versions and who had written them.

## And if I remove the tag?

Removing «Mark as development environment», the folder stops being analysed; the graph files stay until you delete
them, and the graph with them. It is an open choice of MdExplorer: the truth follows your decision, it does not guess it.

[← Trial 4](04-analyse-the-code.md) · [Back to the section](../README.md) · [Back to the start](../../README.md)
