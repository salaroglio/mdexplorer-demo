---
type: Document
title: La gara di Nordica
---

# La gara di Nordica: cinque persone, cinque agenti

## TL;DR

Pentagroup, un'azienda di servizi gestiti, riceve un invito a una gara di Nordica Crediti: un capitolato di molte pagine, da
leggere con occhi diversi (tecnici, legali, di delivery) prima di decidere se partecipare. Ogni persona ha un agente che
prepara la sua scheda; lei la verifica e la approva; alla fine il responsabile dell'offerta ha una sintesi e decide. Chi
lavora dopo chi lo dice il workflow del progetto: si avvia il workflow, e gli step li porta MdExplorer.

- Cinque persone e cinque agenti, ognuno con un lavoro solo: l'account manager, tre responsabili (tecnico, legale,
  delivery) e il responsabile dell'offerta.
- **Gli agenti preparano, le persone decidono**: nessun lavoro passa allo step dopo senza l'approvazione di chi ne risponde;
  i passaggi li fa MdExplorer, seguendo il workflow.
- Tutto è inventato: l'azienda, il committente, la gara (derivata da un capitolato reale, riscritto) e il sito dei bandi.

## Chi c'è

| Persona | Il suo agente | Cosa prepara | Dove |
|---|---|---|---|
| **Account manager** | `account-manager` | cerca i bandi nuovi, archivia la ricerca e propone il giro | `ricerche/ricerca-<data>.md` |
| **Responsabile tecnico** | `responsabile-tecnico` | la fattibilità tecnica: requisiti coperti e non | `schede/tecnica.md` |
| **Responsabile legale** | `responsabile-legale` | le clausole: accettabili, da negoziare, critiche | `schede/contrattuale.md` |
| **Responsabile delivery** | `responsabile-delivery` | il team e le date: se i tempi reggono | `schede/delivery.md` |
| **Responsabile offerta** | `responsabile-offerta` | la sintesi delle tre schede, per decidere se partecipare | `schede/sintesi.md` |

Nel demo **le cinque parti le fai tu**, una dopo l'altra: è il modo più rapido per vedere come passa il lavoro. In
un'azienda ciascuna sarebbe una persona diversa, sul proprio computer.

**Ogni agente risponde a una persona, o a un team.** Lavora solo sul computer di chi ne risponde, ed è quella persona a
valutare ciò che l'agente scrive; finché un agente non ha un responsabile, non parte. Chi risponde di chi sta scritto in
[Chi risponde di quale agente](responsabilita.md): all'inizio la tabella ha i cinque ruoli senza nessuno, e li prendi tu
con «Sono tutti miei».

**Ogni agente produce due cose.** Il **documento** (la colonna «Dove»), che leggi e approvi, e un **messaggio** di poche
righe nella posta, con gli indicatori e il percorso del documento. Il messaggio dice dove guardare, non sostituisce il documento.

## Come gira

Il giro lo disegna MdExplorer dal [workflow della gara](gara.workflow.md): è lo stesso piano che esegue, quindi il disegno non
va mai aggiornato a mano. Un clic su un riquadro apre la scheda dell'agente, un clic su un file apre il documento.

```plantuml(@workflow, ./gara.workflow.json)
```

**Prima di cominciare**, ogni persona prende in carico il proprio agente: da quel momento ne risponde, e l'agente lavora
solo sul suo computer. Poi:

1. **L'account manager avvia il workflow** dall'icona accanto al suo documento, con la pagina del portale come valore
   iniziale, e avvia la ricerca che gli arriva nella posta. Il suo agente legge il sito dei bandi, fa un primo filtro (la natura del bando e il tempo
   per rispondere) e scrive la **ricerca**. Per ogni bando che merita il giro propone un pulsante «Avvia il giro su …».
2. L'account manager approva la ricerca e **preme il pulsante** del bando. Se un agente ha più responsabili (un team),
   sceglie lì chi farà la sua scheda. Da questo momento i passaggi li fa MdExplorer: nessuno incarica nessuno a mano.
3. **Ogni responsabile** trova nella posta la sua scheda «da avviare», con l'incarico. La avvia (con le sue indicazioni,
   se vuole), la rifiuta dicendo perché, o la passa a un collega dello stesso team.
4. L'agente scrive la scheda; **il responsabile** la verifica e la approva, o la rifiuta e la fa ripartire.
5. Quando le tre schede sono approvate, **la sintesi è da avviare** nella posta del responsabile dell'offerta, con i file
   delle tre schede nell'incarico. La avvia, e poi la approva.
6. **Il responsabile dell'offerta decide**: nella posta trova «Decidi se partecipare», con la sintesi, e preme «Partecipiamo» o
   «Non partecipiamo». La decisione resta scritta nel registro del giro.

Ogni step e ogni gesto restano scritti nel **registro del giro**, in git, su un ramo a parte (`mde/giri`): ogni computer
lo legge e fa gli step delle sue persone, senza bisogno di un server che coordini. Nel demo le cinque persone sei tu,
una dopo l'altra, su un computer solo.

## I file

| File | Cos'è |
|---|---|
| [portale-nordica/bandi.md](portale-nordica/bandi.md) | **simula** il sito dei bandi del committente: tre procedure in corso, con il documento di gara allegato in `portale-nordica/documenti/` (la gara di Nordica Crediti, Progetto ATLANTE, riscritta e abbreviata) |
| [registro-bandi.md](registro-bandi.md) | i bandi che Pentagroup ha già visto |
| [profilo-pentagroup.md](profilo-pentagroup.md) | chi è Pentagroup, un capitolo per responsabile, e i criteri per decidere se partecipare |
| `ricerche/` | l'esito di ogni ricerca dell'account manager sul portale |
| `documenti-di-gara/` | i documenti di gara che l'account manager scarica dal portale per i bandi compatibili: i responsabili lavorano su questi |
| `strumenti/` | il programma che scarica un documento di gara, lanciato dall'account manager |
| `schede/` | le tre schede dei responsabili e la sintesi: le scrivono gli agenti |

Gli agenti stanno in [.github/agents](../../.github/agents/account-manager.agent.md): file markdown come gli altri. Il blocco
`a2a:` in alto dice chi sono, che cosa leggono e consegnano e quali pulsanti possono proporre; il testo sotto dice come
lavorano; in fondo, il **prompt** con i suoi parametri è il loro unico lavoro. Chi avvia uno step può scegliere che gli step
del suo agente, d'ora in poi, partano da soli.

## Cosa non fanno gli agenti

- **Non decidono e non si passano il lavoro.** Propongono; ogni step parte da un gesto di una persona (un pulsante,
  un avvio, un'approvazione) o da ciò che il workflow dice, mai da un agente che scrive a un altro.
- **Non scrivono nel progetto da soli.** Ogni documento resta in una copia a parte dell'agente finché non lo approvi.
- **Non inventano.** Se un'informazione non c'è nel capitolato o nel profilo scrivono «da chiarire»; ogni affermazione
  cita la sezione del capitolato, così puoi controllarla.
- **Non eseguono comandi.** Hanno solo gli strumenti per leggere e per scrivere i propri file.

> **Un'avvertenza onesta.** Il sito dei bandi è un file del progetto: in azienda l'agente lo leggerebbe con uno strumento
> di navigazione, che qui non c'è. Il resto del lavoro (lettura, confronto, schede, sintesi) è quello vero.

[Torna alla sezione](../README.md)
