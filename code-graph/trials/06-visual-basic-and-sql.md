---
type: Document
title: "Trial 6: Visual Basic and the SQL in the code"
---

# Trial 6: Visual Basic and the SQL in the code

## TL;DR

MdExplorer also reads **Visual Basic .NET**, with its project file, and recognises the **SQL written in strings**:
the method that writes a query is related to the tables it reads and writes and to the procedures it calls. So «who
writes to this table?» has an answer in the graph, even when the query is built in pieces.

- You mark the `example-vb` folder as in trial 1, with the **Visual Basic .NET** language.
- The tables `TICKET`, `OPERATORE`, `STORICO_RAPPORTI` and the procedure `PKG_RAPPORTI.CHIUDI_SETTIMANA` appear in the graph, with the `reads`, `writes` and `calls` relations.
- Where the table name comes from a variable the graph does not guess: there is an external symbol `?`, and it says so.

## What to do

1. In the tree open `code-graph`, right-click **`example-vb`**, **«Mark as development environment»**.
2. In the «Development environment» window there is **Visual Basic .NET · 2 files · ready**, already ticked. As for C#,
   there is nothing to install: Visual Basic is read by Roslyn, the same compiler MdExplorer carries with it. Under
   «Code description with the LLM» choose **«Only on request»**, as in trial 1.

   ![The Development environment window: Visual Basic .NET, 2 files, ready; Only on request](assets/schermate/ambiente-di-sviluppo-vb.png)

3. Press **«Analyse the code»**. In a couple of seconds the window says **«Code analysis completed»**: 2 files,
   2 graph files loaded into the database, 0 failed.

   ![Code analysis completed: 2 files in scope, 2 re-analysed, 2 graph files loaded, 0 failed](assets/schermate/struttura-estratta-vb.png)

4. Open the **«Mark Agent»** tab and ask the questions below. If the conversation was already open before step 3 and
   you use Copilot or opencode, press **«New chat session»**. The screenshots on this page are of Claude Code with
   Sonnet, with the conversation widened (the icon next to the engine).

## What is in the graph

The program has two `.vb` files. The graph has two classes, `RapportoSettimanale` and the module `Avvio`, with the
namespace `Alpina.Rapporti` taken from the project file; their methods, the event and the `WithEvents` field. The new
relations are these:

| Line | From | Relation | To | Confidence |
|---|---|---|---|---|
| 11 | the constant `SqlOperatoriAttivi` | `reads` | `OPERATORE` | inferred |
| 20 | `RapportoSettimanale.Prepara` | `reads` | `TICKET`, `OPERATORE` | inferred |
| 24 | `RapportoSettimanale.Prepara` | `writes` | `STORICO_RAPPORTI` | inferred |
| 25 | `RapportoSettimanale.Prepara` | `calls` | `PKG_RAPPORTI.CHIUDI_SETTIMANA` | inferred |
| 26 | `RapportoSettimanale.Prepara` | `calls` | the event `RapportoPronto` | certain |
| 14 | the event `RapportoPronto` and the field `_rapporto` | `calls` | `Avvio.QuandoPronto` | inferred |
| 32 | `RapportoSettimanale.Archivia` | `writes` | `?` | ambiguous |

Tables and procedures are **external symbols**: the graph knows their name, not their structure, because the database
schema is not among the analysed files. The relations with the SQL are **inferred**: they come from the text of the
string, not from an SQL interpreter. The «Code graph» page draws the symbols of the program, not the external symbols:
you find the tables by asking Mark.

## Question 1: who writes to a table

> In the program in code-graph/example-vb, which methods write to STORICO_RAPPORTI, and which tables does Prepara read?

The graph has the answer without opening the code: `Prepara` writes to `STORICO_RAPPORTI` at line 24 and reads `TICKET`
and `OPERATORE` at line 20. The query of `Prepara` is written over three lines with `&`: MdExplorer reads it as a single
statement.

![Mark answers: Prepara writes to STORICO_RAPPORTI and reads TICKET and OPERATORE, with file, line and confidence; Archivia deletes from the table it receives](assets/schermate/mark-sql.png)

Mark quotes file, line and confidence of each relation, and finds `Archivia` by himself too, by opening the source.
Look at point 2, though: he says the graph *does not have* the write of `Archivia`, and that is not true, it has it,
towards the external symbol `?`. He notices it by himself at question 1 of [trial 7](07-mark-checks-the-graph.md),
when he reads how the graph is made: it is the reason that trial exists.

There is a detail worth noting. The query starts from `Prepara` but `Conta` runs it, and `Esegui` runs the `INSERT`. The
graph relates the SQL to **where it is written**, not to where it is run: that is the question that matters in an
analysis («which function touches this table?»), and it works even when the query goes through a variable or a parameter.

## Question 2: the table the graph does not know

> Which table does Archivia write to?

In the graph `Archivia` writes to `?`: the statement is `"DELETE FROM " & tabella & …`, and the name comes from the
parameter. The graph does not guess, and marks the relation as **ambiguous**. To answer you have to look at who calls
`Archivia`: `Avvio.Prepara`, at line 11, with the string `"STORICO_RAPPORTI"`. Mark can rebuild this with
`code_neighbors` and by reading the source; the right answer says that today it is `STORICO_RAPPORTI` because the
caller decides it, not `Archivia`.

## Question 3: who handles the event

> What happens when the report is ready?

In the code nobody calls `QuandoPronto`: there is only the word `Handles` on its declaration. The graph turns it into a
relation: `Prepara` raises `RapportoPronto` (certain), the event leads to `QuandoPronto` (inferred). The `WithEvents`
field `_rapporto` leads to the same handler too: in a form or a page it is the **control** (the button, the grid),
and it is the way to follow «click on the button → handler → logic».

![Mark follows the event: RaiseEvent at line 26, Handles in Avvio.vb:14, the print on the console and the second read of OPERATORE](assets/schermate/mark-evento.png)

Mark follows the chain to the end, and also notices the order: the handler prints before `Archivia` cleans the history.

## What the graph does not see

- SQL that is **outside the code**: in an XML file, in a configuration, in a database table.
- **Views and synonyms**: `OPERATORE` may be a view over other tables; the graph sees the name as written.
- The **schema**: `OPERATORE` and `GEST.OPERATORE` are two different external symbols, until the database is in the graph (trial 8).
- Reads of a field inside a method, as for C#: `OperatoriAttivi` uses the constant `SqlOperatoriAttivi`, but
  the relation goes from the constant to the table, not from the method.

## The next step

[Trial 7](07-mark-checks-the-graph.md): asking Mark whether what the graph says is true. And
[trial 8](08-the-code-and-the-database.md): the database of this program, in PL/SQL, enters the graph, and the tables
and the procedure stop being just names.

[Back to the section](../README.md)
