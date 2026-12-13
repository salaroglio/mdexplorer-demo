---
type: Document
title: La sintesi e la tua decisione
---

# Prova 6: la sintesi e la tua decisione

## TL;DR

Avviata la sintesi, l'agente del responsabile dell'offerta scrive i cinque indicatori che gli servono e aggiorna il
registro dei bandi. È una **quarta richiesta**, e la approvi tu come le altre. Poi il giro ti chiede la decisione: uno step
che non è di nessun agente, ma tuo, e si chiude con un pulsante dalla copia del giro.

- La sintesi mette insieme le tre schede e dice dove si sommano o si contraddicono.
- La tabella **I cinque criteri** chiude il filtro della ricerca: l'1 e il 5 li aveva giudicati l'account manager, il 2, il 3 e il
  4 li hanno chiusi le tre schede, ognuno con la scheda da cui viene.
- La raccomandazione è una proposta («andare», «andare a condizioni», «non andare»).
- Anche la sintesi ha «Da verificare da te»: il punto in cui il suo autore è meno sicuro.

## Prima di avviarla: correggi una scheda a metà giro (facoltativo)

Il giro è un laboratorio: una scheda dell'agente corretta nella copia del giro vale subito per gli step che partono dopo.
Prova così:

1. Nella copia del giro (la striscia in alto lo dice) apri `.github/agents/responsabile-offerta.agent.md` e, nella sezione
   «6. Regole che valgono sempre», aggiungi una riga: «In cima alla sintesi, sotto il titolo, scrivi una riga sola:
   «Raccomandazione: partecipare» oppure «Raccomandazione: non partecipare», con il motivo principale in dieci parole al
   massimo.» Salva.
2. Nella posta apri la sintesi da avviare e avviala. Compare **Prima di avviare responsabile-offerta: c'è lavoro non
   salvato**, con la scheda: è nella copia del giro, e l'agente non la vedrebbe. Scrivi un messaggio e clicca **Fai il
   commit, pubblica e avvia**: la correzione entra nel ramo del giro, non in `main`.

   ![La scheda corretta nella copia del giro, da salvare prima di avviare](../presentazione/assets/schermate/prima-di-avviare.png)

La sintesi che arriva comincia con la riga «Raccomandazione: …». Alla fine del giro scegli tu se portare la scheda corretta
anche in `main` (prova 7).

## Leggi la sintesi

1. Un paio di minuti dopo averla avviata, `responsabile-offerta` ti scrive un messaggio con la raccomandazione e i cinque
   indicatori. Nel giro, la riga «Sintesi per decidere» dice «in approvazione».
2. Sotto quel messaggio c'è la riga **Da approvare: l'artefatto**: è la richiesta di `responsabile-offerta`, con due file,
   `schede/sintesi.md` e `registro-bandi.md`.
3. Come nella prova 4: sul file `sintesi.md` clicca **Apri**, leggi, poi **Torna**.

   ![Il messaggio con la raccomandazione e la sintesi da approvare](../presentazione/assets/schermate/posta-sintesi.png)

## I cinque indicatori

| Indicatore | Cosa dice |
|---|---|
| **Andare o non andare** | la raccomandazione, con il motivo in due righe |
| **Rischi aperti per area** | quanti per tecnica, contratto e delivery, e il più grave di ciascuna |
| **Punti da chiarire con il committente** | l'elenco per l'Allegato C: ogni punto con l'area e la sezione del capitolato |
| **Scadenze** | offerta, decreto attuativo, attivazione richiesta, con i giorni che mancano dall'8 marzo 2027 |
| **Cosa serve da ciascun responsabile** | un elenco per persona |

## Cerca dove le schede si parlano

È la parte che un solo agente non potrebbe fare: **«Dove le schede si sommano o si contraddicono»**. Con le tre schede
davanti, di solito trovi che:

- tecnica e legale sono d'accordo su uno scarto della normativa DORA: la notifica degli incidenti che Pentagroup garantisce
  non corrisponde a quella che il capitolato richiede;
- il responsabile delivery ha calcolato che la prima ondata di lavoro richiede più mesi di quelli che restano prima della
  data di attivazione richiesta, anche nel caso più favorevole. Per questo la raccomandazione, di solito, è **non andare**.

**Controlla tu.** Prendi un punto della sintesi e risali: cita la scheda, la scheda cita il capitolato. Tre salti, e sei
alla frase originale. Se un punto non regge, ti sei appena guadagnato la ragione per non approvare.

## Approva, o no

Approva la sintesi con **Autorizza**. Il registro dei bandi ora contiene la gara, «in valutazione».

Se non sei d'accordo, la strada normale è **Ci metto mano**: nella copia dell'agente correggi la sintesi, o la sua scheda e
poi **Rilancia l'agente qui**, torni al tuo lavoro e la approvi. **Rifiuta** è l'eccezione: ti chiede il motivo, e **Fai
ripartire** la fa riscrivere con il tuo motivo.

## La decisione è tua

Approvata la sintesi, in **Da fare** arriva un messaggio del workflow: **Tocca a te: «Decidi se partecipare»** (ruolo
Responsabile offerta), con la sintesi da leggere e due pulsanti, **Partecipiamo** e **Non partecipiamo**.

Lo step si chiude **dalla copia del giro**. Se sei tornato al progetto, il messaggio lo dice e ha il pulsante **Entra nel
giro**; anche **Apri** sulla sintesi ti porta nella copia del giro, perché la sintesi sta lì («Nel ramo del giro»).

![Lo step della persona, fuori dalla copia del giro](../presentazione/assets/schermate/decisione-fuori-dal-giro.png)

Prima di premere, scrivi la decisione dove serve: nella copia del giro apri il [registro dei bandi](../gara/registro-bandi.md)
e, nella riga di NC-2027-014, cambia «in valutazione» con quello che decidi. Poi premi il pulsante. Si apre **Prima di
chiudere lo step: che cosa entra nel giro**, con il registro: scrivi il messaggio del commit e clicca **Fai il commit,
pubblica e chiudi lo step**. Entra tutto quello che hai cambiato nella copia: se c'è qualcosa che non vuoi, annullalo prima.

![Prima di chiudere lo step: il registro dei bandi entra nel giro con il tuo commit](../presentazione/assets/schermate/prima-di-chiudere-il-passo.png)

Gli agenti hanno **preparato**: hanno letto un capitolato lungo, applicato i criteri della tua azienda, incrociato le
competenze e scritto cosa serve decidere. Ma non hanno deciso, e non potevano: la raccomandazione è una riga di una
sintesi, non un impegno. Se vuoi partecipare lo stesso, la sintesi ti ha dato la lista delle condizioni da ottenere: i
punti da chiarire con il committente. Premi il pulsante che scegli: il giro dice «concluso: 6 su 6 step», e nei valori del
workflow trovi tutto quello che ha portato, dal portale alla ricerca.

![Il giro concluso: i valori del workflow e i sei step approvati](../presentazione/assets/schermate/posta-giro-concluso.png)

## Metti in ordine

Il giro è concluso: nella sezione «Giri» dice «concluso: 6 su 6 step». Selezionalo e premi **Archivia il giro**: esce dalla
posta con tutti i suoi messaggi. Lo ritrovi in **Archivio**, nella barra in alto, con «Riporta in posta». Il registro del giro
non cambia: archiviare riguarda solo la tua posta.

![L'archivio: il giro concluso con i suoi messaggi](../presentazione/assets/schermate/posta-archivio.png)

## Dopo la prova

Il giro è concluso, ma il suo ramo c'è ancora: il lavoro degli agenti non è in `main`. Che cosa farne lo decidi nella
[prova 7](07-fine-del-giro.md). Per un altro giro, avvia di nuovo il workflow: ogni giro ha il suo ramo, i suoi valori e il
suo registro. Se vuoi ripartire da zero, riapri il demo con «Crea progetto demo».

## E se non succede niente

- **Non arriva il messaggio con la sintesi.** Nel giro, nella sezione «Giri», le tre righe delle schede
  devono essere verdi (approvato): se una è ancora ambra, quella scheda non è approvata.
- **La sintesi dice che non può calcolare i giorni.** Non ha trovato la «Data di lavoro» nel profilo: controlla che il
  [profilo di Pentagroup](../gara/profilo-pentagroup.md) sia intatto.

[Indice della sezione](../README.md) · [Prova 5](05-approva-e-passa-il-lavoro.md) · [Prova 7](07-fine-del-giro.md) · [Torna all'inizio](../../README.md)
