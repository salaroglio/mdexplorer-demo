---
type: Document
title: The help desk database, in PL/SQL
---

# The help desk database, in PL/SQL

## TL;DR

This folder is the **made-up database** of the Alpina Servizi help desk, in Oracle PL/SQL: the tables, a view,
the package `PKG_RAPPORTI` that the [Visual Basic program](../example-vb/README.md) calls to close the week, a
trigger and a function. It is used by [trial 8](../trials/08-the-code-and-the-database.md): the graph that goes from the code to the
tables through the procedures.

- PL/SQL is not a language of MdExplorer: it is read by the **language package** in `.mde-languages/plsql/`, already in the project.
- It does not run: there is no database here, the files are read.
- The package and the tables have the same names that the SQL of the Visual Basic program writes in its strings.

## What is here

| File | What it contains |
|---|---|
| `tabelle.sql` | the tables `OPERATORE`, `TICKET`, `STORICO_RAPPORTI` and the view `V_TICKET_APERTI` |
| `pkg_rapporti.pks` | the package specification: what it exposes |
| `pkg_rapporti.pkb` | the package body: `CHIUDI_SETTIMANA`, which Visual Basic calls, and the two procedures it uses |
| `trg_ticket_storico.trg` | a trigger on `TICKET` that cleans the history when a ticket is closed |
| `operatori_attivi.fnc` | a standalone function that counts the active operators |

```plantuml
@startuml
!theme plain
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "RapportoSettimanale.Prepara\n(Visual Basic)" as VB
rectangle "PKG_RAPPORTI.\nCHIUDI_SETTIMANA" as C
rectangle "TICKET_APERTI" as A
rectangle "SEGNA_CHIUSI" as S
rectangle "TRG_TICKET_CHIUSO" as T
database "V_TICKET_APERTI" as V
database "TICKET" as K
database "STORICO_RAPPORTI" as H

VB --> C : calls
C --> A : calls
C --> S : calls
C --> H : writes
A --> V : reads
V --> K : reads
S --> K : writes
K ..> T : fires
T --> H : writes
@enduml
```

## Why it is made this way

- **The forms the package must be able to read**: a procedure with a `BEGIN … EXCEPTION … END;` block inside, an
  `IF … END IF;`, a call to a package that does not exist (`PKG_NOTIFICHE.AVVISA`, it stays an external symbol) and one to an Oracle
  package (`DBMS_OUTPUT`, excluded), an `UPDATE` with the table on its line and the `SET` below.
- **The same names as Visual Basic**: `PKG_RAPPORTI.CHIUDI_SETTIMANA`, `TICKET`, `OPERATORE`, `STORICO_RAPPORTI`. When
  this folder enters the graph, the relations that went from Visual Basic to those names move to the real objects.

[Back to the section](../README.md)
