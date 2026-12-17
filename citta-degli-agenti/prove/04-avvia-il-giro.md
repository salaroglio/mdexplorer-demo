---
type: Document
title: Avvia il giro e leggi le schede
---

# Prova 4: avvia il giro sul bando e leggi le schede

## TL;DR

Approvata la ricerca, premi «Avvia il giro su NC-2027-014» sotto il messaggio dell'account manager. Il pulsante porta nel
giro due valori (il codice del bando e la ricerca) e il [workflow della gara](../gara/gara.workflow.md) fa partire per primo
uno **step programma**: MdExplorer esegue lui il programma che scarica il documento di gara. Poi mette le tre schede **da
avviare** nella posta di chi ne risponde. Ogni responsabile la avvia quando vuole; il tecnico può dire su che cosa la
scheda deve insistere.

- Un lavoro esatto lo fa un programma, non un agente: copiare un documento ufficiale non si chiede a un modello.

- Ogni scheda è un agente con un lavoro solo: il suo incarico è il suo prompt, riempito con i valori del giro.
- Il valore che il workflow chiede a chi avvia lo step è un **entry point**: qui `attenzione`, facoltativo, per il tecnico.
- Chi risponde di un agente può scegliere che i suoi step, d'ora in poi, partano da soli.

## Premi «Avvia il giro»

1. Nella posta clicca il messaggio di `account-manager` della prova 3.
2. Sotto il testo c'è **Che cosa puoi rispondere a account-manager**, con il pulsante **Avvia il giro su NC-2027-014** e la
   sua descrizione: il codice del bando e la ricerca su cui lavoreranno i responsabili. Li ha messi l'agente nel pulsante.
3. Premilo.

Se il pulsante è chiuso e c'è scritto «Prima decidi sull'artefatto», non hai ancora approvato la ricerca: è lo step finale
della prova 3. Se un agente avesse più responsabili (un team), sotto il pulsante comparirebbe «Chi lo fa?» con l'elenco
delle persone: si sceglie lì.

## Scarica il documento di gara, con un programma

In **Da fare** compare una riga **Da avviare**: «Scarica il documento di gara». Non è un agente: è il programma
`citta-degli-agenti/gara/strumenti/scarica-documento-di-gara.mjs`, con l'argomento `NC-2027-014`, di cui risponde
l'account manager.

1. Clicca la riga e premi **Avvia**.
2. MdExplorer lancia il programma in una copia del ramo del giro, **isolato**: può scrivere solo nella sua copia, senza
   rete. In pochi secondi lo step è **fatto**.
3. Il file che il programma dichiara, `documenti-di-gara/NC-2027-014-capitolato.md`, entra nel ramo del giro, identico
   al documento del portale. Non c'è niente da approvare: un programma che finisce bene ha fatto esattamente il suo lavoro.

Se il bando non avesse un documento allegato, il programma si fermerebbe con un errore e lo step risulterebbe **non
riuscito**, con il motivo: il giro aspetterebbe che il documento arrivi.

## Le tre schede da avviare

Dopo il download, in **Da fare** compaiono tre righe **Da avviare**, una per scheda: «Scheda tecnica», «Scheda contrattuale», «Scheda di
delivery». Nel giro, i tre step «aspettano che il responsabile li avvii». Nessun agente ha scritto agli altri: lo chiede
«il giro del workflow».

![Le tre schede da avviare, e il giro con la ricerca approvata](../presentazione/assets/schermate/posta-da-avviare-tre.png)

## Avvia la scheda tecnica, con un punto su cui insistere

Clicca la riga di `responsabile-tecnico` e poi **Apri per avviare**. La finestra ha l'incarico (il prompt della scheda
tecnica, con il codice del bando, il documento di gara, la ricerca e il criterio 2 già scritti) e, sotto, un riquadro in
più: **Da indicare per avviare lo step**, con il campo `attenzione` — «Un punto su cui la scheda tecnica deve insistere».

È un **entry point**: un parametro del prompt dell'agente che il workflow non riempie da sé, ma chiede a chi avvia lo step.
Questo è facoltativo; uno obbligatorio terrebbe spento **Avvia** finché non lo scrivi. Scrivi, per esempio:

> la continuità di servizio (RPO e RTO) e la qualificazione ACN

![La finestra di avvio della scheda tecnica, con l'entry point «attenzione» e la spunta dell'avvio automatico](../presentazione/assets/schermate/avvio-passo-entry-point.png)

Clicca **Avvia**. Il valore entra nel prompt al posto di `<attenzione>`: nella scheda che arriverà, quei due punti avranno
il loro spazio.

## Avvia le altre due, una per sempre

1. Riga di `responsabile-legale`, **Apri per avviare**, **Avvia**.
2. Riga di `responsabile-delivery`, **Apri per avviare**. Questa volta spunta **D'ora in poi avvia da soli gli step di
   responsabile-delivery**, poi **Avvia**.

La spunta è una scelta tua, non del workflow: resta sul tuo computer, e dal prossimo giro la scheda di delivery partirà da
sola appena è pronta. Uno step con un entry point obbligatorio ancora da dare, però, aspetta comunque te.

Se una scheda non vuoi farla, **Non lo avvio** ti chiede il perché: lo step si chiude, e chi segue il giro legge il motivo.
In un team c'è anche **Passa a un collega**, per darla a chi risponde dello stesso agente.

## Segui il giro

Clicca il giro nella sezione **Giri**. A destra trovi i **valori del workflow** (il portale dato all'avvio; il codice, il
documento di gara e la ricerca portati dal pulsante), i sei step con il loro stato e i messaggi del giro.

![Il giro: la ricerca approvata e le tre schede al lavoro](../presentazione/assets/schermate/posta-giro-lavorano.png)

| Riga | Che cosa vuol dire | Sfondo |
|---|---|---|
| aspetta che il responsabile lo avvii | lo step è «da avviare» nella posta di chi ne risponde | ambra |
| sta lavorando | l'agente sta scrivendo | azzurro |
| in approvazione | il lavoro c'è: aspetta la decisione del suo responsabile | ambra |
| approvato | il lavoro è nel progetto | verde |
| rifiutato, fermo | il responsabile l'ha rifiutato: non riparte da solo | rosso |
| aspetta gli step prima di lui | la sintesi: diventa «da avviare» quando le tre schede sono approvate | grigio |

Le righe cambiano da sole. È quello che vede **chi ha avviato il giro**: in azienda gli dice a che punto è ciascun
collega, anche se i colleghi lavorano su altri computer.

In **3-5 minuti** ogni responsabile ti scrive un messaggio `[ESITO]` di poche righe, per esempio:

```text
[ESITO] NC-2027-014, criterio 2 soddisfatto a condizioni: 8 coperti / 5 parziali / 4 non coperti / 12 da chiarire,
4 rischi alti. Rischio più grave: RPO 30 minuti contro ≤ 15 richiesti (§6.6); data lakehouse non ancora qualificato ACN (§3.3).
citta-degli-agenti/gara/schede/tecnica.md
```

Sotto ognuno c'è la sua riga «Da approvare: l'artefatto».

## Leggi una scheda prima di approvarla

Prendi quella di `responsabile-delivery`: è quella con il calcolo più facile da controllare.

1. Clicca la riga «Da approvare: l'artefatto» sotto il suo messaggio.
2. Sul file `citta-degli-agenti/gara/schede/delivery.md` clicca **Apri**: lo leggi impaginato, com'è nella copia dell'agente.
3. **Torna** riporta alla richiesta. Non approvare ancora: lo fai nella prova 5.

Cosa guardare, in ordine:

- **«Da verificare da te»**, in fondo: l'agente ti dice dove è meno sicuro.
- **Ogni affermazione cita la sezione del capitolato** (per esempio «§7.4.7»). Aprila nel
  [documento di gara](../gara/documenti-di-gara/README.md) e controlla che dica quello che la scheda dice.
- **Il calcolo delle date**: «9 mesi dalla firma» contro «attivazione entro il 01/01/2028». Rifallo a mano.

## Se una scheda non ti convince

La strada normale è **metterci mano**. Nella richiesta premi **Ci metto mano**: il progetto passa sul ramo dell'agente, sei
nella sua copia di lavoro, e una barra in alto lo dice. Mark ti spiega che cosa puoi fare:

- **correggere tu** la scheda, come un documento qualsiasi;
- **correggere la scheda dell'agente** (il suo `.agent.md`, con Mark se vuoi) e premere **Rilancia l'agente qui**: l'agente rifà
  lo stesso incarico, con la scheda ritoccata e i valori del giro, nella stessa copia;
- **Torna al mio lavoro**: la consegna da approvare resta una, aggiornata.

![Nella copia dell'agente: la barra con «Rilancia l'agente qui» e Mark che spiega che cosa fare](../presentazione/assets/schermate/copia-rilancia.png)

È spiegato in [Lavorare nella copia di un agente](../guida/lavorare-nella-copia-di-un-agente.md).

**Rifiuta** è l'eccezione, per quando conviene rifare da capo. Ti chiede il motivo e poi **ferma**: la riga del giro diventa
rossa, niente riparte da solo, e quando sei pronto **Fai ripartire** manda all'agente lo stesso incarico, più il tuo motivo.

![Un lavoro rifiutato e fermo, con il motivo e il pulsante Fai ripartire](../presentazione/assets/schermate/posta-fermo.png)

## Cosa è successo

- Il pulsante ha portato tre **valori** nel giro; il workflow li ha dati ai parametri delle schede **con lo stesso nome**
  (`codice`, `capitolato`, `ricerca`), senza che nessuno li collegasse a mano. Il criterio è un testo fisso del workflow,
  `attenzione` un entry point: lo vedi in **Impostazioni dei workflow**, nella posta.
- I tre agenti hanno letto **lo stesso capitolato** ma ognuno **il suo capitolo del profilo di Pentagroup**: per questo le
  tre schede dicono cose diverse.
- Hanno lavorato ciascuno nella **sua copia** del progetto, in parallelo: per questo le richieste sono tre e non una.

## E se non succede niente

- **Dopo il pulsante non compare nessun «Da avviare».** Controlla che in «Impostazioni Progetto» la città abbia il
  documento del workflow (`citta-degli-agenti/gara/gara.workflow.md`).
- **Dopo cinque minuti una riga dice ancora «sta lavorando».** Aspetta: il robot nella barra in alto gira finché qualcuno lavora.
- **Il numero degli indicatori è diverso dal mio.** Normale: un modello non dà due volte le stesse parole. Cambiano le
  parole e qualche conteggio; i divari veri (RPO, qualifica ACN, date) no.

[Prova 5: approva, e il giro va avanti](05-approva-e-passa-il-lavoro.md) · [Prova 3](03-avvia-il-workflow.md) · [Indice della sezione](../README.md)
