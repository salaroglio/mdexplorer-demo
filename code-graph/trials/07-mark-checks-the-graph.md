---
type: Document
title: "Trial 7: Mark checks the graph"
---

# Trial 7: Mark checks the graph

## TL;DR

The graph is a **statement** about the code, the source is the **truth**. On a precise question Mark can compare them:
first he reads how the graph is made (`code_ontology`), then he takes the relations, opens the source point by point and
gives a verdict, with the numbers. If a relation is wrong he says who produced it and what can be fixed.

- Three questions to copy on the program of [trial 6](06-visual-basic-and-sql.md): the structure of the graph, a relation to verify, a gap to find; in the screenshot of the first one Mark fixes two of his own answers by himself.
- Mark follows the `mde-code-check` skill, which MdExplorer installs in the project together with the graph one.
- Nothing changes by itself: a fix is a proposal you approve, or a **finding** that goes to whoever maintains MdExplorer.

## Before you start

Do trial 6 first: this one uses the graph of `example-vb`, and the screenshots are the continuation of the same
conversation. You need the project's AI engine.

## Question 1: how the graph is made

> Before answering about the code of example-vb: how is the graph organised, and what did the Visual Basic parser produce in this project?

Mark calls `code_ontology`. The tool returns two things.

- The **TBox** of the graph, in Turtle: the classes of nodes (file, symbol, parameter, relation, call site, annotation,
  description), every property with its meaning and its type, the relations between symbols and the allowed values for
  the kind of symbol and for the confidence. It is the same for all languages.
- For each language of the project, **what its parser produced**: which extractor and which version, how many
  files, which kinds of symbol and which relations, with the numbers. For Visual Basic there are `reads` and `writes`;
  for a language that does not read SQL there are none, and then «who writes to this table?» has no answer in the graph.

It is the step the skill asks Mark to do first: know what is there before looking for it, and say straight away when a
question asks for a relation that language does not produce.

![Mark explains how the graph is made, lists what the Visual Basic parser produced and fixes two of his earlier answers](assets/schermate/mark-ontologia.png)

In the screenshot, taken after the questions of trial 6, something happens that makes the trial worth it: reading the
structure of the graph, Mark **fixes two of his earlier answers by himself**. He had said the graph did not have the
write of `Archivia`: it is there, towards the external symbol `?`. And he had said the graph did not show the read of
`OPERATORE` done by `OperatoriAttivi`: the counts say it is there, but it starts from the constant and not from the
method. He states the second point as likely, not verified.

## Question 2: a relation to verify

> Is it true that Archivia writes only to STORICO_RAPPORTI? Verify it on the source.

Here the `mde-code-check` skill gives Mark a method:

1. **The statement**, in one line, and the relations from the graph with their confidence: `Archivia` → `writes` → `?`, ambiguous.
2. **The sample**: for a single relation, that relation; for a rule or a kind of relation, at least ten
   points spread over different files, half taken from the graph and half searched in the source.
3. **The source**, point by point, with a verdict: right, wrong, or not decidable from the code.
4. **Who produced the relation**, which decides what can be done.
5. **The answer**, first from the source and then with the numbers: «checked 1, right 1».

The honest answer here is *not decidable from `Archivia` alone*: the caller chooses the table. Today the only
caller, `Avvio.Prepara`, passes `"STORICO_RAPPORTI"`; a new caller could pass another one. The graph's external symbol
`?` is right: it says exactly this.

![Mark: yes, but only for how it is called today; the method is Public and deletes from whatever table it is passed](assets/schermate/mark-verifica.png)

Mark answers like this: «yes, but only for how it is called today, not for how it is written». He looks for all the
calls, finds one, compares it with the graph, and qualifies the «only»: `Prepara` writes to `STORICO_RAPPORTI` too.

## Question 3: a gap in the graph

> In the example-vb program, is there SQL the graph has not linked? Check all the strings.

This question has no screenshot. Mark looks for the strings in the source and compares them with the relations of the
graph. A complete answer notes two cases. `Conta`, with
`"SELECT COUNT(*) FROM (" & sql & ")"`: no table, and that is right, the table is in the query that comes from outside.
And `OperatoriAttivi`, which reads `OPERATORE` through the constant: in the graph the relation starts from the constant,
not from the method, because the graph does not record who reads a field. It is a known limit, written in the
[guide](../guide/how-it-works.md#what-the-graph-does-not-know-today).

## What can be fixed, and who does it

| The wrong relation comes from | What Mark does |
|---|---|
| a **rule** he proposed and you approved | he fixes it and proposes it again with the same name; if no rule can be right, and you agree, he withdraws it (`code_rule_remove`) with all its relations |
| a **language package** (`.mde-languages/`) | he fixes the rules of the package and proposes it to you again |
| the MdExplorer **parser** (C#, Visual Basic, Java…) | he cannot change it: he writes a **finding** in `.mde-code/_findings/`, with the forms and the numbers, without names from your code |
| a wrong **description** | he fixes it with `code_set_description`, as in [trial 4](04-analyse-the-code.md) |

The finding reaches whoever maintains MdExplorer with **«Send diagnostics»**, from the list of projects: tick «Attach
MarkAgent's findings», look at the preview and send.

## To go further

[How Mark checks the graph](../guide/how-mark-checks-the-graph.md): the TBox, the rules, the language packages with
their TBox, the findings.

[Back to the section](../README.md)
