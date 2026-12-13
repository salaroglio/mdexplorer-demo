---
type: Document
title: The synthesis and your decision
---

# Trial 6: the synthesis and your decision

## TL;DR

Once the synthesis is started, the offer lead's agent writes the five indicators it needs and updates the
tender register. It is a **fourth request**, and you approve it like the others. Then the round asks you for the decision: a step
that belongs to no agent, but to you, and it closes with a button from the round copy.

- The synthesis puts the three sheets together and says where they add up or contradict each other.
- The **The five criteria** table closes the filter of the search: 1 and 5 had been judged by the account manager, 2, 3 and
  4 were closed by the three sheets, each with the sheet it comes from.
- The recommendation is a proposal («bid», «bid with conditions», «do not bid»).
- The synthesis also has «For you to check»: the point where its author is least sure.

## Before starting it: fix a card halfway through the round (optional)

The round is a workshop: an agent card fixed in the round copy is valid right away for the steps that start after.
Try this:

1. In the round copy (the strip at the top says so) open `.github/agents/offer-lead.agent.md` and, in the section
   «6. Rules that always apply», add a line: «At the top of the synthesis, under the title, write one line only:
   «Recommendation: bid» or «Recommendation: do not bid», with the main reason in ten words at
   most.» Save.
2. In the mailbox open the synthesis to start and start it. **Before starting offer-lead: there is unsaved
   work** appears, with the card: it is in the round copy, and the agent would not see it. Write a message and click **Commit,
   publish and start**: the fix enters the round branch, not `main`.

   ![The card fixed in the round copy, to save before starting](../presentation/assets/schermate/prima-di-avviare.png)

The synthesis that arrives begins with the line «Recommendation: …». At the end of the round you choose whether to bring the fixed card
into `main` too (trial 7).

## Read the synthesis

1. A couple of minutes after you started it, `offer-lead` writes you a message with the recommendation and the five
   indicators. In the round, the «Synthesis for the decision» row says «awaiting approval».
2. Under that message there is the row **To approve: the artefact**: it is the request of `offer-lead`, with two files,
   `sheets/synthesis.md` and `tender-register.md`.
3. As in trial 4: on the file `synthesis.md` click **Open**, read, then **Back**.

   ![The message with the recommendation and the synthesis to approve](../presentation/assets/schermate/posta-sintesi.png)

## The five indicators

| Indicator | What it says |
|---|---|
| **Bid or do not bid** | the recommendation, with the reason in two lines |
| **Open risks by area** | how many for technical, contract and delivery, and the most serious of each |
| **Points to clarify with the client** | the list for Annex C: each point with the area and the section of the specification |
| **Deadlines** | bid, implementing decree, required activation, with the days left from 8 March 2027 |
| **What is needed from each lead** | one list per person |

## Look for where the sheets talk to each other

It is the part a single agent could not do: **«Where the sheets add up or contradict each other»**. With the three sheets
in front of you, you usually find that:

- technical and legal agree on a gap in the DORA regulation: the incident notification Pentagroup guarantees
  does not match the one the specification requires;
- the delivery lead calculated that the first wave of work needs more months than those left before the
  required activation date, even in the most favourable case. That is why the recommendation is usually **do not bid**.

**Check it yourself.** Take a point of the synthesis and trace it back: it cites the sheet, the sheet cites the specification. Three hops, and you are
at the original sentence. If a point does not hold, you have just earned the reason not to approve.

## Approve, or not

Approve the synthesis with **Approve**. The tender register now contains the tender, «under evaluation».

If you do not agree, the normal way is **Take it over**: in the agent's copy you fix the synthesis, or its card and
then **Relaunch the agent here**, you go back to your work and approve it. **Reject** is the exception: it asks you for the reason, and **Restart**
has it rewritten with your reason.

## The decision is yours

Once the synthesis is approved, a message from the workflow arrives in **To do**: **Your turn: «Decide whether to bid»** (role
Offer lead), with the synthesis to read and two buttons, **We bid** and **We do not bid**.

The step is closed **from the round copy**. If you went back to the project, the message says so and has the **Enter the
round** button; **Open** on the synthesis also takes you into the round copy, because the synthesis is there («In the round branch»).

![The person's step, outside the round copy](../presentation/assets/schermate/decisione-fuori-dal-giro.png)

Before pressing, write the decision where it is needed: in the round copy open the [tender register](../tender/tender-register.md)
and, in the NC-2027-014 row, change «under evaluation» to what you decide. Then press the button. **Before
closing the step: what enters the round** opens, with the register: write the commit message and click **Commit,
publish and close the step**. Everything you changed in the copy enters: if there is something you do not want, undo it first.

![Before closing the step: the tender register enters the round with your commit](../presentation/assets/schermate/prima-di-chiudere-il-passo.png)

The agents **prepared**: they read a long specification, applied your company's criteria, cross-checked the
skills and wrote what needs to be decided. But they did not decide, and they could not: the recommendation is one line of a
synthesis, not a commitment. If you want to bid anyway, the synthesis has given you the list of conditions to obtain: the
points to clarify with the client. Press the button you choose: the round says «finished: 6 of 6 steps», and in the workflow
values you find everything it brought, from the portal to the search.

![The finished round: the workflow values and the six approved steps](../presentation/assets/schermate/posta-giro-concluso.png)

## Tidy up

The round is over: in the «Rounds» section it says «finished: 6 of 6 steps». Select it and press **Archive the round**: it leaves the
mailbox with all its messages. You find it again in **Archive**, in the top bar, with «Back to the mail». The round's log
does not change: archiving only concerns your mailbox.

![The archive: the finished round with its messages](../presentation/assets/schermate/posta-archivio.png)

## After the trial

The round is over, but its branch is still there: the agents' work is not in `main`. What to do with it you decide in
[trial 7](07-end-of-the-round.md). For another round, start the workflow again: each round has its own branch, its own values and
its own log. If you want to start over from scratch, reopen the demo with «Create demo project».

## And if nothing happens

- **The message with the synthesis does not arrive.** In the round, in the «Rounds» section, the three rows of the sheets
  must be green (approved): if one is still amber, that sheet is not approved.
- **The synthesis says it cannot calculate the days.** It did not find the «Working date» in the profile: check that
  [Pentagroup's profile](../tender/pentagroup-profile.md) is intact.

[Section index](../README.md) · [Trial 5](05-approve-and-pass-the-work.md) · [Trial 7](07-end-of-the-round.md) · [Back to the start](../../README.md)
