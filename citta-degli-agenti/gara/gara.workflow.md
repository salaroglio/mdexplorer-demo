---
type: Workflow
title: Come si passano il lavoro
mde:
  mde_type: workflow
  workflow: gara.workflow.json
---

# Come si passano il lavoro

## TL;DR

Questo documento dice come le persone della gara e i loro agenti si passano il lavoro: chi avvia ogni step, che cosa
riceve, chi approva e chi decide. Il piano sta in [gara.workflow.json](gara.workflow.json); ogni scheda degli agenti fa
un lavoro solo, con il suo prompt e i suoi parametri. MdExplorer li unisce, li esegue e disegna il diagramma qui sotto.

- Il giro comincia **avviando il workflow** (l'icona accanto a questo documento nell'albero): si dà la pagina del portale,
  e la ricerca dell'account manager arriva nella sua posta da avviare; il pulsante «Avvia il giro su …» sceglie il bando.
- Il documento di gara lo scarica uno **step programma**: MdExplorer esegue `strumenti/scarica-documento-di-gara.mjs`,
  isolato, quando l'account manager lo avvia. Il file entra nel giro senza approvazione.
- Le tre schede le avvia ciascun responsabile (il tecnico può indicare un punto su cui insistere); la sintesi la avvia il
  responsabile dell'offerta, che poi decide se partecipare con un pulsante.
- Chi risponde di un agente può scegliere che i suoi step partano da soli; una scheda rifiutata si rifà con «Fai ripartire».

## Il giro

```plantuml(@workflow, ./gara.workflow.json)
```

Ogni riquadro è un turno di lavoro: il nome in grassetto è lo step, sotto c'è l'agente; il riquadro tratteggiato è il
programma che scarica il documento di gara; il riquadro bianco con la persona è la decisione del responsabile dell'offerta. Gli omini sono i ruoli di [responsabilita.md](responsabilita.md), con che cosa
fanno: avviano, approvano, decidono. In verde i documenti che un lavoro legge, in lilla quelli che consegna; un esagono è
un pulsante, un esito o un'attesa. Un clic sul riquadro apre la scheda dell'agente, uno su un file il documento.

Il diagramma non si disegna a mano: se cambiano il piano, una scheda o i ruoli, MdExplorer lo ridisegna.

## Chi decide e chi scrive

| Cosa | Dove sta |
|---|---|
| Chi risponde di quale agente | [responsabilita.md](responsabilita.md) |
| Come si passano il lavoro (questo documento) | [gara.workflow.json](gara.workflow.json) |
| Che cosa ogni agente riceve | i parametri del suo prompt, in fondo alla sua scheda (`.github/agents/`) |
| Che cosa legge e consegna | la sua scheda, blocco `a2a:` |
| Come fa il suo lavoro | la sua scheda, il testo sotto il blocco |
| Da dove riceve ogni parametro | il workflow, e la finestra «Impostazioni dei workflow» nella posta degli agenti |
| Chi avvia da sé gli step del suo agente | la scelta di ogni responsabile, sul suo computer |
| Che cosa è successo in ogni giro | il registro dei giri, sul ramo `mde/giri` del repository |

[Il caso della gara](README.md) · [Indice della sezione](../README.md)
