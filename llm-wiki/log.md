# 📜 Operations log

Journal of everything that happens in the wiki, in OKF's `log.md` format. Each line is one event. Existing lines are never changed: entries are only added.

> Format: one heading per day (`## YYYY-MM-DD`, newest first) and under it one line per event, newest first: `* **TYPE** (HH:MM) — description`. The event types are listed in [`CLAUDE.md`](CLAUDE.md).

## 2026-05-10

* **LINT** (15:00) — Weekly lint run. 0 broken links, 0 orphan pages, 0 contradictions. GAP found: the concept page "schema document" is missing (referenced in 4 pages but has no dedicated page). TODO: targeted ingest.
* **DIAGRAM-CREATED** (14:50) `diagrams/sequence-query.md` — Sequence diagram of the query flow.
* **DIAGRAM-CREATED** (14:45) `diagrams/workflow-ingestion.md` — Activity diagram of the ingest flow.
* **DIAGRAM-CREATED** (14:40) `diagrams/use-case.md` — Use case diagram of the LLM Wiki pattern.
* **ENTITY-CREATED** (14:32) `entities/carlo-salaroglio.md` — Entity page for the creator of MdExplorer (mentioned in entities/mdexplorer.md).
* **ENTITY-CREATED** (14:25) `entities/mdexplorer.md` — Entity page for MdExplorer (mentioned in 2 sources, had no dedicated page).
* **INGEST** (14:18) `sources/2026-04-beyond-rag-article` — Added the summary of Plaban Nayak's article. Touched: index.md, concepts/rag-vs-wiki.md (NEW).
* **INGEST** (14:05) `sources/2026-04-karpathy-gist` — Added the summary of Karpathy's gist. Touched: index.md, entities/karpathy.md (NEW), concepts/llm-wiki.md (NEW), concepts/knowledge-compounding.md (NEW).
* **WIKI-INIT** (14:00) — Wiki created. Schema CLAUDE.md v1.0 active.
