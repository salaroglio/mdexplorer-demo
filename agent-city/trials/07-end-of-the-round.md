---
type: Document
title: End of the round
---

# Trial 7: end of the round, what you keep and where

## TL;DR

The round is over, but its work is still in the **round branch**, not in `main`. Now you decide: you bring into `main` only
what future rounds need (the fixed agent cards, the responsibilities), and you keep the round branch as a **project
branch** of the client, with all the documents the agents wrote for it. Or you merge everything into `main`.
It is `main` here because the round started from `main`: a round always goes back to the **branch it started from**.

- **Bring the structure** copies into `main` only the files that define the workflow: agent cards, skills, responsibilities,
  workflow. The round's outputs do not enter.
- **Keep the round branch as a project branch** gives it a name (here `cliente/nordica`) and keeps it alive, like a version
  for that client.
- **Merge into main** brings the whole round branch into `main`; **Cancel the round** deletes it. In every case the round copy
  closes.

## Where you are

In the mailbox, **Rounds** section, select the round: it says «finished: 6 of 6 steps». Above the steps there is the line **The round works in the
branch «workflow/…», born from «main»**, with two buttons: **Bring the structure** and **Merge into main**.

The round branch now holds two kinds of files:

| What | Examples | Needed for |
|---|---|---|
| The workflow **structure** | the `offer-lead` card fixed in trial 6, `responsibilities.md` with your name | every future round |
| The round's **outputs** | the search, the three sheets, the synthesis, the register with the decision | this call for tenders, for this client |

## Bring the structure into main

1. Press **Bring the structure**. The window lists, grouped by kind, the structure files changed in the round compared with
   `main`, already ticked. **See** shows the differences; **Change** chooses another branch to bring them into.

   ![Bring the structure: the fixed card and the responsibilities, already ticked](../presentation/assets/schermate/porta-la-struttura.png)

2. At the bottom, **Keep the round branch as a project branch** is already ticked, because the round is over. Write the name:
   `cliente/nordica`.

   ![The round branch kept as a project branch, with its name](../presentation/assets/schermate/tieni-come-ramo-di-progetto.png)

3. Press **Bring into main**.

## What happened

- In `main` there is **one commit in your name** with the two ticked files. The next round starts with the fixed card and with your
  responsibilities.
- In `main` there are **not** the search, the sheets and the synthesis: they belong to the client, not to the method.
- The `workflow/…` branch is now called **`cliente/nordica`** and has everything: structure and outputs. You open it with the branch selector,
  like any other branch.
- The round copy closed and the window went back to the project: the strip is gone.

If a file has changed in the meantime in `main` too, the window shows it unticked with «also changed in «main»»: unticked,
the `main` version stays; ticked, the round's version wins.

## The other ways

- **Merge into main**: the whole round branch enters `main`, outputs included, and the branch is deleted. It is fine when the outputs
  belong to the project and not to a client. If there are conflicts nothing changes, and the window lists the files.
- **A round started from another branch** goes back there. If you start the workflow while on `cliente/nordica`, the round
  branch is born from `cliente/nordica`, the buttons say **Merge into cliente/nordica** and **Bring into cliente/nordica**,
  and `main` does not change: this way a client's version grows with more rounds. If meanwhile the starting branch was
  deleted on origin, «Merge» stops and says so: create it again, or keep the round as a project branch.
- **Cancel the round** (while the round is open): the round branch is deleted, and a notice in the mailbox says so. Before that, the
  window offers you the fixes to the structure you made in the round, to save in the starting branch: they are not lost
  silently.

If there is unsaved work in the round copy, none of the three goes ahead: MdExplorer lists the files, and you save or discard them.

## And if nothing happens

- **You do not see the buttons.** The round has no branch of its own: at the start the «Create a branch for the workflow» tick was removed. Its
  work is already in the branch you started it on.
- **«Merge» and «Keep» are not there.** The round is still in progress: they close when it is finished or stopped. «Bring the structure»
  instead works halfway through the round too.

[Section index](../README.md) · [Trial 6](06-the-synthesis-and-your-decision.md) · [Trial 8](08-ask-for-a-change.md) · [Back to the start](../../README.md)
