---
type: Document
title: "Trial 8: the code and the database"
---

# Trial 8: the code and the database

## TL;DR

PL/SQL is not a language of MdExplorer: it is read by a **language package**, already in the project. When the database
folder enters the graph, the relations that went from the Visual Basic program to the *names* of the tables and of the
procedure move to the **real objects**: MdExplorer does it by itself and says so. So a question like «who writes to
this table?» crosses the code and the database in one go.

- First [trial 6](06-visual-basic-and-sql.md) (the Visual Basic program in the graph), then here you mark `example-db` with the **PL/SQL (Oracle)** language.
- The window says «5 relations from the SQL in the code relinked to the analysed database objects»: nothing to redo on the Visual Basic.
- Mark answers from the graph and checks on the source; here too, the lines he quotes are to be verified.

## The PL/SQL package

It is in the project's `.mde-languages/plsql/` folder. Inside there are the rules (`language.yml`), the prompt Mark uses
to describe PL/SQL, the `plsql-pacchetto` skill with which MarkAgent tunes it on the real code of a project, and
the `tbox.ttl` that says what the rules write in the graph. One line of `language.yml` counts more than the others:
`database: true`. It says that the symbols of this language are objects of a database, and that the SQL written in C#
or Visual Basic code that names them is relinked to them.

| In PL/SQL | In the graph |
|---|---|
| the specification of a package | an interface, with the signatures of the procedures it declares |
| the body of a package | a class, with its procedures and functions (`PKG_RAPPORTI.CHIUDI_SETTIMANA`) |
| `CREATE PROCEDURE`, `CREATE FUNCTION`, a trigger | a function |
| `CREATE TABLE`, `CREATE VIEW`, `CREATE TYPE` | a table, a view, a type |
| `FROM`, `JOIN` | `reads` |
| `INSERT`, `UPDATE`, `DELETE`, `MERGE`, `TRUNCATE` | `writes` |
| `PKG.PROC(…)` and the calls inside the package | `calls` |

Inside a procedure the package creates no nodes: it reads only the calls, the tables read and the ones written, and
turns them into relations that start from the procedure. The rest (variables, cursors, conditions) is in the source and
in Mark's descriptions. If a package has both specification and body, whoever calls it reaches the procedure of the
body; if there is only the specification, the signature.

In your own project the package is added with **«Import language…»**, in the «Development environment» window, from a
zip; you take it elsewhere with **«Export…»** on its row.

## What to do

1. Do [trial 6](06-visual-basic-and-sql.md), if you have not done it yet: the Visual Basic program must be in the graph.
2. Right-click `code-graph/example-db`, **«Mark as development environment»**. The window finds
   **PL/SQL (Oracle) · 5 files · ready**, «defined in .mde-languages/plsql/». Choose **«Only on request»**.

   ![The Development environment window: PL/SQL (Oracle), 5 files, ready, defined in .mde-languages/plsql/](assets/schermate/ambiente-di-sviluppo-db.png)

3. Press **«Analyse the code»**. Under «Code analysis completed», besides the usual numbers, there is a new line:
   **5 relations from the SQL in the code relinked to the analysed database objects**.

   ![Code analysis completed: 5 files, 5 graph files loaded, and 5 relations from the SQL in the code relinked to the database objects](assets/schermate/struttura-estratta-db.png)

## What happened

In trial 6 `RapportoSettimanale.Prepara` read `TICKET` and `OPERATORE`, wrote `STORICO_RAPPORTI` and called
`PKG_RAPPORTI.CHIUDI_SETTIMANA`: five relations towards **external symbols**, names written in strings and nothing
more. Now those names exist in the graph, read from `tabelle.sql` and from `pkg_rapporti.pkb`, and the five relations
go to them. The graph file of the Visual Basic in `.mde-code` has been rewritten: you see it in «Changes», to be saved
to Git like the rest.

The order does not matter. If the database had entered the graph before the Visual Basic, the relations would have
gone straight to the real objects; if a colleague analyses the database and you pull, the relinking happens when the
project opens, and a notice says which graph files changed. If an object disappears (the package file removed from
the project), the relation goes back to the external symbol with its name.

The name is compared ignoring case and, if needed, without the schema in front (`GEST.TICKET` finds `TICKET`). If it
leads to two different objects, the relation stays on the external symbol: the graph does not choose at random.

## The question

> The project has the Visual Basic program in code-graph/example-vb and its PL/SQL database in code-graph/example-db. Who writes to the STORICO_RAPPORTI table, from the Visual Basic code down to the database?

![Mark follows STORICO_RAPPORTI from the Visual Basic to the procedure and the trigger, and compares graph and source on five points](assets/schermate/mark-database.png)

Mark finds the roads that lead to the table: the `INSERT` written in the Visual Basic, the `CHIUDI_SETTIMANA` procedure
called from the Visual Basic, the `TRG_TICKET_CHIUSO` trigger that fires when `SEGNA_CHIUSI` closes the tickets, and
`Archivia`, where the table name comes from the caller. At the end he compares graph and source: four relations right,
one the graph marks as ambiguous (`Archivia`, the external symbol `?` of trial 6).

The trigger has no relation from the Visual Basic, and that is right: nobody calls it, the database fires it when the
`TICKET` table changes. Mark rebuilds it by reading the source, and says so.

Look at the line numbers too. The ones that come from the graph are right (`pkg_rapporti.pkb:27`,
`RapportoSettimanale.vb:24`); some that Mark read in the PL/SQL sources in this answer are not (the «line 98» and the
«line 116» do not exist in forty-line files). This is why [trial 7](07-mark-checks-the-graph.md) insists: an answer
is verified by opening the point quoted.

## What the package does not read yet

- A procedure that ends with `END;` without a name stays open until the next `END name;`.
- A cursor declared at package level and used by a procedure: the table it reads ends up on the package.
- SQL inside a PL/SQL string (`EXECUTE IMMEDIATE`, `OPEN … FOR '…'`) is not read.
- `/* … */` comments are not removed.
- Parameters are read only if they are on the line of `PROCEDURE` or `FUNCTION`.

On a real project the `plsql-pacchetto` skill has MarkAgent count these forms, fix the rules with your yes and
write a finding for whoever maintains the package.

[Trial 9](09-the-web-pages.md) adds the last piece: the web pages, from the button to the method that answers.

[Back to the section](../README.md)
