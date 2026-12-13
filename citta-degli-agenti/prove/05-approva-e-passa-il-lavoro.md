---
type: Document
title: Approva, e il giro va avanti
---

# Prova 5: approva, e il giro va avanti

## TL;DR

Approvare una scheda la porta nel ramo del giro e la scrive nel registro del giro. Non devi passarla a nessuno: chi viene
dopo lo dice il workflow. Dopo la terza approvazione la sintesi diventa **da avviare** nella posta del responsabile
dell'offerta, con i file delle tre schede già nell'incarico.

- Nella richiesta ci sono i tre gesti di sempre: **Autorizza**, **Ci metto mano**, **Rifiuta**.
- Nel giro la riga di ogni scheda approvata diventa verde, e il suo messaggio entra nel giro.
- Nessun agente si scrive con un altro: la sintesi la chiede il giro, e la avvia chi ne risponde (o parte da sola, se l'ha scelto).

## Approva le tre schede

1. Nella posta, in **Da fare**, sotto il messaggio di `responsabile-tecnico`, clicca la riga rientrata **Da approvare: l'artefatto**.
2. Clicca **Autorizza**: la scheda entra nel ramo del giro, e la copia del giro va avanti da sola.
3. Ripeti con `responsabile-legale` e con `responsabile-delivery`.

Dopo ogni approvazione, nel giro la riga della scheda diventa **verde**, approvato, e il messaggio del responsabile passa da
«Da fare» dentro il giro.

## La sintesi è da avviare

Dopo la terza, il giro dice «4 su 6 step» e in **Da fare** compare una riga di `responsabile-offerta`, **Da avviare**:
«Sintesi per decidere». Cliccala e leggi l'incarico: il prompt dell'agente con il codice del bando, la ricerca e **le tre
schede approvate**, e sotto **I file che ricevi**, ognuna con il commit in cui è stata approvata.

![La sintesi da avviare: l'incarico con le tre schede approvate](../presentazione/assets/schermate/posta-sintesi-da-avviare.png)

Clicca **Apri per avviare** e poi **Avvia**. Se nella finestra spunti «D'ora in poi avvia da soli gli step di
responsabile-offerta», dal prossimo giro la sintesi partirà da sola appena le schede sono approvate.

## Cosa è successo, step per step

| Tuo gesto | Cosa fa MdExplorer |
|---|---|
| **Autorizza** la prima e la seconda scheda | le porta nel ramo del giro e scrive «approvato» nel registro del giro; la sintesi aspetta ancora |
| **Autorizza** la terza | come sopra; ora il workflow dice che la sintesi può partire: MdExplorer la mette «da avviare» nella posta di chi risponde di `responsabile-offerta`, con i percorsi delle tre schede approvate |
| **Avvia** la sintesi | l'agente parte sul computer del suo responsabile, con il suo prompt riempito |

Il collegamento fra le schede e la sintesi sta nel workflow: il parametro `schede` della sintesi riceve «le uscite `scheda`
degli step tecnica, contratto e delivery». Lo vedi nel [diagramma](../gara/gara.workflow.md) e in **Impostazioni dei
workflow**, nella posta.

Il registro del giro sta in git, su un ramo a parte (`mde/giri`): ogni gesto ci aggiunge una riga, con chi l'ha fatto e
quando. In azienda è lì che i computer delle cinque persone leggono a che punto è il giro.

## Se rifiuti una scheda

La sintesi **non parte**: aspetta tutte e tre le schede approvate. La scheda rifiutata resta ferma finché il suo
responsabile non preme **Fai ripartire**; quando la nuova versione è approvata, il giro va avanti da dove era.

## E se non succede niente

- **Dopo la terza approvazione la sintesi resta «aspetta gli step prima di lui».** Controlla che le tre righe siano verdi:
  se una è ancora ambra, quella scheda non è approvata. Per rileggere la posta, la freccia circolare in alto a destra.
- **Una riga dice «non riuscito».** Il motivo è in cima al giro, in rosso, con che cosa fare.

[Prova 6: la sintesi e la decisione](06-la-sintesi-e-la-tua-decisione.md) · [Prova 4](04-avvia-il-giro.md) · [Indice della sezione](../README.md)
