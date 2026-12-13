---
type: Document
title: The help desk web pages, in Web Forms
---

# The help desk web pages, in Web Forms

## TL;DR

This folder is the **made-up web part** of the Alpina Servizi help desk, in ASP.NET Web Forms: a ticket search page,
a master page and a user control, each with its **code-behind** in Visual Basic. It is used by
[trial 9](../trials/09-the-web-pages.md): the path from the button on the page to the method that answers, down to the database.

- The pages (`.aspx`, `.ascx`, `.master`) are read by the **language package** in `.mde-languages/webforms/`; the code-behind (`.vb`) by MdExplorer's Visual Basic.
- The buttons on the page are wired in two different ways on purpose: `OnClick=` in the page and `Handles` in Visual Basic.
- The code-behind uses the same database as [trial 8](../trials/08-the-code-and-the-database.md): the table `TICKET` and the procedure `PKG_RAPPORTI.CHIUDI_SETTIMANA`.

## What is here

| File | What it contains |
|---|---|
| `Ricerca.aspx` | the page: a filter, a text box, the Search and Print buttons, a grid of tickets |
| `Ricerca.aspx.vb` | its code-behind: `Page_Load`, `btnCerca_Click` (reads `TICKET`), `btnStampa_Click` (calls the procedure), the grid handler |
| `Ricerca.aspx.designer.vb` | the `WithEvents` fields of the controls, as Visual Studio writes them |
| `Site.master`, `Site.master.vb` | the master page, with its `Page_Load` |
| `Controlli/Filtro.ascx`, `Filtro.ascx.vb` | a user control with a drop-down list |
| `Alpina.Web.vbproj` | the project: it gives the namespace `Alpina.Web` to the code-behind |

```plantuml
@startuml
!theme plain
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "Ricerca.aspx" as P
rectangle "button btnCerca" as C
rectangle "button btnStampa" as S
rectangle "Ricerca.btnCerca_Click" as CC
rectangle "Ricerca.btnStampa_Click" as SC
rectangle "Ricerca.Page_Load" as L
rectangle "PKG_RAPPORTI.\nCHIUDI_SETTIMANA" as K
database "TICKET" as T
rectangle "Site.master" as M
rectangle "Filtro.ascx" as F

P --> M : includes
P --> F : includes
P --> L : AutoEventWireup
C --> CC : OnClick=
S --> SC : Handles
CC --> T : reads
SC --> K : calls
@enduml
```

## Why it is made this way

- **Two ways of wiring a button.** `btnCerca` has `OnClick="btnCerca_Click"` in the page: the relation is written by
  the Web Forms package. `btnStampa` has nothing in the page: its handler says `Handles btnStampa.Click` in Visual Basic, and the
  relation is written by Visual Basic through the `WithEvents` field of the `.designer` file.
- **A convention.** Nobody calls `Page_Load` in the code: ASP.NET calls it by name because the page has
  `AutoEventWireup="true"`.
- **The code-behind talks to the database**: with SQL written in strings, like the program of trial 6.

[Back to the section](../README.md)
