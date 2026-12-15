/* Pruefstand fuer das Metronom: Zeitablauf, Betonungen, Bilder */
#include "harness_gen.c"

FILE *LOG;
dword mockTime = 1000;
int playCount[5];
dword playLog[4096][3];
int playN;
static int fails;

#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FEHLER: "); printf(__VA_ARGS__); printf("\n"); } } while (0)

static void snap(const char *name)
{
    char p[256];
    sprintf(p, "out/%s.log", name);
    LOG = fopen(p, "w");
    MMetroClass_MSG_VIS_DRAW(1);
    fclose(LOG);
    LOG = fopen("/dev/null", "w");
}

static void run_ticks(dword n)
{
    dword i;
    for (i = 0; i < n; i++) {
        mockTime++;
        MMetroClass_MSG_METRO_ANIM();
    }
}

static void reset_play(void) { memset(playCount, 0, sizeof playCount); playN = 0; }

int main(void)
{
    int i;
    LOG = fopen("/dev/null", "w");
    InitSndChunks();
    DefaultAccents();

    /* --- Timing: 120 BPM, 4/4, 60 s --- */
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(120));
    CHECK(sTempo == 120, "Tempo 120");
    reset_play();
    MMetroClass_MSG_METRO_TOGGLE();
    CHECK(sRun, "laeuft");
    run_ticks(3600);
    printf("120 BPM 60 s: %d Klicks (Glocke %d, leise %d)\n", playN, playCount[3], playCount[1]);
    CHECK(playN == 121, "121 Klicks erwartet, %d", playN);
    CHECK(playCount[3] == 31, "31 Glocken erwartet, %d", playCount[3]);
    for (i = 1; i < playN; i++) CHECK(playLog[i][0] - playLog[i - 1][0] == 30, "Abstand %d", (int) (playLog[i][0] - playLog[i - 1][0]));
    MMetroClass_MSG_METRO_TOGGLE();
    CHECK(!sRun, "steht");

    /* --- 97 BPM, Triolen: 60 s = 291 Unterteilungen --- */
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(97));
    MMetroClass_MSG_METRO_SET_SUB(3);
    reset_play();
    MMetroClass_MSG_METRO_TOGGLE();
    run_ticks(3600);
    printf("97 BPM Triolen 60 s: %d Klicks (Unterteilung %d)\n", playN, playCount[4]);
    CHECK(playN == 292, "292 erwartet, %d", playN);
    CHECK(playCount[4] == 194, "194 Unterteilungen erwartet, %d", playCount[4]);
    {   /* Abstand 3600/291 = 12,37 Ticks: nur 12 oder 13 */
        int bad = 0;
        for (i = 1; i < playN; i++) { dword d = playLog[i][0] - playLog[i - 1][0]; if (d != 12 && d != 13) bad++; }
        CHECK(!bad, "Triolen-Abstaende");
    }
    MMetroClass_MSG_METRO_TOGGLE();
    MMetroClass_MSG_METRO_SET_SUB(1);

    /* --- 250 BPM mit Sechzehnteln (1000/min) --- */
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(250));
    MMetroClass_MSG_METRO_SET_SUB(4);
    reset_play();
    MMetroClass_MSG_METRO_TOGGLE();
    run_ticks(3600);
    printf("250 BPM 16tel 60 s: %d Klicks\n", playN);
    CHECK(playN >= 990 && playN <= 1001, "~1000 erwartet");
    MMetroClass_MSG_METRO_TOGGLE();
    MMetroClass_MSG_METRO_SET_SUB(1);

    /* --- Taktarten / Betonung --- */
    MMetroClass_MSG_METRO_SET_METER(0x0806);
    CHECK(sNum == 6 && sDen == 8 && accent[0] == 3 && accent[3] == 2 && accent[1] == 1, "6/8");
    MMetroClass_MSG_METRO_SET_METER(0x0807);
    CHECK(accent[2] == 2 && accent[4] == 2, "7/8");
    MMetroClass_MSG_METRO_SET_METER(0x080c);
    CHECK(sNum == 12 && accent[9] == 2, "12/8");
    MMetroClass_MSG_METRO_SET_METER(0x0404);

    /* --- Tippen: alle 25 Ticks = 144 BPM --- */
    tapCnt = 0;
    for (i = 0; i < 5; i++) { mockTime += 25; MMetroClass_MSG_METRO_TAP(); }
    printf("Tippen alle 25 Ticks: %d BPM\n", sTempo);
    CHECK(sTempo == 144, "144 erwartet");
    mockTime += 500;

    /* --- Tasten --- */
    MMetroClass_MSG_METRO_KEY('+', 0, 0);
    CHECK(sTempo == 145, "+");
    MMetroClass_MSG_METRO_KEY((CS_CONTROL << 8) | VC_NEXT, 0, 0);
    CHECK(sTempo == 135, "Bild ab");
    MMetroClass_MSG_METRO_KEY((CS_CONTROL << 8) | VC_DOWN, 0, 0);
    CHECK(sTempo == 134, "Pfeil ab");
    for (i = 0; i < 30; i++) MMetroClass_MSG_METRO_KEY((CS_CONTROL << 8) | VC_NEXT, 0, 0);
    CHECK(sTempo == TEMPO_MIN, "Untergrenze %d", sTempo);
    for (i = 0; i < 30; i++) MMetroClass_MSG_METRO_KEY((CS_CONTROL << 8) | VC_PREVIOUS, 0, 0);
    CHECK(sTempo == TEMPO_MAX, "Obergrenze %d", sTempo);

    /* --- Skala: Klick setzt Tempo, Hin und zurueck --- */
    for (i = 40; i <= 208; i++) CHECK(TempoOfY(YOfTempo(i)) >= i - 1 && TempoOfY(YOfTempo(i)) <= i + 1, "Skala %d", i);
    {
        MouseReturnParams r;
        sView = VIEW_ANALOG;
        MMetroClass_MSG_META_START_SELECT(CX, YOfTempo(100), &r);
        CHECK(sTempo == 100, "Skalenklick 100 -> %d", sTempo);
        MMetroClass_MSG_META_START_SELECT(LAMP_X, LAMP_Y, &r);
        CHECK(sRun, "Lampe startet");
        MMetroClass_MSG_META_START_SELECT(LAMP_X + 3, LAMP_Y - 3, &r);
        CHECK(!sRun, "Lampe stoppt");
        /* Digital: Zelle oben in Spalte 2 = Glocke, nochmal = betont */
        sView = VIEW_DIGITAL;
        {
            sword l, t, rr, b;
            CellRect(1, 0, &l, &t, &rr, &b);
            MMetroClass_MSG_META_START_SELECT(l + 3, t + 3, &r);
            CHECK(accent[1] == 3, "Zelle -> 3 (%d)", accent[1]);
            MMetroClass_MSG_META_START_SELECT(l + 3, t + 3, &r);
            CHECK(accent[1] == 2, "Zelle -> 2 (%d)", accent[1]);
            CellRect(2, 2, &l, &t, &rr, &b);
            MMetroClass_MSG_META_START_SELECT(l + 3, t + 3, &r);
            CHECK(accent[2] == 0, "unterste Zelle -> stumm (%d)", accent[2]);
            CellRect(11, 2, &l, &t, &rr, &b);
        }
    }
    /* Zellen fuer 1..12 Schlaege innerhalb des Feldes */
    for (i = 1; i <= 12; i++) {
        sword l, t, rr, b; word c;
        sNum = i;
        for (c = 0; c < (word) i; c++) {
            CellRect(c, 2, &l, &t, &rr, &b);
            CHECK(l >= GRID_X && rr <= GRID_X + GRID_W && rr > l + 10, "Zelle %d/%d: %d..%d", c, i, l, rr);
        }
    }
    sNum = 4;

    /* --- Pendel: Ausschlag und Seitenwechsel --- */
    {
        sword mn = 0, mx = 0;
        MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(60));
        MMetroClass_MSG_METRO_TOGGLE();
        for (i = 0; i < 240; i++) { run_ticks(1); if (sAngle < mn) mn = sAngle; if (sAngle > mx) mx = sAngle; }
        printf("Pendel: %d .. %d halbe Grad\n", mn, mx);
        CHECK(mn == -AMP_HD && mx == AMP_HD, "Ausschlag");
        MMetroClass_MSG_METRO_TOGGLE();
    }

    /* --- Doppelpuffer: einmal anlegen, je Schritt ausgeben ---
     * Die Zaehler in mock.h laufen ueber den ganzen Test mit,
     * deshalb werden vor jedem Abschnitt die Staende gemerkt
     * (created/blitted) und nur die Differenz geprueft. So
     * faellt auf, wenn die Bitmap pro Tick neu angelegt wuerde
     * (Differenz > 1) oder gar nicht ausgegeben wuerde. */
    {
        int created, blitted;
        sView = VIEW_ANALOG;
        sRgb = 1;
        MMetroClass_MSG_VIS_CLOSE();          /* Puffer aus dem Lauf davor frei */
        CHECK(sBufBlock == 0 && sBufGs == 0, "Puffer freigegeben");
        created = bufCreateCount; blitted = bufBlitCount;
        MMetroClass_MSG_METRO_TOGGLE();
        run_ticks(120);
        MMetroClass_MSG_METRO_TOGGLE();
        printf("Puffer: %d Anlage(n), %d Ausgaben in 120 Ticks\n",
               bufCreateCount - created, bufBlitCount - blitted);
        CHECK(bufCreateCount - created == 1, "Bitmap nur einmal angelegt");
        CHECK(bufBlitCount - blitted > 10, "Bitmap je Pendelschritt ausgegeben");
        CHECK(bufLastFormat == (BMF_24BIT | BMT_COMPLEX), "Echtfarben-Format %d", bufLastFormat);
        /* Farbwechsel: naechster Pendelschritt legt neu an */
        sRgb = 0;
        created = bufCreateCount;
        MMetroClass_MSG_METRO_TOGGLE();
        run_ticks(30);
        MMetroClass_MSG_METRO_TOGGLE();
        CHECK(bufCreateCount - created == 1, "Bitmap bei Farbwechsel neu angelegt");
        CHECK(bufLastFormat == BMF_4BIT, "16-Farben-Format %d", bufLastFormat);
        /* Schliessen gibt frei, danach geht Neuanlage wieder */
        MMetroClass_MSG_VIS_CLOSE();
        CHECK(sBufBlock == 0 && sBufGs == 0, "Puffer nach Schliessen frei");
        MMetroClass_MSG_VIS_CLOSE();          /* doppelt schliessen: kein Fehler */
        sRgb = 1;
        MMetroClass_MSG_METRO_TOGGLE();
        run_ticks(30);
        MMetroClass_MSG_METRO_TOGGLE();
        CHECK(sBufBlock != 0, "Puffer nach Schliessen neu angelegt");
        MMetroClass_MSG_VIS_CLOSE();
    }

    /* --- Bilder --- */
    system("mkdir -p out");
    DefaultAccents();
    sRgb = 1;
    sView = VIEW_ANALOG;
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(45));
    snap("analog_stopp_rgb");
    sRgb = 0;
    snap("analog_stopp_16");
    sRgb = 1;
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(100));
    MMetroClass_MSG_METRO_TOGGLE();
    run_ticks(36 + 9);                 /* Schlag 2, Pendel schwingt */
    snap("analog_lauf_rgb");
    run_ticks(14);
    snap("analog_lauf2_rgb");
    MMetroClass_MSG_METRO_TOGGLE();

    sView = VIEW_DIGITAL;
    accent[0] = 3; accent[1] = 1; accent[2] = 0; accent[3] = 1;
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(100));
    snap("digital_stopp_rgb");
    MMetroClass_MSG_METRO_TOGGLE();
    accent[0] = 3; accent[1] = 1; accent[2] = 0; accent[3] = 1;
    run_ticks(60 * 28 + 5);
    snap("digital_lauf_rgb");
    sRgb = 0;
    snap("digital_lauf_16");
    sRgb = 1;
    MMetroClass_MSG_METRO_TOGGLE();
    MMetroClass_MSG_METRO_SET_METER(0x080c);
    MMetroClass_MSG_METRO_SET_SUB(3);
    MMetroClass_MSG_METRO_SET_TEMPO(MakeWWFixed(208));
    snap("digital_128_rgb");

    printf(fails ? "%d FEHLER\n" : "Alle Pruefungen bestanden\n", fails);
    return fails != 0;
}
