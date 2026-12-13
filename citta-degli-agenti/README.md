---
type: Document
title: La città degli agenti
---

# La città degli agenti

## TL;DR

In MdExplorer gli agenti AI possono abitare un progetto, ognuno con un nome, un ruolo e il lavoro di una persona. Questa
sezione ti fa provare **come si lavora con loro**: ogni persona ha il suo agente, l'agente prepara, la persona verifica e
approva; chi lavora dopo chi lo dice il workflow del progetto: lo avvii tu, e gli step li porta MdExplorer. Il caso è una gara d'appalto di un'azienda inventata, Pentagroup.

- Sette prove, in ordine, circa un'ora in tutto (la maggior parte è attesa).
- Gli agenti **scrivono schede**, ma nessuna scheda entra nel progetto senza la tua approvazione.
- Serve un motore AI già configurato (GitHub Copilot, Claude Code, opencode o Codex) e la rete.

## Il caso

Pentagroup riceve un invito a una gara di Nordica Crediti: un capitolato lungo, da leggere con occhi diversi prima di
decidere se partecipare. [La gara di Nordica](gara/README.md) dice chi sono i cinque agenti, cosa fa ciascuno e come gira il lavoro: leggila
prima di cominciare.

## Le presentazioni

- [Un assistente per ogni persona](presentazione/citta-degli-agenti.md): l'idea, in ventuno slide.
- [La gara, passo per passo](presentazione/guida-passo-passo.md): cosa fare e dove cliccare, in tre parti e nove gesti, con le
  schermate dell'app di oggi: la posta a tutto schermo, il documento aperto dalla copia dell'agente, l'archivio.

## Per chi vuole capire cosa c'è sotto

- [La posta degli agenti](guida/la-posta-degli-agenti.md). Dove leggi i messaggi, apri i documenti e approvi il lavoro.
- [Lavorare nella copia di un agente](guida/lavorare-nella-copia-di-un-agente.md). Come correggi tu quello che un agente ha scritto, o la sua scheda per rilanciarlo, prima di approvare.
- [Chi risponde di quale agente](gara/responsabilita.md). La tabella delle responsabilità: un agente lavora solo per la persona
  che ne risponde (o per il team).
- [Come si passano il lavoro](gara/gara.workflow.md). Il workflow della gara: chi parte dopo chi, disegnato da MdExplorer dal
  piano che esegue.
- [Nota tecnica: dove finisce il lavoro degli agenti](guida/nota-tecnica-repository-locale.md). Perché il giro non tocca mai il
  demo pubblico su GitHub.

## Il percorso

| # | Pagina | Cosa provi | Tempo |
|---|---|---|---|
| 1 | [Accendi la città](prove/01-accendi-la-citta.md) | una casella nelle impostazioni, e dove consegnano gli agenti | 3 min |
| 2 | [Abilita gli agenti](prove/02-abilita-gli-agenti.md) | leggi cosa fa e cosa può fare ciascun agente, poi lo abiliti | 7 min |
| 3 | [Avvia il workflow](prove/03-avvia-il-workflow.md) | avvii il workflow con il suo valore iniziale, avvii la ricerca e controlli ciò che propone | 6 min |
| 4 | [Avvia il giro e leggi le schede](prove/04-avvia-il-giro.md) | premi «Avvia il giro», avvii le tre schede (una con un entry point, una con l'avvio automatico), segui il giro e le leggi | 12 min |
| 5 | [Approva, e il giro va avanti](prove/05-approva-e-passa-il-lavoro.md) | approvi tre schede: dopo la terza la sintesi è da avviare, con le schede nell'incarico | 8 min |
| 6 | [La sintesi e la tua decisione](prove/06-la-sintesi-e-la-tua-decisione.md) | correggi una scheda a metà giro, leggi la sintesi, decidi dalla copia del giro | 10 min |
| 7 | [Fine del giro](prove/07-fine-del-giro.md) | porti in `main` le schede corrette e tieni il ramo del giro come ramo del cliente | 4 min |
| 8 | [Chiedi una modifica a giro aperto](prove/08-chiedi-una-modifica.md) | guardi lo step sulla mappa, chiedi una modifica allo step vicino e la vedi valere nel giro in corso | 8 min |

## Prima di cominciare

- Apri questo progetto in MdExplorer. La strada più semplice è **«Crea progetto demo»**: prepara tutto, compreso il
  repository su cui gli agenti consegnano.
- La città è **spenta** finché non la accendi (prova 1). Gli agenti ci sono già, in `.github/agents/`.
- Ogni agente chiama il motore AI scelto per il progetto: l'intero percorso fa una decina di chiamate e consuma un po' del
  tuo abbonamento.
- Se usi opencode, scrivi nella scheda dell'agente anche un modello (`runtime: model:`): senza, il livello gratuito non basta.

## Cosa non vedrai qui

La federazione tra città di persone diverse, la memoria degli agenti e il lavoro di più persone su computer diversi hanno
bisogno di cose che un repository pubblico non può dare (una chiave di stanza, un relay, un componente in più). Si mostrano
dal vivo. In questo caso le cinque persone sono tutte tu.

[Torna all'inizio](../README.md)
