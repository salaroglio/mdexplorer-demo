---
type: Document
title: Start the round and read the sheets
---

# Trial 4: start the round on the call for tenders and read the sheets

## TL;DR

Once the search is approved, you press «Start the round on NC-2027-014» under the account manager's message. The button brings into the
round three values (the code of the call for tenders, the tender document, the search) and the [tender workflow](../tender/tender.workflow.md)
puts the three sheets **to start** in the mailbox of whoever answers for them. Each lead starts it whenever they want; the technical lead can
say what the sheet must insist on.

- Each sheet is an agent with one job only: its assignment is its prompt, filled in with the round's values.
- The value the workflow asks of whoever starts the step is an **entry point**: here `focus`, optional, for the technical lead.
- Whoever answers for an agent can choose that its steps, from now on, start by themselves.

## Press «Start the round»

1. In the mailbox click the `account-manager` message from trial 3.
2. Under the text there is **What you can reply to account-manager**, with the **Start the round on NC-2027-014** button and
   its description: the tender document and the search the leads will work on. The paths were put in the button by the
   agent.
3. Press it.

If the button is closed and it says «First decide on the artefact», you have not approved the search yet: it is the final step
of trial 3. If an agent had more than one owner (a team), under the button «Who does it?» would appear with the list
of people: you choose there.

In **To do** three **To start** rows appear right away, one per sheet: «Technical sheet», «Contract sheet», «Delivery
sheet». In the round, the three steps are «waiting for its owner to start it». No agent wrote to the others: it is asked by
«the workflow round».

![The three sheets to start, and the round with the approved search](../presentation/assets/schermate/posta-da-avviare-tre.png)

## Start the technical sheet, with a point to insist on

Click the `technical-lead` row and then **Open to start**. The window has the assignment (the prompt of the technical
sheet, with the code of the call for tenders, the tender document, the search and criterion 2 already written) and, below, one more
box: **To give before starting the step**, with the `focus` field — «A point the technical sheet must insist on».

It is an **entry point**: a parameter of the agent's prompt that the workflow does not fill in by itself, but asks of whoever starts the step.
This one is optional; a required one would keep **Start** off until you write it. Write, for example:

> service continuity (RPO and RTO) and the ACN qualification

![The start window of the technical sheet, with the «focus» entry point and the automatic start tick](../presentation/assets/schermate/avvio-passo-entry-point.png)

Click **Start**. The value goes into the prompt in place of `<focus>`: in the sheet that arrives, those two points will have
their space.

## Start the other two, one for good

1. `legal-lead` row, **Open to start**, **Start**.
2. `delivery-lead` row, **Open to start**. This time tick **From now on start the steps of
   delivery-lead automatically**, then **Start**.

The tick is your choice, not the workflow's: it stays on your computer, and from the next round the delivery sheet will start by
itself as soon as it is ready. A step with a required entry point still to give, though, waits for you anyway.

If you do not want to do a sheet, **Don't start it** asks you why: the step closes, and whoever follows the round reads the reason.
In a team there is also **Pass to a colleague**, to give it to someone who answers for the same agent.

## Follow the round

Click the round in the **Rounds** section. On the right you find the **Workflow values** (the portal given at the start; the code, the
tender document and the search brought by the button), the six steps with their state and the messages of the round.

![The round: the approved search and the three sheets at work](../presentation/assets/schermate/posta-giro-lavorano.png)

| Row | What it means | Background |
|---|---|---|
| waiting for its owner to start it | the step is «to start» in the mailbox of whoever answers for it | amber |
| working | the agent is writing | light blue |
| awaiting approval | the work is there: it waits for its owner's decision | amber |
| approved | the work is in the project | green |
| rejected, stopped | the owner rejected it: it does not restart by itself | red |
| waits for the steps before it | the synthesis: it becomes «to start» when the three sheets are approved | grey |

The rows change by themselves. This is what **whoever started the round** sees: in a company it tells them where each
colleague is, even if the colleagues work on other computers.

In **3-5 minutes** each lead writes you a `[RESULT]` message of a few lines, for example:

```text
[RESULT] NC-2027-014, criterion 2 met with conditions: 8 covered / 5 partial / 4 not covered / 12 to clarify,
4 high risks. Most serious risk: RPO 30 minutes against ≤ 15 required (§6.6); data lakehouse not yet ACN qualified (§3.3).
agent-city/tender/sheets/technical.md
```

Under each one there is its «To approve: the artefact» row.

## Read a sheet before approving it

Take the `delivery-lead` one: it is the one with the easiest calculation to check.

1. Click the «To approve: the artefact» row under its message.
2. On the file `agent-city/tender/sheets/delivery.md` click **Open**: you read it laid out, as it is in the agent's copy.
3. **Back** takes you back to the request. Do not approve yet: you do that in trial 5.

What to look at, in order:

- **«For you to check»**, at the bottom: the agent tells you where it is least sure.
- **Every statement cites the section of the specification** (for example «§7.4.7»). Open it in the
  [tender document](../tender/tender-documents/README.md) and check that it says what the sheet says.
- **The date calculation**: «9 months from signing» against «activation by 01/01/2028». Redo it by hand.

## If a sheet does not convince you

The normal way is **to take it over**. In the request press **Take it over**: the project moves to the agent's branch, you are
in its working copy, and a bar at the top says so. Mark explains what you can do:

- **fix** the sheet **yourself**, like any other document;
- **fix the agent's card** (its `.agent.md`, with Mark if you want) and press **Relaunch the agent here**: the agent redoes
  the same assignment, with the adjusted card and the round's values, in the same copy;
- **Back to my work**: the delivery to approve stays one, updated.

![In the agent's copy: the bar with «Relaunch the agent here» and Mark explaining what to do](../presentation/assets/schermate/copia-rilancia.png)

It is explained in [Working in an agent copy](../guide/working-in-an-agent-copy.md).

**Reject** is the exception, for when it is better to redo it from scratch. It asks you for the reason and then **stops**: the round's row turns
red, nothing restarts by itself, and when you are ready **Restart** sends the agent the same assignment, plus your reason.

![A rejected, stopped piece of work, with the reason and the Restart button](../presentation/assets/schermate/posta-fermo.png)

## What happened

- The button brought three **values** into the round; the workflow gave them to the parameters of the sheets **with the same name**
  (`code`, `specification`, `search`), without anyone connecting them by hand. The criterion is a fixed text of the workflow,
  `focus` an entry point: you see it in **Workflow settings**, in the mailbox.
- The three agents read **the same specification** but each one **its own chapter of Pentagroup's profile**: that is why the
  three sheets say different things.
- They each worked in **their own copy** of the project, in parallel: that is why there are three requests and not one.

## And if nothing happens

- **After the button no «To start» appears.** Check that in «Project Settings» the city has the
  workflow document (`agent-city/tender/tender.workflow.md`).
- **After five minutes a row still says «working».** Wait: the robot in the top bar spins as long as someone is working.
- **The number of indicators is different from mine.** Normal: a model never gives the same words twice. The
  words and a few counts change; the real gaps (RPO, ACN qualification, dates) do not.

[Trial 5: approve, and the round moves on](05-approve-and-pass-the-work.md) · [Trial 3](03-start-the-workflow.md) · [Section index](../README.md)
