---
type: Document
title: The weekly report, in Visual Basic
---

# The weekly report, in Visual Basic

## TL;DR

This folder is a second **made-up program**, in **Visual Basic .NET**: the weekly report of the Alpina Servizi help
desk, which reads the tickets from the database, writes the history and closes the week with a procedure. It is used by
[trials 6 and 7](../README.md#the-path): the VB code, the SQL written in strings, an event and its handler.

- Two `.vb` files and a project file (`Alpina.Rapporti.vbproj`) from which MdExplorer takes the namespace.
- It compiles (`dotnet build`), but it does not run: it needs a database, and there is none here.
- Each SQL string is written in a different way on purpose: whole, in pieces, in a constant, with the table name in a variable.

## What it does

`Avvio.Prepara` creates a `RapportoSettimanale` and asks it for the report of a week. `RapportoSettimanale.Prepara`
counts the tickets of the week with the names of the operators, writes the result to `STORICO_RAPPORTI`, calls the procedure
`PKG_RAPPORTI.CHIUDI_SETTIMANA` and raises the event `RapportoPronto`. `Avvio` listens to it with `Handles` and prints the
result. Then `Archivia` removes the rows older than one year from a table chosen by the caller.

```plantuml
@startuml
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "Avvio.Prepara" as A
rectangle "RapportoSettimanale.Prepara" as P
rectangle "RapportoSettimanale.Archivia" as R
rectangle "event RapportoPronto" as E
rectangle "Avvio.QuandoPronto" as Q
database "TICKET\nOPERATORE" as T
database "STORICO_RAPPORTI" as S
rectangle "PKG_RAPPORTI.\nCHIUDI_SETTIMANA" as K
database "?" as X

A --> P : calls
A --> R : calls
P --> T : reads
P --> S : writes
P --> K : calls
P --> E : raises
E --> Q : handler
R --> X : writes\n(the name comes\nfrom the caller)
@enduml
```

## Where things are

| File | Role |
|---|---|
| `Alpina.Rapporti.vbproj` | the project file: it gives the namespace (`Alpina.Rapporti`) and the language options |
| `RapportoSettimanale.vb` | the class that talks to the database: all the SQL is here |
| `Avvio.vb` | a `Module` with the `WithEvents` field and the event handler |

## Why it is made this way

- **The SQL in four forms.** In `Prepara` the query is a concatenation over three lines (`"SELECT … FROM TICKET T" & " JOIN
  OPERATORE O …" & …`); the `INSERT` and the `BEGIN … END;` block are passed to another method, `Esegui`; the query of the
  operators is in a **constant**; in `Archivia` the table name is a **parameter**. In the graph the SQL is related
  to the method that writes it, not to the one that runs it: for the graph, `Esegui` and `Conta` read and write nothing.
- **An event.** `RaiseEvent RapportoPronto` in `Prepara`, `Handles _rapporto.RapportoPronto` in `Avvio`: in VB the handler
  is bound to the event with one word, and there is no call to `QuandoPronto` anywhere in the code.
- **The forms of VB.** `_rapporto.OperatoriAttivi` without parentheses is a call; a `Module` is a class with shared
  members; the namespace `Alpina.Rapporti` is not written in any `.vb` file, it is in the project file.

[Back to the section](../README.md)
