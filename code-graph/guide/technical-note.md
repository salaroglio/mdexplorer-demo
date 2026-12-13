---
type: Document
title: "Technical note: Fuseki, Java, the grammars and the compiler"
---

# Technical note: Fuseki, Java, the grammars and the compiler

## TL;DR

The code graph lives in the **graph database**, Apache Jena Fuseki, which MdExplorer includes in the package and starts
by itself: the computer needs **Java 21**, the same that runs PlantUML. For languages other than C# and PowerShell
a small grammar is downloaded from mdexplorer.net, once per language.

- No service to install or configure: the graph database starts with MdExplorer, on a local port, and stops with it.
- The data is in MdExplorer's data folder, outside the project; the graph files in the project are enough to rebuild it.
- Everything works without a network, except the first download of a grammar.

## What you need

| What | Why | Where it is checked |
|---|---|---|
| **Java 21** or later | Fuseki 6 is written in Java 21; MdExplorer refuses an older one and says so | at startup MdExplorer checks the configured Java and, if it had chosen it itself and it is old or gone, replaces it with the best one it finds and says so; in the settings there is «Detect the best» |
| **Network**, once per language | to download the tree-sitter grammar (0.1-1.5 MB) | the «Development environment» window, «Download the grammar» button |
| **Network**, once, for **C and C++** | to download the Clang compiler with its headers (about 85 MB) | the «Development environment» window, «Download the compiler» button |
| **An AI engine** for the project | for «Describe with Mark» and for the questions in the Mark Agent tab | project settings, «Project engine»; the model for describing, in the «Development environment» window |

For **C# nothing is needed**: the extractor is Roslyn, the compiler, which MdExplorer carries with it and uses without an SDK,
without MSBuild and without really compiling the program. The same for **PowerShell**: the official parser of the
language is in the package, and `pwsh` does not need to be installed.

## Fuseki, in two lines

Fuseki is the Apache Jena server: an **RDF** database, that is a graph of «subject, relation, object» triples, which is
queried in **SPARQL**. MdExplorer starts its own instance, reachable only from the computer itself, with a
`code` dataset where each «program» folder has its own named graph. The same Fuseki is the memory of the agents of the
[agent city](../../agent-city/README.md), when it is on.

Inside, the vocabulary is the `mde-code` ontology: a symbol is a `code:Symbol` with `code:kind`, `code:qualifiedName`,
`code:signature`, `code:line`; a relation is a direct triple (`code:calls`, `code:implements`…) plus a
«relation» node (`code:Edge`) that carries the line and the confidence; a description is a `code:Description` bound to the symbol, and what
a file is for is a `code:FileDescription` bound to the file. The full-text search (`code_find_symbol` with a
fragment) is done by the jena-text Lucene index on the names and the descriptions.

The graph files in `.mde-code/` are already these triples, written in **Turtle**: MdExplorer loads them into the graph
database as they are,
one file per graph, without translating them. Anyone can load them into another RDF database or query them with the
Apache Jena tools.

## Where the data ends up

| System | Folder of the graph database |
|---|---|
| Windows | `%AppData%\MdExplorer\fuseki-data` |
| Linux | `~/.local/share/MdExplorer/fuseki-data` |
| macOS | `~/Library/Application Support/MdExplorer/fuseki-data` |

It can be deleted: the next time the project opens MdExplorer loads the graph files of `.mde-code/` again and the graph
is back as it was. The opposite does not hold: without the graph files the graph cannot be rebuilt, which is why they are committed.

The downloaded grammars are next to it, in `grammars/<platform>/`, one per language, with the version and
the hash, and the C/C++ compiler in `clang/<platform>/`: MdExplorer checks the hash before installing them and installs
nothing that does not match.

## Keeping the graph database tidy

In the «Development environment» window, under the numbers of the folder, there is **«Graph database status (Fuseki)»**:
**OK** or **Needs attention**, with the reason. The database on disk is made of *generations*: every load adds,
and the space of the old versions is recovered only by compacting.

| Command | What it does | When it is needed |
|---|---|---|
| **Reload the graph database from the files** | loads into the database the graph files already in `.mde-code`, for the whole project; it does not read the sources again and does not use the LLM | after a pull that brought new graph files, or when the status says some files are on disk but not in the database |
| **Reload this folder into the graph database** (on the «This folder» row) | removes the folder from the database, reloads it from its graph files, then compacts | when the graph of a folder looks different from its files |
| **Compact now** | rewrites the database of all projects keeping only the data in use; at the end it restarts the database | when the status recommends compacting: on a big database it takes tens of minutes and as much free space |
| **Check the content** | counts the triples, the graph files on disk and in the database, the projects that use it | to understand what takes up space, or whether a load was interrupted |

Reload and compaction run as background tasks: the progress is in the panel at the bottom right.

## What it costs

On MdExplorer's test machine (a Linux virtual machine) the whole code of **PlantUML**, 3,662 Java files,
was analysed and loaded in **202 seconds**: 40,002 symbols and 210,791 relations, 1.1 GB on disk, about 1 GB of
memory for the graph database. Mark's queries to the graph answer in tens or hundreds of milliseconds; the overview of a
project this big is the only one that takes more than three seconds. The example program of this section, fifteen files, is
analysed in less than a second.

«Describe with Mark» is the only step that uses up your AI subscription: one request to the LLM for each group of symbols of the
same file at the same level, only for what is missing or has changed. For the fifteen example files that is 34 requests,
a couple of minutes. On PlantUML it would be 13,429 requests over 49 levels, plus 3,229 getters, setters and constants that
MdExplorer describes by itself without asking anything: that is why the window shows the count before starting, and why
the model for describing is chosen separately (with Claude Code the default is `haiku`, the lightest). The questions in the
tab and the corrections of the descriptions cost as much as a normal conversation with Mark.

[Back to the section](../README.md)
