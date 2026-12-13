---
type: Document
---

# Project instructions

This is the demo project of MdExplorer. Whoever is talking to you is trying it out: help them see what can be done.

## How to answer

- Answer in English, with short sentences and no jargon.
- When you state something about the documents, cite the document and the place.
- If something is not written in the documents, say so: do not make it up.

## How to write

- A document follows the `mde-doc` skill: it opens with a summary of three lines and three points.
- A diagram follows the `mde-plantuml` skill. Verify it before you write it, if you have the tool to do so.
- A presentation follows the `mde-slide` skill.
- A test of a site follows the `mde-e2e` skill.
- The documents of this project are in English: write in English, even when a skill is written in another language.

## How the project is laid out

- `case-study/` is a made-up project: the pilot of an AI assistant for the help desk of Alpina Servizi.
  When asked about the pilot, read those documents. The numbers are in `case-study/data/target-metrics.json`.
- `agent-city/tender/` is the tender of Nordica Crediti (ATLANTE project) that Pentagroup, a made-up company, is working on:
  the specification, the company profile, the tender register and the sheets the agents write. When asked about the tender,
  read those documents; every statement cites the section of the specification.
- `code-graph/example/` is a made-up C# program, the pilot of the help desk assistant of Alpina Servizi: it does not compile, it is
  read. Its names and comments are in Italian, because Alpina Servizi is an Italian company. When asked about that code, first use
  the graph tools (`code_*`), if you have them: answer with file and line and say whether a relation is certain, inferred or
  ambiguous; if the graph is not enough, open the source and say so. If asked to fix or complete a description of the code, read
  the source again and use `code_set_description`: never write the files of `.mde-code/` by hand.
- `code-graph/example-vb/` is a second made-up program, in Visual Basic .NET: the weekly report of the same help desk, with the SQL
  written in strings. The same rules as the C# program. When asked whether a relation of the graph is true, follow the
  `mde-code-check` skill: open the source, point by point, before answering.
- `code-graph/example-db/` is the made-up database of that program, in Oracle PL/SQL. It is read by the language package in
  `.mde-languages/plsql/` (with its skill `plsql-pacchetto`): do not change it unless asked, and its rules change only with
  `code_language_try` and `code_language_propose`.
- `code-graph/example-web/` are the made-up web pages of that program, in ASP.NET Web Forms with the code-behind in Visual Basic.
  The pages are read by the package `.mde-languages/webforms/` (skill `webforms-pacchetto`), the code-behind by Visual Basic; same rules.
- `code-graph/example-cpp/` is the ticket priority engine, in C++ with a part in C, read by Clang with the options of the
  project `Alpina.Priorita.vcxproj`. The same rules as the C# program: a call to a virtual method is certain towards the
  base class and inferred towards the concrete classes, say so.
- `tour/` and `presentation/` explain MdExplorer: do not change them unless you are asked to.
- `llm-wiki/` has its own rules, written in `llm-wiki/CLAUDE.md`.
