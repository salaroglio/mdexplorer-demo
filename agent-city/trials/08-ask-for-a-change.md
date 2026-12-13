---
type: Document
title: Ask for a change while the round is open
---

# Trial 8: ask for a change to the workflow while the round is open

## TL;DR

Halfway through a round you notice that a step needs something more. You do not write to the agent of the other step: from
the sheet of your step you **ask for a change** to whoever answers for it. They make it, press **Done**, and the open round
takes it at once for the steps that have not started yet.

- **See where you are**: the map of the workflow with «you are here», and the step close up with what it receives and delivers.
- **Ask for a change** sends the request to the mail of who answers for the neighbouring step, with what is needed and why.
- **Done** makes the change apply to the round in progress; a step already started is redone with «Go back to an earlier step».

## Where you are

In a new round, at the point of [trial 4](04-start-the-round.md) where the three sheets are **to start** and you have not
started any of them. You are inside the round's copy (the strip at the top says so).

## Look at the step before touching it

1. In the mail, under **To do**, click **Technical sheet**. The assignment is in four parts: who passes you the work, what
   your agent receives and where it comes from, what you have to give, what your agent will do and deliver.
2. Click **See where you are in the workflow**: the steps from top to bottom, yours in blue with «YOU ARE HERE», and on the
   arrows the names of what goes from one step to the next.
3. Click the name **Technical sheet** in the map: this is the step close up. Above, where each parameter comes from
   (`criterion` is «fixed, written in the workflow»); below, the sheet it delivers, who approves it and who uses it next:
   «Synthesis for the decision».
4. **Back** takes you to the assignment again.

## Ask for the change

The synthesis will compare three sheets: it would be easier if each ended with a score. Ask for it on the technical one.

1. Under the assignment click **Ask for a change**.
2. In **To which step** choose «After: give more to “Synthesis for the decision”».
3. In **What is needed** write: «At the end of the technical sheet, an estimated score from 0 to 10». In **Why**: «The
   synthesis compares it with the other sheets».
4. Click **Send the request**.

Under **To do** a row **Workflow change** appears. In a real team it would reach the mail of who answers for `offer-lead`;
here you answer for all the agents, so you see it yourself. If you open the step close up again, between «Technical sheet»
and «Synthesis for the decision» there is a dashed arrow: «asked: … waiting for» with your name.

## Make the change

1. In the round's copy open `agent-city/tender/tender.workflow.json` and, in the step `technical`, change the value of
   `criterion` from `2 — competence` to `2 — competence, with an estimated score from 0 to 10 at the end of the sheet`. Save.
2. From the git bar at the top, commit and publish: the change goes into the **round branch**, not into `main`.
3. In the mail open the row **Workflow change** and click **Done**.

The notice **The round took the change: it applies to «Technical sheet»** appears.

Instead of point 1, **Make it with MarkAgent** brings MarkAgent the request, the two steps and the file to touch: it
proposes what to change and waits for your go-ahead.

## Check that it applies

1. Open **Technical sheet** under **To do** again: in the table «What your agent receives», `criterion` already has the new value.
2. Start it. The sheet that arrives ends with the estimated score.
3. The row **Workflow change** now says «Change made»: open it and click **Seen** to remove it from the mail.

## What applies at once and what does not

| What you change | In the open round |
|---|---|
| A parameter of a step: its value, which step it comes from, whether it is asked of you | applies at once, for the steps not started yet |
| What a step delivers or computes | applies at once, for the steps not started yet |
| A step already started or finished | stays as it is: redo it with «Go back to an earlier step» |
| Steps added or removed, who does them, what starts them | does not enter the open round: applies from the next round |

## If nothing happens

- **«Nothing changes for this round».** The round reads the workflow from its own branch: the change is saved but not yet
  published there. Commit and publish from the round's copy, then from the map click **Change the bindings** and close the
  window: the round reads again.
- **You do not see «Ask for a change».** The step has no neighbours done by an agent: before and after it there are only people.
- **«Done» is refused.** The change is made by who answers for the agent of the other step: the message says who.
- **You do not want to make it.** **Not going to be made** asks why, and who asked reads it in their mail.

[Section index](../README.md) · [Trial 7](07-end-of-the-round.md) · [Back to the start](../../README.md)
