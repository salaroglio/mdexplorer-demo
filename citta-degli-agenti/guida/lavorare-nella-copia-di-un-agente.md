---
type: Document
title: Lavorare nella copia di un agente
---

# Lavorare nella copia di un agente

## TL;DR

Ogni agente lavora in una copia sua del progetto, non nella tua cartella. Se quello che ha scritto non ti convince, entri nella
sua copia e lo sistemi tu: per l'app è come un cambio di ramo, con l'albero dei file, la ricerca e i documenti della copia.
Se il problema è nella scheda dell'agente, la correggi lì e lo **rilanci nella copia**. Quando torni al tuo lavoro, l'app
ti chiede di autorizzare il salvataggio di ciò che hai cambiato.

- Si entra con **Ci metto mano** dalla richiesta di approvazione, o dal selettore del ramo, voce **Worktree**.
- **Rilancia l'agente qui** fa rifare all'agente lo stesso incarico, con la scheda della copia.
- Mentre sei dentro, l'agente aspetta: nessuno tocca quella copia.
- Per uscire, **Torna al mio lavoro**: se hai cambiato qualcosa, autorizzi commit e pubblicazione in un gesto.

## Quando serve

Un agente ti ha consegnato un documento e c'è qualcosa da correggere: una cifra, una frase, una sezione che manca. Rifiutare è
l'eccezione; la strada normale è **correggere e approvare**. Puoi anche cambiare altre parti del progetto, se la correzione lo
richiede: nella copia puoi fare tutto quello che faresti nella tua cartella.

## Entrare

Dalla posta: nella richiesta di approvazione premi **Ci metto mano**. Il progetto passa subito sul ramo dell'agente, e Mark
ti scrive che cosa puoi fare lì.

Dal selettore del ramo:

1. In alto a destra clicca l'etichetta del ramo (di solito `[main]`).
2. Scegli **Worktree**, poi l'agente.

![La finestra lavora nella copia dell'agente: l'etichetta, la striscia e l'albero sono i suoi](../presentazione/assets/schermate/copia-dentro.png)

Che cosa cambia:

| Dove | Che cosa vedi |
|---|---|
| L'etichetta del ramo | il nome dell'agente, con il robot, al posto di `main` |
| La striscia sopra il documento | «Stai lavorando nella copia di …», con **Torna al mio lavoro** |
| L'albero dei file | quello della copia: ci sono i file che l'agente ha creato |
| I contatori in alto | i file da committare e da pubblicare **della copia** |

Mentre l'app apre la copia, la striscia mostra una rotella: dura qualche secondo.

Non puoi entrare nella copia di un agente che sta lavorando in quel momento: l'app ti dice di aspettare che finisca.

## Lavorare

Apri i file dall'albero e modificali come sempre. L'agente intanto è **in coda**: se gli arriva un messaggio, aspetta che tu
sia uscito. È il motivo per cui la copia è al sicuro mentre ci lavori.

Se chiudi o ricarichi la finestra mentre sei dentro, alla riapertura l'app ti riporta nella stessa copia.

Mark lavora nella copia con te: se gli chiedi di correggere un documento o la scheda dell'agente, scrive lì, non nel tuo
progetto.

## Rilanciare l'agente nella copia

Se il documento è sbagliato perché la **scheda** dell'agente gli chiede la cosa sbagliata, correggere il documento non basta:
al prossimo giro sbaglierebbe di nuovo. Correggi la scheda (il suo `.agent.md`, nella copia), poi premi **Rilancia l'agente
qui** nella striscia in alto.

![Nella copia dell'agente: la striscia con «Rilancia l'agente qui» e «Torna al mio lavoro»](../presentazione/assets/schermate/copia-rilancia.png)

La finestra dice **che cosa rifà**: lo step, la scheda usata, i valori del giro. L'agente rifà **lo stesso incarico**, con la
scheda com'è adesso nella copia; se hai cambiato i suoi strumenti o la sua interfaccia, la finestra te lo mostra e ti chiede
di fidarti per questo rilancio. Alla fine il lavoro è salvato e pubblicato sul ramo dell'agente: la consegna da approvare
resta una, aggiornata. Guardala nel tab **Differenze**, poi torna al tuo lavoro e autorizza.

## Uscire

Clicca **Torna al mio lavoro**.

- **Se non hai cambiato niente**, torni subito al tuo ramo.
- **Se hai cambiato qualcosa**, si apre una finestra con i file modificati e il campo per il messaggio del commit.

![La finestra di uscita: i file da committare, il messaggio, Committa e pubblica](../presentazione/assets/schermate/copia-uscita.png)

| Pulsante | Che cosa fa |
|---|---|
| **Committa e pubblica** | salva le tue modifiche sul ramo dell'agente, le pubblica, e ti riporta al tuo lavoro |
| **Resta nella copia** | non succede niente: continui a lavorare |

Non c'è «esci senza salvare»: una modifica lasciata a metà nella copia non te la ricorderebbe più nessuno. Per buttarne via
una, resta dentro e usa il pannello **Differenze**: lì scarti file per file.

Se il commit o la pubblicazione non riescono (per esempio manca la rete), resti nella copia e l'app ti dice perché.

## Dopo

La tua correzione è sul ramo dell'agente, e la richiesta di approvazione nella posta la comprende: quando premi **Autorizza**
entrano nel progetto sia il lavoro dell'agente sia la tua correzione. La richiesta resta una sola.

## La copia del giro

Un giro avviato con **Crea un ramo per il workflow** ha anche lui una copia: `.worktrees/giro-…`, sul ramo del giro. Funziona
come quella di un agente, ma è tua:

- ci entri all'avvio (casella **Entra nel giro**, già spuntata) o dalla posta, con **Entra nel giro** sulla riga del ramo del
  giro o nel messaggio «Tocca a te»;
- una striscia sotto la barra degli strumenti dice in quale giro sei, con **Torna al progetto**;
- gli step che toccano a te si chiudono da lì: premi l'esito, MdExplorer ti mostra che cosa entra nel giro, autorizzi il commit e
  la pubblicazione nel ramo del giro;
- una scheda dell'agente corretta lì, e salvata nel ramo del giro, vale subito per gli agenti degli step che partono dopo;
- quando il giro finisce (prova 7), la copia si chiude da sola.

Fuori dalla copia del giro, quello che scrivi il giro non lo vede. Puoi avere più giri aperti insieme: ognuno ha la sua copia.

## Da sapere

- I posti di lavoro sono due. Mentre sei dentro una copia, agli agenti ne resta uno: lavorano uno alla volta.
- Il selettore elenca gli agenti che hanno una copia in quel momento. Se la copia di un agente è già passata a un altro,
  il suo documento si legge comunque dalla posta, con **Apri**.
- Il commit porta **il tuo nome**, non quello dell'agente: nella storia del progetto si vede chi ha fatto cosa.

[La posta degli agenti](la-posta-degli-agenti.md) · [Indice della sezione](../README.md)
