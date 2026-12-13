---
type: Document
title: Chiedi una modifica a giro aperto
---

# Prova 8: chiedi una modifica al workflow, a giro aperto

## TL;DR

A metà giro ti accorgi che a uno step serve qualcosa di più. Non scrivi all'agente dell'altro step: dalla scheda del tuo
step **chiedi una modifica** a chi ne risponde. Lui la fa, preme **Fatta**, e il giro aperto la prende subito per gli step
che non sono ancora partiti.

- **Vedi dove sei**: la mappa del workflow con «sei qui», e lo step da vicino con ciò che riceve e ciò che consegna.
- **Chiedi una modifica** manda la richiesta nella posta di chi risponde dello step vicino, con che cosa serve e perché.
- **Fatta** fa valere la modifica nel giro in corso; uno step già partito si rifà con «Torna a uno step precedente».

## Dove sei

In un giro nuovo, al punto della [prova 4](04-avvia-il-giro.md) in cui le tre schede sono **da avviare** e non ne hai ancora
avviata nessuna. Sei dentro la copia del giro (la striscia in alto lo dice).

## Guarda lo step prima di toccarlo

1. Nella posta, in **Da fare**, clicca **Scheda tecnica**. L'incarico è diviso in quattro parti: chi ti passa il lavoro, che
   cosa riceve il tuo agente e da dove, che cosa devi dare tu, che cosa farà e consegnerà.
2. Clicca **Vedi dove sei nel workflow**: gli step dall'alto in basso, il tuo in blu con «SEI QUI», e sulle frecce i nomi di
   ciò che passa da uno step all'altro.
3. Clicca il nome **Scheda tecnica** nella mappa: è lo step da vicino. Sopra, da dove arriva ogni parametro (`criterio` è
   «scritto nel workflow»); sotto, la scheda che consegna, chi la approva e chi la usa: «Sintesi per decidere».
4. **Torna** per tornare all'incarico.

## Chiedi la modifica

La sintesi confronterà tre schede: sarebbe più facile se ognuna finisse con un punteggio. Chiedilo per la tecnica.

1. Sotto l'incarico clicca **Chiedi una modifica**.
2. In **A quale step** scegli «Dopo: dare di più a «Sintesi per decidere»».
3. In **Che cosa serve** scrivi: «In fondo alla scheda tecnica un punteggio stimato da 0 a 10». In **Perché**: «La sintesi
   lo confronta con le altre schede».
4. Clicca **Invia la richiesta**.

In **Da fare** compare una riga **Modifica al workflow**. In una squadra vera arriverebbe nella posta di chi risponde di
`responsabile-offerta`; qui rispondi tu di tutti gli agenti, quindi la vedi tu. Se riapri lo step da vicino, fra «Scheda
tecnica» e «Sintesi per decidere» c'è una freccia tratteggiata: «chiesto: … in attesa di» con il tuo nome.

## Fai la modifica

1. Nella copia del giro apri `citta-degli-agenti/gara/gara.workflow.json` e, nello step `tecnica`, cambia il valore di
   `criterio` da `2 — competenza` a `2 — competenza, con il punteggio stimato da 0 a 10 in fondo alla scheda`. Salva.
2. Dalla barra di git in alto fai il commit e pubblica: la modifica entra nel **ramo del giro**, non in `main`.
3. Nella posta apri la riga **Modifica al workflow** e clicca **Fatta**.

Compare l'avviso **Il giro ha preso la modifica: vale per «Scheda tecnica»**.

In alternativa al punto 1, **Falla con MarkAgent** porta a MarkAgent la richiesta, i due step e il file da toccare: lui
propone che cosa cambiare e aspetta il tuo via.

## Controlla che valga

1. Riapri **Scheda tecnica** in **Da fare**: nella tabella «Che cosa riceve il tuo agente», `criterio` ha già il valore nuovo.
2. Avviala. La scheda che arriva finisce con il punteggio stimato.
3. La riga **Modifica al workflow** ora dice «Modifica fatta»: aprila e clicca **Visto** per toglierla dalla posta.

## Che cosa vale subito e che cosa no

| Che cosa cambi | Nel giro aperto |
|---|---|
| Un parametro di uno step: il suo valore, da quale step arriva, se lo chiede a te | vale subito, per gli step non ancora partiti |
| Ciò che uno step consegna o calcola | vale subito, per gli step non ancora partiti |
| Uno step già partito o finito | resta com'è: lo rifai con «Torna a uno step precedente» |
| Step aggiunti o tolti, chi li fa, che cosa li fa partire | non entra nel giro aperto: vale dal giro dopo |

## E se non succede niente

- **«Per questo giro non cambia niente».** Il giro legge il workflow dal suo ramo: la modifica è salvata ma non ancora
  pubblicata lì. Fai il commit e pubblica dalla copia del giro, poi dalla mappa clicca **Cambia i legami** e chiudi la
  finestra: il giro rilegge.
- **Non vedi «Chiedi una modifica».** Lo step non ha vicini fatti da un agente: prima e dopo ci sono solo persone.
- **«Fatta» è rifiutata.** La modifica la fa chi risponde dell'agente dell'altro step: il messaggio dice chi è.
- **Non vuoi farla.** **Non viene fatta** chiede il perché, e chi ha chiesto lo legge nella sua posta.

[Indice della sezione](../README.md) · [Prova 7](07-fine-del-giro.md) · [Torna all'inizio](../../README.md)
