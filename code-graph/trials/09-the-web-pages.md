---
type: Document
title: "Trial 9: the web pages"
---

# Trial 9: the web pages

## TL;DR

ASP.NET Web Forms pages enter the graph too, with a **language package** already in the project. Every page is
related to its code-behind class in Visual Basic, every button to the method that answers it, the page to its
`Page_Load`. With [trial 8](08-the-code-and-the-database.md) done first, the path goes from the button down to the tables.

- You mark `example-web` with **two** languages, which the window already proposes: Visual Basic .NET for the code-behind, ASP.NET Web Forms for the pages.
- The button with `OnClick=` in the page and the one with `Handles` in the Visual Basic both reach their handler, by two different roads.
- Mark follows «what happens when I press Stampa?» from the page to the database, and says where the graph is certain and where it infers.

## The Web Forms package

It is in the `.mde-languages/webforms/` folder: rules, prompt for Mark, the `webforms-pacchetto` skill to tune it on
real pages, the `tbox.ttl`. It is a **page dialect**: MdExplorer reads the HTML by itself, and the package says what to
recognise in the ASP.NET directives and attributes.

| In the page | In the graph |
|---|---|
| `<%@ Page … Inherits="Alpina.Web.Ricerca" %>` | the code-behind class `Ricerca` `renders` the page |
| `<asp:Button ID="btnCerca" OnClick="btnCerca_Click" …>` | the control `btnCerca` `calls` the method `btnCerca_Click` |
| `AutoEventWireup="true"` | the page `calls` its `Page_Load` |
| `MasterPageFile="~/Site.master"`, `<%@ Register Src="~/Controlli/Filtro.ascx" %>` | the page `includes` the master page and the user control |
| `OnClientClick="return confirm(…)"` | the control, with the JavaScript it runs in the browser |

A button hooked up in the Visual Basic with `Handles btnStampa.Click` has nothing in the page: the relation is written
by the Visual Basic, from the `WithEvents` field of the `.designer` file to the handler.

## What to do

1. Do [trial 8](08-the-code-and-the-database.md), if you have not done it yet: the database must be in the graph.
2. Right-click `code-graph/example-web`, **«Mark as development environment»**. The window finds two languages,
   **Visual Basic .NET · 4 files** and **ASP.NET Web Forms · 3 files**, both ticked. Leave them like that: without the
   Visual Basic the pages would be left without their class. Choose **«Only on request»**.

   ![The Development environment window: Visual Basic .NET 4 files and ASP.NET Web Forms 3 files, both ticked](assets/schermate/ambiente-di-sviluppo-web.png)

3. Press **«Analyse the code»**: 7 files, 7 graph files loaded. And again the SQL line: the code-behind reads `TICKET`
   and calls `PKG_RAPPORTI.CHIUDI_SETTIMANA`, which the graph already has from trial 8, so the two relations go straight
   to the real objects.

   ![Code analysis completed: 7 files, 7 graph files loaded, 2 relations from the SQL in the code relinked to the database objects](assets/schermate/struttura-estratta-web.png)

## The question

> In the page code-graph/example-web/Ricerca.aspx, what happens when the user presses Cerca and when they press Stampa? Follow it from the page down to the database.

![Mark follows Cerca and Stampa from the page to the database, tells OnClick apart from Handles and says where the graph is certain and where it infers](assets/schermate/mark-pagina.png)

The things to notice in the answer:

- **Cerca**: page (`OnClick`, certain relation) → `btnCerca_Click` → the query on `TICKET` (inferred from the text of the query).
- **Stampa**: the page has no `OnClick`, only the confirmation in the browser; the handler is found through `Handles`,
  and he calls it «inferred and partly ambiguous», because the button's type comes from a library that is not here.
  Then the procedure, its `UPDATE` of `TICKET`, the `INSERT` into the history, and the trigger that `UPDATE` fires,
  which Mark derives from the source and declares not verified on the graph.
- **What does not add up**: Mark reads the code and points out that `Connessione()` returns `Nothing`, that the
  query parameters get no value, that the grid does not call `DataBind()`. It is a made-up example and he knows it, but
  on a real program these are exactly the things an analysis needs.
- **The misleading name**: «the Stampa button does not print: it closes the week in the database». This is the kind of
  answer the graph makes possible without reading everything by hand.

## What the package does not read yet

- Handlers hooked up in C# code with `+=` are seen by C#, not by the package.
- Events inside the templates of a grid (`OnRowCommand`, `CommandName`): the method depends on the command.
- Navigation between pages (`Response.Redirect("Dettaglio.aspx")`): the strings are in the graph, a rule can turn them into relations.
- `SqlDataSource` and `ObjectDataSource` with the query or the method written in the page.

On a real project the `webforms-pacchetto` skill has MarkAgent count these forms, fix the rules with your yes
and write a finding for whoever maintains the package.

[Trial 10: C and C++](10-c-and-cpp.md) · [Back to the section](../README.md)
