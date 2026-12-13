---
type: Document
title: Approve, and the round moves on
---

# Trial 5: approve, and the round moves on

## TL;DR

Approving a sheet brings it into the round branch and writes it in the round's log. You do not have to pass it to anyone: who comes
next is set by the workflow. After the third approval the synthesis becomes **to start** in the mailbox of the offer
lead, with the files of the three sheets already in the assignment.

- In the request there are the usual three gestures: **Approve**, **Take it over**, **Reject**.
- In the round the row of each approved sheet turns green, and its message enters the round.
- No agent writes to another: the synthesis is asked for by the round, and started by whoever answers for it (or it starts by itself, if they chose so).

## Approve the three sheets

1. In the mailbox, in **To do**, under the `technical-lead` message, click the indented row **To approve: the artefact**.
2. Click **Approve**: the sheet enters the round branch, and the round copy moves forward by itself.
3. Repeat with `legal-lead` and with `delivery-lead`.

After each approval, in the round the row of the sheet turns **green**, approved, and the lead's message moves from
«To do» into the round.

## The synthesis is to start

After the third, the round says «4 of 6 steps» and in **To do** an `offer-lead` row appears, **To start**:
«Synthesis for the decision». Click it and read the assignment: the agent's prompt with the code of the call for tenders, the search and **the three
approved sheets**, and below **The files you receive**, each with the commit in which it was approved.

![The synthesis to start: the assignment with the three approved sheets](../presentation/assets/schermate/posta-sintesi-da-avviare.png)

Click **Open to start** and then **Start**. If in the window you tick «From now on start the steps of
offer-lead automatically», from the next round the synthesis will start by itself as soon as the sheets are approved.

## What happened, step by step

| Your gesture | What MdExplorer does |
|---|---|
| **Approve** the first and the second sheet | brings them into the round branch and writes «approved» in the round's log; the synthesis still waits |
| **Approve** the third | as above; now the workflow says the synthesis can start: MdExplorer puts it «to start» in the mailbox of whoever answers for `offer-lead`, with the paths of the three approved sheets |
| **Start** the synthesis | the agent starts on its owner's computer, with its prompt filled in |

The link between the sheets and the synthesis is in the workflow: the synthesis's `sheets` parameter receives «the `sheet` outputs
of the technical, contract and delivery steps». You see it in the [diagram](../tender/tender.workflow.md) and in **Workflow
settings**, in the mailbox.

The round's log is in git, on a separate branch (`mde/giri`): every gesture adds a line to it, with who did it and
when. In a company that is where the computers of the five people read how far along the round is.

## If you reject a sheet

The synthesis **does not start**: it waits for all three sheets to be approved. The rejected sheet stays stopped until its
owner presses **Restart**; when the new version is approved, the round moves on from where it was.

## And if nothing happens

- **After the third approval the synthesis stays «waits for the steps before it».** Check that the three rows are green:
  if one is still amber, that sheet is not approved. To reload the mailbox, the circular arrow at the top right.
- **A row says «failed».** The reason is at the top of the round, in red, with what to do.

[Trial 6: the synthesis and the decision](06-the-synthesis-and-your-decision.md) · [Trial 4](04-start-the-round.md) · [Section index](../README.md)
