---
type: Document
title: "Trial 2: look at the graph"
---

# Trial 2: look at the graph

## TL;DR

The «Code graph» page opens on a **map**: the parts of the program, one per subfolder, with the relations between them
summed up. From there you go down into the **files** and then, on request, into the symbols of a file and the calls that
start from there, in a cascade, one line below the other. Every relation has a colour for its type and a line style for
its confidence. The report, a markdown document, gives the same facts in numbers.

- It opens from the folder menu («Code graph») or from the «Development environment» window, on the map of the parts.
- The **+** on a file opens its entry points; the **+** on a method follows its calls, into the other files too.
- Right-clicking a file, a symbol or a relation asks Mark (you try it in [trial 3](03-ask-mark.md)).

## What to do

1. Right-click `example` → **«Code graph»** (or «Open the graph» from the window of trial 1). The page opens on the
   **map**: one box per subfolder (`Assistente`, `Tickets`, `Notifiche`, `Conoscenza`, `Metriche`) plus «Files of this
   folder», with how many files and symbols each one has. At first the parts are in a row, with no arrows: click
   **`Assistente`**, and the map draws its relations with the other parts. An arrow sums all the relations between two
   parts: calls, types used, implementations; the thicker it is, the more relations. At the top who uses, at the bottom
   who is used: `Assistente` uses the other four, and only «Files of this folder», that is `Program.cs`, uses it.

   ![The map after clicking Assistente: its relations with the other parts](assets/schermate/grafo-mappa.png)

   The first time the **Mark** window opens too, with four ready questions («What is it for?», «Where does it
   start?»…). You try them in [trial 3](03-ask-mark.md); for now close it. On a big program the map is the way not to
   get lost: a double click on a part goes into it, the path at the top takes you back up.
2. Press **«Show the files»** at the top. The view becomes the one by file, and «Map» takes you back to the map.

   ![The graph page: the fifteen files as an indented list and the relations between them](assets/schermate/grafo-file.png)

3. Read the header: **15 files, 0 symbols shown, 48 relations**. At first the graph is **by file**: each box is
   a source, coloured by folder (`Assistente`, `Tickets`, `Notifiche`…), one per line, and a relation between two files
   sums up the relations between their symbols.
4. Look at the **legend** at the bottom. Relations have a colour: *calls*, *uses the type*, *inherits from*,
   *implements*, *instantiates*, *imports*. Confidence has a line style: **solid** for what is written in the code,
   **dashed** for what is deduced from the name, **dotted** for the ambiguous, with several candidates, and **dash-dot**
   for an ambiguous call where Mark, while describing the code, chose the right candidate. Find the dashed lines that
   start from `ServizioAssistente.cs`: they are the calls on the interfaces, towards the two implementations.
5. Click `ServizioAssistente.cs`: a **card** opens with the path, what the file is for and two buttons.
   **«Show the symbols»** (the same as the **+** next to the name) opens the file's **entry point**: the class
   `ServizioAssistente`, with next to it the number of symbols that would open.
6. Click the class and then **«Follow the calls (4)»** (or the **+** next to it): the constructor and the methods
   `Gestisci`, `Conferma`, `Scala` appear. Again: click `Gestisci` → **«Follow the calls (5)»**. Below `Gestisci` the
   methods it calls appear, indented: `Aggiungi` and `Proponi`, even though they are in other files, one per line.
   `Aggiungi` appears twice: on the `IArchivioTicket` interface and on the class that implements it.

   ![The cascade: Gestisci with its calls and the card with the description](assets/schermate/grafo-cascata.png)

   `Proponi` appears three times: once for the `IMotoreRisposte` interface, on which the call is written, and once for
   each of the two classes that implement it, with a dashed relation. The graph does not choose which engine runs: that
   is decided by whoever builds the service.
7. The **−** closes again. A method you do not need to see (in a real program, a log function everybody calls) is
   removed with right-click, **«Hide … from the graph»**: «Hidden: 1» appears at the top, and from there you put it back.

## What each file is for

After [trial 4](04-analyse-the-code.md) every file has a sentence that says what it is for. The **«Purpose of the
files»** button at the top right opens them all, the arrow to the left of a file opens only its own:

![The files with their purpose underneath, written by Mark](assets/schermate/utilita-file.png)

If you do it before trial 4, the page tells you: the status at the top counts the files without a description.

## The report

From the folder menu choose **«Development environment…»** and then **«Open the report»**: `.md/codegraph/report.md`
opens, a markdown document like the others, which MdExplorer rewrites at every analysis. In it you find:

- how many symbols and how many relations, split by type and by confidence (here 73 symbols and 152 relations, 9 of them inferred and none ambiguous);
- the **most connected** symbols, the ones everything depends on (here `Ticket`, with twelve relations, and `Program.Main`, which builds everything);
- the biggest files, with what they are for next to them;
- the symbols **without a description** and the descriptions **to review**: all without, until you do [trial 4](04-analyse-the-code.md).

The report is meant to be read by a person or pasted into a conversation; the real graph stays in the database,
where Mark queries it in [trial 3](03-ask-mark.md).

## To understand what you are looking at

- A **file → file** relation does not exist in the graph: the page draws it so as not to show hundreds of symbols
  straight away. As soon as you open the files, the relations become the real ones, symbol by symbol.
- An open file shows only its **entry points**: the symbols that no other symbol of the same file calls or
  contains. The rest comes by following the calls. On a big file it is the difference between a map and a tangle.
- A method that **nobody calls** has a dashed orange border: in a real program it is often dead code, or an
  entry point called from outside.
- **External symbols** (`Console`, `Dictionary`, `Math`…) are not drawn: each symbol's card lists them. Mark sees them.
- On a big project the view by file is the only readable one: the PlantUML graph has 40,000 symbols.

[← Trial 1](01-mark-the-folder.md) · [Trial 3: ask Mark →](03-ask-mark.md) · [Back to the section](../README.md)
