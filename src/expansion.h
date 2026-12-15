/*
 * expansion.h - Contenuto espansione di HacksToHacks (v2.5.0)
 *
 * Hub con 6 nuove operazioni internazionali e minigioco missione
 * a sequenza di frecce con timer e punteggio.
 *
 * Modulo autonomo: dipende solo da raylib e dalla libreria standard C.
 * Non carica asset: tutto viene disegnato con primitive raylib, quindi
 * funziona su ogni piattaforma dove gira il gioco base.
 *
 * Integrazione da main.c:
 *   ExpansionState expansion;
 *   ExpansionInit(&expansion);                       // una volta
 *   ExpansionResult r = ExpansionUpdateHub(&expansion, dt);
 *   if (r == EXPANSION_RESULT_START_MISSION) { schermata missione }
 *   if (r == EXPANSION_RESULT_EXIT_HUB)      { torna al titolo }
 *   ExpansionDrawHub(&expansion, 1280, 720);        // nel draw
 *   r = ExpansionUpdateMission(&expansion, dt);
 *   if (r == EXPANSION_RESULT_MISSION_WON)   { ... }
 *   if (r == EXPANSION_RESULT_MISSION_LOST)  { ... }
 *   if (r == EXPANSION_RESULT_EXIT_MISSION)  { ... }
 *   ExpansionDrawMission(&expansion, 1280, 720);
 *
 * Per avviare una missione direttamente (es. dai target della mappa):
 *   ExpansionStartMission(&expansion, indiceOperazione); // 0..5
 */
#ifndef EXPANSION_H
#define EXPANSION_H

#include "raylib.h"

#define EXPANSION_OPERATION_COUNT 6
#define EXPANSION_MAX_SEQUENCE 16

typedef enum ExpansionResult {
    EXPANSION_RESULT_NONE = 0,     /* resta nella schermata corrente */
    EXPANSION_RESULT_EXIT_HUB,     /* ESC nell'hub: torna al titolo */
    EXPANSION_RESULT_START_MISSION,/* missione avviata dall'hub */
    EXPANSION_RESULT_MISSION_WON,  /* sequenza completata in tempo */
    EXPANSION_RESULT_MISSION_LOST, /* timer scaduto o troppi errori */
    EXPANSION_RESULT_EXIT_MISSION  /* ESC durante la missione */
} ExpansionResult;

typedef struct ExpansionOperation {
    const char *name;        /* nome visualizzato, es. "TOKYO METRO GRID" */
    const char *city;        /* citta' dell'operazione */
    int difficulty;          /* 1..5 */
    int reward;              /* crediti base a missione riuscita */
    float timeLimit;         /* secondi a disposizione */
    int sequenceLength;      /* frecce da inserire */
} ExpansionOperation;

typedef struct ExpansionState {
    int selected;            /* operazione selezionata nell'hub (0..5) */
    int activeOperation;     /* operazione della missione in corso */
    int sequence[EXPANSION_MAX_SEQUENCE]; /* 0=su 1=giu' 2=sinistra 3=destra */
    int sequenceLength;
    int progress;            /* frecce inserite correttamente */
    int mistakes;            /* errori nella missione corrente */
    float timeLeft;          /* secondi rimasti */
    float elapsed;           /* tempo trascorso nella missione */
    int finished;            /* 0=in corso, 1=vinta, -1=persa */
    int lastScore;           /* punteggio dell'ultima missione conclusa */
    int totalScore;          /* crediti totali accumulati nell'espansione */
    int completed[EXPANSION_OPERATION_COUNT]; /* 1 se gia' completata */
    float hubAnim;           /* timer per le animazioni dell'hub */
} ExpansionState;

/* Inizializza lo stato (nessun asset da caricare). */
void ExpansionInit(ExpansionState *state);

/* Tabella delle operazioni (sola lettura). */
const ExpansionOperation *ExpansionGetOperation(int index);
int ExpansionGetOperationCount(void);

/* Avvia subito la missione dell'operazione index (0..5). */
void ExpansionStartMission(ExpansionState *state, int operationIndex);

/* Update: gestiscono input e timer, non disegnano. */
ExpansionResult ExpansionUpdateHub(ExpansionState *state, float dt);
ExpansionResult ExpansionUpdateMission(ExpansionState *state, float dt);

/* Draw: disegnano soltanto, non gestiscono input. */
void ExpansionDrawHub(const ExpansionState *state, int screenWidth, int screenHeight);
void ExpansionDrawMission(const ExpansionState *state, int screenWidth, int screenHeight);

/* Sorgente GLSL degli shader espansione 104..193 (generati a runtime). */
const char *ExpansionShaderSource(int index);

#endif /* EXPANSION_H */
