/*
 * expansion.c - Vedi expansion.h per l'API e le note di integrazione.
 *
 * Regole del minigioco missione:
 *  - viene mostrata una sequenza di frecce (su/giu'/sinistra/destra);
 *  - il giocatore la ripete con le frecce della tastiera o WASD,
 *    oppure toccando/cliccando i quattro pulsanti a schermo;
 *  - un errore azzera il progresso nella sequenza e conta come mistake;
 *  - 3 errori oppure il timer a zero = missione fallita;
 *  - punteggio = ricompensa + bonus tempo rimasto - 25 per errore,
 *    mai sotto un quarto della ricompensa.
 */
#include "expansion.h"

#include <stddef.h>
#include <string.h>

#define EXPANSION_MAX_MISTAKES 3
#define EXPANSION_GREEN      (Color){ 0, 255, 65, 255 }
#define EXPANSION_DARK_GREEN (Color){ 0, 143, 17, 255 }
#define EXPANSION_BG         (Color){ 5, 10, 8, 255 }
#define EXPANSION_PANEL      (Color){ 10, 20, 16, 235 }

static const ExpansionOperation kOperations[EXPANSION_OPERATION_COUNT] = {
    { "TOKYO METRO GRID",        "Tokyo",    2,  800, 30.0f,  8 },
    { "BERLIN DATA VAULT",       "Berlino",  3, 1200, 28.0f, 10 },
    { "PARIS MUSEUM SECURITY",   "Parigi",   3, 1400, 26.0f, 10 },
    { "NEW YORK STOCK FEED",     "New York", 4, 2000, 24.0f, 12 },
    { "DUBAI SKY TOWER SYSTEMS", "Dubai",    5, 3000, 22.0f, 14 },
    { "SYDNEY HARBOUR NETWORK",  "Sydney",   4, 2200, 25.0f, 12 }
};

/* Frecce: 0=su 1=giu' 2=sinistra 3=destra */
static const char *kArrowGlyph[4] = { "^", "v", "<", ">" };
static const char *kArrowName[4]  = { "SU", "GIU'", "SINISTRA", "DESTRA" };

const ExpansionOperation *ExpansionGetOperation(int index)
{
    if (index < 0 || index >= EXPANSION_OPERATION_COUNT) return NULL;
    return &kOperations[index];
}

int ExpansionGetOperationCount(void)
{
    return EXPANSION_OPERATION_COUNT;
}

void ExpansionInit(ExpansionState *state)
{
    if (state == NULL) return;
    memset(state, 0, sizeof(*state));
    state->selected = 0;
    state->activeOperation = 0;
}

void ExpansionStartMission(ExpansionState *state, int operationIndex)
{
    const ExpansionOperation *op;
    int i;

    if (state == NULL) return;
    if (operationIndex < 0 || operationIndex >= EXPANSION_OPERATION_COUNT) {
        operationIndex = 0;
    }
    op = &kOperations[operationIndex];

    state->selected = operationIndex;
    state->activeOperation = operationIndex;
    state->sequenceLength = op->sequenceLength;
    if (state->sequenceLength > EXPANSION_MAX_SEQUENCE) {
        state->sequenceLength = EXPANSION_MAX_SEQUENCE;
    }
    for (i = 0; i < state->sequenceLength; i++) {
        int arrow = GetRandomValue(0, 3);
        /* Evita tre frecce uguali di fila: piu' leggibile e piu' giusto. */
        if (i >= 2 && state->sequence[i - 1] == arrow &&
            state->sequence[i - 2] == arrow) {
            arrow = (arrow + 1) % 4;
        }
        state->sequence[i] = arrow;
    }
    state->progress = 0;
    state->mistakes = 0;
    state->timeLeft = op->timeLimit;
    state->elapsed = 0.0f;
    state->finished = 0;
    state->lastScore = 0;
}

/* ------------------------------------------------------------------ */
/* Hub                                                                 */
/* ------------------------------------------------------------------ */

static Rectangle HubRowRect(int index, int screenWidth)
{
    Rectangle row;
    row.x = (float)screenWidth * 0.5f - 420.0f;
    row.y = 170.0f + (float)index * 72.0f;
    row.width = 840.0f;
    row.height = 60.0f;
    return row;
}

ExpansionResult ExpansionUpdateHub(ExpansionState *state, float dt)
{
    Vector2 mouse;
    int i;

    if (state == NULL) return EXPANSION_RESULT_NONE;
    state->hubAnim += dt;

    if (IsKeyPressed(KEY_ESCAPE)) return EXPANSION_RESULT_EXIT_HUB;
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        state->selected = (state->selected + 1) % EXPANSION_OPERATION_COUNT;
    }
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        state->selected = (state->selected - 1 + EXPANSION_OPERATION_COUNT)
                          % EXPANSION_OPERATION_COUNT;
    }
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        ExpansionStartMission(state, state->selected);
        return EXPANSION_RESULT_START_MISSION;
    }

    mouse = GetMousePosition();
    for (i = 0; i < EXPANSION_OPERATION_COUNT; i++) {
        Rectangle row = HubRowRect(i, GetScreenWidth());
        if (CheckCollisionPointRec(mouse, row)) {
            state->selected = i;
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                ExpansionStartMission(state, i);
                return EXPANSION_RESULT_START_MISSION;
            }
        }
    }
    return EXPANSION_RESULT_NONE;
}

void ExpansionDrawHub(const ExpansionState *state, int screenWidth, int screenHeight)
{
    int i;
    (void)screenHeight;
    if (state == NULL) return;

    ClearBackground(EXPANSION_BG);
    DrawText("ESPANSIONE // OPERAZIONI GLOBALI",
             screenWidth / 2 - MeasureText("ESPANSIONE // OPERAZIONI GLOBALI", 40) / 2,
             60, 40, EXPANSION_GREEN);
    DrawText(TextFormat("CREDITI TOTALI: %d", state->totalScore),
             screenWidth / 2 - MeasureText("CREDITI TOTALI: 000000", 24) / 2,
             115, 24, WHITE);

    for (i = 0; i < EXPANSION_OPERATION_COUNT; i++) {
        const ExpansionOperation *op = &kOperations[i];
        Rectangle row = HubRowRect(i, screenWidth);
        int isSelected = (i == state->selected);
        Color border = isSelected ? EXPANSION_GREEN : EXPANSION_DARK_GREEN;
        Color text = isSelected ? WHITE : EXPANSION_DARK_GREEN;
        int d;

        DrawRectangleRec(row, EXPANSION_PANEL);
        DrawRectangleLinesEx(row, isSelected ? 3.0f : 1.0f, border);
        DrawText(isSelected ? ">" : " ", (int)row.x + 16, (int)row.y + 14, 32,
                 EXPANSION_GREEN);
        DrawText(op->name, (int)row.x + 52, (int)row.y + 8, 28, text);
        DrawText(TextFormat("%s  -  %d frecce  -  %ds  -  %d crediti%s",
                            op->city, op->sequenceLength, (int)op->timeLimit,
                            op->reward,
                            state->completed[i] ? "  [COMPLETATA]" : ""),
                 (int)row.x + 52, (int)row.y + 38, 18,
                 state->completed[i] ? EXPANSION_GREEN : GRAY);

        /* Indicatore difficolta': 5 tacche, piene fino a difficulty. */
        for (d = 0; d < 5; d++) {
            Rectangle tick = { row.x + row.width - 150.0f + (float)d * 26.0f,
                               row.y + 18.0f, 18.0f, 24.0f };
            if (d < op->difficulty) {
                DrawRectangleRec(tick, d >= 3 ? RED : EXPANSION_GREEN);
            } else {
                DrawRectangleLinesEx(tick, 1.0f, EXPANSION_DARK_GREEN);
            }
        }
    }

    DrawText("FRECCE/WASD o mouse per scegliere - INVIO per iniziare - ESC per tornare",
             screenWidth / 2 -
                 MeasureText("FRECCE/WASD o mouse per scegliere - INVIO per iniziare - ESC per tornare", 20) / 2,
             620, 20, GRAY);
}

/* ------------------------------------------------------------------ */
/* Missione                                                            */
/* ------------------------------------------------------------------ */

static Rectangle MissionButtonRect(int arrow, int screenWidth, int screenHeight)
{
    /* Disposizione a rombo in basso al centro: su, sinistra, destra, giu'. */
    float cx = (float)screenWidth * 0.5f;
    float cy = (float)screenHeight - 130.0f;
    Rectangle btn = { cx - 35.0f, cy - 35.0f, 70.0f, 70.0f };
    if (arrow == 0) btn.y -= 78.0f;       /* su */
    if (arrow == 1) btn.y += 78.0f;       /* giu' */
    if (arrow == 2) btn.x -= 88.0f;       /* sinistra */
    if (arrow == 3) btn.x += 88.0f;       /* destra */
    return btn;
}

static int MissionPressedArrow(const ExpansionState *state)
{
    Vector2 mouse;
    int i;

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) return 0;
    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) return 1;
    if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) return 2;
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) return 3;

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        mouse = GetMousePosition();
        for (i = 0; i < 4; i++) {
            Rectangle btn = MissionButtonRect(i, GetScreenWidth(), GetScreenHeight());
            if (CheckCollisionPointRec(mouse, btn)) return i;
        }
    }
    (void)state;
    return -1;
}

static void MissionFinish(ExpansionState *state, int won)
{
    const ExpansionOperation *op = &kOperations[state->activeOperation];
    state->finished = won ? 1 : -1;
    if (won) {
        int score = op->reward + (int)(state->timeLeft * 20.0f)
                    - state->mistakes * 25;
        if (score < op->reward / 4) score = op->reward / 4;
        state->lastScore = score;
        state->totalScore += score;
        state->completed[state->activeOperation] = 1;
    } else {
        state->lastScore = 0;
    }
}

ExpansionResult ExpansionUpdateMission(ExpansionState *state, float dt)
{
    int arrow;

    if (state == NULL) return EXPANSION_RESULT_NONE;

    if (state->finished != 0) {
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
            IsKeyPressed(KEY_ESCAPE) ||
            IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            return (state->finished > 0) ? EXPANSION_RESULT_MISSION_WON
                                         : EXPANSION_RESULT_MISSION_LOST;
        }
        return EXPANSION_RESULT_NONE;
    }

    if (IsKeyPressed(KEY_ESCAPE)) return EXPANSION_RESULT_EXIT_MISSION;

    state->elapsed += dt;
    state->timeLeft -= dt;
    if (state->timeLeft <= 0.0f) {
        state->timeLeft = 0.0f;
        MissionFinish(state, 0);
        return EXPANSION_RESULT_NONE;
    }

    arrow = MissionPressedArrow(state);
    if (arrow < 0) return EXPANSION_RESULT_NONE;

    if (arrow == state->sequence[state->progress]) {
        state->progress++;
        if (state->progress >= state->sequenceLength) {
            MissionFinish(state, 1);
        }
    } else {
        state->mistakes++;
        state->progress = 0;
        if (state->mistakes >= EXPANSION_MAX_MISTAKES) {
            MissionFinish(state, 0);
        }
    }
    return EXPANSION_RESULT_NONE;
}

void ExpansionDrawMission(const ExpansionState *state, int screenWidth, int screenHeight)
{
    const ExpansionOperation *op;
    float barWidth;
    int i;

    if (state == NULL) return;
    op = &kOperations[state->activeOperation];

    ClearBackground(EXPANSION_BG);
    DrawText(op->name,
             screenWidth / 2 - MeasureText(op->name, 40) / 2, 50, 40,
             EXPANSION_GREEN);
    DrawText(TextFormat("Ripeti la sequenza: %d/%d   Errori: %d/%d",
                        state->progress, state->sequenceLength,
                        state->mistakes, EXPANSION_MAX_MISTAKES),
             screenWidth / 2 - 220, 105, 24, WHITE);

    /* Barra del timer: verde, poi rossa sotto i 5 secondi. */
    barWidth = 640.0f * (op->timeLimit > 0.0f
                             ? state->timeLeft / op->timeLimit : 0.0f);
    if (barWidth < 0.0f) barWidth = 0.0f;
    DrawRectangle(screenWidth / 2 - 320, 145, 640, 18, EXPANSION_PANEL);
    DrawRectangle(screenWidth / 2 - 320, 145, (int)barWidth, 18,
                  state->timeLeft < 5.0f ? RED : EXPANSION_GREEN);
    DrawRectangleLines(screenWidth / 2 - 320, 145, 640, 18, EXPANSION_DARK_GREEN);
    DrawText(TextFormat("%.1fs", state->timeLeft), screenWidth / 2 + 335, 143,
             22, WHITE);

    /* Sequenza: completate verdi, corrente evidenziata, future grigie. */
    {
        int totalWidth = state->sequenceLength * 64;
        int startX = screenWidth / 2 - totalWidth / 2;
        for (i = 0; i < state->sequenceLength; i++) {
            Rectangle cell = { (float)(startX + i * 64), 210.0f, 56.0f, 64.0f };
            Color border = EXPANSION_DARK_GREEN;
            Color glyph = GRAY;
            if (i < state->progress) {
                border = EXPANSION_GREEN;
                glyph = EXPANSION_GREEN;
            } else if (i == state->progress && state->finished == 0) {
                border = WHITE;
                glyph = WHITE;
            }
            DrawRectangleRec(cell, EXPANSION_PANEL);
            DrawRectangleLinesEx(cell, (i == state->progress) ? 3.0f : 1.0f,
                                 border);
            DrawText(kArrowGlyph[state->sequence[i]],
                     (int)cell.x + 18, (int)cell.y + 14, 36, glyph);
        }
        if (state->finished == 0 && state->progress < state->sequenceLength) {
            const char *next = kArrowName[state->sequence[state->progress]];
            DrawText(TextFormat("Prossima: %s", next),
                     screenWidth / 2 - MeasureText("Prossima: SINISTRA", 24) / 2,
                     300, 24, WHITE);
        }
    }

    /* Pulsanti freccia cliccabili/toccabili. */
    for (i = 0; i < 4; i++) {
        Rectangle btn = MissionButtonRect(i, screenWidth, screenHeight);
        DrawRectangleRec(btn, EXPANSION_PANEL);
        DrawRectangleLinesEx(btn, 2.0f, EXPANSION_GREEN);
        DrawText(kArrowGlyph[i], (int)btn.x + 24, (int)btn.y + 16, 40,
                 EXPANSION_GREEN);
    }

    if (state->finished > 0) {
        DrawRectangle(0, screenHeight / 2 - 70, screenWidth, 140,
                      (Color){ 0, 60, 20, 220 });
        DrawText("ACCESSO GARANTITO",
                 screenWidth / 2 - MeasureText("ACCESSO GARANTITO", 48) / 2,
                 screenHeight / 2 - 55, 48, WHITE);
        DrawText(TextFormat("+%d crediti - INVIO per continuare", state->lastScore),
                 screenWidth / 2 -
                     MeasureText("+00000 crediti - INVIO per continuare", 24) / 2,
                 screenHeight / 2 + 10, 24, EXPANSION_GREEN);
    } else if (state->finished < 0) {
        DrawRectangle(0, screenHeight / 2 - 70, screenWidth, 140,
                      (Color){ 70, 0, 0, 220 });
        DrawText("CONNESSIONE INTERROTTA",
                 screenWidth / 2 - MeasureText("CONNESSIONE INTERROTTA", 48) / 2,
                 screenHeight / 2 - 55, 48, WHITE);
        DrawText("Missione fallita - INVIO per continuare",
                 screenWidth / 2 -
                     MeasureText("Missione fallita - INVIO per continuare", 24) / 2,
                 screenHeight / 2 + 10, 24, RED);
    } else {
        DrawText("ESC per abbandonare", 20, screenHeight - 32, 20, GRAY);
    }
}

/* ------------------------------------------------------------------ */
/* Shader espansione 104..193: 18 famiglie x 5 varianti parametriche,  */
/* generati a runtime e caricati con LoadShaderFromMemory, cosi'     */
/* non servono 90 file .fs aggiuntivi nella repository.               */
/* ------------------------------------------------------------------ */
#include <stdio.h>

const char *ExpansionShaderSource(int index)
{
    static char buffer[2048];
    int family = (index - 104) % 18;
    int variant = (index - 104) / 18;          /* 0..4 */
    float a = 0.01f + 0.01f * (float)variant;  /* intensita' base */
    float b = 2.0f + 3.0f * (float)variant;    /* frequenza base */
    const char *body = "vec4 texel = texture2D(texture0, uv);";

    switch (family) {
        case 0:  body = "vec4 texel = texture2D(texture0, uv); texel.rgb -= sin(uv.y * 600.0 + time * 4.0) * A;"; break;
        case 1:  body = "vec4 texel = vec4(texture2D(texture0, uv + vec2(A, 0.0)).r, texture2D(texture0, uv).g, texture2D(texture0, uv - vec2(A, 0.0)).b, 1.0);"; break;
        case 2:  body = "vec4 texel = texture2D(texture0, uv); float d = distance(uv, vec2(0.5)); texel.rgb *= 1.0 - d * d * B * 0.25;"; break;
        case 3:  body = "vec2 puv = floor(uv * (40.0 + B * 20.0)) / (40.0 + B * 20.0); vec4 texel = texture2D(texture0, puv);"; break;
        case 4:  body = "vec4 texel = texture2D(texture0, uv); texel.rgb = texel.brg * (0.8 + A * 4.0);"; break;
        case 5:  body = "vec2 wuv = uv; wuv.x += sin(uv.y * B * 6.0 + time * 3.0) * A; vec4 texel = texture2D(texture0, wuv);"; break;
        case 6:  body = "vec4 texel = texture2D(texture0, uv); float n = fract(sin(dot(uv * (100.0 + B * 40.0), vec2(12.9898, 78.233))) * 43758.5453); texel.rgb += (n - 0.5) * A * 6.0;"; break;
        case 7:  body = "vec4 texel = texture2D(texture0, uv); float levels = 3.0 + B; texel.rgb = floor(texel.rgb * levels) / levels;"; break;
        case 8:  body = "vec4 texel = texture2D(texture0, uv); texel.rgb = mix(texel.rgb, 1.0 - texel.rgb, A * 8.0);"; break;
        case 9:  body = "vec2 cuv = uv - 0.5; vec2 buv = cuv * (1.0 + dot(cuv, cuv) * A * 6.0) + 0.5; vec4 texel = texture2D(texture0, buv);"; break;
        case 10: body = "float pulse = A * (1.0 + sin(time * B)); vec4 texel = vec4(texture2D(texture0, uv + vec2(pulse, 0.0)).r, texture2D(texture0, uv).g, texture2D(texture0, uv - vec2(pulse, 0.0)).b, 1.0);"; break;
        case 11: body = "vec4 texel = texture2D(texture0, uv); float g = dot(texel.rgb, vec3(0.299, 0.587, 0.114)); texel.rgb = mix(texel.rgb, vec3(g * 0.3, g * 1.4, g * 0.4), 0.35 + A * 6.0);"; break;
        case 12: body = "vec4 texel = texture2D(texture0, uv); float g = dot(texel.rgb, vec3(0.299, 0.587, 0.114)); texel.rgb = mix(vec3(0.0, 0.08, 0.02), vec3(0.2, 1.0, 0.45), g);"; break;
        case 13: body = "vec4 texel = texture2D(texture0, uv); float e = abs(texture2D(texture0, uv + vec2(A, 0.0)).g - texture2D(texture0, uv - vec2(A, 0.0)).g); texel.rgb += e * B;"; break;
        case 14: body = "vec4 texel = texture2D(texture0, uv) * 0.4 + texture2D(texture0, uv + vec2(A, 0.0)) * 0.3 + texture2D(texture0, uv - vec2(A, 0.0)) * 0.3;"; break;
        case 15: body = "vec4 texel = texture2D(texture0, uv) * (1.0 + A * 10.0) - texture2D(texture0, uv + vec2(0.004, 0.0)) * A * 5.0 - texture2D(texture0, uv - vec2(0.004, 0.0)) * A * 5.0;"; break;
        case 16: body = "vec2 muv = uv; if (muv.x > 0.5) muv.x = 1.0 - muv.x; vec4 texel = texture2D(texture0, muv); texel.rgb *= 0.85 + A * 3.0;"; break;
        default: body = "vec2 guv = uv; float block = floor(uv.y * (8.0 + B * 4.0)); float n = fract(sin(block * 91.7 + floor(time * 6.0)) * 43758.5453); if (n > 0.82) guv.x += A * 3.0; vec4 texel = texture2D(texture0, guv);"; break;
    }

    snprintf(buffer, sizeof(buffer),
        "#version 100\n"
        "precision mediump float;\n"
        "varying vec2 fragTexCoord;\n"
        "varying vec4 fragColor;\n"
        "uniform sampler2D texture0;\n"
        "uniform vec4 colDiffuse;\n"
        "uniform float time;\n"
        "void main() {\n"
        "    vec2 uv = fragTexCoord;\n"
        "    const float A = %f;\n"
        "    const float B = %f;\n"
        "    %s\n"
        "    gl_FragColor = texel * colDiffuse * fragColor;\n"
        "}\n", a, b, body);
    return buffer;
}
