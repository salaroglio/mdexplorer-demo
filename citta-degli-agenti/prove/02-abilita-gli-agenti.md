---
type: Document
title: Abilita gli agenti
---

# Prova 2: abilita gli agenti

## TL;DR

Un agente è un file di testo nel progetto: chiunque può modificarlo, anche dopo che l'hai letto. Per questo nessun
agente parte finché non lo **abiliti** tu, uno per uno, dopo aver letto cosa fa e cosa può fare sul tuo computer. In
MdExplorer questo gesto si chiama «Concedi trust».

- Prima dici **di chi sono**: un agente lavora solo per la persona che ne risponde, e senza un responsabile non parte.
- Poi li abiliti dal **registro** (icona delle due persone), leggendo per ognuno una finestra con due blocchi distinti.
- Un blocco è scritto dall'**autore** (non verificato), l'altro lo **calcola l'app**; se la scheda cambia, l'abilitazione **decade**.

## Apri il registro

Clicca l'icona delle due persone, «Città degli agenti». Si apre l'elenco degli agenti scoperti nel progetto. Per
questo caso interessano cinque righe, tutte «Non fidato»:

| Agente | Cosa fa, in una frase |
|---|---|
| `account-manager` | cerca i bandi nuovi e propone il giro su quelli compatibili |
| `responsabile-tecnico` | scrive la scheda di fattibilità tecnica |
| `responsabile-legale` | scrive la scheda contrattuale |
| `responsabile-delivery` | scrive la scheda di team e piano |
| `responsabile-offerta` | mette insieme le tre schede e scrive la sintesi per decidere |

Sotto il nome di ognuno leggi, in arancione, **«Senza responsabile: non parte»**.

## Prima di tutto: di chi sono

Ogni agente lavora per una persona: gira solo sul suo computer, ed è lei a valutare ciò che l'agente scrive. In un'azienda vera i
cinque agenti sarebbero di cinque persone diverse, e ognuna abiliterebbe il suo dal proprio computer. Qui le parti le fai
tutte tu.

![Il registro: gli agenti senza responsabile e il pulsante «Sono tutti miei»](../presentazione/assets/schermate/registro-responsabili.png)

1. In cima al registro leggi chi sei per questo progetto: è la tua **email git**.
2. Sotto, una riga arancione dice che cinque agenti non hanno un responsabile. Clicca **Sono tutti miei**.
3. Ora sotto ogni nome leggi, in verde, **«Risponde a te: lavora su questo computer»**, e compare il pulsante «Concedi trust».

Che cosa è successo: MdExplorer ha scritto cinque righe, con il tuo nome, nel documento
[Chi risponde di quale agente](../gara/responsabilita.md). È un file del progetto, e lo vedi aprirsi dietro la finestra. Finché un
agente non compare lì non parte e non si può abilitare; se fosse di un collega, lavorerebbe sul computer del collega e non sul tuo.

> Il documento ora contiene il tuo nome e la tua email, e risulta «da committare». Nel progetto creato con «Crea progetto demo»
> resta sul tuo computer.

## Che cosa mostra ogni riga

Ogni riga mostra il ruolo, un riassunto di due o tre righe, il **lavoro** dell'agente e gli strumenti dichiarati. Ogni agente
fa un lavoro solo: per questo la sintesi, che prima era un secondo lavoro dell'account manager, ha un agente suo. Gli strumenti che cambiano le
cose (`edit`, `shell`) sono **in rosso**. Gli altri agenti che vedi nell'elenco non fanno parte di questa prova.

## Leggi la finestra di un agente

Su `responsabile-tecnico` clicca **Concedi trust**. Si apre «Concedi il trust a questo agente?», con due blocchi.

**«Che cosa fa»**, con l'etichetta arancione *scritto dall'autore, non verificato*. È il riassunto che l'autore ha
messo nella scheda: ti dice cosa produce e per chi. L'app non lo può controllare, per questo ti dice di leggerlo con
la testa.

**«Cosa può fare sul tuo computer»**, con l'etichetta verde *calcolato dall'app*. Un elenco di sì e di no dedotto dagli
strumenti dichiarati, gli unici che l'app fa rispettare:

| Voce | Per `responsabile-tecnico` |
|---|---|
| Legge i file del progetto | sì |
| Cerca nei documenti del progetto | no |
| Crea e modifica file nel progetto | **sì**, in rosso: *le consegne passano dalla tua approvazione* |
| Esegue comandi sul computer | **no** |
| Può scrivere agli altri agenti e a te | sì |

Sotto, una nota dice che l'app limita comandi e scrittura di file, ma che altri strumenti del motore (per esempio la
rete) dipendono dal motore scelto.

## Perché questa finestra ti serve

Guarda gli strumenti: questo agente **non può eseguire comandi**, e tutto ciò che scrive resta in una copia a parte
finché non lo approvi. Il suo errore peggiore, quindi, è una scheda sbagliata: e quella la leggi tu prima che entri
nel progetto. È per questo che puoi abilitarlo con tranquillità, e che il controllo vero, nel resto del caso, sarà la tua
verifica di ciò che scrive.

Un agente con `shell` sarebbe un'altra storia: potrebbe fare danni **mentre lavora**, prima che tu veda un solo
risultato. La finestra lo scriverebbe in rosso.

## Abilitali

Clicca **Mi fido** e ripeti per gli altri quattro agenti. Quando hai finito la riga di ognuno dice «Fidato» e il pulsante
diventa «Revoca trust».

## Cambia una parola e guarda cosa succede

1. Apri `.github/agents/responsabile-tecnico.agent.md` e, nel riassunto (`summary:`), cambia una parola. Salva.
2. Torna al registro e premi **Aggiorna**.

`responsabile-tecnico` non è più fidato: hai letto una descrizione, ne trovi un'altra, e l'app te lo fa rifare. Vale per
ogni cosa dentro `a2a:` e per gli strumenti (`tools:`): se cambiano, l'abilitazione decade. Se invece cambi il testo
**sotto** il blocco in alto (le istruzioni), resta valida.

Rimetti la parola com'era e abilitalo di nuovo prima di proseguire. Se la riga dice «Non fidato» invece di «decaduto»,
è lo stesso effetto: dipende da chi se n'è accorto per primo.

## E se non succede niente

- **Non vedi i cinque agenti.** Aspetta qualche secondo che il progetto finisca di indicizzare e premi **Aggiorna**.
- **«Concedi trust» non risponde.** Chiudi e riapri il registro.

[Prova 3: avvia il workflow](03-avvia-il-workflow.md) · [Prova 1](01-accendi-la-citta.md) · [Indice della sezione](../README.md)
