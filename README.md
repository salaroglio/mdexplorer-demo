---
type: Document
title: MdExplorer, il progetto demo
description: Progetto demo di MdExplorer. Una presentazione, dieci prove da fare con le proprie mani, un caso di studio su cui far lavorare l'agente AI, la città degli agenti e il grafo del codice.
mde:
  author: Mark
---

# MdExplorer, il progetto demo

> **TL;DR** — Questo progetto mostra cosa fa MdExplorer usando MdExplorer. C'è una presentazione da
> guardare, un percorso di dieci prove da fare, e un caso di studio su cui far lavorare MarkAgent, l'agente AI.
> Tutto ciò che vedi è un file markdown dentro un repository git.

MdExplorer è il posto dove persone e agenti AI lavorano sugli stessi documenti. Le persone leggono,
correggono e presentano. Gli agenti leggono, scrivono e verificano. Il formato è uno solo, il markdown, e la
cronologia è una sola, git.

## Da dove partire

| Se hai | Apri | Cosa trovi |
|---|---|---|
| dieci minuti | [La presentazione](presentazione/mdexplorer.md) | l'idea, in venti slide |
| mezz'ora | [Il percorso: prova tu](tour/01-documenti-vivi.md) | dieci prove da fare |
| un'ora | [Il caso di studio](caso-studio/README.md) | un progetto su cui far lavorare l'AI |
| mezz'ora in più | [La città degli agenti](citta-degli-agenti/README.md) | gli agenti AI che abitano il progetto, e il workflow che li fa lavorare insieme |
| mezz'ora, per chi sviluppa | [Il grafo del codice](grafo-del-codice/README.md) | il codice letto da MdExplorer e interrogato da Mark |

## Il percorso: prova tu

| # | Pagina | Cosa provi |
|---|---|---|
| 1 | [Documenti vivi](tour/01-documenti-vivi.md) | file inclusi, comandi che si eseguono, testo che si corregge sul posto |
| 2 | [Diagrammi che rispondono](tour/02-diagrammi.md) | un clic accende le relazioni, con un colore per tipo |
| 3 | [MarkAgent](tour/03-markagent.md) | l'agente AI che legge e scrive i documenti del progetto |
| 4 | [Presentazioni](tour/04-presentazioni.md) | slide scritte in markdown, corrette dalla slide stessa |
| 5 | [Word, PDF e sito](tour/05-word-pdf-sito.md) | i formati di consegna, rigenerati quando serve |
| 6 | [Git senza terminale](tour/06-git.md) | cosa è cambiato, chi l'ha cambiato, come si salva |
| 7 | [Regole, skill e MCP](tour/07-regole-skill-mcp.md) | come si insegna all'agente il modo di lavorare di casa |
| 8 | [Test scritti in italiano](tour/08-test-e2e.md) | l'agente controlla un sito e lascia le prove |
| 9 | [Le issue di Redmine](tour/09-redmine.md) | MarkAgent legge e aggiorna le issue, con la tua chiave personale |
| 10 | [Il telecomando Telegram](tour/10-telegram.md) | il tuo bot personale e il canale degli avvisi del progetto |

## La città degli agenti

Gli agenti AI possono anche **abitare** il progetto: ognuno è l'assistente di una persona, prepara il lavoro e te lo
consegna da verificare; gli step li porta un workflow che avvii tu. [Sette prove](citta-degli-agenti/README.md) per vederlo con le
tue mani, su una gara d'appalto: cinque persone, cinque agenti, una sintesi e la tua decisione.

## Il grafo del codice

MdExplorer legge anche il **codice**: segni una cartella come ambiente di sviluppo e il programma diventa un grafo di classi,
metodi e relazioni, con la riga e con quanto è sicura ogni relazione. Lo guardi, lo leggi in un report e lo interroghi con
Mark, che risponde con fatti e cita le righe; Mark scrive anche a che cosa serve ogni file e ogni metodo, e lo corregge
quando glielo chiedi. [Dieci prove](grafo-del-codice/README.md) su piccoli programmi scritti apposta, in C#, in
Visual Basic e in C/C++, sul database in PL/SQL e sulle pagine web in Web Forms: dal pulsante della pagina alle tabelle
vere, Mark che verifica il grafo sul sorgente, e il C++ letto da un compilatore vero.

## Il caso di studio

[Alpina Servizi](caso-studio/README.md) è un'azienda inventata che prova un assistente AI per il suo help
desk. Nella cartella ci sono i requisiti, l'architettura, il piano, un verbale e una presentazione.
Nei documenti sono nascoste **tre incongruenze**: chiedi a MarkAgent di trovarle.

## Un esempio in più: il wiki che si mantiene da solo

La cartella [llm-wiki](llm-wiki/README.md) mostra un altro modo di usare un progetto MdExplorer: un wiki che
un agente AI tiene aggiornato, secondo lo schema proposto da Andrej Karpathy.

## I documenti parlano OKF

Tutti i documenti di questo progetto sono nell'**Open Knowledge Format** (OKF), il formato aperto proposto da
Google per dare agli agenti AI la conoscenza di un'organizzazione: una cartella di file markdown, ognuno con
i suoi metadati in testa e il suo `type`. Qualunque strumento che legge OKF li capisce senza MdExplorer.

- Apri un documento: la fascia sopra il testo dice il tipo, l'autore e, dove ci sono, lo stato e la scadenza.
- Il pulsante con l'etichetta nella barra degli strumenti cambia tipo, stato, descrizione e tag.
- In «Impostazioni del progetto», scheda «OKF», «Verifica» controlla tutti i documenti in un colpo.

Le chiavi di MdExplorer (l'autore, il tipo di documento, le impostazioni delle slide) stanno sotto `mde:`,
così non si confondono con quelle di OKF. Il [wiki](llm-wiki/README.md) usa anche `index.md` e `log.md`,
i due file che OKF riserva all'indice e al diario di una cartella.

## Come è fatto questo progetto

```plantuml
@startmindmap
!theme plain
<style>
mindmapDiagram {
  node {
    BackgroundColor #F1F3F4
    LineColor #5F6368
    RoundCorner 8
    Padding 6
  }
  :depth(0) {
    BackgroundColor #E8F0FE
    LineColor #1A73E8
    LineThickness 2
    FontStyle bold
  }
  boxless {
    FontColor #5F6368
  }
}
</style>
* Progetto demo
** presentazione
***_ la presentazione di MdExplorer
***_ dietro le quinte
** tour
***_ dieci prove da fare
left side
** caso-studio
***_ requisiti, architettura, piano
***_ verbale e slide del comitato
** grafo-del-codice
***_ dieci prove sul codice
***_ il programma dell'help desk
** llm-wiki
***_ un wiki mantenuto dall'AI
@endmindmap
```

---

*Questo repository fa parte di [MdExplorer](https://github.com/salaroglio/MdExplorer), software libero con
licenza MIT. In MdExplorer si apre con la guida di Mark, voce «Crea progetto demo». La versione inglese di questo
demo è nel ramo `en` dello stesso repository: Mark scarica quella della lingua impostata in MdExplorer.*
