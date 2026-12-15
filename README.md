# HacksToHacks

[![Build and Deploy (WebAssembly & Windows)](https://github.com/outfrancesco51-collab/HacksToHacks/actions/workflows/build.yml/badge.svg)](https://github.com/outfrancesco51-collab/HacksToHacks/actions/workflows/build.yml)
[![Multi-Platform Release](https://github.com/outfrancesco51-collab/HacksToHacks/actions/workflows/release.yml/badge.svg)](https://github.com/outfrancesco51-collab/HacksToHacks/actions/workflows/release.yml)

**HacksToHacks** è un gioco di simulazione hacking in stile cyberpunk, scritto in **C11** con [raylib](https://www.raylib.com/). Interpreti un hacker guidato da SYS-KAREN e dall'Agente A: scegli un bersaglio sulla mappa virtuale, supera i minigiochi di intrusione e ottieni l'accesso, tra terminali, cutscene, shader glitch e una città 3D procedurale.

> ⚠️ **Avviso fotosensibilità:** il gioco contiene luci lampeggianti, effetti glitch intensi e shader animati. All'avvio è presente una schermata di avviso: se sei sensibile a questo tipo di stimoli, non giocarci.

> ℹ️ È un gioco di finzione a scopo di intrattenimento: tutti i "target", i codici e le procedure mostrati sono inventati e non insegnano tecniche reali di intrusione.

## Caratteristiche

- **12 target sulla mappa**: banca di Napoli, griglia CCTV di Milano, PC sconosciuto, ascensori di Milano, torre di Madrid, rete smart TV di Buenos Aires e le 6 operazioni dell'espansione.
- **Espansione "Operazioni Globali"** (nuova in 2.5.0): hub dedicato con 6 operazioni — Tokyo, Berlino, Parigi, New York, Dubai, Sydney — ognuna con difficoltà, ricompensa in crediti e un minigioco a **sequenza di frecce con timer**, errori limitati e punteggio.
- **Minigiochi di intrusione**: terminale "hacker typer", scansione impronta digitale, ricablaggio dei cavi e QTE.
- **194 shader avanzati** a rotazione (scanline CRT, RGB split, pixelate, hue shift, glitch a blocchi, vignette e altro), più shader glitch e bloom dedicati.
- **Cutscene e voci**: dialoghi con SYS-KAREN e l'Agente A, voci sintetizzate e musica di sottofondo.
- **Città 3D procedurale** come sfondo della mappa operativa.
- **Localizzazione**: italiano e inglese completi; spagnolo, francese e giapponese parziali.
- **Multi-piattaforma**: web, Windows, Linux, iOS/iPadOS via AltStore, più build sperimentali Wii U e Raspberry Pi.

## Piattaforme e stato

| Piattaforma | Stato | Note |
|---|---|---|
| Web (WebAssembly) | ✅ Supportata | Build automatica a ogni push su `main`, pubblicata su GitHub Pages |
| Windows 10/11 x64 | ✅ Supportata | Eseguibile MinGW con asset inclusi nelle release |
| Linux x86_64 | ✅ Supportata | Build con backend SDL3 nelle release |
| iOS / iPadOS | ✅ Supportata via AltStore | IPA non firmata da installare con AltStore; raylib XCFramework 6.0.3 (vedi sotto) |
| Raspberry Pi (AArch64) | 🧪 Sperimentale | Cross-compilata in CI, non testata su hardware reale |
| Wii U (homebrew) | 🧪 Sperimentale | Richiede custom firmware Tiramisu o Aroma |
| Android | 🚧 Non rilasciata | Esistono tracce di build nel codice, ma nessuna release ufficiale |

Dalla versione 2.5.0 il gioco usa **raylib 6.2** su web, Windows, Linux e Raspberry Pi. Su iOS si resta temporaneamente agli XCFramework raylib **6.0.3** (pacchetto community di ghera), perché non esiste ancora un pacchetto iOS ufficiale per la 6.2.

## Download

- **Release GitHub** (Windows, Linux, iOS, Wii U, Raspberry Pi): <https://github.com/outfrancesco51-collab/HacksToHacks/releases>
  - Le release con tag `v*` sono le versioni stabili; la release `nightly` viene aggiornata a ogni push su `main` e può contenere lavoro in corso.
- **Web**: gioca nel browser su GitHub Pages: <https://outfrancesco51-collab.github.io/HacksToHacks/>
- **iOS/iPadOS con AltStore**: aggiungi questa sorgente in AltStore → *Browse* → `+`:

  ```
  https://raw.githubusercontent.com/outfrancesco51-collab/HacksToHacks/main/altstore.json
  ```

  Poi installa HacksToHacks dalla sorgente. Serve un account AltStore funzionante e il refresh periodico previsto da AltStore per le app sideloadate.

## Come si gioca

1. Supera l'avviso iniziale e inserisci il tuo alias.
2. Dal menu principale scegli **GIOCA** per la campagna classica, **ESPANSIONE** per le Operazioni Globali, **IMPOSTAZIONI** per la lingua.
3. Sulla mappa seleziona un target con le frecce `←`/`→` a schermo o `↑`/`↓` da tastiera e premi **INITIATE HACK**.
4. Ogni target ha il suo minigioco: digita per far scorrere il codice nel terminale, completa la scansione dell'impronta, ricollega i cavi o supera il QTE.
5. Nelle operazioni dell'espansione ripeti la **sequenza di frecce** mostrata prima che scada il timer: 3 errori e la connessione cade.

### Controlli

| Azione | Tastiera | Mouse / touch |
|---|---|---|
| Navigare i menu | `↑` `↓` + `Invio` | Clic sulla voce |
| Cambiare target | `↑` `↓` | Pulsanti `<` `>` sulla mappa |
| Avviare un hack | — | Pulsante **INITIATE HACK** |
| Terminale hacker typer | Qualsiasi tasto | Clic ripetuto |
| Sequenza espansione | Frecce o `WASD` | Pulsanti freccia a schermo |
| Lingua (impostazioni) | `1` italiano, `2` inglese | Pulsanti ITA / ENG |
| Indietro / abbandona | `ESC` | Pulsante **BACK** dove presente |

## Build da sorgente

Il modo consigliato è **CMake**, che scarica e compila raylib 6.2 in automatico (serve una connessione per il primo download):

```bash
git clone https://github.com/outfrancesco51-collab/HacksToHacks.git
cd HacksToHacks
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

L'eseguibile viene creato nella cartella `build/`, insieme a copie di `assets/` e `locales/` (il gioco li cerca in percorsi relativi: avvialo dalla cartella che li contiene).

Requisiti: compilatore C11, CMake 3.16+ e le dipendenze di sistema di raylib per la tua piattaforma (su Linux: OpenGL, X11/Wayland, ALSA; vedi la [documentazione raylib](https://github.com/raysan5/raylib#build-and-installation)).

Alternative su Windows:

- `build.bat` o `make` (MinGW-w64): richiedono lo SDK raylib 6.2 scompattato in `.\raylib` con `raylib\include` e `raylib\lib` — scaricalo da <https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_win64_mingw-w64.zip>. Producono `bin\HacksToHacks.exe` con asset e locales copiati in `bin\`.

Le build ufficiali multi-piattaforma sono definite in `.github/workflows/build.yml` (web + Windows + deploy Pages) e `.github/workflows/release.yml` (iOS, Windows, Linux SDL3, Wii U, Raspberry Pi e pubblicazione release).

## Struttura della repository

```text
HacksToHacks/
├── .github/workflows/   # CI: build web/Windows, release multi-piattaforma
├── assets/              # Immagini, audio, voci, font e 194 shader (assets/shaders/)
├── locales/             # Testi di gioco (it, en completi; es, fr, ja parziali)
├── scripts/             # Generazione voci / TTS
├── src/                 # Sorgenti C del gioco
│   ├── main.c           # Loop principale, schermate, mappa, menu
│   ├── expansion.c/.h   # Espansione Operazioni Globali (hub + missione)
│   ├── city3d.c         # Città 3D procedurale
│   ├── cutscene.c       # Sistema cutscene
│   ├── minigame_*.c     # Impronta, cavi, QTE
│   └── cJSON.c          # Parser JSON per localizzazione e dataset
├── wiiu/                # Port Wii U (sperimentale)
├── altstore.json        # Sorgente AltStore (URL pubblico: non spostare)
├── CMakeLists.txt       # Build consigliata (raylib 6.2 via FetchContent)
├── build.bat / Makefile # Build Windows MinGW
├── minshell.html        # Shell HTML per la build web
└── CHANGELOG.md         # Novità per versione
```

## Roadmap

- [ ] Completare le localizzazioni spagnolo, francese e giapponese (voci incluse)
- [ ] Allineare iOS a raylib 6.2 appena disponibile un pacchetto XCFramework
- [ ] Testare la build Raspberry Pi su hardware reale
- [ ] Nuove operazioni dell'espansione e salvataggio dei progressi/crediti
- [ ] Pulizia della repository: rimozione di log e file generati versionati, audit degli asset duplicati
- [ ] Valutare una release Android ufficiale

## Changelog

Le novità di ogni versione sono in [CHANGELOG.md](CHANGELOG.md).

## Licenza

Il codice del gioco è distribuito con la licenza presente nel file [LICENSE](LICENSE) della repository. Gli asset (immagini, audio, voci) restano dei rispettivi autori: verifica i diritti prima di riutilizzarli fuori dal progetto.

## Crediti

- Sviluppo: **Outfrancesco** ([@outfrancesco51-collab](https://github.com/outfrancesco51-collab))
- Motore grafico/audio: [raylib](https://www.raylib.com/) di Ramon Santamaria ([@raysan5](https://github.com/raysan5)) — licenza zlib/libpng
- XCFramework raylib per iOS: [ghera/raylib-iOS](https://github.com/ghera/raylib-iOS)
- Parser JSON: [cJSON](https://github.com/DaveGamble/cJSON) di Dave Gamble — licenza MIT
- Backend Linux: [SDL3](https://www.libsdl.org/) — licenza zlib

*HacksToHacks è un progetto amatoriale in evoluzione: bug e build sperimentali fanno parte del percorso. Segnalazioni e idee sono benvenute nelle [issue](https://github.com/outfrancesco51-collab/HacksToHacks/issues).*
