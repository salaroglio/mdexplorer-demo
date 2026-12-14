# CHANGELOG

## 2.2.0 — 2026-12-14
- The project is in the **Open Knowledge Format** (OKF): every document opens with `type`, and MdExplorer's keys (author, document type, slide settings, test steps) live under `mde:`. The «OKF» tab of the project settings checks it: 87 conformant documents out of 87.
- The wiki (`llm-wiki/`) uses `index.md` and `log.md` in OKF's format: the index without front matter, the journal with one heading per day. The pages declare their type with `type` instead of `kind`; the rules in `llm-wiki/CLAUDE.md` follow.
- README: the section «The documents speak OKF».
- Requires MdExplorer 2026.12.13.9 or newer.

## 2.1.0 — 2026-12-11
- Agent city, **trial 8, «Ask for a change while the round is open»**: the step sheet in the mail, the workflow map with «you are here», the step close up, the change request to who answers for the neighbouring step, and the change that applies at once to the round in progress.
- Requires MdExplorer 2026.12.11.9 or newer.

## 2.0.0 — 2026-12-08
- The agent city with **the workflow at the centre**. The tender round starts by starting the workflow (the icon next to `agent-city/tender/tender.workflow.md`, or «Start a workflow» in the mailbox), with the starting value `portal`; each step reaches whoever answers for its agent, ready to start.
- One agent, one job, one prompt: each card in `.github/agents/` has its own «Prompt template» with its parameters, and no more `skills[]`. The account manager only searches for calls for tenders; the synthesis belongs to a new agent, `offer-lead`, with the role «Offer lead» in `responsibilities.md`, who also decides whether to bid.
- The workflow (`tender.workflow.json`, `mde_workflow: 4`) without `skill` and `start`; the technical sheet has an optional entry point, `focus`. The workflow document is now called `tender.workflow.md`.
- Each round works in its own branch and its own copy («Enter the round»); at the end you merge it, keep it as a project branch, or bring only the workflow structure into `main`. Trials 2-6, the guides and the two presentations are rewritten on the new round; trial 3 is now «Start the workflow», trial 7 «End of the round» is new.
- New section **code graph** (`code-graph/`), ten trials as in Italian: C#, Visual Basic and SQL, the PL/SQL database, the Web Forms pages, Mark checking the graph, C and C++ read by Clang. The example programs keep their Italian names and comments.
- Requires MdExplorer 2026.12.06.14 or newer: projects created with 1.9.x keep the old workflow path in `.development.yml` and must be created again.

## 1.9.1 — 2026-11-14
- Trial 8, "Tests written in plain language": the test of the site follows the new MdExplorer site (www.mdexplorer.net, rewritten in November 2026). It checks the title and a text of the English home page, and the way from the home page to the code graph.

## 1.9.0 — 2026-11-12
- No changes in English. The Italian demo adds a ninth thing to try to its code-graph section (Web Forms pages with their code-behind, with a language package); the version rises in both languages so that they stay in step.

## 1.8.0 — 2026-11-12
- No changes in English. The Italian demo adds an eighth thing to try to its code-graph section (the database in PL/SQL, with its language package); the version rises in both languages so that they stay in step.

## 1.7.5 — 2026-11-12
- It needs MdExplorer 2026.11.11.5 or newer.

## 1.7.4 — 2026-11-12
- It needs MdExplorer 2026.11.11.6 or newer. Version 1.7.3 asked by mistake for 2026.11.12, a version that does not exist.

## 1.7.3 — 2026-11-12
- No changes in English. The Italian demo adds the screenshots of two things to try in its code-graph section; the version rises in both languages so that they stay in step. It needs MdExplorer 2026.11.12 or newer.

## 1.7.2 — 2026-11-12
- No changes in English. The Italian demo updates the slide of MarkAgent's code-graph tools in its code-graph section; the version rises in both languages so that they stay in step.

## 1.7.1 — 2026-11-11
- No changes in English. The Italian demo adds the class diagram of the code-graph ontology to its code-graph section; the version rises in both languages so that they stay in step.

## 1.7.0 — 2026-11-11
- No changes in English. The Italian demo adds two things to try to its code-graph section (Visual Basic with the SQL in the code, and MarkAgent checking the graph against the source), which the English demo does not have; the version rises in both languages so that they stay in step. It needs MdExplorer 2026.11.11 or newer.

## 1.6.0 — 2026-11-05
- The tour goes from eight to ten things to try. Number 9 is about Redmine issues: where the connection is set up, what stays in the project and what stays on your computer, what to ask MarkAgent. Number 10 is about the Telegram remote control: the personal bot and the project notice channel. Real screenshots, in English and in Italian. It needs MdExplorer 2026.11.05 or newer.

## 1.5.0 — 2026-10-23
- No changes in English. The Italian demo updates its code-graph section, which the English demo does not have; the version rises in both languages so that they stay in step.

## 1.4.0 — 2026-10-19
- The presentation in MdExplorer's style (theme `mde-space`): the aliens to open, the orbits to close, an icon in each title. It needs MdExplorer 2026.10.19.11 or newer.

## 1.3.0 — 2026-10-19
- The presentation for the «Create new project» showcase (`slides`): what is in the demo and where to start. It needs MdExplorer 2026.10.19 or newer.

## 1.2.0 — 2026-10-18
- The tender's workflow is now version 3, like the Italian demo: the agent cards say what each piece of work receives, reads and delivers, the account manager's decision is a step of the round («We bid» / «We do not bid»), the roles are ready in `responsibilities.md` and MdExplorer draws the diagram. Before this version the English workflow could not be read and the round did not start. The changed cards ask for trust again.

## 1.1.0 — 2026-10-18
- `.development.yml`: the tender's workflow is in the list `agentCity.workflowDocs`, because a project can have several workflows. It needs an MdExplorer that knows the list; a project with the old `workflowDoc` row sees it converted by itself when it is opened.

## 1.0.0 — 2026-10-18
- First version as a template: the demo project is created from here («Create demo project») and its updates come from here.
