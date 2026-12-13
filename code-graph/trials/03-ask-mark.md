---
type: Document
title: "Trial 3: ask Mark"
---

# Trial 3: ask Mark

## TL;DR

With the graph loaded, Mark has the tools to query it and uses them by himself when the question is about the code.
The answers quote file and line, keep what is certain apart from what is inferred, and when the graph is not enough
Mark says so and opens the source. You write the questions in the tab, or ask them from the graph with a right-click.

- Three questions to copy: who implements, what changes if I touch a threshold, what is the path between two points; and one from the graph.
- Each answer arrives in about twenty seconds and costs a fraction of a cent.
- You need the project's AI engine; with Claude Code or Copilot it works as it is.

## Before you start

Open the **«Mark Agent»** tab at the bottom of the left panel. With Claude Code the graph tools arrive by themselves,
even in a conversation that is already open. With GitHub Copilot and opencode, if you opened it before marking the
folder, press **«New chat session»** (the icon with the +): for them the tools are turned on at the start of a
conversation.

## Question 1: who implements, who calls

> In the program in code-graph/example: who implements IMotoreRisposte, and who calls the Proponi method?

Mark answers with two lists. `IMotoreRisposte` is implemented by `MotoreRisposteDiProva` and `MotoreRisposteParoleChiave`,
with file and line; `Proponi` is called only by `ServizioAssistente.Gestisci`, at line 32. And he adds a remark that
makes the trial worth it: *the call is written on the interface, which engine actually runs depends on the one passed to
the constructor; this is why the graph marks the call towards the two concrete classes as inferred, not certain.*

What he did, without you asking: `code_find_symbol` to find the two symbols, `code_neighbors` with the
`implements` relation and with `calls` backwards. If you ask him («list the tools you used»), he lists them.

## Question 2: the impact of a threshold

> If I raise SogliaFiducia in ServizioAssistente, what is affected?

Here the graph **is not enough**, and Mark says so: `code_impact` on the constant finds only who builds the class,
because the graph records the types of the fields but not who reads them inside a method. So he opens
`ServizioAssistente.cs` and rebuilds the chain by hand: the line `if (proposta != null && proposta.Fiducia >= SogliaFiducia)`
in `Gestisci`, the `else` branch that calls `Scala`, `RegistraScalato` going up, `RegistraRisolto` firing less,
`TassoPrimoContatto` going down and `Program.Main` printing it. Conclusion: *stricter confidence means more load on the
second level and a lower first-contact rate.*

This is the right way to use the graph: where it is certain you use it, where it is missing you read the source, and
you say so.

## Question 3: the path

> What is the path from Program.Main to MetricheRisoluzione.TassoPrimoContatto?

`code_path` finds the shortest path: **one** single step, `Main` calls `TassoPrimoContatto()` at line 28. Mark adds the
long path, the one of the data: `Main` passes the `metriche` object to `ServizioAssistente`, which updates it with
`RegistraRisolto` and `RegistraScalato`, and in the end `Main` reads the rate.

## Question 4: from the graph, with a right-click

Go back to the graph page of [trial 2](02-look-at-the-graph.md), with the cascade of `Gestisci` open. Right-click
`Gestisci`:

![The right-click menu on Gestisci](assets/schermate/menu-simbolo.png)

Choose **«Ask MarkAgent about «Gestisci»»**. You type nothing: the page tells Mark which symbol, with the file, the
line, the signature and the description it already has, and asks him to explain it using the graph and the source. The
answer arrives in Mark's window, in the same conversation as the tab:

![Mark's window with the explanation of Gestisci](assets/schermate/mark-spiega.png)

In our trial the answer had all three ingredients. **The fact**: «Only `Program.Main` (`Program.cs:25`), with a
certain relation»; the calls with their line, `Aggiungi` at 31, `Proponi` at 32, `Scala` at 40. **The confidence**:
«certain; inferred towards `MotoreRisposteDiProva` and `MotoreRisposteParoleChiave`… which implementation actually runs
is decided by `Main`». **The limit**: «the notification might use the network, but it depends on the implementation of
`INotifica`, which I have not opened». And on top of that the delicate points nobody had asked about: the ticket is
archived *before* asking for the proposal, so if `Proponi` throws an exception it stays in the archive without a
consistent state. You will use it in [trial 4](04-analyse-the-code.md).

The same right-click works on a **file** («Ask MarkAgent to explain «…» and its relations») and on a **relation**
(«Ask MarkAgent: what does «A → B» mean?»: useful on inferred relations, when it is not clear why there is a relation
between two files).

![The right-click menu on a file](assets/schermate/menu-file.png)

## More questions to try

| Question | Tool Mark will use |
|---|---|
| «What is in Conoscenza/CatalogoFaq.cs?» | `code_outline`: what the file is for and its symbols, in line order |
| «Describe ServizioAssistente.Conferma with its parameters» | `code_describe`: signature, parameters, descriptions if there are any |
| «What breaks if I change the signature of INotifica.Invia?» | `code_impact` three hops backwards |
| «Give me an overview of the program» | `code_overview`: how many symbols, the most connected, the biggest files |
| «Which method computes the share of tickets closed at first contact?» | `code_find_symbol` on the text: it really works after [trial 4](04-analyse-the-code.md) |
| «How far along is the description of the example program?» | `code_inventory`: files and symbols read, how many described, the run in progress or the last one |
| «The description of CatalogoFaq.Cerca is too vague: rewrite it» | `code_set_description`: you try it in [trial 4](04-analyse-the-code.md) |

The full list, with an example for each, is in [The questions Mark can answer](../guide/marks-questions.md).

## If something goes wrong

- **Mark reads the files instead of using the graph**: with Copilot or opencode, the conversation started before the
  folder was marked. «New chat session» and try again.
- **«The project has no graph»**: the analysis of trial 1 was not done, or the graph database did not
  start (it needs Java 21: see the [technical note](../guide/technical-note.md)).
- **An ambiguous name**: if you ask about `Invia` and there are three, Mark offers you the ids to choose from. It is the
  graph that does not guess in your place.

[← Trial 2](02-look-at-the-graph.md) · [Trial 4: have Mark describe the code →](04-analyse-the-code.md) · [Back to the section](../README.md)
