# Changelog

Tutte le novità rilevanti di HacksToHacks, versione per versione.
Il formato segue liberamente [Keep a Changelog](https://keepachangelog.com/it/1.1.0/).

## [2.5.0] - Non rilasciata

### Aggiunto

- **Espansione "Operazioni Globali"**: nuovo hub accessibile dal menu
  principale con 6 operazioni (Tokyo, Berlino, Parigi, New York, Dubai,
  Sydney), ognuna con difficoltà (1–5), ricompensa in crediti, timer e
  minigioco a sequenza di frecce (tastiera, WASD o pulsanti a schermo),
  con errori limitati, punteggio e tracciamento delle operazioni completate.
- I 6 nuovi target compaiono anche sulla mappa di gioco (12 target totali):
  selezionandoli e premendo INITIATE HACK si avvia la missione dell'espansione.
- **90 nuovi shader avanzati** (indici 104–193, generati a runtime da `src/expansion.c`): scanline CRT, RGB split, vignette, pixelate, hue shift,
  onde, grana, posterize, inversione parziale, distorsione barrel, duotone,
  edge glow, glitch a blocchi e altre varianti. Totale: **194 shader**.
- `README.md` professionale e questo `CHANGELOG.md`.
- Voce di menu "ESPANSIONE / EXPANSION" localizzata (it/en).

### Modificato

- **raylib aggiornata da 5.0 a 6.2** su web, Windows, Linux e Raspberry Pi
  (CMake FetchContent, SDK ufficiali e clone del tag `6.2` in CI).
  iOS resta temporaneamente sugli XCFramework 6.0.3 di ghera, perché non
  esiste ancora un pacchetto iOS per la 6.2: è documentato nel workflow.
- Versione allineata a **2.5.0** in CMake, bundle macOS/iOS e Info.plist
  generato dalla pipeline di release (prima: 2.1 / 1.0 / 2.4.1 / 2.4.2).
- Menu principale a 4 voci (Gioca, Espansione, Impostazioni, Esci),
  navigabile con mouse e tastiera.

### Corretto

- **Build Linux (SDL3)**: falliva allo step di compilazione di raylib 5.0
  con il CMake moderno dei runner GitHub; con raylib 6.2 la build torna
  compatibile. Aggiunti anche `minigame_qte.c` ed `expansion.c` alla lista
  sorgenti Linux.
- **CMakeLists.txt**: mancava `src/minigame_qte.c` (la build locale
  compilava un gioco diverso da quello CI); ora la lista sorgenti è completa.
- **build.bat**: compilava solo 3 sorgenti, richiedeva un percorso raylib
  locale senza dirlo e non propagava l'errore (la CI Windows risultava
  verde anche senza eseguibile). Ora compila tutti i sorgenti, segnala
  chiaramente se manca lo SDK raylib 6.2, esce con il codice di errore
  reale e fa `pause` solo fuori CI.
- **Makefile**: allineato alla lista sorgenti completa.
- **Workflow build.yml**: riscritto con raylib 6.2, sorgenti completi su
  web e Windows, `ALLOW_MEMORY_GROWTH` per la build web, artifact con
  `if-no-files-found: error` e permessi minimi (`contents: write` solo
  per il deploy su GitHub Pages).
- **Job Raspberry Pi**: prima poteva risultare verde senza produrre alcun
  binario (`|| echo` che nascondeva il fallimento). Ora scarica lo SDK
  raylib 6.2 ARM64 ufficiale, cross-compila con `aarch64-linux-gnu-gcc`
  e fallisce se il binario AArch64 non viene prodotto. Resta sperimentale:
  non è testato su hardware reale.

### Note per la release

- `altstore.json` va aggiornato **dopo** la prima IPA 2.5.0 pubblicata:
  versione, data, URL di download e soprattutto la **dimensione esatta**
  del file IPA, come richiesto da AltStore. Fino ad allora la sorgente
  continua a offrire la 2.4.2.
- L'icona dichiarata in `altstore.json` punta a
  `assets/ui/hacker_icon.png`, ma in `assets/` non risulta una cartella
  `ui/`: verificare e correggere il percorso nella stessa occasione.

## [2.4.2] - 2026-08-11

- Hotfix packaging iOS/AltStore: versione e dimensione IPA allineate in
  `altstore.json`, ZIP deterministico e permessi corretti nel bundle.
- Animazioni Ruby aggiornate, supporto Raspberry Pi introdotto in CI
  (in forma sperimentale), fix build iOS e Windows.
