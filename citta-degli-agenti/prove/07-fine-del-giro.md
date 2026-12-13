---
type: Document
title: Fine del giro
---

# Prova 7: fine del giro, che cosa tieni e dove

## TL;DR

Il giro è concluso, ma il suo lavoro sta ancora nel **ramo del giro**, non in `main`. Adesso decidi tu: porti in `main` solo
quello che serve ai giri futuri (le schede degli agenti corrette, le responsabilità), e tieni il ramo del giro come **ramo di
progetto** del cliente, con tutti i documenti che gli agenti hanno scritto per lui. Oppure fondi tutto in `main`.
Qui è `main` perché il giro è partito da `main`: il giro torna sempre nel **ramo da cui è partito**.

- **Porta la struttura** copia in `main` solo i file che definiscono il workflow: schede degli agenti, skill, responsabilità,
  workflow. Gli output del giro non entrano.
- **Tieni il ramo del giro come ramo di progetto** gli dà un nome (qui `cliente/nordica`) e lo lascia vivo, come una versione
  per quel cliente.
- **Fondi in main** porta in `main` tutto il ramo del giro; **Annulla il giro** lo cancella. In tutti i casi la copia del giro
  si chiude.

## Dove sei

Nella posta, sezione **Giri**, seleziona il giro: dice «concluso: 6 su 6 step». Sopra gli step c'è la riga **Il giro lavora nel
ramo «workflow/…», nato da «main»**, con due pulsanti: **Porta la struttura** e **Fondi in main**.

Nel ramo del giro adesso ci sono due tipi di file:

| Che cosa | Esempi | Serve a |
|---|---|---|
| La **struttura** del workflow | la scheda di `responsabile-offerta` corretta nella prova 6, `responsabilita.md` con il tuo nome | ogni giro futuro |
| Gli **output** del giro | la ricerca, le tre schede, la sintesi, il registro con la decisione | questo bando, per questo cliente |

## Porta la struttura in main

1. Premi **Porta la struttura**. La finestra elenca, divisi per tipo, i file della struttura cambiati nel giro rispetto a
   `main`, già spuntati. **Vedi** mostra le differenze; **Cambia** sceglie un altro ramo in cui portarli.

   ![Porta la struttura: la scheda corretta e le responsabilità, già spuntate](../presentazione/assets/schermate/porta-la-struttura.png)

2. In fondo, **Tieni il ramo del giro come ramo di progetto** è già spuntata, perché il giro è concluso. Scrivi il nome:
   `cliente/nordica`.

   ![Il ramo del giro tenuto come ramo di progetto, con il suo nome](../presentazione/assets/schermate/tieni-come-ramo-di-progetto.png)

3. Premi **Porta in main**.

## Che cosa è successo

- In `main` c'è **un commit a tuo nome** con i due file spuntati. Il prossimo giro parte con la scheda corretta e con le tue
  responsabilità.
- In `main` **non** ci sono la ricerca, le schede e la sintesi: sono del cliente, non del metodo.
- Il ramo `workflow/…` si chiama ora **`cliente/nordica`** e ha tutto: struttura e output. Lo apri con il selettore del ramo,
  come ogni altro ramo.
- La copia del giro si è chiusa e la finestra è tornata al progetto: la striscia non c'è più.

Se un file è cambiato nel frattempo anche in `main`, la finestra lo mostra senza spunta con «cambiato anche in main»: senza
spunta resta la versione di `main`, con la spunta vince quella del giro.

## Le altre strade

- **Fondi in main**: tutto il ramo del giro entra in `main`, output compresi, e il ramo si cancella. Va bene quando gli output
  sono del progetto e non di un cliente. Se ci sono conflitti non cambia niente, e la finestra elenca i file.
- **Un giro partito da un altro ramo** torna lì. Se avvii il workflow stando in `cliente/nordica`, il ramo del giro nasce da
  `cliente/nordica`, i pulsanti dicono **Fondi in cliente/nordica** e **Porta in cliente/nordica**, e `main` non cambia: così
  la versione di un cliente cresce con altri giri. Se intanto il ramo di partenza è stato cancellato su origin, «Fondi» si
  ferma e lo dice: lo ricrei, oppure tieni il giro come ramo di progetto.
- **Annulla il giro** (finché il giro è aperto): il ramo del giro si cancella, e un avviso nella posta lo dice. Prima, la
  finestra ti propone le correzioni alla struttura che hai fatto nel giro, da salvare nel ramo di partenza: non si perdono in
  silenzio.

Se nella copia del giro c'è lavoro non salvato, nessuna delle tre parte: MdExplorer elenca i file, e tu li salvi o li scarti.

## E se non succede niente

- **Non vedi i pulsanti.** Il giro non ha un ramo suo: all'avvio era stata tolta la spunta «Crea un ramo per il workflow». Il
  suo lavoro è già nel ramo su cui l'hai avviato.
- **«Fondi» e «Tieni» non ci sono.** Il giro è ancora in corso: si chiudono quando è concluso o fermo. «Porta la struttura»
  invece funziona anche a metà giro.

[Indice della sezione](../README.md) · [Prova 6](06-la-sintesi-e-la-tua-decisione.md) · [Prova 8](08-chiedi-una-modifica.md) · [Torna all'inizio](../../README.md)
