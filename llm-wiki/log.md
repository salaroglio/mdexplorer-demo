# 📜 Log delle operazioni

Diario di tutto ciò che succede nel wiki, nel formato `log.md` di OKF. Ogni riga è un evento. Le righe esistenti non si modificano: si aggiunge soltanto.

> Formato: un titolo per giorno (`## AAAA-MM-GG`, il più recente in cima) e sotto una riga per evento, la più recente in cima: `* **TIPO** (HH:MM) — descrizione`. I tipi di evento sono elencati in [`CLAUDE.md`](CLAUDE.md).

## 2026-05-10

* **LINT** (15:00) — Eseguito lint settimanale. 0 link rotti, 0 pagine orfane, 0 contraddizioni. GAP rilevato: manca pagina concept "schema document" (riferito in 4 pagine ma non ha dedicated page). TODO: ingestione mirata.
* **DIAGRAM-CREATED** (14:50) `diagrams/sequence-query.md` — Diagramma sequence del flusso di query.
* **DIAGRAM-CREATED** (14:45) `diagrams/workflow-ingestion.md` — Diagramma activity del flusso di ingest.
* **DIAGRAM-CREATED** (14:40) `diagrams/use-case.md` — Diagramma use case del pattern LLM Wiki.
* **ENTITY-CREATED** (14:32) `entities/carlo-salaroglio.md` — Pagina entità per il creator di MdExplorer (menzionato in entities/mdexplorer.md).
* **ENTITY-CREATED** (14:25) `entities/mdexplorer.md` — Pagina entità per MdExplorer (menzionato in 2 sources, mancava pagina dedicata).
* **INGEST** (14:18) `sources/2026-04-beyond-rag-article` — Aggiunto riassunto dell'articolo di Plaban Nayak. Touched: index.md, concepts/rag-vs-wiki.md (NEW).
* **INGEST** (14:05) `sources/2026-04-karpathy-gist` — Aggiunto riassunto del gist di Karpathy. Touched: index.md, entities/karpathy.md (NEW), concepts/llm-wiki.md (NEW), concepts/knowledge-compounding.md (NEW).
* **WIKI-INIT** (14:00) — Wiki creato. Schema CLAUDE.md v1.0 attivo.
