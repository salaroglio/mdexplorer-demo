---
type: Document
title: The priority engine, in C and C++
---

# The priority engine, in C and C++

## TL;DR

This folder is a third **made-up program**, in **C++ with a part in C**: the engine that gives a priority to the tickets
of the Alpina Servizi help desk. It is used by [trial 10](../trials/10-c-and-cpp.md): MdExplorer reads it with a real
compiler, Clang, which understands types, virtual methods, templates and the calls inside macros.

- Six headers in `include/`, five sources in `src/` (four `.cpp` and one `.c`) and the Visual C++ project
  `Alpina.Priorita.vcxproj`, from which MdExplorer takes the compile options.
- It compiles and runs: `Ticket 4211: priorità 62`, and the ticket becomes urgent.
- It has, on purpose, an abstract class with two concrete rules, a template, a macro that contains a call to a
  C function, and SQL written in strings.

## What it does

`main` creates a `Classificatore`, adds two rules to it (`RegolaAttesa` and `RegolaVip`, which derive from
`RegolaPriorita`) and computes the priority of a ticket: the sum of the points of the rules, kept between 0 and 100 by the template
`Limita`. Above `Classificatore::SogliaUrgente` the ticket is urgent, and `ArchivioTicket::SegnaUrgente` prepares
the update of the table `TICKET`. The macro `REGISTRA` writes a line in the log by calling `registro_scrivi`,
written in C.

```plantuml
@startuml
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "main" as M
rectangle "Classificatore.Calcola" as C
rectangle "RegolaPriorita.Punteggio\n(virtual)" as R
rectangle "RegolaAttesa · RegolaVip" as RC
rectangle "ArchivioTicket.SegnaUrgente" as A
database "TICKET" as T
rectangle "registro_scrivi (C)" as L

M --> C
C --> R
R <|-- RC
M --> A
A --> T : UPDATE
M --> L : macro REGISTRA
@enduml
```

## To compile it

With gcc or clang, from the `example-cpp` folder:

```bash
gcc -std=c17 -Iinclude -DHELPDESK_REGISTRO -c src/registro.c -o registro.o
g++ -std=c++17 -Iinclude -DHELPDESK_REGISTRO src/*.cpp registro.o -o priorita
./priorita
```

With Visual Studio, open `Alpina.Priorita.vcxproj`.

## The compile options

MdExplorer does not guess how the program is compiled: it reads it from the project. First it looks for a `compile_commands.json`
(the one CMake, Meson or Ninja write, in the folder or in a `build*/` folder), then for a Visual C++ `.vcxproj`. Here there is the
second one: the header folders (`include`), the macros (`HELPDESK_REGISTRO`) and the standard (C++17). Without either
of them the code is analysed all the same, with the default options, and a warning says which files.

[Trial 10](../trials/10-c-and-cpp.md) · [The code graph](../README.md)
