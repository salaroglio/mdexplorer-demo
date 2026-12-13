---
type: Document
title: Start the workflow
---

# Trial 3: start the workflow, and the account manager looks for the call for tenders

## TL;DR

A round of the tender does not begin by launching an agent: it begins by **starting the workflow**. You give it its initial value (the
page of the client's portal) and MdExplorer opens the round. The first step, the account manager's search, arrives in
your mailbox **to start**: you start it, the agent reads the procedures and proposes the round on the compatible call for tenders.

- You start the workflow from the icon next to its document in the tree, or from **Start a workflow** in the agents' mailbox;
  the round works in a **branch of its own** and you in its **copy**, so `main` stays as it is.
- The agent's assignment is **its prompt with the parameters filled in** by the workflow: you read it before starting it.
- The agent delivers **two things**: the search, to approve, and a message with a button, «Start the round on …».

## Start the workflow

1. In the left panel open `agent-city` and then `tender`. Next to **`tender.workflow.md`** there is a round icon
   with a triangle: «Start the workflow». If the panel is narrow, the icon may be cut off: widen it a little.

   ![The tender folder: next to the workflow document, the icon to start it](../presentation/assets/schermate/albero-gara.png)

2. Click it. **Start a workflow — Tender: from the call for tenders to the decision** opens: what the workflow does, which steps start
   first, and the **initial values**. Here there is one, `portal`: the portal page with the published procedures. It is already
   filled in with the value the workflow proposes (`agent-city/tender/nordica-portal/tenders.md`); with **Choose the
   document** you would pick another one.

   Below, the **Branch** section, with three boxes already ticked:

   - **Create a branch for the workflow**: the round works in a branch of its own, `workflow/…`, born from the **starting branch**
     (`main`, the one you are on; with **Change** you would choose another one). Your `main` does not change until, at the end,
     you decide it (trial 7).
   - **Enter the round**: after the start the MdExplorer window works in the **round copy**, a separate folder
     (`.worktrees/giro-…`) on the round branch.
   - **Move the unsaved changes (3) into the workflow branch**: these are the files you changed in trials 1 and 2
     (`responsibilities.md` and two files MdExplorer writes by itself). They enter the round branch with a commit in your name, so
     the agents see them, and they leave your folder.

   ![The workflow start window: the initial value already proposed, and the round branch](../presentation/assets/schermate/avvia-workflow.png)

3. Click **Start**.

The round is open. A notice says which branch it works in and that you are now in its copy; under the toolbar a
strip stays: **You are working in the copy of the round «Tender: from the call for tenders to the decision»**, with the **Back to the project** button.
What you write here enters the round; what you write outside, the round does not see.

![The strip of the round copy, under the toolbar](../presentation/assets/schermate/striscia-del-giro.png)

You can also start it from the agents' mailbox (the speech bubble in the toolbar), with the **Start a workflow** button
at the top: it opens the same window.

## Start the first step

Open the mailbox. In **To do** there is an `account-manager` row, **To start**: «Find the calls for tenders: it is asked by the
workflow round». Below, in the **Rounds** section, the round you have just opened with its six steps: the first one «waiting for its owner
to start it», the others «wait for the steps before it».

![The search to start: the assignment built from the agent's prompt, and the round with its six steps](../presentation/assets/schermate/posta-da-avviare.png)

Click the row and read the **assignment**. Nobody wrote it by hand: it is the prompt of the agent's card (at the bottom of
`.github/agents/account-manager.agent.md`, section «Prompt template») with the `<portal>` parameter replaced by the value you
gave at the start, plus what it has to deliver.

1. Click **Open to start**. The **Start the assignment — account-manager** window shows the assignment again, a box for
   your directions (optional), the engine and the model.

   ![The step start window: the assignment, the directions, the engine](../presentation/assets/schermate/avvio-passo.png)

2. Click **Start**.

The agent starts from the round branch, where the changes of trials 1 and 2 already are: the «Move the
unsaved changes» box brought them there. If you had unticked it at the start, the window **Before starting account-manager: there is unsaved
work** appears: write a message, for example «city on», and click **Commit, publish and start**. Everything goes to your
local repository, not to the demo's public one.

In the round the «Find the calls for tenders» row becomes **working**.

![The open round: the workflow values and the six steps, the first one at work](../presentation/assets/schermate/giro-avviato.png)

## Read the message

In about a minute, a message from `account-manager` arrives in **To do**. The words change, because behind it there is a
model, but the content is this:

```text
[RESULT] Three new procedures on the portal:
- NC-2027-014: compatible; platform (criterion 1), 53 days to the deadline (criterion 5). Document downloaded.
- NC-2027-012: not compatible; licence resale (criterion 1) and only 16 days (criterion 5).
- NC-2027-011: not compatible; building maintenance, so construction work (criterion 1).
agent-city/tender/searches/search-2027-03-08.md
```

Under the message there is a **button**: «Start the round on NC-2027-014», with a note on what happens when you press it. The possible
replies are declared by the agent's card: you do not have to guess what to write. Under the button there is also a
box, to write to the agent in your own words. For now both are **closed**: first you have to decide on the search.

![The «Start the round» button closed until the search is approved](../presentation/assets/schermate/posta-risposta-chiusa.png)

## Read the search and approve it

Under the message, the indented row **To approve: the artefact** is the approval request. Click it: there are **two
files**, both «in the agent's copy»:

- `agent-city/tender/searches/search-2027-03-08.md`, the search, written by the agent;
- `agent-city/tender/tender-documents/NC-2027-014-specification.md`, the specification of the compatible call for tenders. The agent did not
  write it: it was copied byte for byte by the program `agent-city/tender/tools/download-tender-document.mjs`,
  which the agent ran. An official document is not copied out by hand.

![The approval request for the search and the specification](../presentation/assets/schermate/posta-approva-ricerca.png)

Click **Open** on the search. Inside you find the table of the procedures with the days left until the deadline; for each
procedure the five criteria (the two that block, the nature of the call for tenders and the time to respond, are judged by the account manager;
the other three say «to be assessed in the round», and by whom); **For the leads**, the question it leaves to each one.

**Compatible** here means «worth a round of the three leads», not «worth bidding for»: that is what their sheets will say.

**Check it**, in two minutes:

1. Open the [tender site](../tender/nordica-portal/tenders.md): are all three open procedures there? Are the codes right?
2. Open [Pentagroup's profile](../tender/pentagroup-profile.md), at the bottom: the «Working date» is 8 March 2027. From there to the
   deadline of NC-2027-012 (24 March) there are **16 days**, to that of NC-2027-014 (30 April) **53**. Do they add up?
3. Open the [register](../tender/tender-register.md): the two procedures already seen are **not** in the message. Why?

Then go back to the request and press **Approve**: the two files enter the project, and the round's «Find the calls for tenders» row turns
green. Only now does the «Start the round» button open. It is a rule of the app, not a courtesy of the agent: a piece of work does not
move on until you have approved what justifies it.

## What happened

- You started the **workflow**, not an agent: the round was born with its initial value, and MdExplorer put the first step
  in the mailbox of whoever answers for it.
- The agent received **its prompt** filled in by the workflow: the same prompt you would have launched by hand, with the portal
  in place of `<portal>`.
- It **discarded** two procedures with a reason you can check, and proposed one.
- It ended with a **question** and not with an action: you decide to start the round on the call for tenders, with the button.
- Nothing changed in your folder until you approved.

## And if nothing happens

- **There is no icon next to `tender.workflow.md`.** The city is not on, or the document is not among the project's workflow
  documents: redo [trial 1](01-turn-on-the-city.md).
- **No message after two minutes.** The AI engine does not answer: check that the command line (`copilot`, `claude`,
  `opencode` or `codex`) is installed and signed in, or choose another engine in the step start window.
- **The step says «failed».** The reason is at the top of the round, in red, with what to do.
- **The speech bubble has no number.** Open the mailbox and click the circular arrow at the top right.

[Trial 4: start the round on the call for tenders](04-start-the-round.md) · [Trial 2](02-enable-the-agents.md) · [Section index](../README.md)
