/* Pruefstand: GEOS-Typen und -Funktionen fuer gcc nachgebildet.
 * Zeichenbefehle werden als Text protokolliert (render.py malt sie). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef uint8_t byte; typedef int8_t sbyte;
typedef uint16_t word; typedef int16_t sword;
typedef uint32_t dword; typedef int32_t sdword;
typedef int Boolean;
#define TRUE 1
#define FALSE 0
typedef const char *optr;
typedef word MemHandle; typedef word GStateHandle; typedef word TimerHandle;
typedef word VMBlockHandle; typedef word VMFileHandle;
typedef dword WWFixedAsDWord;
#define NullHandle 0
#define MakeWWFixed(x) ((WWFixedAsDWord) ((x) * 65536L))
typedef struct { sword P_x, P_y; } Point;
typedef struct { word flags; } MouseReturnParams;
#define MRF_PROCESSED 0x8000
#define MAKE_SIZE_DWORD(w, h) (((dword) (h) << 16) | (w))
#define CF_INDEX 0
#define CF_RGB 2
#define ODD_EVEN 0
#define TS_BOLD 0x20
#define FID_DTC_URW_SANS 0x1200
#define C_LIGHT_GRAY 7
#define CS_CONTROL 0xff
#define VC_ENTER 0x0d
#define VC_UP 0x90
#define VC_DOWN 0x91
#define VC_RIGHT 0x92
#define VC_LEFT 0x93
#define VC_PREVIOUS 0x96
#define VC_NEXT 0x97
#define VC_F1 0x80
#define HT_NORMAL_HELP 0
#define TIMER_EVENT_ONE_SHOT 4
#define MSG_METRO_ANIM 1
#define VUM_DELAYED_VIA_UI_QUEUE 3
#define VUM_NOW 0

/* Klang */
typedef word SoundDriverCapability;
typedef struct { word SFD_manufact; word SFD_format; word SFD_rate; byte SFD_playFlags; } SampleFormatDescription;
#define DACPF_CATENATE 0x80
#define MANUFACTURER_ID_GEOWORKS 0
#define SOUND_ERROR_NO_ERRORS 0
#define SP_STANDARD 30
#define SSDTT_MSEC 8
#define IT_STANDARD_TABLE 0
typedef enum { IP_WOODBLOCK = 115, IP_TINKLE_BELL = 112, IP_LEAD_SQUARE = 80 } InstrumentPatch;
#define DYNAMIC_FF 0xd000
#define DYNAMIC_MF 0xad00
#define DYNAMIC_MP 0x9800
#define DYNAMIC_PP 0x6800

extern FILE *LOG;
extern dword mockTime;
extern int playCount[5];
extern dword playLog[4096][3];
extern int playN;

static inline void GrSetAreaColor(GStateHandle g, int f, word r, word gg, word b) { fprintf(LOG, "AREA %d %d %d %d\n", f, r, gg, b); }
static inline void GrSetTextColor(GStateHandle g, int f, word r, word gg, word b) { fprintf(LOG, "TCOL %d %d %d %d\n", f, r, gg, b); }
static inline void GrSetLineColor(GStateHandle g, int f, word r, word gg, word b) { fprintf(LOG, "LCOL %d %d %d %d\n", f, r, gg, b); }
static word curFont = 12;
static inline void GrSetFont(GStateHandle g, word id, WWFixedAsDWord sz) { curFont = sz >> 16; fprintf(LOG, "FONT %d\n", curFont); }
static inline void GrSetTextStyle(GStateHandle g, word set, word reset) { fprintf(LOG, "STYLE %d %d\n", set, reset); }
static inline void GrFillRect(GStateHandle g, sword l, sword t, sword r, sword b) { fprintf(LOG, "FRECT %d %d %d %d\n", l, t, r, b); }
static inline void GrFillRoundRect(GStateHandle g, sword l, sword t, sword r, sword b, word rad) { fprintf(LOG, "FRR %d %d %d %d %d\n", l, t, r, b, rad); }
static inline void GrDrawRoundRect(GStateHandle g, sword l, sword t, sword r, sword b, word rad) { fprintf(LOG, "DRR %d %d %d %d %d\n", l, t, r, b, rad); }
static inline void GrFillEllipse(GStateHandle g, sword l, sword t, sword r, sword b) { fprintf(LOG, "FELL %d %d %d %d\n", l, t, r, b); }
static inline void GrDrawEllipse(GStateHandle g, sword l, sword t, sword r, sword b) { fprintf(LOG, "DELL %d %d %d %d\n", l, t, r, b); }
static inline void GrDrawLine(GStateHandle g, sword a, sword b, sword c, sword d) { fprintf(LOG, "LINE %d %d %d %d\n", a, b, c, d); }
static inline void GrSetLineWidth(GStateHandle g, WWFixedAsDWord w) { fprintf(LOG, "LW %d\n", (int) (w >> 16)); }
static inline void GrFillPolygon(GStateHandle g, int rule, const Point *p, word n) { word i; fprintf(LOG, "FPOLY %d", n); for (i = 0; i < n; i++) fprintf(LOG, " %d %d", p[i].P_x, p[i].P_y); fprintf(LOG, "\n"); }
static inline void GrDrawPolygon(GStateHandle g, const Point *p, word n) { word i; fprintf(LOG, "DPOLY %d", n); for (i = 0; i < n; i++) fprintf(LOG, " %d %d", p[i].P_x, p[i].P_y); fprintf(LOG, "\n"); }
static inline void GrDrawText(GStateHandle g, sword x, sword y, const char *s, word n) { if (!n) n = strlen(s); fprintf(LOG, "TEXT %d %d %.*s\n", x, y, n, s); }
static inline word GrTextWidth(GStateHandle g, const char *s, word n) { return (word) (n * curFont * 0.58); }
static inline void GrSaveState(GStateHandle g) {}
static inline void GrRestoreState(GStateHandle g) {}
static inline void GrDestroyState(GStateHandle g) {}
static inline void GrApplyTranslation(GStateHandle g, WWFixedAsDWord x, WWFixedAsDWord y) {}
static inline GStateHandle mock_create_gstate(void) { return 1; }
static inline void mock_noop(void) {}
static inline dword TimerGetCount(void) { return mockTime; }
static inline TimerHandle TimerStart(int t, int o, word ticks, int m, word iv, word *id) { return 1; }
static inline Boolean TimerStop(TimerHandle h, word id) { return TRUE; }
static inline void *LMemDeref(optr o) { return (void *) o; }
static inline MemHandle OptrToHandle(optr o) { return 1; }
static inline void *MemLock(MemHandle h) { return 0; }
static inline void MemUnlock(MemHandle h) {}
#define LMemGetChunkSizePtr(p) ((word) 100)
static inline void HelpSendHelpNotification(word t, const char *c, const char *f) {}
static inline Boolean InitFileReadInteger(const char *c, const char *k, word *w) { return TRUE; }
static inline void InitFileWriteInteger(const char *c, const char *k, word v) {}
static inline void InitFileCommit(void) {}
static inline word SoundAllocMusicNote(InstrumentPatch ip, word t, word f, word v, int dt, word d, MemHandle *mh) { *mh = 1; return 0; }
static inline word SoundReallocMusicNote(MemHandle mh, word f, word v, int dt, word d, InstrumentPatch ip, word t) { return 0; }
static inline word SoundPlayMusicNote(MemHandle mh, int p, word tempo, int fl) { return 0; }
static inline word SoundStopMusicNote(MemHandle mh) { return 0; }
static inline void SoundFreeMusicNote(MemHandle mh) {}
static inline void SoundSampleDriverInfo(word *v, SoundDriverCapability *c) { *v = 1; }
static inline word SoundAllocSampleStream(MemHandle *mh) { *mh = 2; return 0; }
static inline word SoundEnableSampleStream(MemHandle mh, int p, word r, word m, word f) { return 0; }
static inline void SoundDisableSampleStream(MemHandle mh) {}
static inline word SoundPlayToSampleStream(MemHandle mh, const word *s, word n, const SampleFormatDescription *f) { return 0; }
static inline void SoundFreeSampleStream(MemHandle mh) {}
static inline void mock_play(word level, word rate) {
    if (playN < 4096) { playLog[playN][0] = mockTime; playLog[playN][1] = level; playLog[playN][2] = rate; playN++; }
    if (level < 5) playCount[level]++;
}
typedef struct { byte DS_displayType; } DisplayScheme;
#define DT_DISP_CLASS 0x0f
#define DT_DISP_CLASS_OFFSET 0
#define DC_COLOR_8 3
#define DC_GRAY_8 4
#define DC_CF_RGB 5
#define CF_RELEASE 0x40
#define CF_STATE_KEY 0x10
#define SS_LALT 0x80
#define SS_RALT 0x40
#define SS_LCTRL 0x20
#define SS_RCTRL 0x10
#define PCT_REPLACE 1
static inline void GrSetClipRect(GStateHandle g, int f, sword l, sword t, sword r, sword b) { fprintf(LOG, "CLIP %d %d %d %d\n", l, t, r, b); }

/* Pendel-Doppelpuffer (HugeBitmap): Zaehler fuer die Pruefungen
 * in main.c - Anlage nur einmal, Ausgabe je Pendelschritt,
 * Freigabe beim Schliessen. Die Zeichenbefehle in die Bitmap
 * stehen wie sonst im Protokoll (Koordinaten feldbezogen,
 * weil GrApplyTranslation hier nichts tut); render.py
 * ignoriert die neuen Zeilen BMCREATE/BLIT/BMDESTROY.
 * Die zurueckgegebenen Handles sind Attrappen (VM-Datei 9,
 * Bitmap-Block 3, Bitmap-Kontext 2): Wichtig ist nur, dass
 * sie nicht NullHandle sind, damit EnsurePendulumBuffer()
 * Erfolg sieht, und dass main.c sie nach dem Schliessen
 * wieder als 0 vorfindet. bufLastFormat haelt das Format der
 * letzten Anlage fest (Farbwechsel-Pruefung), bufDestroyCount
 * zaehlt die Freigaben mit. Die Konstantenwerte sind die
 * echten aus graphics.h, damit die Format-Pruefung in main.c
 * dieselben Zahlen sieht wie das Programm unter GEOS. */
#define BMF_4BIT 1
#define BMF_24BIT 3
#define BMT_COMPLEX 0x08
#define BMD_KILL_DATA 0
static int bufCreateCount, bufBlitCount, bufDestroyCount, bufLastFormat;
static inline VMFileHandle ClipboardGetClipboardFile(void) { return 9; }
static inline VMBlockHandle GrCreateBitmap(int fmt, word w, word h, VMFileHandle f, optr od, GStateHandle *bmgs) {
    bufCreateCount++; bufLastFormat = fmt;
    fprintf(LOG, "BMCREATE %d %d %d\n", fmt, w, h);
    *bmgs = 2;
    return 3;
}
static inline void GrDrawHugeBitmap(GStateHandle g, sword x, sword y, VMFileHandle f, VMBlockHandle b) {
    bufBlitCount++;
    fprintf(LOG, "BLIT %d %d\n", x, y);
}
static inline void GrDestroyBitmap(GStateHandle g, int flags) {
    bufDestroyCount++;
    fprintf(LOG, "BMDESTROY %d\n", flags);
}
