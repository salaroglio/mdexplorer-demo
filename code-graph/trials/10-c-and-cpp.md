---
type: Document
title: "Trial 10: C and C++, read by a real compiler"
---

# Trial 10: C and C++, read by a real compiler

## TL;DR

MdExplorer also reads **C** and **C++** with **Clang**, a real compiler: it understands types, abstract classes,
templates, C code called from C++ and calls written inside macros. The compiler is not in the package: it is
downloaded the first time, from the «Development environment» window.

- You mark the `example-cpp` folder as in trial 1, download the compiler (85 MB) and press «Analyse the code».
- MdExplorer takes the compile options (header folders, macros, standard) from the project: here from the
  Visual C++ file `Alpina.Priorita.vcxproj`.
- A call to a virtual method is **certain** towards the base class and **inferred** towards the two concrete rules:
  which one actually runs is decided when the program runs.

## What to do

1. In the tree open `code-graph`, right-click **`example-cpp`**, **«Mark as development environment»**.
2. The «Development environment» window finds **C / C++ · 11 files** and, next to it, **«Download the compiler (85 MB)»**.
   Press it: in about twenty seconds the language becomes **ready**. It is downloaded only once, for all projects.

   ![The Development environment window: C / C++, 11 files, and the button to download the compiler](assets/schermate/ambiente-di-sviluppo-cpp-scarica.png)

3. Tick **C / C++**, under «Code description with the LLM» choose **«Only on request»** and press **«Save»**.

   ![C / C++ ready and ticked, Only on request](assets/schermate/ambiente-di-sviluppo-cpp.png)

4. Press **«Analyse the code»**. In a couple of seconds the window says **«Code analysis completed»**: 11 files
   in scope, 11 graph files loaded into the database, 0 failed. If you did [trial 8](08-the-code-and-the-database.md)
   there is also **«2 relations from the SQL in the code relinked to the analysed database objects»**: the `TICKET`
   table that the C++ reads and writes is the real one, from `tabelle.sql`.

   ![Code analysis completed: 11 files, 11 graph files loaded, 0 failed, 2 relations from the SQL relinked](assets/schermate/analisi-completata-cpp.png)

5. Press **«Open the graph»**, then **«Show the files»**: two parts, `include` and `src`, and their 11 files with the relations.

   ![The graph of the C/C++ program: the headers at the top, the sources at the bottom](assets/schermate/grafo-cpp.png)

## What is in the graph

The program is the help desk's [priority engine](../example-cpp/README.md): `main` creates two rules, gives them to a
`Classificatore` and computes the priority of a ticket. The relations that matter:

| Line | From | Relation | To | Confidence |
|---|---|---|---|---|
| `RegolaPriorita.h:17`, `:24` | `RegolaAttesa`, `RegolaVip` | inherits from | `RegolaPriorita` | certain |
| `main.cpp:13`, `:14` | `main` | calls | `Classificatore::Aggiungi` | certain |
| `Classificatore.cpp:18` | `Calcola` | calls | `RegolaPriorita::Punteggio`, the virtual method | certain |
| `Classificatore.cpp:18` | `Calcola` | calls | `RegolaAttesa::Punteggio`, `RegolaVip::Punteggio` | inferred |
| `Classificatore.cpp:20` | `Calcola` | calls | the template `Limita` | certain |
| `main.cpp:28` | `main` | calls | `registro_scrivi`, written in C, inside the `REGISTRA` macro | certain |
| `ArchivioTicket.cpp:7` | `SegnaUrgente` | writes | the `TICKET` table | inferred |
| `ArchivioTicket.cpp:12` | `ContaAperti` | reads | the `TICKET` table | inferred |

Three things a parser without a compiler could not do:

- **The macro.** `REGISTRA` becomes a call to `registro_scrivi` only because the project defines
  `HELPDESK_REGISTRO`. Clang expands the macro with the project's options, and the call ends up in the graph at the line
  where the macro is used.
- **C from C++.** `registro_scrivi` is in a `.c` file, declared with `extern "C"`: it is the same symbol, called from
  two C++ sources.
- **The virtual call.** The code calls `Punteggio` on the base class; the two concrete rules are **inferred**,
  because which of the two runs is decided by the object, when the program runs.

SQL written in strings is read as in the Visual Basic of [trial 6](06-visual-basic-and-sql.md): the relation is
inferred from the text of the query, and goes to the database's `TICKET` table if [trial 8](08-the-code-and-the-database.md)
put it in the graph; otherwise to an external symbol with its name.

## Ask Mark

In the graph press **«Ask MarkAgent»** and type:

> Who calls Punteggio in Calcola, and which rule actually runs? Say whether the relation is certain or inferred.

Mark answers from the graph, with file and line: the call towards `RegolaPriorita::Punteggio` is certain, the ones
towards `RegolaAttesa` and `RegolaVip` inferred. Then he says that, in his view, both run, because `main` creates and
adds them, and he keeps this apart from the facts: «my inference». Among the limits he recalls that the graph does not
say which objects reach `Aggiungi`.

![Mark: the call to the base class is certain, the ones to the two rules are inferred](assets/schermate/mark-cpp.png)

**Check it yourself.** Open `src/main.cpp` at lines 9-14: the two rules are created and added. Then `src/RegoleBase.cpp`:
`RegolaAttesa` gives one point every fifteen minutes of waiting, up to 40; `RegolaVip` 30. With 480 minutes it makes
32 + 30 = 62, above the threshold of 60: the ticket is urgent. That is what the program prints.

## The compile options

To read C++ the way the compiler reads it you need the same options it is compiled with. MdExplorer looks for them,
in this order:

| Source | Where | What it takes from it |
|---|---|---|
| `compile_commands.json` | in the folder or in a `build*/` | the options of each file: it is what CMake, Meson and Ninja write |
| a Visual C++ project (`.vcxproj`) | in the folder | header folders, macros, standard, and which project each file belongs to |
| neither | — | the default options (C++17, C17, the folders of the scope); a warning says for which files |

You find the warnings of the analysis in the **report** («Open the report», section «Warnings of the last extraction,
per folder»). On Linux and macOS, with this program, there is one: the project is Visual C++, and the Windows and
Visual C++ headers are not there. The example program uses none of them, and does not use the standard library either,
on purpose: so the graph is complete on any computer.

## On a real program

- **The system headers** (`<string>`, `<vector>`, the Windows ones) come from the compiler installed on the
  computer: gcc or clang on Linux and macOS, Visual Studio or the Build Tools on Windows. If they are missing, what they
  declare stays unresolved, the calls that go through them are lost, and a warning says so with the number of
  compile errors.
- **A Visual C++ project is analysed well on Windows**, with Visual Studio installed. On Linux, better a
  `compile_commands.json`.
- **Macros are not symbols**: the calls inside a macro are, the macro is not.
- **A call through a function pointer** has no destination in the graph.

[Trial 9](09-the-web-pages.md) · [Back to the section](../README.md)
