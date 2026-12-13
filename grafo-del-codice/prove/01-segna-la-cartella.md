---
type: Document
title: "Prova 1: segna la cartella"
---

# Prova 1: segna la cartella

## TL;DR

Una cartella diventa un «ambiente di sviluppo» con una voce del menu. MdExplorer riconosce i linguaggi che ci sono
dentro, tu scegli quali leggere, e «Analizza il codice» lo fa: in pochi secondi il programma d'esempio è un grafo.

- Un gesto: tasto destro sulla cartella `esempio`, «Segna come ambiente di sviluppo».
- La finestra «Ambiente di sviluppo» dice cosa ha trovato (C#, 15 file) e cosa farà.
- «Analizza il codice» scrive i file del grafo in `.mde-code/` e li carica nel database del grafo. Senza AI: la descrizione è lo step 2, nella prova 4.

## Cosa fare

1. Nell'albero dei documenti apri `grafo-del-codice` e fai **clic con il tasto destro** su `esempio`.
2. Nel menu scegli **«Segna come ambiente di sviluppo»**. La cartella cambia icona, e si apre la finestra
   **«Ambiente di sviluppo»**.

   ![La finestra Ambiente di sviluppo: C#, 15 file, pronto](assets/schermate/ambiente-di-sviluppo.png)

3. Leggi la finestra. Sotto «Linguaggi rilevati» c'è **C# · 15 file · pronto**: *pronto* vuol dire che l'estrattore c'è
   già (per il C# è Roslyn, dentro MdExplorer; per il PowerShell è il parser ufficiale del linguaggio). Per un progetto
   TypeScript, Python o Java vedresti invece un pulsante «Scarica la grammatica»: una volta sola, da 0,5 a 1,5 MB.
   La riga «Le modifiche si leggono da Git» dice come MdExplorer capirà, la prossima volta, cosa rianalizzare.
4. Sotto **«Descrizione del codice con l'LLM»** scegli **«Solo su richiesta»**. L'altra voce, «Descrivi tutto, in
   background», fa partire Mark da solo dopo ogni lettura del codice: comodo nel lavoro di tutti i giorni, ma qui vuoi
   vedere uno step alla volta. La scelta si cambia quando vuoi, nella stessa finestra.
5. Guarda i due step in fondo. **«1 · Analisi del codice»**, «Analizza il codice»: legge il codice con il parser, classi,
   funzioni e chi chiama chi, senza AI. **«2 · Descrizione»**, «Descrivi con Mark»: per ora è spento, con la scritta
   «Prima va eseguita l'analisi del codice (step 1).»
6. Premi **«Analizza il codice»**.

## Cosa succede

In un paio di secondi la finestra mostra **«Analisi del codice completata»**:

![Analisi del codice completata: 15 file nell'ambito, 15 rianalizzati, 15 file del grafo caricati, 0 falliti](assets/schermate/analisi-completata.png)

- **15 file nell'ambito (modo git)**: i file C# della cartella, letti dall'elenco di Git.
- **15 candidati, 15 rianalizzati**: la prima volta si legge tutto. Se la rifai senza toccare il codice, vedrai «0 rianalizzati».
- **15 file del grafo caricati nel database, 0 falliti**: quanti file del grafo sono finiti nel database del grafo.

Ora «Descrivi con Mark» è acceso. In fondo ci sono **«Apri il grafo»** ([prova 2](02-guarda-il-grafo.md)) e **«Apri il
report»**.

Sotto «Descrivi con Mark» c'è il preventivo dello step 2, che fai nella [prova 4](04-analizza-il-codice.md): una tabella che
dice «non ancora calcolato». I numeri si calcolano a comando, perché il calcolo rilegge tutti i file del grafo della
cartella. Premi **«Ricalcola»**: in pochi secondi la tabella dice **56 simboli da descrivere in 15 file** e **34
richieste all'LLM** su 5 livelli, e la riga «Descrizioni e triple calcolate il …» dice quando. Se la tabella non c'è,
chiudi la finestra e riaprila (tasto destro su `esempio` → **«Ambiente di sviluppo…»**): con le versioni di MdExplorer
precedenti alla 2026.12.04.2 compare solo così.

![La tabella dopo «Ricalcola»: 56 simboli da descrivere in 15 file, 34 richieste all'LLM su 5 livelli](assets/schermate/tabella-descrizione.png)

Per adesso premi **«Apri il grafo»**.

Da questo momento Mark ha gli strumenti del grafo: MdExplorer li accende da solo dopo «Analizza il codice». Con Claude
Code valgono anche nella conversazione già aperta; con GitHub Copilot e opencode, da una conversazione nuova.

## Cosa è cambiato nel progetto

Apri la scheda **«Differenze»** in fondo al pannello di sinistra: ci sono file nuovi.

| File | Che cos'è |
|---|---|
| `.development.yml` | la cartella `esempio` con il tag `program` e `codeGraph.languages: [csharp]` |
| `.mde-code/grafo-del-codice/esempio/**/*.ast.ttl` | un file del grafo per sorgente: i simboli e le relazioni che l'estrattore ha letto |

Apri un file del grafo, per esempio `.mde-code/grafo-del-codice/esempio/Assistente/ServizioAssistente.cs.ast.ttl`: è un file
di testo in **Turtle**, il formato standard dei grafi RDF, una riga per fatto. Ci trovi il file, la classe, i suoi metodi
con i parametri, e le relazioni, ciascuna con il tipo, la fiducia e la riga:

```turtle
<urn:mde:edge:86360773…:contains:a6549e2e…:14> a code:Edge ;
    code:relation "contains" ; code:confidence "extracted" ; code:line 14 .
```

È questo che va su Git, nella [prova 5](05-il-grafo-va-su-git.md). Essendo Turtle lo legge anche chi non usa MdExplorer:
qualsiasi strumento di Apache Jena, o un altro database RDF.

## Se qualcosa non va

- **La cartella `esempio` non si vede**: l'albero mostra le cartelle che contengono un documento markdown; `esempio` ha un
  README apposta. In un progetto tuo, metti un README nella cartella del programma.
- **Dopo un aggiornamento dell'albero la cartella ha perso l'icona** e il menu non mostra più «Grafo del codice»:
  riapri il progetto dalla pagina dei progetti. Il tag è salvato; è l'albero che non lo ha riletto.
- **«N file analizzati con una versione precedente dell'estrattore»**, in arancione in cima alla finestra: dopo un
  aggiornamento, MdExplorer legge il codice meglio di prima, ma non rifà i file del grafo da solo. Premi **«Analizza il
  codice»**: rianalizza quei file. Se premi «Descrivi con Mark» senza farlo, la finestra te lo chiede prima di partire: Mark descriverebbe
  il grafo vecchio.
- **«Nessun file di un linguaggio conosciuto»**: la cartella non contiene sorgenti dei linguaggi che MdExplorer sa leggere
  (C#, PowerShell, TypeScript, JavaScript, Python, Java).

[Prova 2: guarda il grafo →](02-guarda-il-grafo.md) · [Torna alla sezione](../README.md)
