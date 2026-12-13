---
type: Document
title: "Prova 7: Mark controlla il grafo"
---

# Prova 7: Mark controlla il grafo

## TL;DR

Il grafo è una **affermazione** sul codice, il sorgente è la **verità**. A una domanda precisa Mark può confrontarli: prima
legge com'è fatto il grafo (`code_ontology`), poi prende le relazioni, apre il sorgente punto per punto e dà un verdetto,
con i numeri. Se una relazione è sbagliata dice chi l'ha prodotta e che cosa si può correggere.

- Tre domande da copiare sul programma della [prova 6](06-visual-basic-e-sql.md): la struttura del grafo, una relazione da verificare, un buco da trovare; nella schermata della prima Mark corregge da solo due sue risposte.
- Mark segue la skill `mde-code-check`, che MdExplorer installa nel progetto insieme a quella del grafo.
- Niente si cambia da solo: una correzione è una proposta che approvi tu, o una **rilevazione** che va a chi mantiene MdExplorer.

## Prima di cominciare

Fai prima la prova 6: questa usa il grafo di `esempio-vb`, e le schermate sono la continuazione della stessa
conversazione. Serve il motore AI del progetto.

## Domanda 1: com'è fatto il grafo

> Prima di rispondere sul codice di esempio-vb: com'è organizzato il grafo, e che cosa ha prodotto il parser del Visual Basic in questo progetto?

Mark chiama `code_ontology`. Lo strumento restituisce due cose.

- Il **TBox** del grafo, in Turtle: le classi di nodi (file, simbolo, parametro, relazione, punto di chiamata, annotazione,
  descrizione), ogni proprietà con il suo significato e il suo tipo, le relazioni fra simboli e i valori ammessi per il
  tipo di simbolo e per la fiducia. È lo stesso per tutti i linguaggi.
- Per ogni linguaggio del progetto, **che cosa ha prodotto il suo parser**: quale estrattore e quale versione, quanti
  file, quali tipi di simbolo e quali relazioni, con i numeri. Per il Visual Basic ci sono `reads` e `writes`; per un
  linguaggio che non legge l'SQL non ci sono, e allora «chi scrive su questa tabella?» non ha risposta nel grafo.

È lo step che la skill chiede a Mark per primo: sapere che cosa c'è prima di cercarlo, e dire subito quando una domanda
chiede una relazione che quel linguaggio non produce.

![Mark spiega com'è fatto il grafo, elenca che cosa ha prodotto il parser del Visual Basic e corregge due sue risposte di prima](assets/schermate/mark-ontologia.png)

Nella schermata, fatta dopo le domande della prova 6, succede qualcosa che vale la prova: leggendo la struttura del grafo
Mark **corregge da solo due sue risposte di prima**. Aveva detto che il grafo non aveva la scrittura di `Archivia`: c'è,
verso il simbolo esterno `?`. E aveva detto che il grafo non mostrava la lettura di `OPERATORE` fatta da `OperatoriAttivi`: i conti
dicono che c'è, ma parte dalla costante e non dal metodo. Il secondo punto lo dichiara come probabile, non verificato.

## Domanda 2: una relazione da verificare

> È vero che Archivia scrive solo su STORICO_RAPPORTI? Verifica sul sorgente.

Qui la skill `mde-code-check` dà a Mark un metodo:

1. **L'affermazione**, in una riga, e le relazioni dal grafo con la loro fiducia: `Archivia` → `writes` → `?`, ambigua.
2. **Il campione**: per una sola relazione, quella relazione; per una regola o un tipo di relazione, almeno dieci
   punti sparsi su file diversi, metà presi dal grafo e metà cercati nel sorgente.
3. **Il sorgente**, punto per punto, con un verdetto: giusto, sbagliato, o non decidibile dal codice.
4. **Chi ha prodotto la relazione**, che decide che cosa si può fare.
5. **La risposta**, prima dal sorgente e poi con i numeri: «controllati 1, giusti 1».

La risposta onesta qui è *non decidibile dalla sola `Archivia`*: la tabella la sceglie il chiamante. Oggi l'unico
chiamante, `Avvio.Prepara`, passa `"STORICO_RAPPORTI"`; un chiamante nuovo potrebbe passarne un'altra. Il simbolo esterno `?`
del grafo è giusto: dice proprio questo.

![Mark: sì, ma solo per come viene chiamata oggi; il metodo è Public e cancella da qualunque tabella gli si step](assets/schermate/mark-verifica.png)

Mark risponde così: «sì, ma solo per come viene chiamata oggi, non per come è scritta». Cerca tutte le chiamate, ne trova
una, la confronta con il grafo, e precisa il «solo»: su `STORICO_RAPPORTI` scrive anche `Prepara`.

## Domanda 3: un buco del grafo

> Nel programma esempio-vb c'è SQL che il grafo non ha collegato? Controlla tutte le stringhe.

Questa domanda non ha una schermata. Mark cerca le stringhe nel sorgente e le confronta con le relazioni del grafo. Una
risposta completa nota due casi. `Conta`, con
`"SELECT COUNT(*) FROM (" & sql & ")"`: nessuna tabella, ed è giusto, la tabella sta nella query che arriva da fuori. E
`OperatoriAttivi`, che legge `OPERATORE` attraverso la costante: nel grafo la relazione parte dalla costante, non dal metodo,
perché non registra chi legge un campo. È un limite noto, scritto nella [guida](../guida/come-funziona.md#cosa-il-grafo-non-sa-oggi).

## Che cosa si può correggere, e chi lo fa

| La relazione sbagliata viene da | Che cosa fa Mark |
|---|---|
| una **regola** che ha proposto lui e che tu hai approvato | la corregge e te la ripropone con lo stesso nome; se nessuna regola può essere giusta, e tu sei d'accordo, la ritira (`code_rule_remove`) con tutte le sue relazioni |
| un **pacchetto di linguaggio** (`.mde-languages/`) | corregge le regole del pacchetto e te lo ripropone |
| il **parser** di MdExplorer (C#, Visual Basic, Java…) | non può cambiarlo: scrive una **rilevazione** in `.mde-code/_findings/`, con le forme e i numeri, senza nomi del tuo codice |
| una **descrizione** sbagliata | la corregge con `code_set_description`, come nella [prova 4](04-analizza-il-codice.md) |

La rilevazione arriva a chi mantiene MdExplorer con **«Invia diagnostica»**, dalla lista dei progetti: spunta «Allega le
rilevazioni di MarkAgent», guarda l'anteprima e invia.

## Per approfondire

[Come Mark verifica il grafo](../guida/come-mark-verifica-il-grafo.md): il TBox, le regole, i pacchetti di linguaggio con
il loro TBox, le rilevazioni.

[Torna alla sezione](../README.md)
