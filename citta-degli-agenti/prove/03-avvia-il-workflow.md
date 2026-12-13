---
type: Document
title: Avvia il workflow
---

# Prova 3: avvia il workflow, e l'account manager cerca il bando

## TL;DR

Un giro della gara non comincia lanciando un agente: comincia **avviando il workflow**. Gli dai il suo valore iniziale (la
pagina del portale del committente) e MdExplorer apre il giro. Il primo step, la ricerca dell'account manager, arriva nella
tua posta **da avviare**: lo avvii tu, l'agente legge le procedure e propone il giro sul bando compatibile.

- Il workflow si avvia dall'icona accanto al suo documento nell'albero, o da **Avvia un workflow** nella posta degli agenti;
  il giro lavora in un **ramo suo** e tu nella sua **copia**, così `main` resta com'è.
- L'incarico dell'agente è **il suo prompt con i parametri riempiti** dal workflow: lo leggi prima di avviarlo.
- L'agente consegna **due cose**: la ricerca, da approvare, e un messaggio con un pulsante, «Avvia il giro su …».

## Avvia il workflow

1. Nel pannello di sinistra apri `citta-degli-agenti` e poi `gara`. Accanto a **`gara.workflow.md`** c'è un'icona rotonda
   con il triangolo: «Avvia il workflow». Se il pannello è stretto l'icona può essere tagliata: allargalo un po'.

   ![La cartella della gara: accanto al documento del workflow, l'icona per avviarlo](../presentazione/assets/schermate/albero-gara.png)

2. Cliccala. Si apre **Avvia un workflow — Gara: dal bando alla decisione**: che cosa fa il workflow, quali step partono per
   primi, e i **valori iniziali**. Qui ce n'è uno, `portale`: la pagina del portale con le procedure pubblicate. È già
   compilato con il valore che il workflow propone (`citta-degli-agenti/gara/portale-nordica/bandi.md`); con **Scegli il
   documento** ne indicheresti un altro.

   Sotto, la sezione **Ramo**, con tre caselle già spuntate:

   - **Crea un ramo per il workflow**: il giro lavora in un ramo suo, `workflow/…`, che nasce dal **ramo di partenza**
     (`main`, quello su cui sei; con **Cambia** ne sceglieresti un altro). Il tuo `main` non cambia finché, alla fine, non
     lo decidi tu (prova 7).
   - **Entra nel giro**: dopo l'avvio la finestra di MdExplorer lavora nella **copia del giro**, una cartella a parte
     (`.worktrees/giro-…`) sul ramo del giro.
   - **Sposta le modifiche non salvate (3) nel ramo del workflow**: sono i file che hai cambiato nelle prove 1 e 2
     (`responsabilita.md` e due file che MdExplorer scrive da sé). Entrano nel ramo del giro con un commit a tuo nome, così
     gli agenti le vedono, ed escono dalla tua cartella.

   ![La finestra di avvio del workflow: il valore iniziale già proposto, e il ramo del giro](../presentazione/assets/schermate/avvia-workflow.png)

3. Clicca **Avvia**.

Il giro è aperto. Un avviso dice in quale ramo lavora e che ora sei nella sua copia; sotto la barra degli strumenti resta una
striscia: **Stai lavorando nella copia del giro «Gara: dal bando alla decisione»**, con il pulsante **Torna al progetto**.
Quello che scrivi qui entra nel giro; quello che scrivi fuori, il giro non lo vede.

![La striscia della copia del giro, sotto la barra degli strumenti](../presentazione/assets/schermate/striscia-del-giro.png)

Puoi avviarlo anche dalla posta degli agenti (il fumetto nella barra degli strumenti), con il pulsante **Avvia un workflow**
in alto: apre la stessa finestra.

## Avvia il primo step

Apri la posta. In **Da fare** c'è una riga di `account-manager`, **Da avviare**: «Cerca i bandi: lo chiede il giro del
workflow». Sotto, nella sezione **Giri**, il giro appena aperto con i suoi sei step: il primo «aspetta che il responsabile
lo avvii», gli altri «aspettano gli step prima di lui».

![La ricerca da avviare: l'incarico composto dal prompt dell'agente, e il giro con i suoi sei step](../presentazione/assets/schermate/posta-da-avviare.png)

Clicca la riga e leggi l'**incarico**. Non l'ha scritto nessuno a mano: è il prompt della scheda dell'agente (in fondo a
`.github/agents/account-manager.agent.md`, sezione «Prompt template») con il parametro `<portale>` sostituito dal valore che
hai dato all'avvio, più che cosa deve consegnare.

1. Clicca **Apri per avviare**. La finestra **Avvia l'incarico — account-manager** mostra di nuovo l'incarico, una casella per
   le tue indicazioni (facoltative), il motore e il modello.

   ![La finestra di avvio del passo: l'incarico, le indicazioni, il motore](../presentazione/assets/schermate/avvio-passo.png)

2. Clicca **Avvia**.

L'agente parte dal ramo del giro, dove ci sono già le modifiche delle prove 1 e 2: le ha portate lì la casella «Sposta le
modifiche non salvate». Se all'avvio l'avevi tolta, compare la finestra **Prima di avviare account-manager: c'è lavoro non
salvato**: scrivi un messaggio, per esempio «città accesa», e clicca **Fai il commit, pubblica e avvia**. Va tutto nel tuo
repository locale, non su quello pubblico del demo.

Nel giro la riga «Cerca i bandi» diventa **sta lavorando**.

![Il giro aperto: i valori del workflow e i sei step, il primo al lavoro](../presentazione/assets/schermate/giro-avviato.png)

## Leggi il messaggio

In circa un minuto, in **Da fare** arriva un messaggio di `account-manager`. Le parole cambiano, perché dietro c'è un
modello, ma il contenuto è questo:

```text
[ESITO] Tre procedure nuove sul portale:
- NC-2027-014: compatibile; piattaforma (criterio 1), 53 giorni alla scadenza (criterio 5). Documento scaricato.
- NC-2027-012: non compatibile; rivendita di licenze (criterio 1) e solo 16 giorni (criterio 5).
- NC-2027-011: non compatibile; manutenzione immobili, quindi lavori edili (criterio 1).
citta-degli-agenti/gara/ricerche/ricerca-2027-03-08.md
```

Sotto il messaggio c'è un **pulsante**: «Avvia il giro su NC-2027-014», con scritto che cosa succede premendolo. Le risposte
possibili le dichiara la scheda dell'agente: tu non devi indovinare che cosa scrivere. Sotto il pulsante c'è anche una
casella, per scrivere all'agente con parole tue. Per ora sono **chiusi** tutti e due: prima devi decidere sulla ricerca.

![Il pulsante «Avvia il giro» chiuso finché la ricerca non è approvata](../presentazione/assets/schermate/posta-risposta-chiusa.png)

## Leggi la ricerca e approvala

Sotto il messaggio, la riga rientrata **Da approvare: l'artefatto** è la richiesta di approvazione. Cliccala: ci sono **due
file**, tutti e due «nella copia dell'agente»:

- `citta-degli-agenti/gara/ricerche/ricerca-2027-03-08.md`, la ricerca, scritta dall'agente;
- `citta-degli-agenti/gara/documenti-di-gara/NC-2027-014-capitolato.md`, il capitolato del bando compatibile. Non l'ha
  scritto l'agente: l'ha copiato byte per byte il programma `citta-degli-agenti/gara/strumenti/scarica-documento-di-gara.mjs`,
  che l'agente ha lanciato. Un documento ufficiale non si ricopia a mano.

![La richiesta di approvazione della ricerca e del capitolato](../presentazione/assets/schermate/posta-approva-ricerca.png)

Clicca **Apri** sulla ricerca. Dentro trovi la tabella delle procedure con i giorni che mancano alla scadenza; per ogni
procedura i cinque criteri (i due che bloccano, la natura del bando e il tempo per rispondere, li giudica l'account manager;
gli altri tre dicono «da valutare nel giro», e da chi); **Per i responsabili**, la domanda che lascia a ciascuno.

**Compatibile** qui vuol dire «merita il giro dei tre responsabili», non «conviene partecipare»: quello lo diranno le loro schede.

**Controllala**, in due minuti:

1. Apri il [sito dei bandi](../gara/portale-nordica/bandi.md): le tre procedure in corso ci sono tutte? I codici sono giusti?
2. Apri il [profilo di Pentagroup](../gara/profilo-pentagroup.md), in fondo: la «Data di lavoro» è l'8 marzo 2027. Da lì alla
   scadenza di NC-2027-012 (24 marzo) sono **16 giorni**, a quella di NC-2027-014 (30 aprile) **53**. Tornano?
3. Apri il [registro](../gara/registro-bandi.md): le due procedure già viste **non** sono nel messaggio. Perché?

Poi torna alla richiesta e premi **Autorizza**: i due file entrano nel progetto, e la riga «Cerca i bandi» del giro diventa
verde. Solo adesso il pulsante «Avvia il giro» si apre. È una regola dell'app, non una cortesia dell'agente: un lavoro non
passa avanti finché non hai approvato quello che lo giustifica.

## Cosa è successo

- Hai avviato il **workflow**, non un agente: il giro è nato con il suo valore iniziale, e MdExplorer ha messo il primo step
  nella posta di chi ne risponde.
- L'agente ha ricevuto **il suo prompt** riempito dal workflow: lo stesso prompt che avresti lanciato a mano, con il portale
  al posto di `<portale>`.
- Ha **scartato** due procedure con un motivo che puoi controllare, e ne ha proposta una.
- Ha chiuso con una **domanda** e non con un'azione: l'avvio del giro sul bando lo decidi tu, con il pulsante.
- Nella tua cartella non è cambiato niente finché non hai approvato.

## E se non succede niente

- **Accanto a `gara.workflow.md` non c'è l'icona.** La città non è accesa, o il documento non è fra i documenti del workflow
  del progetto: rifai la [prova 1](01-accendi-la-citta.md).
- **Nessun messaggio dopo due minuti.** Il motore AI non risponde: controlla che la riga di comando (`copilot`, `claude`,
  `opencode` o `codex`) sia installata e con l'accesso fatto, o scegli un altro motore nella finestra di avvio dello step.
- **Lo step dice «non riuscito».** Il motivo è in cima al giro, in rosso, con che cosa fare.
- **Il fumetto non ha il numero.** Apri la posta e clicca la freccia circolare in alto a destra.

[Prova 4: avvia il giro sul bando](04-avvia-il-giro.md) · [Prova 2](02-abilita-gli-agenti.md) · [Indice della sezione](../README.md)
