---
type: Document
title: The example program
---

# The example program: the Alpina Servizi help desk

## TL;DR

This folder is a **made-up C# program**, small on purpose: the pilot of the AI assistant for the Alpina Servizi
help desk, the same one as in the [case study](../../case-study/README.md). It is there to try the code graph
without installing anything: C# is analysed by Roslyn, which MdExplorer carries with it.

- Fifteen files, four folders, two interfaces with two implementations each: enough to have real questions.
- It is not compiled or run from MdExplorer: it is **read**, like a document, and queried through the graph.
- It is the target of the [first five trials](../README.md#the-path) of the section.

## What it does

A ticket arrives at the help desk. The assistant searches the FAQ for an answer and **proposes** it; an operator
**confirms** it and the answer goes to the customer, or the ticket is **escalated** to the second level. The metrics
count how many tickets are closed at the first contact: it is the number the committee of the case study wants to see.

```plantuml
@startuml
skinparam componentStyle rectangle
skinparam shadowing false
skinparam defaultFontSize 13

actor Customer
actor Operator

rectangle "ServizioAssistente" as S
rectangle "IMotoreRisposte\n(keywords · test)" as M
rectangle "CatalogoFaq" as F
rectangle "IArchivioTicket\n(in memory)" as A
rectangle "INotifica\n(email · console)" as N
rectangle "MetricheRisoluzione" as K

Customer --> S : ticket
S --> A : stores
S --> M : asks for a proposal
M --> F : searches the FAQ
Operator --> S : confirms / escalates
S --> N : notifies
S --> K : counts
@enduml
```

## Where things are

| Folder | Files | Role |
|---|---|---|
| `.` | `Program.cs` | puts the pieces together and handles a test ticket |
| `Tickets/` | `Ticket.cs`, `IArchivioTicket.cs`, `ArchivioTicketInMemoria.cs` | the ticket, its states, where tickets are kept |
| `Assistente/` | `ServizioAssistente.cs`, `IMotoreRisposte.cs`, `MotoreRisposteParoleChiave.cs`, `MotoreRisposteDiProva.cs`, `Risposta.cs` | the core: proposes, confirms, escalates |
| `Conoscenza/` | `CatalogoFaq.cs`, `VoceFaq.cs` | the frequently asked questions with the approved answer |
| `Notifiche/` | `INotifica.cs`, `NotificaEmail.cs`, `NotificaConsole.cs` | how a customer or a colleague is notified |
| `Metriche/` | `MetricheRisoluzione.cs` | the first-contact resolution rate |

## Why it is made this way

- **Two interfaces with two implementations**: `IMotoreRisposte` and `INotifica`. When `ServizioAssistente` calls
  `_motore.Proponi(...)`, the graph does not know which of the two implementations will answer: it marks the relation to each one as
  **inferred**. It is the honest way of saying «it depends on who builds it».
- **A constant with a meaning**: `SogliaFiducia` in `ServizioAssistente`. Asking Mark «what happens if I
  raise it?» is an impact question.
- **A number the committee looks at**: `TassoPrimoContatto()` in `MetricheRisoluzione`. The path from `Program.Main`
  to that method goes through the whole program.

The code has no framework and no packages, on purpose: every symbol you see in the graph is written here, except
those of the .NET runtime (`Console`, `Dictionary`, `Math`…), which the graph marks as **external symbols**.

[Back to the section](../README.md)
