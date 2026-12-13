---
type: Document
title: "Prova 10: C e C++, letti da un compilatore vero"
---

# Prova 10: C e C++, letti da un compilatore vero

## TL;DR

MdExplorer legge anche il **C** e il **C++** con **Clang**, un compilatore vero: capisce i tipi, le classi astratte, i
template, il codice C chiamato dal C++ e le chiamate scritte dentro le macro. Il compilatore non è nel pacchetto: si
scarica la prima volta, dalla finestra «Ambiente di sviluppo».

- Segni la cartella `esempio-cpp` come nella prova 1, scarichi il compilatore (85 MB) e premi «Analizza il codice».
- Le opzioni di compilazione (cartelle delle intestazioni, macro, standard) MdExplorer le prende dal progetto: qui dal
  file di Visual C++ `Alpina.Priorita.vcxproj`.
- Una chiamata a un metodo virtuale è **certa** verso la classe base e **dedotta** verso le due regole concrete: quale
  parte davvero si decide quando il programma gira.

## Cosa fare

1. Nell'albero apri `grafo-del-codice`, tasto destro su **`esempio-cpp`**, **«Segna come ambiente di sviluppo»**.
2. La finestra «Ambiente di sviluppo» trova **C / C++ · 11 file** e, accanto, **«Scarica il compilatore (85 MB)»**.
   Premilo: in una ventina di secondi il linguaggio diventa **pronto**. Si scarica una volta sola, per tutti i progetti.

   ![La finestra Ambiente di sviluppo: C / C++, 11 file, e il pulsante per scaricare il compilatore](assets/schermate/ambiente-di-sviluppo-cpp-scarica.png)

3. Spunta **C / C++**, sotto «Descrizione del codice con l'LLM» scegli **«Solo su richiesta»** e premi **«Salva»**.

   ![C / C++ pronto e spuntato, Solo su richiesta](assets/schermate/ambiente-di-sviluppo-cpp.png)

4. Premi **«Analizza il codice»**. In un paio di secondi la finestra dice **«Analisi del codice completata»**: 11 file
   nell'ambito, 11 file del grafo caricati nel database, 0 falliti. Se hai fatto la [prova 8](08-il-codice-e-il-database.md)
   c'è anche **«2 relazioni dall'SQL del codice ricollegate agli oggetti del database analizzati»**: la tabella `TICKET`
   che il C++ legge e scrive è quella vera, di `tabelle.sql`.

   ![Analisi del codice completata: 11 file, 11 file del grafo caricati, 0 falliti, 2 relazioni dall'SQL ricollegate](assets/schermate/analisi-completata-cpp.png)

5. Premi **«Apri il grafo»**, poi **«Mostra i file»**: due parti, `include` e `src`, e i loro 11 file con le relazioni.

   ![Il grafo del programma C/C++: le intestazioni in alto, i sorgenti in basso](assets/schermate/grafo-cpp.png)

## Che cosa c'è nel grafo

Il programma è il [motore delle priorità](../esempio-cpp/README.md) dell'help desk: `main` crea due regole, le dà a un
`Classificatore` e calcola la priorità di un ticket. Le relazioni che contano:

| Riga | Da | Relazione | A | Fiducia |
|---|---|---|---|---|
| `RegolaPriorita.h:17`, `:24` | `RegolaAttesa`, `RegolaVip` | eredita da | `RegolaPriorita` | certa |
| `main.cpp:13`, `:14` | `main` | chiama | `Classificatore::Aggiungi` | certa |
| `Classificatore.cpp:18` | `Calcola` | chiama | `RegolaPriorita::Punteggio`, il metodo virtuale | certa |
| `Classificatore.cpp:18` | `Calcola` | chiama | `RegolaAttesa::Punteggio`, `RegolaVip::Punteggio` | dedotta |
| `Classificatore.cpp:20` | `Calcola` | chiama | il template `Limita` | certa |
| `main.cpp:28` | `main` | chiama | `registro_scrivi`, scritta in C, dentro la macro `REGISTRA` | certa |
| `ArchivioTicket.cpp:7` | `SegnaUrgente` | scrive | la tabella `TICKET` | dedotta |
| `ArchivioTicket.cpp:12` | `ContaAperti` | legge | la tabella `TICKET` | dedotta |

Tre cose che un parser senza compilatore non saprebbe fare:

- **La macro.** `REGISTRA` diventa una chiamata a `registro_scrivi` solo perché il progetto definisce
  `HELPDESK_REGISTRO`. Clang espande la macro con le opzioni del progetto, e la chiamata finisce nel grafo alla riga dove
  la macro è usata.
- **Il C dal C++.** `registro_scrivi` è in un file `.c`, dichiarata con `extern "C"`: è lo stesso simbolo, chiamato da
  due sorgenti C++.
- **La chiamata virtuale.** Il codice chiama `Punteggio` sulla classe base; le due regole concrete sono **dedotte**,
  perché quale delle due parte lo decide l'oggetto, quando il programma gira.

L'SQL scritto nelle stringhe si legge come nel Visual Basic della [prova 6](06-visual-basic-e-sql.md): la relazione è
dedotta dal testo della query, e va alla tabella `TICKET` del database se la [prova 8](08-il-codice-e-il-database.md) l'ha
messa nel grafo; altrimenti a un simbolo esterno con il suo nome.

## Chiedi a Mark

Nel grafo premi **«Chiedi a MarkAgent»** e scrivi:

> Chi chiama Punteggio in Calcola, e quale regola gira davvero? Di' se la relazione è certa o dedotta.

Mark risponde dal grafo, con file e riga: la chiamata verso `RegolaPriorita::Punteggio` è certa, quelle verso
`RegolaAttesa` e `RegolaVip` dedotte. Poi dice che, secondo lui, girano tutte e due, perché `main` le crea e le aggiunge, e
lo separa dai fatti: «mia deduzione». Nei limiti ricorda che il grafo non dice quali oggetti arrivano ad `Aggiungi`.

![Mark: la chiamata alla classe base è certa, quelle alle due regole sono dedotte](assets/schermate/mark-cpp.png)

**Controlla tu.** Apri `src/main.cpp` alle righe 9-14: le due regole sono create e aggiunte. Poi `src/RegoleBase.cpp`:
`RegolaAttesa` dà un punto ogni quindici minuti di attesa, fino a 40; `RegolaVip` 30. Con 480 minuti fa 32 + 30 = 62,
sopra la soglia di 60: il ticket è urgente. È quello che stampa il programma.

## Le opzioni di compilazione

Per leggere il C++ come lo legge il compilatore servono le stesse opzioni con cui si compila. MdExplorer le cerca, in
quest'ordine:

| Fonte | Dove | Che cosa ci prende |
|---|---|---|
| `compile_commands.json` | nella cartella o in una `build*/` | le opzioni di ogni file: è quello che scrivono CMake, Meson e Ninja |
| un progetto di Visual C++ (`.vcxproj`) | nella cartella | cartelle delle intestazioni, macro, standard, e a quale progetto appartiene ogni file |
| nessuna delle due | — | le opzioni predefinite (C++17, C17, le cartelle dell'ambito); un avviso dice per quali file |

Gli avvisi dell'analisi li trovi nel **report** («Apri il report», sezione «Avvisi dell'ultima estrazione»). Su Linux e
macOS, con questo programma, ce n'è uno: il progetto è di Visual C++, e le intestazioni di Windows e di Visual C++ lì non
ci sono. Il programma d'esempio non ne usa, e non usa nemmeno la libreria standard, apposta: così il grafo è completo
su qualunque computer.

## Su un programma vero

- **Le intestazioni di sistema** (`<string>`, `<vector>`, quelle di Windows) le dà il compilatore installato sul
  computer: gcc o clang su Linux e macOS, Visual Studio o i Build Tools su Windows. Se mancano, ciò che dichiarano resta
  non risolto, le chiamate che ci passano si perdono, e un avviso lo dice con il numero degli errori di compilazione.
- **Un progetto di Visual C++ si analizza bene su Windows**, con Visual Studio installato. Su Linux, meglio un
  `compile_commands.json`.
- **Le macro non sono simboli**: le chiamate dentro una macro sì, la macro no.
- **Una chiamata attraverso un puntatore a funzione** non ha una destinazione nel grafo.

[Prova 9](09-le-pagine-web.md) · [Torna alla sezione](../README.md)
