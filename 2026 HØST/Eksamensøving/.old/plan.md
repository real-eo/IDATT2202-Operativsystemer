# 1. Hva du må kunne

## Modul 1 - Introduksjon (kap. 1)
- [ ] Hva et OS er: **abstraksjon**, **multiplexing**, **isolasjon**
- [ ] Hvorfor isolasjon er nødvendig (buggy/ondsinnet kode skal ikke kunne ta ned systemet)
- [ ] **Policy vs. mekanisme** - hvorfor de skilles
- [ ] OS-strukturer: monolittisk, mikrokjerne, lagdelt, modular, hybrid - fordeler/ulemper

## Modul 2 - Kjernabstraksjonen (kap. 2)
- [ ] Prosessbegrepet, PCB, tilstandene running/ready/blocked
- [ ] **Dual-mode** (ring 0/ring 3), privilegerte instruksjoner
- [ ] Mode transfer: interrupt vs. trap vs. exception
- [ ] Sikker overgang bruker $\rightarrow$ kjerne: egen kernel-stack, trap-tabell, validering, copy-in/copy-out
- [ ] Implementasjon av systemkall (argumenter i registre, returverdi, `sysret`/`iret`)
- [ ] `fork` / `execve` / `exit` / `wait` - presis semantikk
- [ ] **Upcall** (signal, scheduler activations)
- [ ] Boot-sekvens: firmware $\rightarrow$ bootloader $\rightarrow$ kjerne $\rightarrow$ `init`
- [ ] Virtuelle maskiner: trap-and-emulate, sensitive instruksjoner, VT-x/EPT

## Modul 3 - Programmeringsgrensesnittet (kap. 3)
- [ ] Prosesshåndtering: `fork`, `exec`, `wait`, `exit`, `getpid`
- [ ] I/O: fd, `open`/`read`/`write`/`close`/`lseek`/`dup`/`dup2`
- [ ] fd $\rightarrow$ open file description $\rightarrow$ inode (tre nivåer, deling og offset)
- [ ] Shell: fork+exec+wait, pipe, redirection, `waitpid`
- [ ] IPC: pipe, socket, shared memory, message queue, signal - kostnad og farer
- [ ] Hvorfor IPC er dyrt sammenlignet med funksjonskall / tråder

## Modul 4 - Tråder (kap. 4)
- [ ] Tråd vs. prosess: delt vs. privat tilstand
- [ ] **TCB** - hvorfor én per tråd
- [ ] `pthread_create` / `pthread_join` / `pthread_exit` / `pthread_detach`
- [ ] Trådens livssyklus
- [ ] Brukernivå- vs. kjernenivåtråder, mange-til-mange
- [ ] Kooperativ vs. preemptiv tråding
- [ ] Multithreading vs. multiprocessing - når velge hva
- [ ] **Amdahls lov**

## Modul 5 - Synkronisering (kap. 5)
- [ ] Race condition, kritisk seksjon, entry/exit/remainder
- [ ] Tre krav: **mutual exclusion, progress, bounded waiting**
- [ ] Atomiske instruksjoner: test-and-set, exchange, compare-and-swap
- [ ] Spinlock vs. blocking lock - når velge hva
- [ ] Mutex (eierskap)
- [ ] **Condition variables**: wait/signal/broadcast, Mesa-semantikk, `while`-løkke
- [ ] **Semaforer**: P/V, binær vs. tellende
- [ ] Monitor
- [ ] Producer-consumer / bounded buffer (både semaforer og mutex+CV)
- [ ] Readers-writers (tre varianter)
- [ ] Lost wakeup, spurious wakeup, barging
- [ ] Hvorfor semaforer er «harmful» sammenlignet med mutex+CV

## Modul 6 - Multi-objekt synkronisering (kap. 6)
- [ ] Lock contention, cache-line ping-pong, **false sharing**, memory ordering/fences
- [ ] Lock design patterns: grov- vs. finkornet, lock ordering, lock hierarchy
- [ ] **MCS-lock** (FIFO-kø, O(1) per acquisition)
- [ ] **RCU** (read-copy-update, grace period)
- [ ] Deadlock vs. starvation vs. livelock
- [ ] **Coffmans fire betingelser**
- [ ] Prevention / avoidance / detection / recovery
- [ ] Wait-for-graph, reduksjonsalgoritmen, **Banker's algorithm**
- [ ] Priority inversion og priority inheritance

## Modul 7 - Scheduling (kap. 7)
- [ ] Metrikker: response, turnaround, throughput, waiting time, fairness
- [ ] FIFO/FCFS, SJF, STCF, RR, priority, **MLFQ**
- [ ] Når FIFO er optimal, convoy-effekten, kvantumets betydning
- [ ] Multiprosessor: global vs. per-core kø, **work stealing**, cache-affinitet, load balancing
- [ ] Sanntid: Rate Monotonic vs. EDF

## Modul 8 - Adresseoversettelse (kap. 8)
- [ ] Virtuell vs. fysisk adresse, MMU
- [ ] Base-and-bound, segmentering, paging - styrker/svakheter
- [ ] Page table, PTE, flernivåtabell, invertert tabell
- [ ] **TLB**, TLB-flush ved context switch
- [ ] Page fault, demand paging
- [ ] **Copy-on-write**
- [ ] Protection bits, valid/dirty/reference bit
- [ ] ASLR, hvorfor adresse 0 er umappet
- [ ] Regneoppgaver: antall sider, PTE-størrelse, tabellstørrelse

## Modul 9 - Caching og virtuelt minne (kap. 9)
- [ ] Cache-prinsippet, temporær og romlig lokalitet
- [ ] Memory hierarchy
- [ ] Direct-mapped / set-associative / fully associative
- [ ] Replacement: optimal, LRU, FIFO, random, clock
- [ ] Write-through vs. write-back
- [ ] **Belady's anomaly**, stack algorithms
- [ ] Working set, **thrashing**
- [ ] Memory-mapped files, page cache, swap

## Modul 10 - Filsystemer (kap. 10)
- [ ] Designfaktorer: ytelse vs. pålitelighet
- [ ] Metadata, inode, katalog, dentry
- [ ] **FAT**, **FFS/ext4** (cylinder groups, extents, delayed allocation), **NTFS** (MFT, resident/non-resident, runlists)
- [ ] Hard link vs. soft link, lenketall ($2+n$)
- [ ] **Journaling** (write-ahead log, `data=ordered/writeback/journal`)
- [ ] **Copy-on-write** filsystemer (ZFS/btrfs), atomisk rotpeker, sjekksummer, snapshots
- [ ] Crash consistency, fsck, write ordering
- [ ] VFS, page cache, buffer cache
- [ ] Regneoppgaver: metadata-størrelse for store filer, antall I/O-er

## Modul 11 - Lagringssystemer (kap. 11)
- [ ] Disk-geometri: seek, rotational latency ($\frac{60}{2\cdot\text{RPM}}$), transfer
- [ ] Disk scheduling: FCFS, SSTF, SCAN, C-SCAN
- [ ] **RAID 0/1/4/5/6**, paritet, write hole
- [ ] Flash/SSD: erase blocks, FTL, wear leveling, **write amplification**, TRIM

## Modul 12 - Sikkerhet (Hailperin kap. 11)
- [ ] Autentisering vs. autorisasjon
- [ ] Passord: salt, rainbow tables, treg KDF (bcrypt/scrypt/Argon2), pepper
- [ ] **Setuid**, effektiv UID, `/etc/shadow`, risikoen med setuid-programmer
- [ ] Access control: ACL vs. capabilities, DAC vs. MAC
- [ ] **Buffer overflow**, `gets` vs. `fgets`, canary, NX, ASLR, ROP
- [ ] **TOCTOU**, confused deputy
- [ ] Minste privilegium, **TCB**, mikrokjerne-sikkerhet
- [ ] Krypto: symmetrisk/asymmetrisk, hash, MAC, digital signatur, TLS
- [ ] DoS/DDoS, malware, sandboxing

---

# 2. Begreper og definisjoner

### Grunnbegreper
| Begrep | Definisjon |
|---|---|
| **Operativsystem** | Programvare som abstraherer maskinvaren, multiplexer ressurser og isolerer prosesser |
| **Kjerne (kernel)** | Den delen som kjører i kernel mode med full maskinvaretilgang |
| **Policy vs. mekanisme** | *Hva* skal gjøres vs. *hvordan* det gjøres |
| **TCB** | Trusted Computing Base - all kode/maskinvare som må være korrekt for at sikkerheten holder |
| **Systemkall** | Trap til kjernen for en privilegert tjeneste (`read`, `fork`, `mmap`) |
| **Upcall** | Kall fra kjernen inn i brukerkode (signal, scheduler activation) |
| **Trap** | Synkron overgang til kjernen initiert av programmet |
| **Interrupt** | Asynkron maskinvarehendelse (timer, disk, nett) |
| **Exception** | Synkron feil i en instruksjon (page fault, divide by zero) |
| **Dual-mode** | CPU har minst to privilegenivåer (ring 0 = kjerne, ring 3 = bruker) |
| **Privilegert instruksjon** | Instruksjon som bare kan kjøres i kernel mode (I/O, CR3, `hlt`, `iret`) |

### Prosesser og tråder
| Begrep | Definisjon |
|---|---|
| **Prosess** | Program i kjøring med eget adresserom og egne ressurser |
| **Tråd** | Utførelsesenhet i en prosess; deler adresserom, har egen stack og registre |
| **PCB** | Process Control Block - kjernens datastruktur for en prosess |
| **TCB** | Thread Control Block - per-tråd kjøretilstand (PC, SP, registre, prioritet) |
| **Context switch** | Lagre/gjenopprette kjøretilstand for å bytte tråd/prosess |
| **Running / Ready / Blocked** | Kjører nå / kan kjøre / venter på hendelse |
| **Zombie** | Terminert prosess som ikke er reapet av forelderen |
| **Orphan** | Prosess hvis forelder har terminert; adopteres av `init` |
| **fork** | Lager en kopi av prosessen (COW); returnerer 0 i barn, PID i forelder |
| **exec** | Erstatter prosessens program og adresserom |
| **Copy-on-write** | Sider deles read-only til noen skriver; da kopieres de |
| **Kooperativ tråding** | Tråden gir fra seg CPU-en frivillig (`yield`) |
| **Preemptiv tråding** | OS-et kan avbryte tråden når som helst (timer) |
| **Amdahls lov** | $S=\frac{1}{(1-p)+p/N}$ - seriell andel setter taket |

### Synkronisering
| Begrep | Definisjon |
|---|---|
| **Race condition** | Korrektheten avhenger av timingen av samtidige tilganger til delt tilstand |
| **Kritisk seksjon** | Kode som aksesserer delt ressurs og må kjøres av maks én om gangen |
| **Mutual exclusion** | Maks én tråd inne i den kritiske seksjonen |
| **Progress** | Er seksjonen ledig, må en ventende kunne komme inn |
| **Bounded waiting** | Ingen tråd kan sulte |
| **Atomisk operasjon** | Udelelig read-modify-write (test-and-set, CAS, exchange) |
| **Spinlock** | Lås som busy-waiter med atomisk test |
| **Busy waiting** | Tråden spinner i running-tilstand og brenner CPU |
| **Blocking lock** | Tråden settes i blocked og vekkes ved frigivelse |
| **Mutex** | Gjensidig utelukkelseslås med eierskap |
| **Condition variable** | Venteobjekt for «predikat blir sant»; brukes med mutex |
| **Mesa-semantikk** | `signal` er et hint; den vekkede må re-teste predikatet (`while`) |
| **Hoare-semantikk** | Den vekkede tråden får kjøre umiddelbart |
| **Lost wakeup** | Signal sendes mellom predikatsjekk og `wait` og går tapt |
| **Spurious wakeup** | `wait` returnerer uten at noen signaliserte |
| **Semafor** | Teller med atomiske P (wait) og V (post) |
| **Binær semafor** | Semafor med verdi 0/1 - mutex uten eierskap |
| **Monitor** | Mutex + CV-er + delt tilstand innkapslet |
| **Readers-writers** | Mange lesere eller én skriver |
| **Barging** | En ny tråd tar låsen foran en som nettopp ble vekket |
| **False sharing** | To variabler på samme cache-linje gir coherence-trafikk uten logisk deling |
| **MCS-lock** | Købasert spinlock, FIFO, O(1) coherence-trafikk |
| **RCU** | Read-copy-update: lesere låser ikke, skrivere kopierer og publiserer atomisk |

### Deadlock
| Begrep | Definisjon |
|---|---|
| **Deadlock** | Syklisk venting der ingen kan komme videre uten inngripen |
| **Starvation** | Ubestemt utsettelse; systemet gjør fremgang, ikke prosessen |
| **Livelock** | Prosessene kjører og endrer tilstand, men gjør ingen reell fremgang |
| **Coffmans betingelser** | Mutual exclusion, hold-and-wait, no preemption, circular wait |
| **Prevention** | Fjern én betingelse strukturelt (f.eks. låserekkefølge) |
| **Avoidance** | Nekt forespørsler som fører til usikker tilstand (Banker's) |
| **Detection** | Oppdag deadlock etterpå (wait-for-graph, reduksjon) |
| **Safe state** | Det finnes en sekvens der alle prosesser kan fullføre |
| **Priority inversion** | Høy prioritet blokkeres indirekte av lav via en mellomprioritert |
| **Priority inheritance** | Lav tråd arver høy prioritet mens den holder låsen |

### Scheduling
| Begrep | Definisjon |
|---|---|
| **Response time** | Tid fra jobben er klar til første CPU-tildeling |
| **Turnaround time** | Tid fra innlevering til fullføring |
| **Throughput** | Fullførte jobber per tidsenhet |
| **Quantum / time slice** | Hvor lenge en jobb får kjøre før preemption |
| **FIFO/FCFS** | Kjører i ankomstorden, ikke-preemptivt |
| **SJF** | Korteste jobb først; optimal for response når alle er tilgjengelige |
| **STCF** | Preemptiv SJF; optimal for turnaround |
| **Round Robin** | Roterer med fast kvantum; god respons, dårlig turnaround |
| **MLFQ** | Flere prioritetskøer med demotering og aging |
| **Convoy-effekt** | Lang jobb foran korte forsinker alle |
| **Work stealing** | Ledig kjerne stjeler fra halen av en annens deque |
| **Cache affinity** | Tråden bør kjøre på samme kjerne som sist |
| **EDF** | Earliest Deadline First - dynamisk, optimal ved utnyttelse ≤ 1 |
| **Rate Monotonic** | Kortest periode = høyest prioritet, statisk |

### Minne
| Begrep | Definisjon |
|---|---|
| **MMU** | Maskinvaren som oversetter virtuelle til fysiske adresser |
| **Base-and-bound** | Enkelt (base, bound)-par per prosess |
| **Segmentering** | Variable segmenter med (base, limit) |
| **Paging** | Faste sider og rammer; page table mapper |
| **PTE** | Page Table Entry - rammenummer + flagg (valid, dirty, accessed, protection) |
| **Flernivå page table** | Tretabell som bare allokerer brukte deler |
| **Invertert page table** | Én oppføring per fysisk ramme, hashet |
| **TLB** | Cache for adresseoversettelser |
| **Page fault** | Siden er ikke i minnet; trap til kjernen |
| **Demand paging** | Sider lastes først ved første tilgang |
| **Intern fragmentering** | Siste side er delvis ubrukt |
| **Ekstern fragmentering** | Ledig minne finnes, men ikke kontinuerlig |
| **ASLR** | Randomisering av adresseromslayout |
| **Working set** | Sidene referert i siste tidsvindu $\Delta$ |
| **Thrashing** | Sum working sets > fysisk minne; all tid går til paging |
| **Belady's anomaly** | Flere rammer gir flere page faults (FIFO) |
| **Stack algorithm** | Sidene med $N$ rammer er delmengde av sidene med $N+1$ (LRU) |
| **Write-through / write-back** | Skriv til alle nivåer / skriv bare til cache og merk dirty |

### Filsystemer og lagring
| Begrep | Definisjon |
|---|---|
| **Inode** | Metadata + blokkpekere for en fil; navnet ligger i katalogen |
| **Dentry** | Katalogoppføring: navn $\rightarrow$ inodenummer |
| **Hard link** | Katalogoppføring mot samme inode; deler data, øker lenketall |
| **Soft link** | Egen fil med en stistreng som innhold |
| **Lenketall** | Antall katalogoppføringer mot inoden; katalog = $2+n$ |
| **FAT** | Tabell med én oppføring per klynge, lenket liste |
| **FFS** | Cylinder groups, inoder, bitmaps, indirekte blokker, lokalitet |
| **Extent** | Beskrivelse av en sammenhengende kjøring (logisk, lengde, fysisk) |
| **NTFS MFT** | Master File Table med attributter, resident eller non-resident |
| **Runlist** | Liste av (VCN, LCN, lengde) for non-resident attributt |
| **Journaling** | Write-ahead log; redo/undo ved oppstart |
| **Copy-on-write FS** | Skriv aldri på stedet; atomisk rotpeker, sjekksummer, snapshots |
| **fsck** | Konsistenssjekk av filsystemet |
| **VFS** | Felles grensesnitt over ulike filsystemer |
| **Page cache** | Kjernens cache av filsider |
| **RAID 0/1/5/6** | Striping / speiling / distribuert paritet / dobbel paritet |
| **Write hole** | Avbrutt stripeoppdatering gir inkonsistent paritet |
| **FTL** | Flash Translation Layer - logisk $\rightarrow$ fysisk mapping på SSD |
| **Wear leveling** | Sprer skrivinger over flash-blokker |
| **Write amplification** | Fysisk skrevne bytes / logisk skrevne bytes |

### Sikkerhet
| Begrep | Definisjon |
|---|---|
| **Autentisering** | Bevise identitet |
| **Autorisasjon** | Avgjøre hva identiteten har lov til |
| **Salt** | Unik tilfeldig verdi per passordhash; hindrer rainbow tables |
| **KDF** | Key derivation function; bevisst treg (bcrypt, scrypt, Argon2) |
| **Setuid** | Kjør med filens eier som effektiv UID |
| **ACL** | Access Control List - hvem har hvilke rettigheter til objektet |
| **Capability** | Uforfalskbar billett til et objekt |
| **DAC / MAC** | Eier bestemmer / systempolitikk bestemmer |
| **Buffer overflow** | Skriving forbi buffergrensen; overskriver returadresse |
| **Stack canary** | Vaktverdi som oppdager overskriving før retur |
| **NX/DEP** | Sider kan merkes ikke-kjørbare |
| **ROP** | Return-oriented programming - gjenbruker eksisterende kode |
| **TOCTOU** | Time-of-check to time-of-use - tilstand endres mellom sjekk og bruk |
| **Confused deputy** | Privilegert program lures til å bruke sin rettighet for angriperen |
| **Minste privilegium** | Hver komponent har bare nødvendige rettigheter |

---

# 3. 100 spørsmål med svar

## Del 1 - Introduksjon og OS-struktur (1-5)

**1. Hva er et operativsystem, og hvilke tre hovedoppgaver har det?**
Et OS ligger mellom applikasjonene og maskinvaren. Det (1) **abstraherer** maskinvaren til et enklere grensesnitt (prosesser, filer, sockets), (2) **multiplexer** fysiske ressurser (CPU, minne, disk, nett) mellom mange prosesser og brukere, og (3) **isolerer** prosesser fra hverandre og fra kjernen, slik at en feil eller ondsinnet prosess ikke kan ødelegge resten.

**2. Hva er forskjellen mellom policy og mekanisme?**
Mekanisme er *hvordan* noe gjøres (f.eks. hvordan en context switch utføres); policy er *hva* som skal gjøres (hvilken tråd som skal kjøre). Å skille dem gjør kjernen fleksibel: samme mekanisme kan tjene ulike policyer, og policyen kan endres uten å endre kjernen.

**3. Hva kjennetegner en monolittisk kjerne?**
Hele OS-et - scheduler, minnehåndtering, filsystemer, drivere, nettstack - kjører i kernel mode i ett adresserom. Det gir høy ytelse (funksjonskall i stedet for IPC), men stor TCB og dårlig feilisolasjon: en bug i en driver kan ta ned hele maskinen. Linux og Windows er monolittiske (Windows mer hybrid).

**4. Hva kjennetegner en mikrokjerne?**
Bare minimal mekanisme - adresseromsstyring, trådscheduling og IPC - ligger i kernel mode. Drivere, filsystemer og nettstack kjører som uprivilegerte brukerprosesser som snakker med kjernen via IPC. Det gir liten TCB, feilisolasjon og mulighet for formell verifisering (seL4), men historisk høyere IPC-kostnad.

**5. Hva er en virtuell maskin, og hva er en hypervisor?**
En VM er en emulert maskin som kjører et helt OS. Hypervisoren (VMM) multiplexer den fysiske maskinen mellom flere VM-er. Type 1 kjører direkte på maskinvaren (ESXi, Xen, KVM); type 2 kjører som applikasjon på et verts-OS (VirtualBox). Virtualisering krever trap-and-emulate av sensitive instruksjoner, eller maskinvarestøtte (VT-x/AMD-V) med to nivåer page tables (EPT/NPT).

## Del 2 - Kjernabstraksjonen (6-14)

**6. Hva er en prosess?**
En instans av et program i kjøring. Den består av et adresserom (text, data, bss, heap, stack), en eller flere tråder med hver sin kjøretilstand, og kjerneressurser som filbeskrivelser, UID/GID og signalmasker. Prosessen er både en **beskyttelsesenhet** og en **scheduling-enhet**.

**7. Hva ligger i en PCB?**
Prosess-ID, foreldre-ID, tilstand (running/ready/blocked/zombie), lagret CPU-kontekst (PC, SP, registre), peker til adresserommet (page table), åpne filbeskrivelser, UID/GID, signalhandlere og -masker, scheduling-info (prioritet, CPU-tid) og en liste over TCB-er.

**8. Hva er forskjellen på running, ready og blocked?**
Running = kjører på en CPU nå. Ready = kunne kjørt, men venter på scheduler. Blocked = kan ikke kjøre før en hendelse inntreffer (I/O ferdig, lås frigitt, signal). Overgangen running $\rightarrow$ blocked er alltid initiert av prosessen selv (systemkall); running $\rightarrow$ ready er typisk en timer-interrupt (preemption).

**9. Hva er dual-mode operation, og hvorfor trengs det?**
CPU-en har minst to privilegenivåer (x86-64: ring 0 = kjerne, ring 3 = bruker). I kernel mode er alle instruksjoner tillatt, inkludert privilegerte (I/O, endre CR3, maskere interrupts, endre privilegenivå). I user mode gir et forsøk på en privilegert instruksjon en general protection fault. Det gir **beskyttelse** (kan ikke lese andres minne), **kontroll** (alt privilegert må gå via systemkall som kjernen validerer) og **stabilitet** (en bug kan bare krasje prosessen selv).

**10. Hva er forskjellen på interrupt, trap og exception?**
**Interrupt** er asynkront og kommer fra maskinvaren (timer, disk, nett) - ikke relatert til instruksjonen som kjører. **Trap** er synkront og initiert av programmet, typisk et systemkall (`syscall`). **Exception** er synkront og forårsaket av en feil i instruksjonen (page fault, divide by zero, illegal instruction). Alle tre overfører kontrollen til kjernen via trap-tabellen, men bare trap og exception er knyttet til en bestemt instruksjon.

**11. Hvordan implementeres en sikker overgang fra bruker til kjerne?**
Maskinvaren bytter til kernel mode, lagrer PC/SP/flags og hopper til en adresse fra trap-tabellen (som bare kjernen har satt opp). Kjernen bytter til en egen kernel-stack (brukerens stack er utrygg), lagrer brukerregistrene og validerer systemkallnummeret mot en tabell. Argumentene må valideres: pekere fra brukeren kan ikke derefereres direkte - kjernen bruker copy-in/copy-out (`copy_from_user`) som sjekker at adressen ligger i brukerens adresserom og håndterer page faults. Retur skjer med en privilegert returinstruksjon (`sysret`/`iret`) som gjenoppretter brukerkonteksten og senker privileget.

**12. Hva er en upcall?**
Et kall fra kjernen inn i brukerkode - motsatt av et systemkall. Det brukes når kjernen må varsle prosessen om en hendelse den ikke kan håndtere selv, f.eks. et signal (SIGSEGV, SIGALRM) eller scheduler activations. Kjernen setter opp brukerens stack og PC slik at prosessen begynner i signalhandleren når den returnerer til user mode.

**13. Hva skjer steg for steg når et program startes med `execve`?**
(1) Kjernen validerer filformatet (ELF, ellers `ENOEXEC`). (2) Den river ned det gamle adresserommet fra `fork` og lager et nytt: ny page table, `PT_LOAD`-segmentene (.text, .data, .bss) mappes lazy via demand paging. (3) For dynamisk lenkede binærer mappes interpreteren fra `PT_INTERP` (`ld-linux.so`). (4) Brukerstacken settes opp med `argc`, `argv[]`, `envp[]` og auxiliary vector, og PC settes til entry point (`_start`, som kaller `main`). (5) Retur til user mode med `sysret`/`iret`. PID, åpne filbeskrivelser (uten `CLOEXEC`) og signalmasker beholdes.

**14. Hva skjer under boot av en kjerne?**
Maskinvaren starter i firmware (BIOS eller UEFI), som initialiserer minimalt og laster bootloaderen. Bootloaderen (GRUB, systemd-boot) leser kjernelbildet fra disk, setter opp en midlertidig page table og hopper til kjernens entry point. Kjernen initialiserer trap-tabellen, MMU, scheduler og drivere (via device tree eller ACPI), monterer rotfilsystemet og starter den første brukerprosessen (`init`/systemd, PID 1), som starter tjenester og login.

## Del 3 - Programmeringsgrensesnittet og IPC (15-24)

**15. Hva gjør `fork()`, og hva returnerer den?**
`fork()` lager en ny prosess som er en nesten eksakt kopi av forelderen: samme adresserom (kopiert med copy-on-write), samme åpne filbeskrivelser (delt open file description, så filoffset deles) og samme signalhandlere. Den returnerer **0 i barnet**, **barnets PID i forelderen** og **-1 ved feil**. Rekkefølgen mellom forelder og barn er ikke deterministisk.

**16. Hva gjør `exec`-familien, og hva bevares?**
`execve(path, argv, envp)` erstatter prosessens adresserom og program med et nytt program fra disk. PID, foreldre, prioritet og åpne filbeskrivelser (med mindre `FD_CLOEXEC` er satt) bevares; adresserom, heap, stack, signalhandlere (tilbake til default) og minne-mapninger forsvinner. Ved suksess returnerer `exec` aldri.

**17. Hva er en zombie og en orphan?**
En **zombie** er en prosess som har terminert, men som ikke er «reapet» av forelderen med `wait()`; den ligger igjen i proc-tabellen med exit-status. En **orphan** er en prosess hvis forelder har terminert; den adopteres av `init`/systemd (PID 1), som reaper den.

**18. Hva er forskjellen på fd, open file description og inode?**
En **filbeskrivelse (fd)** er et lite heltall som indekserer prosessens fd-tabell. Oppføringen peker til en **open file description** i kjernen, som holder filoffset, tilgangsmodus og status-flagg. Den peker igjen til **inoden**, som er filens metadata og blokkpekere på disk. `fork` deler open file description (delt offset); `dup` lager en ny fd mot samme description; to separate `open` gir to descriptions med hvert sitt offset.

**19. Hvordan implementerer en shell en pipeline som `ls | grep .c`?**
Shell kaller `pipe()` og får to fd-er. For hver kommando: `fork()`, i barnet `dup2()` write-enden til stdout (for `ls`) eller read-enden til stdin (for `grep`), lukk de ubrukte endene, og `execve()`. Forelderen lukker begge endene og `waitpid()`-er på begge barna. Kjernen kopierer bytes gjennom pipe-bufferen, og `grep` får EOF når alle write-ender er lukket.

**20. Hva er forskjellen på en pipe og en socket?**
En pipe er en envegs byte-strøm mellom beslektede prosesser på samme maskin, med en kjernepuffer (typisk 64 KiB på Linux). En socket er et tovegs endepunkt adressert med (IP, port) eller en UNIX-domain path, kan brukes mellom ubeslektede prosesser og over nett, og har egne send- og receive-buffere. Begge er byte-strømmer uten meldingsgrenser (med mindre man bruker `SOCK_DGRAM`/`SOCK_SEQPACKET`).

**21. Hva er shared memory, og hvilket ansvar følger med?**
`shmget`/`shmat` eller `mmap(MAP_SHARED)` mapper de samme fysiske sidene inn i to eller flere adresserom, slik at prosessene leser og skriver de samme bytene uten kopiering. Det er den raskeste IPC-formen, men kjernen gir ingen rekkefølge eller gjensidig utelukkelse - prosessene må selv bruke semaforer/mutexer. Det bryter også med isolasjonen: en bug i den ene prosessen korrumperer den andres data.

**22. Hvorfor er IPC dyrere enn et funksjonskall?**
Hvert `read`/`write` er et systemkall: mode-bytte, lagring/gjenoppretting av kontekst, validering av argumenter og en kopi mellom bruker- og kjernerom. I tillegg kommer blokkering/vekking (to context switches) når bufferen er tom eller full. Et funksjonskall er bare et hopp på noen nanosekunder; et systemkall koster typisk hundrevis av nanosekunder til et par mikrosekunder.

**23. Hva er et signal, og hvilke signaler kan ikke fanges?**
Et signal er en asynkron varsling fra kjernen eller en annen prosess (SIGINT, SIGTERM, SIGSEGV, SIGCHLD). Prosessen kan installere en handler, ignorere det (der det er tillatt) eller bruke default (terminate/core dump/ignore). **`SIGKILL` og `SIGSTOP`** kan verken fanges, ignoreres eller blokkeres - de gir administratoren en garantert utvei.

**24. Hva er forskjellen på en blokkert og en avbrutt systemkall?**
En **blokkert** systemkall venter på en hendelse (f.eks. `read` på en tom pipe) og vekkes når den inntreffer. En **avbrutt** systemkall returnerer `-1` med `errno = EINTR` fordi et signal ble levert mens prosessen ventet; programmet må da typisk prøve på nytt (eller bruke `SA_RESTART`).

## Del 4 - Tråder (25-33)

**25. Hva er forskjellen på en prosess og en tråd?**
En prosess har eget adresserom og egne ressurser; en tråd er en utførelsesenhet inne i en prosess. Tråder i samme prosess deler adresserom, heap, globale variabler og åpne filer, men har hver sin stack, registre, PC og scheduling-tilstand. Derfor er kommunikasjon mellom tråder billig (delt minne), men en bug i én tråd kan ødelegge for alle. Prosesser er isolerte og må bruke IPC.

**26. Hvorfor trengs en TCB per tråd?**
Fordi hver tråd er en egen scheduling-enhet med privat kjøretilstand. TCB-en lagrer CPU-kontekst (PC, SP, registre), tilstand (running/ready/blocked), prioritet, stack-peker og per-tråd kjernedata (signalmaske, thread ID). Ved context switch lagres den utgående trådens registre i dens TCB og den innkommendes gjenopprettes. Uten TCB-er ville trådene overskrevet hverandres tilstand.

**27. Hva er forskjellen på kooperativ og preemptiv tråding?**
**Kooperativ:** tråden kjører til den selv gir fra seg CPU-en (`yield()`, blokkering på I/O eller lås). Billig, men en tråd som ikke yielder kan sulte alle andre. **Preemptiv:** OS-et kan avbryte når som helst, typisk ved timer-interrupt når kvantumet er brukt opp eller en høyere prioritert tråd blir klar. Krever eksplisitt synkronisering fordi byttet kan skje midt i en delt oppdatering.

**28. Hva gjør `pthread_create`, `pthread_join` og `pthread_exit`?**
`pthread_create(&tid, attr, start_routine, arg)` gjør en ny tråd klar til å begynne i `start_routine(arg)`. `pthread_join(tid, &retval)` blokkerer til tråden terminerer, henter returverdien og frigjør trådens ressurser (stack, TCB). `pthread_exit(retval)` terminerer den kallende tråden og leverer returverdien til den som joiner. En tråd som terminerer uten å bli joinet blir en zombie-tråd.

**29. Hva er trådens livssyklus?**
Ready $\rightarrow$ Running (scheduler velger den) $\rightarrow$ Blocked (venter på I/O, lås, CV) $\rightarrow$ Ready (hendelsen inntraff) $\rightarrow$ Running $\rightarrow$ Terminated. I tillegg kan Running $\rightarrow$ Ready skje ved preemption. En terminert tråd er ikke lenger schedulérbar, men ressursene frigjøres først ved join (eller detach).

**30. Hva er forskjellen på brukernivå- og kjernenivåtråder?**
**Brukernivåtråder** schedules av et bibliotek i brukerrommet uten kjernens viten; bytte er billig (ingen mode switch), men en blokkerende systemkall blokkerer hele prosessen, og trådene kan ikke kjøre parallelt på flere kjerner. **Kjernenivåtråder** er synlige for kjernen og schedules individuelt; de kan kjøre parallelt og blokkere uavhengig, men bytte koster et systemkall. Mange-til-mange (scheduler activations) kombinerer begge.

**31. Når bør man velge multithreading fremfor multiprocessing?**
**Tråder** når oppgavene må dele mye tilstand og kommunisere tett (spill: rendering, fysikk, input; servere med delt cache), fordi delt minne er billig. **Prosesser** når oppgavene er uavhengige, CPU-bundne eller krever feil-/sikkerhetsisolasjon (web-server med worker-prosesser, vitenskapelige beregninger, robotikk der en krasjet driver ikke skal ta ned motorstyringen).

**32. Hva sier Amdahls lov?**
Speedup med $N$ prosessorer når en andel $p$ kan parallelliseres er $S = \frac{1}{(1-p) + p/N}$. Grensen når $N \to \infty$ er $\frac{1}{1-p}$, så den serielle delen setter et hardt tak. Med 10 % seriell kode er maksimal speedup 10× uansett hvor mange kjerner man har.

**33. Hva er en context switch, og hva koster den?**
Lagring av den kjørende trådens/prosessens kontekst (registre, PC, SP, FPU-tilstand) og gjenoppretting av en annens. Direkte kostnad er noen hundre instruksjoner; indirekte kostnad er at cache og TLB blir kalde (spesielt ved prosessbytte, som også bytter page table og dermed flusher TLB). Derfor er trådbytte billigere enn prosessbytte.

## Del 5 - Synkronisering (34-47)

**34. Hva er en race condition?**
En situasjon der programmets korrekthet avhenger av den relative rekkefølgen av samtidige tilganger til delt tilstand, der minst én er en skriving. `counter++` er tre instruksjoner (load, add, store), og scheduler kan bytte mellom dem, så to tråder kan begge lese samme verdi og én oppdatering går tapt.

**35. Hva er en kritisk seksjon, og hvilke tre krav stilles til en løsning?**
Kode som aksesserer en delt ressurs og derfor ikke kan kjøres av mer enn én tråd/prosess samtidig. Kravene er: (1) **mutual exclusion** - maks én inne om gangen; (2) **progress** - hvis seksjonen er ledig, må en ventende kunne komme inn, og valget kan ikke utsettes på ubestemt tid av tråder i remainder; (3) **bounded waiting** - ingen tråd kan sulte.

**36. Kan en prosess avbrytes inne i en kritisk seksjon?**
Ja. Kritisk seksjon er en software-konvensjon; CPU-en vet ikke om den. Timer-interrupt, page fault, I/O-fullføring eller preemption kan skje ved enhver instruksjonsgrense. Derfor må seksjonen beskyttes av en atomisk protokoll (lås), ikke av antakelsen om at den kjører uforstyrret. Eneste måte å faktisk hindre avbrudd er å maskere interrupts, som bare virker på en enkeltkjerne og ødelegger responsiviteten.

**37. Hva er en spinlock, og når er den riktig valg?**
En lås der ventende tråder busy-waiter: de looper og tester låsordet med en atomisk read-modify-write (test-and-set, exchange, CAS) til de får den. Den er billig når kritisk seksjon er kortere enn to context switches, og den er eneste alternativ der man ikke kan sove (interrupt-handlere, scheduler, mens man holder en annen lås). Feil valg ved lange ventetider og på enkeltkjerne uten preemption (da deadlocker den).

**38. Hva er forskjellen på busy waiting og blocking?**
**Busy waiting** holder tråden i running-tilstand og brenner CPU i en løkke; latensen er minimal (ingen context switch), men CPU sløses bort. **Blocking** gir fra seg CPU-en: tråden settes i blocked, fjernes fra ready-køen og vekkes av en wakeup når låsen frigis. Ingen CPU sløses uansett ventetid, men det koster to context switches og to kjernelinnganger. Tommelfingerregel: spin hvis forventet ventetid < kostnaden ved context switch og en kjerne er ledig; ellers blokker.

**39. Hva er en mutex, og hvordan skiller den seg fra en spinlock?**
En mutex er en gjensidig utelukkelseslås som **blokkerer** (sover) når den er tatt, i stedet for å spinne. Den har **eierskap**: bare tråden som låste den kan låse den opp (i motsetning til en semafor). Implementasjoner er ofte adaptive: spinner kort, blokkerer deretter (futex på Linux).

**40. Hva er en condition variable, og hvorfor må den brukes med en mutex?**
En CV lar en tråd vente på at et predikat blir sann, uten å spinne. `wait(cv, mutex)` frigir mutexen og blokkerer **atomisk**, og tar mutexen tilbake ved oppvåkning; `signal(cv)` vekker én ventende, `broadcast(cv)` vekker alle. Mutexen trengs fordi predikatet er delt tilstand: uten den kunne en signalering mellom sjekk og wait gått tapt (lost wakeup), og predikatet kunne endres mens man tester det.

**41. Hva er Mesa-semantikk, og hvorfor bruker man `while` rundt `wait`?**
Under Mesa-semantikk (det POSIX og de fleste systemer bruker) er `signal` bare et hint: den vekkede tråden må konkurrere på nytt om mutexen, og predikatet kan ha blitt usant igjen (barging, spurious wakeup). Derfor skriver man alltid `while (!predicate) cond_wait(...)`, aldri `if`. Hoare-semantikk, der den vekkede tråden får kjøre umiddelbart, er lettere å resonnere om, men vanskeligere å implementere effektivt.

**42. Hva er en semafor, og hva betyr P og V?**
En semafor er en heltallsvariabel med to atomiske operasjoner: **P**/`wait`/`sem_wait` dekrementerer og blokkerer hvis verdien ville blitt negativ; **V**/`signal`/`sem_post` inkrementerer og vekker en ventende. En binær semafor (0/1) er en mutex uten eierskap; en tellende semafor brukes til å telle ledige ressurser (f.eks. plasser i en buffer).

**43. Hvordan løser man producer-consumer med semaforer?**
Tre semaforer: `empty = N` (ledige plasser), `full = 0` (fylte plasser), `mutex = 1` (bufferet). Produsent: `P(empty); P(mutex); put(); V(mutex); V(full);`. Konsument: `P(full); P(mutex); get(); V(mutex); V(empty);`. Rekkefølgen er kritisk: tar man `mutex` før `empty`/`full`, deadlocker man når bufferen er full/tom.

**44. Hva er problemet med semaforer sammenlignet med mutex + CV?**
Semaforer er ikke strukturerte: de har ikke eierskap, de kan brukes både til mutual exclusion og til signalering, og `V` kan kalles av en annen tråd enn den som kalte `P`. Det gjør programmer vanskelige å lese og lette å få feil (glemt `V`, feil rekkefølge, deadlock). Anderson & Dahlin argumenterer i «Semaphores considered harmful» for at mutex + CV (monitorer) er tryggere fordi de skiller de to bruksområdene og gir eierskap.

**45. Hva er en monitor?**
En abstraksjon som kombinerer en mutex og en eller flere condition variables med delt tilstand: bare én tråd kan være inne i monitoren om gangen, og venting skjer på CV-er inne i monitoren. Java `synchronized` og `wait`/`notify` er en monitor. Det gir innkapsling og gjør det vanskeligere å glemme låsen.

**46. Hva er readers-writers-problemet, og hva er de tre variantene?**
Flere lesere kan lese samtidig, men en skriver må ha eksklusiv tilgang. **Første variant** (readers preference) gir lesere prioritet - skrivere kan sulte. **Andre variant** (writers preference) gir skrivere prioritet - lesere kan sulte. **Tredje variant** gir FIFO-rettferdighet. Løsningen bruker en mutex for lesertelleren, en «turnstile»-semafor for å blokkere nye lesere når en skriver venter, og en semafor for selve ressursen.

**47. Hva er false sharing?**
To uavhengige variabler som ligger på samme cache-linje (typisk 64 B) deles mellom kjerner. Når én kjerne skriver til sin variabel, invalideres hele linjen hos de andre, selv om de aldri rører den andres variabel. Resultatet er coherence-trafikk og ytelsestap uten noen logisk deling. Løsningen er padding/alignering slik at hver variabel får sin egen cache-linje.

## Del 6 - Deadlock (48-54)

**48. Hva er forskjellen på deadlock og starvation?**
**Deadlock** er en permanent stillstand der en syklus av prosesser hver holder en ressurs og venter på en annen, så ingen kan komme videre uten inngripen utenfra. **Starvation** er ubestemt utsettelse: prosessen er kjørbar og ville kommet videre hvis de andre ble ferdige, men policyen velger den stadig bort (lav prioritet, readers-preferanse). Systemet gjør fremgang ved starvation, men ikke ved deadlock; deadlock krever en syklus, starvation gjør det ikke.

**49. Hva er Coffmans fire nødvendige betingelser?**
(1) **Mutual exclusion** - ressursen er ikke-delbar og holdes eksklusivt. (2) **Hold-and-wait** - en prosess holder en ressurs mens den ber om en annen. (3) **No preemption** - ressursen frigis bare frivillig. (4) **Circular wait** - det finnes en syklus av holdere og ventere. Alle fire må gjelde samtidig; bryter man én, er deadlock umulig. Mutual exclusion og no preemption er i stor grad iboende i ressursen; hold-and-wait og circular wait er policyvalg og er det prevention angriper.

**50. Hva er forskjellen på prevention, avoidance og detection?**
**Prevention** fjerner én av de fire betingelsene strukturelt (f.eks. global låserekkefølge mot circular wait, eller alt-på-en-gang-allokering mot hold-and-wait). **Avoidance** bruker fremtidig informasjon til å nekte en forespørsel som ville ført til en usikker tilstand (Banker's algorithm). **Detection** lar deadlock skje og finner det etterpå med en wait-for-graph eller en reduksjonsalgoritme, og gjenoppretter ved å drepe eller rulle tilbake en prosess.

**51. Hvordan detekterer OS-et en deadlock?**
Det bygger en **wait-for-graph** der noder er prosesser og en kant $P_i \to P_j$ betyr at $P_i$ venter på en ressurs $P_j$ holder. Med én instans per ressurs er en syklus nødvendig og tilstrekkelig. Med flere instanser er en syklus bare nødvendig, ikke tilstrekkelig - en prosess utenfor syklusen kan holde en ledig instans og frigjøre den. Da må man kjøre en **reduksjonsalgoritme** som gjentatte ganger tilfredsstiller forespørsler fra tilgjengelige instanser og markerer prosesser som kan fullføre; deadlock finnes hvis noen forblir umarkerte.

**52. Hva er Banker's algorithm?**
En avoidance-algoritme som krever at hver prosess på forhånd oppgir sitt maksimale ressursbehov. Ved hver forespørsel simulerer OS-et allokeringen og sjekker om systemet fortsatt er i en **safe state** - det vil si om det finnes en sekvens der alle prosesser kan fullføre med de tilgjengelige ressursene. Er svaret nei, utsettes forespørselen. Den er trygg, men konservativ og lite brukt i praksis fordi maks-behov sjelden er kjent.

**53. Hva er priority inversion, og hvordan løses det?**
En høy-prioritert tråd blokkeres indirekte av en lav-prioritert tråd som holder en lås den trenger, mens en mellomprioritert tråd preempterer den lave og forlenger blokkeringen. Kjent fra Mars Pathfinder. Løsningen er **priority inheritance** (den lave arver den høyes prioritet mens den holder låsen) eller **priority ceiling** (låsen heves til høyeste prioritet som kan bruke den).

**54. Hvordan unngår man deadlock i praksis?**
Global låserekkefølge (alltid ta lås A før B), ta alle låser man trenger samtidig, bruke timeouts/`try_lock` med tilbakerulling, holde kritiske seksjoner korte og aldri kalle ukjent kode mens man holder en lås, og bruke verktøy som `lockdep` i Linux som oppdager sykluser i låsegrafen ved kjøring.

## Del 7 - Scheduling (55-64)

**55. Hvilke metrikker brukes for å vurdere en scheduler?**
**Response time** (tid fra jobben blir klar til den første gang får CPU), **turnaround time** (fra innlevering til fullføring), **throughput** (jobber per tidsenhet), **waiting time** (total tid i ready-kø), CPU-utnyttelse og **fairness**. Man kan ikke optimalisere alle samtidig - det er alltid en avveining, typisk response vs. throughput.

**56. Hva er FIFO/FCFS, og når er den optimal?**
First-In-First-Out kjører jobbene i ankomstorden, ikke-preemptivt. Den er optimal for gjennomsnittlig response time **bare** i spesialtilfellet der alle jobber ankommer samtidig og har lik lengde - da gir alle rekkefølger samme gjennomsnitt. Så snart lengdene varierer, er SJF bedre, og ved ulike ankomsttider lider FIFO av **convoy-effekten**: en lang jobb først i køen forsinker alle korte bak.

**57. Hva er SJF og STCF?**
**Shortest Job First** er ikke-preemptiv og velger jobben med kortest total kjøretid; den er optimal for gjennomsnittlig response time når alle jobber er tilgjengelige samtidig. **STCF** (Shortest Time-to-Completion First, preemptiv SJF) velger jobben med kortest gjenstående tid og preempterer når en kortere ankommer; den er optimal for gjennomsnittlig turnaround time. Begge krever at kjøretiden er kjent på forhånd, noe den sjelden er - derfor estimerer man med eksponentiell glatting.

**58. Hva er Round Robin, og hva er avveiningen?**
RR gir hver jobb et fast kvantum (typisk 1-100 ms) og roterer i ready-køen, preemptivt ved timer-interrupt. Det gir god response time og fairness, men dårlig turnaround fordi alle jobber drar hverandre ut i tid. Kort kvantum gir bedre respons, men mer overhead fra context switches; langt kvantum nærmer seg FIFO.

**59. Hva er convoy-effekten?**
Når en CPU-bundet jobb ligger foran mange I/O-bundne jobber i køen, må alle de korte vente på den lange, og både CPU og I/O-enheter går ledige i perioder. Det gir dårlig utnyttelse og høy gjennomsnittlig response time. Løsningen er å la I/O-bundne jobber få høyere prioritet eller kjøre dem først (som MLFQ gjør).

**60. Hvordan kombinerer MLFQ FIFO, SJF og RR?**
Flere køer på ulike prioritetsnivåer, servert i prioritetsorden. Nye jobber starter i toppkøen som kjøres **round robin** med lite kvantum, så interaktive og korte jobber får rask respons. Bruker en jobb opp kvantumet, demoteres den til neste nivå med større kvantum, så CPU-bundne jobber synker. Bunnkøen kjøres **FIFO**. Dermed approksimeres **SJF** (korte jobber fullføres før de demoteres), med RR-fairness på toppen og FIFO i bunnen. **Aging** promoterer sultne jobber tilbake.

**61. Hva er problemene med MLFQ?**
Den er en heuristikk med mange parametre (antall køer, kvantum per nivå, demoterings- og promoteringsregler) og gir ingen garanti for fairness eller optimalitet. Den kan utnyttes: en prosess som yielder rett før kvantumet utløper beholder høy prioritet, og en prosess med vekslende I/O- og CPU-faser kan feilklassifiseres. Uten aging sulter lave prioriteter; med aging kan promoteringspolicyen oppheve prioriteringsordenen.

**62. Hvorfor er en enkeltprosessor-scheduler dårlig på multicore?**
(1) **Lock contention**: én global run queue betyr at alle kjerner serialiserer på samme lås. (2) **Tapt cache-affinitet**: en tråd som migreres finner working set kaldt og TLB tomt. (3) **Load imbalance**: én global kø gir et bilde som er utdatert når det brukes, så noen kjerner går ledige mens andre har backlog. Scheduleren blir selv et serialiseringspunkt som ikke skalerer.

**63. Hva er work stealing?**
Hver kjerne har sin egen run queue, typisk en deque. En kjerne tar arbeid fra **hodet** av sin egen deque (nylig opprettet, varmt i cache) uten global lås. Når den går tom, blir den «tyv» og stjeler fra **halen** av en annen kjernes deque. Bare offerets deque berøres, og bare når et tyveri skjer, så kontensjonen er lav og designet skalerer. Prisen er at stjålet arbeid er kaldt i tyvens cache, og at dequen trenger egen synkronisering.

**64. Hva er forskjellen på EDF og Rate Monotonic i sanntidsscheduling?**
**Rate Monotonic** er statisk prioritet: kortest periode får høyest prioritet. **EDF** (Earliest Deadline First) er dynamisk: jobben med nærmeste deadline kjører først. EDF er optimal for enkeltprosessor så lenge utnyttelsen $\sum C_i/T_i \le 1$; RM garanterer bare opptil ca. 69 % utnyttelse for vilkårlige perioder, men er enklere og mer forutsigbar.

## Del 8 - Adresseoversettelse (65-73)

**65. Hvorfor trengs adresseoversettelse?**
For å gi hver prosess sitt eget virtuelle adresserom, slik at (1) **isolasjon** oppnås - en prosess kan ikke adressere en annens eller kjernens minne, (2) fysisk minne kan deles og over-allokeres, (3) programmer kan lenkes til faste virtuelle adresser uavhengig av hvor de lastes, og (4) man får fordeler som demand paging, COW og minnemappede filer.

**66. Hva er base-and-bound, og hva er begrensningene?**
Hver prosess får en **base** (fysisk startadresse) og en **bound** (lengde). MMU-en sjekker at virtuell adresse $< bound$ og adderer base. Det er enkelt og raskt, men krever kontinuerlig fysisk allokering, gir **ekstern fragmentering**, vanskeliggjør deling og vekst, og hele prosessen må ligge i minnet.

**67. Hva er segmentering?**
Adresserommet deles i variable store segmenter (text, data, stack, heap), hver med sin egen (base, limit). En virtuell adresse er et (segment, offset)-par; MMU slår opp segmenttabellen og sjekker offset mot limit. Det gir logisk struktur og deling per segment, men variabel størrelse gir ekstern fragmentering og krevende allokering.

**68. Hva er paging, og hva er intern fragmentering?**
Fysisk minne deles i faste **rammer** og virtuelt minne i like store **sider** (typisk 4 KiB). En page table mapper virtuelle sidenumre til fysiske rammenumre, og offset er likt i begge. Paging gir ingen ekstern fragmentering og gjør allokering trivielt, men en fil som er 1 byte bruker en hel side - det er **intern fragmentering** (i snitt en halv side per objekt).

**69. Hvordan regner man ut størrelsen på en page table?**
Antall virtuelle sider $= 2^{\text{VA-bits}} / 2^{\text{offset-bits}}$. Med 32-bit VA og 4 KiB sider er offset 12 bits, så det er $2^{20}$ sider. Med 4-byte PTE-er blir tabellen $2^{20} \times 4 = 4$ MiB per prosess - derfor trenger man flernivåtabeller.

**70. Hvordan sparer en flernivå page table plass?**
En en-nivå tabell må dekke hele det virtuelle adresserommet, også de enorme hullene. En flernivåtabell deler indeksen i biter og lar hvert nivå peke til en tabell som bare allokeres hvis den er i bruk. For et sparsomt adresserom (typisk: text, data, stack, heap) allokeres bare noen få tabeller, så minnebruken blir proporsjonal med det som faktisk er mappet. Prisen er flere minnetilganger per oversettelse - derfor TLB.

**71. Hva er en TLB?**
**Translation Lookaside Buffer** er en liten, rask, fullt assosiativ cache i MMU-en for nylige adresseoversettelser (typisk 16-512 oppføringer). Treff koster ~1 syklus; bom koster en page-table walk (flere minnetilganger). Ved context switch må TLB flushes eller tagges med ASID/PCID, ellers ville prosesser sett hverandres oversettelser.

**72. Hva skjer ved en page fault?**
MMU-en finner ikke en gyldig PTE og utløser en trap til kjernen. Kjernen sjekker om adressen er lovlig for prosessen (ellers SIGSEGV), finner en ledig ramme (eller ofrer en side via replacement policy, og skriver den tilbake hvis dirty), leser siden fra disk/swap, oppdaterer PTE, flusher TLB-oppføringen og starter den feilende instruksjonen på nytt. Prosessen merker ingenting.

**73. Hva er copy-on-write?**
Ved `fork` kopieres ikke sidene; begge prosesser mapper de samme fysiske rammene read-only. Når en av dem skriver, utløses en page fault, kjernen kopierer siden til en ny ramme, gir skriveren skrivetilgang og lar den andre beholde originalen. Det gjør `fork` billig når barnet umiddelbart kaller `exec` (som kaster alt), og sparer minne så lenge sidene ikke endres.

## Del 9 - Caching og virtuelt minne (74-80)

**74. Hva er prinsippet bak en cache, og hva er lokalitet?**
En cache er en liten, rask lagring som holder en delmengde av dataene fra et større, tregere lager, basert på at programmer har lokalitet. **Temporær lokalitet**: nettopp brukte data brukes snart igjen (løkker, variabler). **Romlig lokalitet**: data nær hverandre brukes sammen (arrays, sekvensielle instruksjoner). Treffraten avgjør om cachen hjelper.

**75. Hva er forskjellen på direct-mapped, set-associative og fully associative cache?**
**Direct-mapped**: hver blokk har nøyaktig én plass, så indeksen bestemmer plasseringen - enkelt og billig, men konfliktmiss når to blokker mapper til samme plass. **Fully associative**: en blokk kan ligge hvor som helst - ingen konfliktmiss, men krever parallell søkning i alle veier (dyrt). **Set-associative**: $N$ veier per sett, kompromisset mellom de to; typisk 4-16 veier.

**76. Hvilke replacement-policyer finnes, og hvilke egenskaper har de?**
**Optimal (MIN)** ofrer den som brukes lengst frem i tid - best, men krever fremtiden, så bare referanse. **LRU** ofrer den minst nylig brukte - nær optimal, men vanskelig å implementere eksakt; tilnærmes med clock/second-chance. **FIFO** ofrer den eldste - enkel, men kan ha Belady's anomaly. **Random** er enkelt og overraskende konkurransedyktig. For page replacement brukes ofte clock eller working-set-basert.

**77. Hva er Belady's anomaly?**
Med FIFO page replacement kan antall page faults **øke** når man gir prosessen flere rammer. Det bryter intuisjonen om at mer minne er bedre. LRU og andre **stack algorithms** har ikke anomalien, fordi sidene som er i minnet med $N$ rammer alltid er en delmengde av sidene med $N+1$ rammer.

**78. Hva er forskjellen på write-through og write-back?**
**Write-through** skriver hver skriving både til cache og til nivået under - enkelt og konsistent, men gir mye trafikk. **Write-back** skriver bare til cachen og markerer linjen **dirty**; den skrives tilbake først når den erstattes. Det gir færre skrivinger og bedre ytelse, men krever at man håndterer tilbakeskriving ved eviction og ved koherens mellom kjerner.

**79. Hva er working set, og hva er thrashing?**
**Working set** er mengden sider en prosess har referert i det siste tidsvinduet $\Delta$ - en tilnærming til hvor mye minne den trenger for å unngå mange page faults. **Thrashing** er når summen av working sets overstiger fysisk minne: hver kjøring forårsaker page faults som kaster ut sider andre trenger, så systemet bruker all tid på paging og nesten ingen på nyttig arbeid. Løsningen er å redusere graden av multiprogrammering eller øke minnet.

**80. Hva er en minnemappet fil?**
`mmap` mapper en fils sider inn i prosessens adresserom, så filen leses og skrives med vanlige minneoperasjoner i stedet for `read`/`write`. Sidene lastes lazy ved page fault, og delte mappinger (`MAP_SHARED`) skrives tilbake til filen ved eviction eller `msync`. Det gir rask tilgang, deling mellom prosesser og enkel strukturering av store filer, men feil ved tilgang gir SIGBUS/SIGSEGV i stedet for feilkoder.

## Del 10 - Filsystemer (81-90)

**81. Hva er de to viktigste designfaktorene for et filsystem?**
**Ytelse** og **pålitelighet**, og de trekker i hverandre. Ytelse handler om antall I/O-er: blokkstørrelse (store blokker gir god sekvensiell throughput, men intern fragmentering), allokeringspolicy (kontinuerlig vs. spredt), caching/read-ahead og katalogstruktur. Pålitelighet handler om å overleve krasj når som helst: journaling eller copy-on-write, sjekksummer, atomiske metadataoppdateringer, write ordering og fsck - alt koster ekstra skrivinger.

**82. Hva er filmetadata, og gi eksempler?**
Alt om filen unntatt innholdet: navn og inodenummer, type (regular, directory, symlink, device, socket, FIFO), størrelse og antall blokker, eier-UID/GID, rettighetsbits (inkl. setuid/setgid/sticky), ACL-er og xattrs, tidsstempler (`atime`, `mtime`, `ctime`, `crtime`), link-tall, flagg og sjekksum. NTFS legger til MFT-record-nummer, sequence number og alternate data streams.

**83. Hva er en inode?**
Inoden er filsystemets metadata-struktur for en fil: type, rettigheter, eier, størrelse, tidsstempler, link-tall og pekere til datablokkene (direkte, indirekte, dobbelt/trippelt indirekte, eller extents). **Filnavnet ligger ikke i inoden**, men i katalogens oppføring som mapper navn $\rightarrow$ inodenummer. Derfor kan flere navn peke til samme inode (hard links).

**84. Hva er forskjellen på en hard link og en symbolsk link?**
En **hard link** er en katalogoppføring som peker direkte til samme inodenummer - ingen kopi, delt inode og data, og link-tallet øker. Alle hard links er likeverdige; dataene frigis når tallet når 0. Den kan ikke krysse filsystemgrenser (inodenummer er bare unikt innenfor ett filsystem) og ikke lages for kataloger (ville laget sykluser). En **symlink** er en egen fil med egen inode der innholdet er en stistreng; den kan krysse filsystemer, peke på kataloger og bli dangling. `lstat` viser lenken, `stat` følger den.

**85. Hvorfor har en katalog minst 2 lenker, og hva er tallet med 5 underkataloger?**
Katalogen har `.` som peker til seg selv, og én oppføring i forelderen som navngir den - to hard links. Hver underkatalog bidrar med `..` som er en hard link til forelderen, så en katalog med $n$ underkataloger har $2+n$ lenker. Med 5 underkataloger blir det **7**. Rotkatalogen er unntaket: den har ingen forelderoppføring og `..` peker til seg selv.

**86. Hvordan oppnår FFS romlig lokalitet?**
Disken deles i **cylinder groups** (block groups i ext2/3/4), hver med egen kopi av superblokken, inode-bitmap, blokk-bitmap og en del av inode-tabellen. **Blokkplassering** holder en fils datablokker i samme gruppe som inoden og legger konsekutive blokker nær hverandre, så sekvensiell lesing slipper seek. **Inode-plassering** legger nye kataloger i grupper med lav katalog-til-ledig-forhold og legger filenes inoder i samme gruppe som katalogen, så `ls` leser ett sammenhengende område. En liten andel av hver gruppe reserveres for fremtidig allokering.

**87. Hvordan skiller FAT, FFS og extents seg?**
**FAT** mapper én oppføring per klynge i en tabell som følges som en lenket liste - enkel, men mange avhengige I/O-er og ingen rettigheter. **FFS** bruker en inode med direkte og indirekte blokker - én peker per blokk, så metadata vokser med filstørrelsen. **Extents** beskriver en sammenhengende kjøring med én descriptor (logisk start, lengde, fysisk start), så en fullt kontinuerlig 1 GiB-fil trenger én descriptor i stedet for ~1 MiB med pekere. Det gir færre I/O-er, kontinuitetsbevisst allokering, billige sparse filer og 64-bit adressering.

**88. Hva er journaling, og hvordan gir det crash consistency?**
Journaling er en **write-ahead log**: før metadata (eller data) endres på sin endelige plass, skrives endringen til en journal på disk og committes med en sjekksum. Etter en krasj replayer kjernen journalen (redo) eller ruller tilbake (undo), og filsystemet er konsistent uten full fsck. ext4 har tre moduser: `data=journal` (både data og metadata journalføres - tryggest, tregest), `data=ordered` (bare metadata journalføres, men data skrives før metadata committes - standard), og `data=writeback` (bare metadata - raskest, kan gi gamle data i nye filer).

**89. Hvordan beskytter copy-on-write filsystemer mot korrupsjon?**
Data overskrives aldri på stedet. En endring skriver nye blokker og oppdaterer pekerne i foreldrenoden, rekursivt opp til roten. Selve commit er **én atomisk skriving av rotpekeren** i superblokken: krasjer man før, er det gamle treet intakt; krasjer man etter, er det nye intakt - det finnes ingen mellomtilstand. Rivne skrivinger er ufarlige fordi den nye blokken ennå ikke er referert. Sjekksummer i foreldrenoden gjør korrupsjon oppdagbar og repeterbar, og snapshots er bare en lagret rotpeker. Prisen er mer fragmentering og ekstra skrivinger.

**90. Hva er VFS og page cache?**
**VFS** (Virtual File System) er kjernens abstraksjonslag som gir ett felles grensesnitt (`open`, `read`, `write`, `readdir`) over ulike filsystemer (ext4, NTFS, NFS, tmpfs) via objekttypene superblock, inode, dentry og file. **Page cache** er kjernens cache av filsider i ledig RAM; lesinger treffer cachen, og skrivinger går til cachen og skrives tilbake asynkront (write-back). Den er avgjørende for ytelse og deles med minnemappede filer.

## Del 11 - Lagringssystemer (91-94)

**91. Hva består tilgangstiden til en harddisk av?**
**Seek time** (flytte armen til riktig spor), **rotational latency** (vente på at sektoren roterer under hodet - i snitt en halv omdreining, $\frac{60}{2 \cdot \text{RPM}}$ sekunder) og **transfer time** (lese dataene). Seek og rotasjon dominerer, derfor er sekvensiell tilgang enormt mye billigere enn random, og derfor er blokkstørrelse og plassering så viktig.

**92. Hva er forskjellen på RAID 0, 1, 5 og 6?**
**RAID 0** striper data over diskene uten redundans - maks ytelse og kapasitet, men ett diskhavarier tap alt. **RAID 1** speiler - full redundans og dobbel leseytelse, men halv kapasitet. **RAID 5** striper på blokknivå med distribuert paritet - tåler én diskfeil, god leseytelse, men skriving koster read-modify-write. **RAID 6** har to paritetsblokker - tåler to feil, men enda dyrere skriving. RAID er ikke backup.

**93. Hva er RAID write hole?**
Ved oppdatering av en stripe i RAID 4/5/6 må data og paritet skrives; avbrytes dette av strømbrudd, kan pariteten bli inkonsistent med dataene, og en senere diskfeil gir korrupsjon som RAID ikke kan reparere. Copy-on-write filsystemer unngår problemet fordi en stripe aldri overskrives delvis - den er enten helt gammel eller helt ny.

**94. Hvordan fungerer flash/SSD, og hva er write amplification?**
Flash kan leses og skrives i **sider**, men slettes bare i hele **erase blocks**. En **FTL** (Flash Translation Layer) mapper logiske blokker til fysiske og håndterer at en side må skrives til en ny plass fordi den ikke kan overskrives før blokken er slettet (out-of-place update). **Wear leveling** sprer skrivinger over blokkene fordi hver blokk tåler et begrenset antall sykluser. **Write amplification** er forholdet mellom fysisk skrevne bytes og logisk skrevne bytes - det øker når garbage collection må kopiere gyldige sider fra en blokk før den slettes. **TRIM** hjelper FTL å vite hvilke sider som er fri.

## Del 12 - Sikkerhet (95-100)

**95. Hva er forskjellen på autentisering og autorisasjon?**
**Autentisering** er å bevise hvem du er (passord, nøkkel, biometri, sertifikat). **Autorisasjon** er å avgjøre hva du har lov til å gjøre (rettigheter, ACL-er, capabilities). Autentisering kommer først; autorisasjon forutsetter en identitet.

**96. Hvorfor salter man passordhasher?**
Uten salt gir samme passord samme hash, så en angriper kan bygge én **rainbow table** og slå opp alle hasher i alle stjålne databaser. Med et unikt, tilfeldig salt per bruker (typisk 16 byte) må hashen beregnes separat per bruker, og forhåndsberegning koster like mye som brute force på den ene brukeren. Saltet skjuler også at to brukere har samme passord. Saltet er ikke hemmelig - det ligger ved siden av hashen. Salt hjelper ikke mot målrettet brute force; det er jobben til en **treg KDF** (bcrypt, scrypt, Argon2, PBKDF2).

**97. Hvordan kan en vanlig bruker endre `/etc/shadow`?**
`/etc/shadow` eies av root med mode 0600/0640, så brukeren kan ikke skrive den. `/usr/bin/passwd` har **setuid-bit** satt (`-rwsr-xr-x`), så når en bruker kjører den, setter kjernen prosessens **effektive UID** til filens eier (root). Programmet kjører dermed med root-rettigheter, verifiserer det gamle passordet, hasher det nye med salt og en treg KDF, låser databasen (`lckpwdf`) og skriver atomisk. Risikoen er at hele programmet er root - enhver bug (buffer overflow, format string, path traversal) er en root-kompromittering, så setuid-programmer må være små, reviderte og droppe privilegier tidlig.

**98. Hva er en buffer overflow, og hvilke forsvar finnes?**
En buffer overflow skjer når et program skriver mer data enn bufferen har plass til, slik at tilstøtende minne overskrives - på stacken typisk lagret frame pointer og **returadresse**. Angriperen kan overskrive returadressen med adressen til shellcode eller en ROP-kjede og overta kontrollen. `gets()` er klassisk usikker fordi den ikke kjenner buffergrensen; `fgets(buf, sizeof buf, stdin)` er trygg. Forsvar: **stack canaries** (oppdager overskriving før retur), **NX/DEP** (stacken kan ikke kjøres), **ASLR** (randomiserer adresser) og bounds-checking/CFI. Ingen av dem er vanntett alene.

**99. Hva er TOCTOU, og hvordan unngår man det?**
**Time-of-check to time-of-use**: programmet sjekker en betingelse (f.eks. at en fil er lesbar for brukeren) og handler på den senere, og i mellomtiden kan angriperen endre tilstanden (bytte ut filen med en symlink). Det er en race condition i sikkerhetskritisk kode. Løsningen er å gjøre sjekk og bruk atomisk - åpne filen én gang og bruke file descriptor-en (`openat` med `O_NOFOLLOW`), eller bruke `fstat` på den åpnede fd-en i stedet for `stat` på stien.

**100. Hva er prinsippet om minste privilegium, og hva er TCB?**
**Minste privilegium** betyr at hver komponent bare skal ha de rettighetene den trenger for oppgaven, og ikke mer - en nettleser skal ikke kunne skrive til `/etc`, og en driver skal ikke kjøre i ring 0 hvis den kan kjøre i brukerrommet. **TCB** (Trusted Computing Base) er helheten av kode og maskinvare som må være korrekt for at sikkerhetspolitikken skal holde - kjernen, MMU-en og alt som kjører i kernel mode. Jo mindre TCB, jo færre steder kan en bug bli en sikkerhetsbrist; det er kjerneargumentet for mikrokjerner (seL4 ~10k linjer vs. Linux titalls millioner).

---

## Siste tips før eksamen

- **Regneoppgaver** er nesten garantert: page-table-størrelse, TLB-treff, gjennomsnittlig rotational latency, metadata-størrelse for store filer (FAT vs. FFS vs. extents), lenketall for kataloger, CPU-utnyttelse i scheduling.
- **Kodeoppgaver** fra tidligere eksamener: `fork`/`exec`/`wait`-shell, pthreads med mutex, semafor-deadlock (se `sem-deadlock.c`), `fops` (open/write/fsync/unlink), signal-handler.
- **Alltid begrunn** med *hvorfor* - eksamenssensorene ser etter mekanisme + konsekvens, ikke bare definisjonen.
- Bruk `OBL1-OS.md`, `OBL2-OS.md`, `OBL3-OS.md` og `OS-OBL4.md` som fasit - de dekker nesten hele pensum med gode formuleringer.

Jeg er i read-only-modus og kan ikke skrive filer. Vil du ha dette lagret som en `.md`-fil i `Eksamen øving`-mappen, kan du bytte til en agent med skrivetilgang (f.eks. Agent-modus) og be meg gjøre det.