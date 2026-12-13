---
type: Workflow
title: How they pass the work
mde:
  mde_type: workflow
  workflow: tender.workflow.json
---

# How they pass the work

## TL;DR

This document says how the people of the tender and their agents pass the work to each other: who starts each step, what
it receives, who approves and who decides. The plan is in [tender.workflow.json](tender.workflow.json); each agent card
does one job, with its own prompt and its parameters. MdExplorer joins them, runs them and draws the diagram below.

- The round starts by **starting the workflow** (the icon next to this document in the tree): you give the portal page,
  and the account manager's search reaches its mailbox, ready to start; the button «Start the round on …» picks the call
  for tenders.
- Each lead starts their own sheet (the technical lead can give a point to insist on); the offer lead starts the
  synthesis, then decides whether to bid with a button.
- Whoever answers for an agent can choose that its steps start by themselves; a rejected sheet is redone with «Restart».

## The round

```plantuml(@workflow, ./tender.workflow.json)
```

Each box is a turn of work: the name in bold is the step, below it is the agent; the white box with the person is the
offer lead's decision. The little figures are the roles of [responsibilities.md](responsibilities.md), with what they do:
start, approve, decide. In green the documents a job reads, in lilac the ones it delivers; a hexagon is a button, an
outcome or a wait. A click on a box opens the agent's card, one on a file opens the document.

The diagram is not drawn by hand: if the plan, a card or the roles change, MdExplorer draws it again.

## Who decides and who writes

| What | Where it is |
|---|---|
| Who answers for which agent | [responsibilities.md](responsibilities.md) |
| How they pass the work (this document) | [tender.workflow.json](tender.workflow.json) |
| What each agent receives | the parameters of its prompt, at the bottom of its card (`.github/agents/`) |
| What it reads and delivers | its card, the `a2a:` block |
| How it does its job | its card, the text under the block |
| Where each parameter comes from | the workflow, and the window «Workflow settings» in the agents' mailbox |
| Who starts their agent's steps by themselves | the choice of each owner, on their own computer |
| What happened in each round | the rounds register, on the `mde/giri` branch of the repository |

[The tender case](README.md) · [Section index](../README.md)
