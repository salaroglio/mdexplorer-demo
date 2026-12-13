---
type: Document
title: Il motore delle priorità, in C e C++
---

# Il motore delle priorità, in C e C++

## TL;DR

Questa cartella è un terzo **programma inventato**, in **C++ con una parte in C**: il motore che dà una priorità ai ticket
dell'help desk di Alpina Servizi. Serve alla [prova 10](../prove/10-c-e-cpp.md): MdExplorer lo legge con un compilatore
vero, Clang, che capisce tipi, metodi virtuali, template e le chiamate dentro le macro.

- Sei intestazioni in `include/`, cinque sorgenti in `src/` (quattro `.cpp` e un `.c`) e il progetto di Visual C++
  `Alpina.Priorita.vcxproj`, da cui MdExplorer prende le opzioni di compilazione.
- Si compila e gira: `Ticket 4211: priorità 62`, e il ticket diventa urgente.
- Ci sono apposta una classe astratta con due regole concrete, un template, una macro che contiene una chiamata a una
  funzione C e l'SQL scritto nelle stringhe.

## Cosa fa

`main` crea un `Classificatore`, gli aggiunge due regole (`RegolaAttesa` e `RegolaVip`, che derivano da
`RegolaPriorita`) e calcola la priorità di un ticket: la somma dei punti delle regole, tenuta fra 0 e 100 dal template
`Limita`. Sopra `Classificatore::SogliaUrgente` il ticket è urgente, e `ArchivioTicket::SegnaUrgente` prepara
l'aggiornamento della tabella `TICKET`. La macro `REGISTRA` scrive una riga nel registro chiamando `registro_scrivi`,
scritta in C.

```plantuml
@startuml
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "main" as M
rectangle "Classificatore.Calcola" as C
rectangle "RegolaPriorita.Punteggio\n(virtuale)" as R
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

## Per compilarlo

Con gcc o clang, dalla cartella `esempio-cpp`:

```bash
gcc -std=c17 -Iinclude -DHELPDESK_REGISTRO -c src/registro.c -o registro.o
g++ -std=c++17 -Iinclude -DHELPDESK_REGISTRO src/*.cpp registro.o -o priorita
./priorita
```

Con Visual Studio si apre `Alpina.Priorita.vcxproj`.

## Le opzioni di compilazione

MdExplorer non indovina come si compila il programma: lo legge dal progetto. Prima cerca un `compile_commands.json`
(quello che CMake, Meson o Ninja scrivono, nella cartella o in una `build*/`), poi un `.vcxproj` di Visual C++. Qui c'è il
secondo: le cartelle delle intestazioni (`include`), le macro (`HELPDESK_REGISTRO`) e lo standard (C++17). Senza nessuno
dei due il codice si analizza lo stesso, con le opzioni predefinite, e un avviso dice quali file.

[La prova 10](../prove/10-c-e-cpp.md) · [Il grafo del codice](../README.md)
