---
type: Document
title: "Trial 4: have Mark describe the code"
---

# Trial 4: have Mark describe the code

## TL;DR

The graph knows *who calls whom*, not *what it is for*. «Describe with Mark» is the second step of the «Development
environment» window: Mark reads the code and writes what each file is for and, for each symbol, a description with the
meaning of the parameters and of the return value. He starts from the functions that call nobody and goes up: whoever
calls a function finds it already described. The descriptions end up in the graph, from there you search **by
meaning**, and if one is not right you have Mark fix it by talking to him.

- One button, **«Describe with Mark»**. The work goes on by itself and you follow it in a table and in the «Building knowledge» panel.
- The model is chosen separately: a light one is enough to describe (with Claude Code, `haiku`).
- Mark describes only what is missing or has changed: the second time he does nothing.
- The lines that do not respect the schema are **rejected and counted**. If a request to the LLM fails, whoever depends on it does not start and the run tells you.

## What to do

1. Right-click `example` → **«Development environment…»**. The window has two steps, one below the other:
   **«1 · Code analysis»** with «Analyse the code», which you already did in [trial 1](01-mark-the-folder.md), and
   **«2 · Description»** with **«Describe with Mark»**. The first reads the code with the parser, with no AI; the second
   asks Mark.
2. Look at the table under the steps. It says what there is to do before spending a single request:

   | Row | In our run |
   |---|---|
   | **To describe** | 56 symbols in 15 files, all new |
   | **Requests to the LLM** | 34 to run, over 5 levels, from the leaves up |
   | **Graph database** | how much space it takes on disk, for all projects |
   | **This folder** | how much it weighs in the database and how much its graph files in `.mde-code` weigh |

   A **request** is a group of symbols of the same file at the same level: 34 requests for 56 symbols.
   The figures are computed on command: if the table says «not computed yet», press **«Recompute»**. The line
   «Descriptions and triples computed on …» says when they were computed.
3. Under «Describe with Mark» there is **«Model for descriptions»**. The engine is the project's one; you can change
   the model just for this job, because the descriptions are many requests. With no choice the default for
   descriptions applies: `haiku` with Claude Code, `gpt-6-luna` with GitHub Copilot. The Mark Agent tab keeps its own model.
4. Press **«Describe with Mark»**. The work starts **in the background**: you can close the window and keep working. The
   «Requests to the LLM» row counts the answers, and at the bottom right the **«Building knowledge»** panel shows
   the same progress, with «Stop».

   ![During the run: 10 answers out of 34, and the Building knowledge panel](assets/schermate/descrizione-in-corso.png)

5. Wait for the final line: **«Description with Mark completed: 71 symbols in 34 requests (0 lines rejected)»**. They
   are the 56 symbols plus the 15 files: each file gets its sentence too. Now the table says «0 symbols in 0 files» to describe.

   ![The window at the end: description with Mark completed, 71 symbols in 34 requests, 0 lines rejected](assets/schermate/analisi-con-mark.png)

6. Open the graph and press **«Purpose of the files»**: under each file there is now a sentence saying what it is for.
   A click on a method shows its description in the card.

## From the leaves up

The window's log starts like this:

```text
Engine Claude Code (haiku): 56 symbols in 34 requests over 5 levels, from the leaves up (0 trivial methods described by MdExplorer)
1/34 level 0 · code-graph/example/Assistente/IMotoreRisposte.cs: 1 symbols to analyze
2/34 level 0 · code-graph/example/Assistente/MotoreRisposteDiProva.cs: 1 symbols to analyze
…
```

**Level 0** is the functions that call nothing in the program. A level 1 function calls only level 0 functions, and
so on. When Mark describes `ServizioAssistente.Gestisci`, he already finds in the request the description of
`Proponi`, `Aggiungi` and `Scala`, just written: he explains what `Gestisci` does knowing what the functions it calls
do, without guessing it from the name. Requests of the same level start together, some in parallel, and each one
starts as soon as the ones it depends on are finished.

`Program.Main` calls almost everything: it is the last one, at level 4.

## If a request fails

MdExplorer does not trust the AI on form. A line with a field the schema does not allow, or a parameter the method
does not have, is **thrown away and counted**, never corrected or guessed. In this run none was rejected.

If instead a request gets no answer, or leaves symbols without a description, the requests that **depend** on it do
not start: they would describe a function without knowing what the ones it calls do, and they would do it badly without
saying so. At the end of the run the window writes it in orange: *«Description incomplete: 1 requests without an
answer, 0 with symbols left undescribed, 4 not started because they depend on them»*. In the «Building knowledge»
panel press **«Resume»**: it redoes only the ones left behind, the rest is already written.

For a single symbol there is the right-click on the graph: **«Describe with Mark»**, or **«Describe with Mark again»**
if it already has one; for a file, **«Describe the file with Mark»** or **«Describe the file with Mark again»**.

## Where they ended up

Open the «Changes» tab: next to each `.ast.ttl` there is now a **`.doc.ttl`**. Open one, for example
`.mde-code/code-graph/example/Metriche/MetricheRisoluzione.cs.doc.ttl`. The description of `TassoPrimoContatto` looks
like this:

```turtle
<urn:mde:doc:2de96d4134a5f466ae880efe> a code:Description ;
    code:describes <urn:mde:sym:2de96d4134a5f466ae880efe> ;
    code:summary "Calcola la quota di ticket chiusi al primo contatto sul totale dei ticket gestiti, cioè risolti più scalati. Non modifica lo stato." ;
    code:returnsDescription "Un numero tra 0 e 1: i ticket risolti al primo contatto divisi per risolti più scalati. Torna 0 se non è stato ancora registrato nessun ticket, senza sollevare eccezioni." ;
    code:writtenBy "mde-code-doc 10 / Claude Code (haiku)" ;
    code:signatureHash "d70c1a02…" ; code:bodyHash "52972cf4…" ; code:contextHash "e3b0c442…" ; code:promptVersion "10" .
```

Every description says **who wrote it** (the version of the instructions, the engine and the model) and carries three
**hashes** of the moment it was written:

| Hash | If it changes | What happens |
|---|---|---|
| of the **signature** (`signatureHash`) | the method changes parameters or type | the description is redone at the next «Describe with Mark» |
| of the **body** (`bodyHash`) | the code inside the method changes | it is redone too; spaces do not count, comments do |
| of the **context** (`contextHash`) | the description of a called function changes | it becomes **«to review»**: it is not redone by itself |

The descriptions «to review» appear in a row of the table and in a separate button, **«Also review the N to
review»**. They do not start by themselves because while you work on the code they change often, and redoing them all
in a cascade would cost many requests for little. The same goes when the version of Mark's instructions changes
(`promptVersion`).

What the file is for is in a separate entry, `code:FileDescription`, in the same graph file.

## Searching by meaning

Go back to the «Mark Agent» tab and ask:

> Which method computes the share of tickets closed at first contact? Search by meaning in the graph and tell me what the description says.

None of those words is in the name of the method. Mark finds it anyway, `MetricheRisoluzione.TassoPrimoContatto()`,
because the graph's full-text search indexes the descriptions too; and he reports the summary, the return value («a
number between 0 and 1… returns 0 if no ticket has been recorded yet») and who wrote it. Then he closes the circle with
the question of trial 3: *now I have the formula: raising the threshold, the escalated go up and the resolved go down,
the rate drops.*

One detail, if you ask questions while Mark is still describing: the descriptions go into the database in batches,
every 200 requests or every five minutes. On a big program, in the tab Mark may not see the latest ones yet. In the
example program the run is so short that you do not notice.

## Have a description fixed

Descriptions are not set in stone. In [trial 3](03-ask-mark.md) Mark found a delicate point of `Gestisci`: the ticket
is archived before asking for the proposal. The description written in the run does not say so. Ask Mark, in his
window or in the tab:

> Add to the description of Gestisci in the graph, as a warning, the delicate point you found about the ticket archived before the proposal. Do not touch the rest.

![Mark confirms the fix: the warning added, the rest unchanged](assets/schermate/mark-corregge.png)

Mark uses the `code_set_description` tool, the only graph tool that writes. He does not open the graph file and does not
write it himself: he asks MdExplorer to update the description, and MdExplorer checks the request the way it checks the
answers of the run. A parameter the method does not have is refused with the list of the real ones; a description
written for an old signature is not touched up without rewriting it all. Then it updates the `.doc.ttl` graph file and
the graph, with today's hashes.

In our run, in `ServizioAssistente.cs.doc.ttl` the notes of `Gestisci` end like this:

> … **Avvertenza:** il ticket è archiviato prima di chiedere la proposta al motore. Se Proponi solleva un'eccezione (per
> esempio il motore a parole chiave con testo nullo), il ticket resta nell'archivio senza una proposta, senza il
> passaggio a InAttesaDiConferma e senza scalo al secondo livello.

(In English: the ticket is archived before asking the engine for the proposal. If Proponi throws an exception, for
example the keyword engine with a null text, the ticket stays in the archive without a proposal, without the move to
InAttesaDiConferma and without escalation to the second level.)

That description now says `writtenBy "code_set_description"`; the others in the graph file keep their author. A fix
made this way never becomes «to review» and the next «Describe with Mark» does not rewrite it: it is redone only if the
signature or the body of the method change.

## How much it costs and when to redo it

- One request to the LLM per group of symbols. For the example program, 34 requests; with the light model, a few
  cents. Before starting, the table tells you how many: on a project of a thousand files, a choice to make calmly,
  folder by folder.
- It is redone when the table shows something «to describe»: a new symbol, or one whose signature or body changed.
  What is already described and has not changed is not touched.
- Getters, setters and empty methods in Java are described by MdExplorer itself, with a fixed sentence: they cost no
  requests. The log counts them («trivial methods described by MdExplorer»); in the C# example they are zero.
- A fix with `code_set_description` calls no extra AI: Mark writes the text in the conversation.
- The descriptions go to Git with the graph files: one person writes them, everybody reads them ([trial 5](05-the-graph-goes-to-git.md)).

[← Trial 3](03-ask-mark.md) · [Trial 5: the graph goes to Git →](05-the-graph-goes-to-git.md) · [Back to the section](../README.md)
