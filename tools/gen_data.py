#!/usr/bin/env python3
"""Erzeugt die Daten des Metronoms fuer FreeGEOS:

  Metronom/mdata.goh   Sinustabelle (0..90 Grad in halben Grad, *1024)
  Metronom/msound.goh  Klaenge als 8-Bit-PCM (11025 Hz, vorzeichenlos)

Je Klangart vier Klaenge: Glocke/Hochton (Stufe 3), betont (2),
normal (1) und Unterteilung (0). Aufruf:  python3 gen_data.py"""
import math, os, random

here = os.path.dirname(os.path.abspath(__file__))
out = os.path.join(here, '..', 'Metronom')
RATE = 11025

# ---------------------------------------------------------------- Sinus
sin_tab = [round(1024 * math.sin(math.radians(i / 2))) for i in range(181)]
with open(os.path.join(out, 'mdata.goh'), 'w') as f:
    f.write('/* Erzeugt von tools/gen_data.py - nicht von Hand aendern. */\n\n')
    f.write('/* sin(i/2 Grad) * 1024, i = 0..180 */\n')
    f.write('static const word sinTab[181] = {\n')
    for i in range(0, 181, 12):
        f.write('    ' + ', '.join('%4d' % v for v in sin_tab[i:i + 12]) + ',\n')
    f.write('};\n')

# ---------------------------------------------------------------- Klaenge
def env_exp(t, tau, att=0.0006):
    a = min(1.0, t / att) if att else 1.0
    return a * math.exp(-t / tau)


def klack(n_sec, seed, pitch=1.0):
    """mechanisches Klacken: Rauschstoss + zwei gedaempfte Resonanzen"""
    rnd = random.Random(seed)
    s = []
    for i in range(int(n_sec * RATE)):
        t = i / RATE
        v = (0.55 * (rnd.random() * 2 - 1) * env_exp(t, 0.0025)
             + 0.85 * math.sin(2 * math.pi * 3100 * pitch * t) * env_exp(t, 0.0045)
             + 0.50 * math.sin(2 * math.pi * 1250 * pitch * t + 0.7) * env_exp(t, 0.0075))
        # zweiter, leiser Anschlag nach 0,7 ms (Hemmung)
        t2 = t - 0.0007
        if t2 > 0:
            v += 0.35 * math.sin(2 * math.pi * 2300 * pitch * t2) * env_exp(t2, 0.003)
        s.append(v)
    return s


def bell(n_sec):
    """kleine Glocke: unharmonische Teiltoene, langsam abklingend"""
    parts = [(1900, 1.00, 0.30), (3420, 0.35, 0.16), (4410, 0.30, 0.10),
             (950, 0.12, 0.22), (2280, 0.18, 0.20)]
    s = []
    for i in range(int(n_sec * RATE)):
        t = i / RATE
        s.append(sum(a * math.sin(2 * math.pi * fq * t) * env_exp(t, tau, 0.001)
                     for fq, a, tau in parts))
    k = klack(0.035, 7)
    for i, v in enumerate(k):
        s[i] += 0.8 * v
    return s


def woodblock(n_sec, fq):
    rnd = random.Random(int(fq))
    s = []
    for i in range(int(n_sec * RATE)):
        t = i / RATE
        v = (math.sin(2 * math.pi * fq * t) * env_exp(t, 0.016, 0.0004)
             + 0.45 * math.sin(2 * math.pi * fq * 2.76 * t) * env_exp(t, 0.007, 0.0004)
             + 0.25 * (rnd.random() * 2 - 1) * env_exp(t, 0.0015))
        s.append(v)
    return s


def beep(n_sec, fq):
    n = int(n_sec * RATE)
    r = int(0.003 * RATE)
    s = []
    for i in range(n):
        a = min(1.0, i / r, (n - 1 - i) / r)
        s.append(a * math.sin(2 * math.pi * fq * i / RATE))
    return s


def pcm(s, vol):
    peak = max(abs(v) for v in s) or 1.0
    d = [max(0, min(255, round(128 + 120 * vol * v / peak))) for v in s]
    # sanft auf die Mitte auslaufen lassen
    fade = min(len(d), int(0.004 * RATE))
    for k in range(fade):
        i = len(d) - fade + k
        d[i] = round(128 + (d[i] - 128) * (fade - k) / fade)
    return d


sounds = {
    # Mechanisch (Klack und Glocke)
    'SndM3': pcm(bell(0.40), 1.0),
    'SndM2': pcm(klack(0.035, 1), 1.0),
    'SndM1': pcm(klack(0.035, 2), 0.55),
    'SndM0': pcm(klack(0.030, 3, 1.15), 0.30),
    # Holzblock
    'SndH3': pcm(woodblock(0.08, 1400), 1.0),
    'SndH2': pcm(woodblock(0.08, 950), 1.0),
    'SndH1': pcm(woodblock(0.08, 950), 0.55),
    'SndH0': pcm(woodblock(0.06, 1100), 0.30),
    # Elektronisch (Piep)
    'SndE3': pcm(beep(0.06, 1760), 0.9),
    'SndE2': pcm(beep(0.05, 1320), 0.9),
    'SndE1': pcm(beep(0.05, 880), 0.55),
    'SndE0': pcm(beep(0.03, 880), 0.30),
}

total = 0
with open(os.path.join(out, 'msound.goh'), 'w') as f:
    f.write('/* Erzeugt von tools/gen_data.py - nicht von Hand aendern.\n')
    f.write(' * 8-Bit-PCM, vorzeichenlos, %d Hz, mono. */\n\n' % RATE)
    # je Klangart eine eigene Ressource (kleine Bloecke fuer den Heap)
    for res, pre in (('SoundMech', 'SndM'), ('SoundHolz', 'SndH'), ('SoundElek', 'SndE')):
        f.write('@start %s, data;\n\n' % res)
        for name, d in sounds.items():
            if not name.startswith(pre):
                continue
            total += len(d)
            f.write('@chunk byte %s[] = {\n' % name)
            for i in range(0, len(d), 16):
                f.write('    ' + ', '.join('0x%02x' % v for v in d[i:i + 16]) + ',\n')
            f.write('};\n\n')
        f.write('@end %s;\n\n' % res)

# zum Anhoeren: WAV-Dateien
try:
    import wave
    wd = os.path.join(here, '..', 'tools', 'klaenge')
    os.makedirs(wd, exist_ok=True)
    for name, d in sounds.items():
        w = wave.open(os.path.join(wd, name + '.wav'), 'wb')
        w.setnchannels(1); w.setsampwidth(1); w.setframerate(RATE)
        w.writeframes(bytes(d)); w.close()
except Exception as e:
    print('WAV nicht geschrieben:', e)

print('mdata.goh und msound.goh geschrieben (%d Bytes Klang)' % total)
