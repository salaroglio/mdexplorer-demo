---
type: Document
title: MdExplorer, the demo project
description: The demo project of MdExplorer. A presentation, ten things to try with your own hands, and a case study for the AI agent to work on.
mde:
  author: Mark
---

# MdExplorer, the demo project

> **TL;DR** — This project shows what MdExplorer does by using MdExplorer. There is a presentation to
> watch, a tour of ten things to try, and a case study for MarkAgent, the AI agent, to work on.
> Everything you see is a markdown file inside a git repository.

MdExplorer is the place where people and AI agents work on the same documents. People read, correct and
present. Agents read, write and verify. There is one format, markdown, and one history, git.

## Where to start

| If you have | Open | What you find |
|---|---|---|
| ten minutes | [The presentation](presentation/mdexplorer.md) | the idea, in twenty slides |
| half an hour | [The tour: try it yourself](tour/01-living-documents.md) | ten things to try |
| an hour | [The case study](case-study/README.md) | a project for the AI to work on |
| half an hour more | [The agent city](agent-city/README.md) | AI agents that live in the project, and the workflow that makes them work together |
| half an hour, for developers | [The code graph](code-graph/README.md) | code read by MdExplorer and queried by Mark |

## The tour: try it yourself

| # | Page | What you try |
|---|---|---|
| 1 | [Living documents](tour/01-living-documents.md) | included files, commands that run, text you correct in place |
| 2 | [Diagrams that answer](tour/02-diagrams.md) | a click lights up the relations, one colour per type |
| 3 | [MarkAgent](tour/03-markagent.md) | the AI agent that reads and writes the documents of the project |
| 4 | [Presentations](tour/04-presentations.md) | slides written in markdown, corrected from the slide itself |
| 5 | [Word, PDF and site](tour/05-word-pdf-site.md) | the delivery formats, regenerated when needed |
| 6 | [Git without the terminal](tour/06-git.md) | what changed, who changed it, how to save |
| 7 | [Rules, skills and MCP](tour/07-rules-skills-mcp.md) | how the agent learns the way your team works |
| 8 | [Tests written in plain language](tour/08-e2e-tests.md) | the agent checks a site and leaves the evidence |
| 9 | [Redmine issues](tour/09-redmine.md) | MarkAgent reads and updates the issues, with your personal key |
| 10 | [The Telegram remote control](tour/10-telegram.md) | your personal bot and the project notice channel |

## The agent city

AI agents can also **live** in the project: each one is a person's assistant, prepares the work and hands it to you to
check; the steps are carried by a workflow you start. [Seven trials](agent-city/README.md) to see it with your own
hands, on a public tender: five people, five agents, a synthesis and your decision; and a
[presentation](agent-city/presentation/agent-city.md).

## The code graph

MdExplorer also reads **code**: you mark a folder as a development environment and the program becomes a graph of classes,
methods and relations, with the line and with how sure each relation is. You look at it, read it in a report and query it with
Mark, who answers with facts and cites the lines; Mark also writes what each file and each method is for, and fixes it
when you ask. [Ten trials](code-graph/README.md) on small programs written on purpose, in C#, in
Visual Basic and in C/C++, on the PL/SQL database and on the Web Forms pages: from the page button to the real tables,
Mark checking the graph against the source, and the C++ read by a real compiler.

## The case study

[Alpina Servizi](case-study/README.md) is a made-up company trying an AI assistant for its help desk.
The folder holds the requirements, the architecture, the plan, the minutes of a meeting and a presentation.
**Three inconsistencies** are hidden in the documents: ask MarkAgent to find them.

## One more example: the wiki that maintains itself

The [llm-wiki](llm-wiki/README.md) folder shows another way to use an MdExplorer project: a wiki that an AI
agent keeps up to date, following the pattern proposed by Andrej Karpathy.

## The documents speak OKF

Every document of this project is in the **Open Knowledge Format** (OKF), the open format proposed by Google
to give AI agents the knowledge of an organisation: a folder of markdown files, each with its front matter
and its `type`. Any tool that reads OKF understands them without MdExplorer.

- Open a document: the strip above the text shows its type, its author and, where present, status and expiry.
- The tag button in the toolbar changes type, status, description and tags.
- In «Project settings», tab «OKF», «Check» verifies every document at once.

MdExplorer's own keys (the author, the document type, the slide settings) live under `mde:`, so they never
mix with OKF's. The [wiki](llm-wiki/README.md) also uses `index.md` and `log.md`, the two files OKF reserves
for the index and the journal of a folder.

## How this project is laid out

```plantuml
@startmindmap
!theme plain
<style>
mindmapDiagram {
  node {
    BackgroundColor #F1F3F4
    LineColor #5F6368
    RoundCorner 8
    Padding 6
  }
  :depth(0) {
    BackgroundColor #E8F0FE
    LineColor #1A73E8
    LineThickness 2
    FontStyle bold
  }
  boxless {
    FontColor #5F6368
  }
}
</style>
* Demo project
** presentation
***_ the MdExplorer presentation
***_ behind the scenes
** tour
***_ ten things to try
left side
** case-study
***_ requirements, architecture, plan
***_ minutes and committee slides
** code-graph
***_ ten trials on the code
***_ the help desk program
** llm-wiki
***_ a wiki maintained by the AI
@endmindmap
```

---

*This repository is part of [MdExplorer](https://github.com/salaroglio/MdExplorer), free software under the
MIT licence. In MdExplorer it opens from Mark's guide, with "Create demo project". The Italian version of
this demo is on the `main` branch of the same repository.*
