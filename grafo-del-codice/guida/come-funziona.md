---
type: Document
title: Come funziona il grafo del codice
---

# Come funziona il grafo del codice

## TL;DR

Il grafo del codice nasce in due tempi: un **programma** legge il codice e scrive, per ogni file sorgente, un elenco di
simboli e relazioni, con la riga e con quanto è sicuro di ciascuna; poi **Mark**, l'agente AI, ragiona su quel grafo e,
se glielo chiedi, scrive a che cosa serve ogni file e ogni simbolo, e lo corregge quando gli dici che è sbagliato.
Niente viene inventato: ciò che è nel grafo è stato letto nel codice, e ogni fatto dice da dove viene.

- Il grafo è **deterministico**: stesso codice, stesso grafo. L'AI entra solo dove si ragiona.
- La fonte di verità sono **file di testo nel progetto** (`.mde-code/`), che viaggiano con Git; il database del grafo è un indice.
- Ogni relazione ha un **grado di fiducia**: certa, dedotta o ambigua. Mark lo dice quando risponde.

## Due tempi: il parser e Mark

```plantuml
@startuml
skinparam shadowing false
skinparam defaultFontSize 13
left to right direction

rectangle "Codice sorgente\n(cartella «program»)" as src
rectangle "Estrattore\nRoslyn (C#, VB), PowerShell\no tree-sitter" as ext
file "File del grafo .ast.ttl\nuno per sorgente" as scripts
database "Database del grafo\nun grafo per cartella" as db
rectangle "Vista del grafo\nReport" as view
rectangle "Mark\n20 strumenti" as mark
file "Descrizioni\n.doc.ttl" as doc

src --> ext : legge
ext --> scripts : scrive
scripts --> db : caricati
db --> view
db --> mark : interroga
mark --> doc : «Descrivi con Mark»\ncode_set_description
doc --> db : caricate
@enduml
```

1. **Il parser.** Quando una cartella è segnata come «ambiente di sviluppo» e ha un linguaggio scelto, MdExplorer
   legge i file di quel linguaggio con un estrattore: **Roslyn** per il C# e il Visual Basic .NET (il compilatore stesso,
   che MdExplorer si porta dietro: niente SDK da installare; dal file di progetto, `.csproj` o `.vbproj`, prende lo spazio
   dei nomi, le opzioni e le librerie riferite), il **parser ufficiale di PowerShell** per gli script `.ps1`, anche lui nel
   pacchetto, **tree-sitter** per TypeScript, JavaScript, Python e Java, con una grammatica per linguaggio scaricata al
   primo uso. L'estrattore scrive un **file del grafo** per ogni sorgente, in **Turtle** (il formato standard dei grafi RDF): i
   simboli (classi, interfacce, metodi, proprietà, campi, con i parametri), le relazioni fra loro e la riga in cui stanno.
2. **Il database del grafo.** I file del grafo vengono caricati nel **database del grafo** (Apache Jena Fuseki), che
   MdExplorer avvia da sé, sul tuo computer, senza che tu veda niente. Ogni cartella «program» ha il suo grafo. Da lì leggono la pagina
   «Grafo del codice», il report e gli strumenti di Mark.
3. **Mark.** Nel tab «Mark Agent» l'agente ha una ventina di strumenti per il grafo: dieci per leggerlo e scrivere le
   descrizioni (trova un simbolo, descrivilo, l'outline di un file, i vicini, l'impatto, il cammino, la panoramica,
   l'inventario, dove sta il codice, correggi una descrizione), gli altri per capire com'è fatto e migliorarlo (vedi
   [Come Mark verifica il grafo](come-mark-verifica-il-grafo.md)). Li usa da solo quando la domanda riguarda il codice; dalla pagina del grafo gli si chiede con il tasto
   destro. Con «Descrivi con Mark» legge il codice e scrive a che cosa serve il file e, per ogni simbolo,
   una **descrizione** con il significato dei parametri e del ritorno: finiscono in un secondo file del grafo accanto al primo,
   e nel grafo.

## Cosa c'è nel grafo

| Nodi | Relazioni | Fiducia |
|---|---|---|
| file, classe, interfaccia, record, struct, enum, metodo, costruttore, proprietà, campo, evento, parametro | `contains` (il file contiene la classe, la classe il metodo) · `inherits` · `implements` · `references` (il tipo di un campo, di un parametro, di un ritorno) · `calls` · `instantiates` · `imports` · `reads` e `writes` (le tabelle dell'SQL scritto nel codice) | **extracted**: letto nel codice, senza dubbi · **inferred**: dedotto, per esempio la chiamata su un'interfaccia verso ogni classe che la implementa · **ambiguous**: più candidati e la sola sintassi non sa scegliere · **rule**: aggiunto da una regola che hai approvato |

Un simbolo che non sta nella cartella, come `Console` o `Dictionary`, diventa un **simbolo esterno** con il suo nome:
il grafo sa che è usato, ma non lo descrive. Lo stesso vale per le tabelle e le procedure nominate dall'SQL.

Nel C# e nel Visual Basic ci sono anche:

- **gli eventi**: chi solleva un evento lo chiama, l'evento chiama i suoi gestori (`Handles`, `AddHandler`, `+=`); in VB
  anche il campo `WithEvents`, cioè il controllo di un form o di una pagina, porta al suo gestore;
- **l'SQL scritto nelle stringhe**: il metodo che scrive una query legge (`reads`) le tabelle di `FROM` e `JOIN`, scrive
  (`writes`) quelle di `INSERT`, `UPDATE`, `DELETE`, `MERGE`, chiama le procedure di `BEGIN … END;`, `CALL`, `EXEC`. Conta
  dove la frase è scritta, anche a pezzi, non dove viene eseguita; se il nome della tabella arriva da una variabile, il
  bersaglio è il simbolo esterno `?`. Lo provi nella [prova 6](../prove/06-visual-basic-e-sql.md);
- **i nomi nelle stringhe**, come fatti per le regole: un nome assegnato a una proprietà (`cmd.CommandText = "PKG.PROC"`),
  passato a un costruttore, tenuto in una costante.

Quando nel grafo c'è anche il database, letto da un pacchetto di linguaggio che si dichiara `database: true` (il PL/SQL
della [prova 8](../prove/08-il-codice-e-il-database.md)), le relazioni dell'SQL del codice non restano sui nomi: vanno alle
tabelle e alle procedure vere. MdExplorer le ricollega da solo ogni volta che i file del grafo cambiano (dopo un'analisi del codice,
all'apertura del progetto, dopo un pull), in qualunque ordine si analizzino le cartelle, e lo dice.

Le pagine con un code-behind (ASP.NET Web Forms, [prova 9](../prove/09-le-pagine-web.md)) sono in relazione con la loro classe
C# o Visual Basic: la classe `renders` la pagina, il controllo `calls` il metodo scritto nel suo `OnClick=`, la pagina
`calls` il suo `Page_Load`. La cartella va segnata con tutti e due i linguaggi.

### Perché la fiducia conta

Prendi `ServizioAssistente.Gestisci` nel [programma d'esempio](../esempio/README.md): chiama `_motore.Proponi(ticket)`
su un'interfaccia, `IMotoreRisposte`, che ha due implementazioni. Quale parta davvero lo decide chi costruisce il
servizio, e il codice del metodo non lo dice. Il grafo non sceglie: segna **due** relazioni `calls`, uno per implementazione,
entrambi **inferred**. Quando Mark risponde «lo chiama solo `Gestisci`, ma quale motore parta dipende dal costruttore»,
sta leggendo esattamente quello.

## Dove stanno le cose

| Cosa | Dove | Va su Git? |
|---|---|---|
| la scelta dei linguaggi per cartella | `.development.yml`, voce `folders` | sì: vale per tutto il gruppo di lavoro |
| i file del grafo dell'estrattore | `.mde-code/<cartella>/<file>.ast.ttl` | sì: chi fa `git pull` ha il grafo senza rianalizzare |
| le descrizioni scritte da Mark | `.mde-code/<cartella>/<file>.doc.ttl` | sì, come sopra |
| il report | `.md/codegraph/report.md` | no: si rigenera |
| il database del grafo | nella cartella dati di MdExplorer, fuori dal progetto | no: è un indice, si ricostruisce dai file del grafo |

I file del grafo sono la **verità**: il database si può cancellare e ricostruire da loro. È anche il motivo per cui vanno
committati: un collega che scarica il progetto trova il grafo già pronto, e chi non usa MdExplorer trova comunque un
file di testo leggibile per ogni sorgente, che qualsiasi strumento RDF (Apache Jena, un altro database RDF) sa caricare.

## Che cosa si rilegge, e quando

L'analisi non riparte mai da zero. Se la cartella sta in un repository Git, MdExplorer chiede a Git **quali file sono
cambiati** dall'ultima analisi e rianalizza solo quelli; fuori da Git confronta l'hash di ogni file. Un sorgente
cancellato porta via il suo file del grafo e le sue righe nel grafo. Un estrattore nuovo, cioè una versione nuova di MdExplorer
che legge meglio, non rifà i file del grafo in silenzio: la pagina del grafo e la finestra «Ambiente di sviluppo» dicono
quanti file sono stati letti con la versione precedente, e «Analizza il codice» li rianalizza.

Le descrizioni di Mark seguono la stessa regola: «Descrivi con Mark» chiede all'AI solo i simboli **senza
descrizione, con la firma cambiata o con il corpo cambiato**, e a che cosa serve il file solo quando manca. Rinominare un
parametro fa riscrivere la descrizione di quel metodo, non delle altre cento.

L'ordine viene dal grafo: prima le funzioni che non chiamano niente del programma, poi quelle che chiamano solo funzioni
già descritte, e così via fino in cima. Così Mark descrive una funzione sapendo che cosa fanno quelle che chiama. Se una
richiesta all'LLM non riesce, chi dipende da lei non parte, e l'esecuzione lo dice; «Riprendi» rifà solo quelle. Quando cambia la
descrizione di una funzione chiamata, chi la chiama diventa **«da rivedere»**: non si rifà da solo, lo decidi tu con
«Rivedi anche le N da rivedere».

## Le descrizioni: chi le scrive e chi le corregge

| Cosa | Chi la scrive | Dove si vede |
|---|---|---|
| a che cosa serve un **file**, in una o due frasi | Mark, con «Descrivi con Mark» o dal tasto destro sul file | sotto il file nella pagina del grafo («Scopo dei file»), nel report, negli strumenti `code_outline` e `code_overview` |
| che cosa fa un **simbolo**, che cosa restituisce, le avvertenze | Mark, come sopra, o dal tasto destro sul simbolo | nella scheda del simbolo, in `code_describe`, nella ricerca a testo |
| che cosa rappresenta ogni **parametro** | Mark, come sopra | in `code_describe` |
| i parametri con cui si lancia uno **script** (il `param()` di PowerShell) | Mark, come sopra; lo script stesso non ha una descrizione sua: è quella del file | nella scheda dello script, in «Dettagli», e in `code_describe` |

Una descrizione sbagliata o incompleta la **corregge Mark parlando con te**: «la descrizione di `Gestisci` non dice
che…, sistemala». Mark rilegge il sorgente e usa `code_set_description`; MdExplorer controlla la richiesta (un parametro
che non esiste, una firma vecchia: rifiutati, con il motivo), aggiorna il file del grafo `.doc.ttl` e il grafo. Nessuno
scrive a mano i file del grafo: si rigenerano, e una modifica a mano si perderebbe alla prossima analisi.

Ogni descrizione dice chi l'ha scritta (`writtenBy`: le istruzioni, il motore e il modello, oppure
`code_set_description` per una correzione) e per quale firma, quale corpo e quale contesto (`signatureHash`,
`bodyHash`, `contextHash`). La storia completa, con le versioni precedenti, la tiene Git.

## Cosa il grafo non sa, oggi

- **Il significato, da solo.** Il grafo dice *che* `Gestisci` chiama `Scala`, non *perché*. Il perché lo aggiunge Mark
  con le descrizioni, o lo legge nel sorgente quando risponde.
- **Le letture di un campo dentro un metodo.** `SogliaFiducia` è usata in `Gestisci`, ma la relazione non c'è: il grafo
  registra i tipi dei campi, non chi li legge. Mark lo compensa aprendo il file (lo vedi nella [prova 3](../prove/03-chiedi-a-mark.md)).
- **I linguaggi senza estrattore** (Go e Rust sono in arrivo) e le dipendenze esterne (pacchetti NuGet, npm): restano
  simboli esterni, senza struttura. Un linguaggio che MdExplorer non conosce si può aggiungere con un pacchetto (vedi
  [Come Mark verifica il grafo](come-mark-verifica-il-grafo.md#i-linguaggi-aggiunti-con-il-loro-tbox)).
- **L'SQL fuori dal codice** (file XML, configurazione, il database stesso) e lo schema del database: le tabelle sono
  nomi, senza colonne.
- **Quali relazioni valgono.** Su un progetto grande (PlantUML: 3.662 file Java) un terzo delle relazioni è ambiguo e il
  cammino più corto fra due classi lontane può passare per un `import` comune, che non dice niente. Decidere che cosa
  è conoscenza e che cosa è rumore è il prossimo step di MdExplorer.

[Torna alla sezione](../README.md)
