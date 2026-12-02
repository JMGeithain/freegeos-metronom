#!/usr/bin/env python3
"""Macht aus Metronom/metronom.goc reines C fuer den Pruefstand."""
import re, os
here = os.path.dirname(os.path.abspath(__file__))
s = open(os.path.join(here, '..', 'Metronom', 'metronom.goc')).read()

chunks = re.findall(r'@chunk char (\w+)\[\]\s*=\s*((?:"[^"]*"\s*)+);', s)
s = re.sub(r'^@include <[^>]*>\n', '', s, flags=re.M)
s = re.sub(r'^#include <[^>]*>\n', '', s, flags=re.M)
s = s.replace('@include "mdata.goh"', '#include "../Metronom/mdata.goh"')
s = s.replace('@include "msound.goh"', '')
s = re.sub(r'^@class .*?^@endc;\n', '', s, flags=re.M | re.S)
s = re.sub(r'^@classdecl .*\n', '', s, flags=re.M)
s = re.sub(r'^@start (\w+).*?^@end \1;\n', '', s, flags=re.M | re.S)

sig = {
    'MSG_VIS_RECALC_SIZE': 'dword %s(void)',
    'MSG_VIS_DRAW': 'void %s(GStateHandle gstate)',
    'MSG_METRO_SET_TEMPO': 'void %s(WWFixedAsDWord value)',
    'MSG_MP_SET_BELL': 'void %s(word selectedBooleans)',
    'MSG_MP_PLAY': 'void %s(word level, word rate)',
    'MSG_METRO_KEY': 'void %s(word character, word flags, word state)',
    'MSG_META_KBD_CHAR': 'void %s(word character, word flags, word state)',
    'MSG_META_START_SELECT': 'void %s(word xPosition, word yPosition, MouseReturnParams *retVal)',
    'MSG_GEN_PROCESS_CLOSE_APPLICATION': 'word %s(void)',
}
def meth(m):
    cls, msg = m.group(1), m.group(2)
    name = cls + '_' + msg
    if msg in sig:
        return sig[msg] % name
    if msg.startswith('MSG_METRO_SET') or msg.startswith('MSG_MP_SET'):
        return 'void %s(word selection)' % name
    return 'void %s(void)' % name
s = re.sub(r'^@method (\w+), (\w+)', meth, s, flags=re.M)
s = s.replace('@call MMetro::MSG_VIS_VUP_CREATE_GSTATE()', 'mock_create_gstate()')
s = s.replace('@send process::MSG_MP_PLAY(', 'mock_play(')
s = re.sub(r'@(?:call|send)\s+\w+::MSG_\w+\((?:[^()]|\((?:[^()]|\([^()]*\))*\))*\)', 'mock_noop()', s)
s = s.replace('return @callsuper();', 'return 0;').replace('@callsuper();', '')
s = re.sub(r'@(Str\w+|Snd\w+)', r'S_\1', s)
s = s.replace('@MMetro', '0')
assert '@' not in re.sub(r'/\*.*?\*/', '', s, flags=re.S), [l for l in s.split('\n') if '@' in l and '/*' not in l][:5]

head = ['#include "mock.h"',
        'static struct { struct { sword R_left, R_top; } VI_bounds; } mockSelf, *pself = &mockSelf;']
for n, v in chunks:
    head.append('static const char S_%s[] = %s;' % (n, v))
for n in ['SndM0','SndM1','SndM2','SndM3','SndH0','SndH1','SndH2','SndH3','SndE0','SndE1','SndE2','SndE3']:
    head.append('static const char S_%s[] = "x";' % n)
open(os.path.join(here, 'harness_gen.c'), 'w').write('\n'.join(head) + '\n' + s)
print('harness_gen.c geschrieben')
