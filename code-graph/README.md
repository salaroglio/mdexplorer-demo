---
type: Document
title: The code graph
---

# The code graph

## TL;DR

MdExplorer reads the code of a program and turns it into a **graph**: classes, methods, who calls whom, who implements
what, with the line and with how sure it is of each relation. You can look at the graph, read it in a report and, above
all, **Mark**, the AI agent, queries it, so it answers about the code with facts and not from memory; and Mark writes,
and corrects when you ask, what each file and each method is for. This section lets you try it on a small program,
written on purpose.

- Ten trials, in order, a little over an hour: the first five on the C# program, 6 and 7 on a Visual Basic program with SQL in the code and on checking the graph, 8 on its PL/SQL database, 9 on the Web Forms web pages, 10 on a C and C++ program.
- The programs are in **C#** and in **Visual Basic .NET**, which need nothing to install (they are read by the compiler that MdExplorer carries with it), and in **C/C++**, whose compiler is downloaded at the first analysis.
- Trials 3 and 4 need an AI engine configured for the project (GitHub Copilot, Claude Code or opencode).

## The case

The [case study](../case-study/README.md) tells the story of the pilot of an AI assistant for the Alpina Servizi help desk.
Here is the **program** of that pilot, in small: fifteen C# files in [example/](example/README.md). A ticket
arrives, the assistant proposes an answer by searching the FAQ, an operator confirms it or passes the ticket to a
colleague, and the metrics count how many tickets are closed at the first contact. Two interfaces with two
implementations each, a threshold that decides, a number the committee wants to see: enough to ask real questions.

Next to it is the **weekly report** of the same help desk, in Visual Basic, in [example-vb/](example-vb/README.md):
two files that read the tickets from the database, write the history and close the week with a procedure. And the
**database** it uses, in PL/SQL, in [example-db/](example-db/README.md): the tables, the package with the procedure, a
trigger; it is read by the language package in `.mde-languages/plsql/`. And the **web pages** in ASP.NET Web Forms, in
[example-web/](example-web/README.md), with their code-behind in Visual Basic; they are read by the package in
`.mde-languages/webforms/`. Finally the **priority engine** of the tickets, in C and C++, in
[example-cpp/](example-cpp/README.md): Clang reads it, with the options of its Visual C++ project.

The example programs keep their Italian names and comments (classes, methods, tables, files), because Alpina Servizi
is an Italian company: the documents quote them exactly as they are written.

## The presentation

- [Code, explained by the code](presentation/code-graph.md): the idea and how it works, in eighteen slides.

## For those who want to know what is underneath

- [How it works](guide/how-it-works.md). The two phases, the parser and Mark; what is in the graph; why every relation has a
  degree of confidence; Mark's descriptions and who corrects them; what goes to Git and what does not; what the graph does not know yet.
- [The questions Mark can answer](guide/marks-questions.md). The tools to read the graph, with an example question for each,
  and the questions from the right-click on the graph.
- [How Mark checks the graph](guide/how-mark-checks-the-graph.md). The TBox that says how the graph is made, the check
  against the source, the rules, the added languages with their TBox, the findings for those who maintain MdExplorer.
- [Technical note: Fuseki, Java, the grammars and the compiler](guide/technical-note.md). What the computer needs, where the data ends up, how to keep the graph database tidy, what it costs.

## The path

| # | Page | What you try | Time |
|---|---|---|---|
| 1 | [Mark the folder](trials/01-mark-the-folder.md) | the folder becomes a «Development environment», you choose the language, you analyse the code | 3 min |
| 2 | [Look at the graph](trials/02-look-at-the-graph.md) | the graph page, from the files to the cascading calls, and the report | 5 min |
| 3 | [Ask Mark](trials/03-ask-mark.md) | who implements, who calls, what changes if I touch a threshold; and the right-click on the graph | 8 min |
| 4 | [Have Mark describe the code](trials/04-analyse-the-code.md) | Mark writes what each file and each symbol is for, from the leaves up; you search by meaning and have it correct a description | 10 min |
| 5 | [The graph goes to Git](trials/05-the-graph-goes-to-git.md) | the graph files in the project, the commit, what a colleague finds | 5 min |
| 6 | [Visual Basic and the SQL in the code](trials/06-visual-basic-and-sql.md) | a VB program, the tables it reads and writes, the procedure it calls, an event and its handler | 8 min |
| 7 | [Mark checks the graph](trials/07-mark-checks-the-graph.md) | how the graph is made, a relation checked against the source, what gets corrected and who does it | 10 min |
| 8 | [The code and the database](trials/08-the-code-and-the-database.md) | the PL/SQL database with its language package; the relations from Visual Basic move to the real tables and procedure | 8 min |
| 9 | [The web pages](trials/09-the-web-pages.md) | the Web Forms pages with their code-behind: from the button to the method that answers, down to the database | 8 min |
| 10 | [C and C++](trials/10-c-and-cpp.md) | the compiler downloaded on demand, the options from the project, a virtual call, a macro, C called from C++ | 6 min |

## Before you start

- Open this project in MdExplorer. The simplest way is **«Create demo project»** from Mark's guide.
- You need **Java 21** or later: the same Java as PlantUML. MdExplorer checks it at startup and, if it is missing, tells you where to get it.
- The AI engine is chosen **once per project** in the project settings, «Project engine» panel
  (see [MarkAgent in the tour](../tour/03-markagent.md)). Without it, trials 1, 2 and 5 work all the same.
- The trials write files in the project (`.development.yml`, `.mde-code/`): you see them in the «Changes» tab, and trial 5 has you commit them.

## What you will not see here

The graph of a big program (MdExplorer has been tried on PlantUML, 3,662 Java files), the other languages
(PowerShell, which like C# needs nothing; TypeScript, JavaScript, Python and Java, with a grammar downloaded at first
use; those added with a package, besides the PL/SQL of trial 8 and the Web Forms of trial 9), code that lives outside the project (the external roots), a rule
proposed by Mark and approved in the wizard, and the next step, which is deciding which relations of the graph are knowledge
and which are noise. The [guides](guide/how-it-works.md) talk about them; the rest is shown live.

[Back to the start](../README.md)
