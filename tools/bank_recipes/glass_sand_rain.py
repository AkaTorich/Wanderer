# Wanderer: the Glass Sand Rain bank: 256 effects in the manner of 2000s psytrance, written as recipes: zaps,
# bubbles, buzzers and the rest, each of glass (clean, ringing), of sand (noise and grit) and of rain (wet, resonant).
# Every number is the position of a knob as the panel prints it. Run:
#   python tools/bank_recipes/glass_sand_rain.py
# It reads the parameter list from src/engine/param_list.h and writes data/banks/12_glass_sand_rain.wandererbank.
import glob
import os
import re

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
BANK_NAME = 'Glass Sand Rain'
BANK_FILE = os.path.join(ROOT, 'data', 'banks', '12_glass_sand_rain.wandererbank')
NAME_LENGTH = 24

# ---- the parameters and their Init values
ORDER = []
INIT = {}
for line in open(os.path.join(ROOT, 'src', 'engine', 'param_list.h'), encoding='utf-8'):
    found = re.match(r'WANDERER_PARAM\(\w+,\s*"(\w+)",\s*(-?[\d.]+)f,\s*(-?[\d.]+)f,\s*(-?[\d.]+)f', line)
    if found:
        ORDER.append(found.group(1))
        INIT[found.group(1)] = (float(found.group(2)), float(found.group(3)), float(found.group(4)))

# ---- positions of the switches
k32, k16, k8, k4, k2, k1 = range(6)
TRI, SQ, SH, OSC3, MOD2, PGM = range(6)                       # bus source
PITCH, OSC2PITCH, OSC3PITCH, FILTER, WAVE, PGMDEST = range(6) # bus destination
BY_FILTER_ENV, BY_VELOCITY, BY_PRESSURE, ON = range(4)        # bus shaping
P_NOISE, P_FILTER_ENV, P_AMP_ENV, P_SMOOTH, P_OSC1, P_OSC2 = range(6)
TO_LFO_RATE, TO_RESONANCE, TO_SPACING, TO_PAN, TO_LEVEL1, TO_LEVEL2, TO_LEVEL3, TO_NOISE = range(8)
FREE, TO_CLOCK, TO_KEY, TO_ENV_GATE = range(4)
GATE_INPUT, GATE_LFO, GATE_CLOCK, GATE_KEYS, GATE_ON, GATE_OFF = range(6)
TRIANGLE, SAW, SQUARE, PULSE = 0.0, 3.33, 6.67, 10.0
PULSE35, PULSE25, PULSE15, PULSE10 = 7.7, 8.5, 9.2, 9.6
# CUTOFF where the singing filter (RESONANCE 10, KB CONT. AMOUNT 10) plays the key's pitch and octaves above it
AT_KEY, OCTAVE_UP, TWO_UP = 4.019, 5.103, 6.186


class P:
    def __init__(self, name):
        assert len(name) <= NAME_LENGTH, name
        self.name = name
        self.v = {}
        self.set('osc_1_on', 0).set('keyboard_mode', 2)

    def set(self, key, value):
        low, high, _ = INIT[key]
        assert low <= value <= high, (self.name, key, value)
        self.v[key] = float(value)
        return self

    # ---- oscillators and mixer
    def osc1(self, octave, wave, level):
        return self.set('osc_1_on', 1).set('osc_1_octave', octave).set('osc_1_wave', wave).set('osc_1_level', level)

    def osc2(self, octave, frequency, wave, level):
        return (self.set('osc_2_on', 1).set('osc_2_octave', octave).set('osc_2_frequency', frequency)
                .set('osc_2_wave', wave).set('osc_2_level', level))

    def osc3Silent(self, octave, frequency, wave):
        return self.set('osc_3_on', 0).set('osc_3_octave', octave).set('osc_3_frequency', frequency).set('osc_3_wave', wave)

    def osc3Lfo(self, octave, frequency, wave):
        return self.osc3Silent(octave, frequency, wave).set('osc_3_range', 0).set('osc_3_kb_control', 0)

    def osc3Free(self):             return self.set('osc_3_kb_control', 0)
    def noise(self, level):         return self.set('noise_on', 1).set('noise_level', level)
    def sync(self):                 return self.set('osc_sync', 1)
    def fm(self):                   return self.set('osc_fm', 1)

    # ---- filters
    def filter(self, cutoff, resonance, keyboard, envelope):
        return (self.set('cutoff', cutoff).set('resonance', resonance).set('kb_amount', keyboard)
                .set('filter_env_amount', envelope))

    # the filter shut until its envelope opens it: a clean oscillator is heard only while the envelope is up
    def closed(self, cutoff=3.0, resonance=0.0, amount=5.0):
        return self.filter(cutoff, resonance, 0, amount)

    def spacing(self, octaves):     return self.set('spacing', octaves)
    def highLow(self, octaves):     return self.set('filter_mode', 1).set('spacing', octaves)
    def poles(self, a, b):          return self.set('filter_a_poles', a - 1).set('filter_b_poles', b - 1)

    # ---- envelopes
    def filterEnv(self, a, d, s, r):
        return self.set('filter_attack', a).set('filter_decay', d).set('filter_sustain', s).set('filter_release', r)

    def volumeEnv(self, a, d, s, r):
        return self.set('volume_attack', a).set('volume_decay', d).set('volume_sustain', s).set('volume_release', r)

    # the filter envelope as one stroke: up in a, down in d
    def stroke(self, a, d):         return self.filterEnv(a, d, 0, d)
    # the filter envelope as a climb that stays up
    def climb(self, a, r=4.0):      return self.filterEnv(a, 0, 10, r)
    # the volume: one shot that dies away, or held by the key
    def shot(self, d, r):           return self.volumeEnv(0, d, 0, r).set('trigger_mode', 1)
    def held(self, r):              return self.volumeEnv(0, 6, 10, r)

    # the filter envelope starts again from the LFO's square or from the clock while the keys hold the volume
    def filterGate(self, source):
        return self.set('env_gate', 1).set('filter_env_gate_source', source).set('amp_env_gate_source', GATE_KEYS)

    def byLfo(self, rate):          return self.filterGate(GATE_LFO).lfo(rate)
    def byClock(self, divider):     return self.filterGate(GATE_CLOCK).set('lfo_clock_divider', divider)  # 12: sixteenths

    # ---- LFO and busses. The wheel's bus is opened by the key's velocity; the pedal's bus is always on.
    def lfo(self, rate, place=FREE):
        return self.set('lfo_rate', rate).set('lfo_sync', place)

    def wheel(self, source, destination, amount, shaping=ON):
        return (self.set('mw_source', source).set('mw_destination', destination).set('mw_amount', amount)
                .set('mw_shaping', shaping).set('pot_map_3_source', 3).set('pot_map_3_destination', 1)
                .set('pot_map_3_amount', 3))

    def pedal(self, source, destination, amount, shaping=ON):
        return (self.set('pedal_source', source).set('pedal_destination', destination).set('pedal_amount', amount)
                .set('pedal_shaping', shaping))

    def wheelPgm(self, source, destination=0):
        return self.set('pgm_mw_source', source).set('pgm_mw_destination', destination)

    def pedalPgm(self, source, destination=0):
        return self.set('pgm_pedal_source', source).set('pgm_pedal_destination', destination)

    # the filter envelope moves the pitch (pedal's bus): 10 is three octaves
    def pitchEnv(self, amount):
        return self.pedal(PGM, PITCH, amount).pedalPgm(P_FILTER_ENV)

    # a source at level 0 that the filter envelope lets through (pedal's bus)
    def opened(self, destination):
        return self.pedal(PGM, PGMDEST, 10).pedalPgm(P_FILTER_ENV, destination)

    def volume(self, level):        return self.set('master_volume', level)
    def retrigger(self):            return self.set('trigger_mode', 1)
    def clock(self, divider):       return self.set('lfo_clock_divider', divider)

    def osc3(self, octave, frequency, wave, level):
        return (self.set('osc_3_on', 1).set('osc_3_octave', octave).set('osc_3_frequency', frequency)
                .set('osc_3_wave', wave).set('osc_3_level', level))

    # a bus that opens and shuts a mixer level (or moves the pan) straight from its source
    def pedalTo(self, source, destination, amount=10):
        return self.pedal(source, PGMDEST, amount).set('pgm_pedal_destination', destination)

    def wheelTo(self, source, destination, amount=10):
        return self.wheel(source, PGMDEST, amount).set('pgm_mw_destination', destination)


# The first half of every material: short buzzing stabs, squelches and talkers, bubbles (a small hop of pitch, not a
# slide), fading echoes, repeats that speed up or slow down, voices from frequency modulation. No wide slides of
# pitch: those are lasers.
def glass():
    return [
        'STB',  # stabs
        P('Glass Stab').osc1(k4, SAW, 8).osc2(k4, 7, SAW, 7).filter(6, 5, 3, 2.4).highLow(0.8).stroke(0, 4.6)
            .shot(5.2, 4.6).volume(7),
        P('Sync Glass Stab').osc1(k4, SAW, 3).osc2(k2, 3, SAW, 9).sync().filter(8.6, 3, 0, 0).highLow(0.6)
            .stroke(0, 4.6).shot(5, 4.4).pedal(PGM, OSC2PITCH, 2).pedalPgm(P_FILTER_ENV).volume(7),
        P('Metal Stab').osc1(k4, TRIANGLE, 9).osc3Silent(k4, 5.7, SQUARE).osc3Free().fm().filter(8.6, 3, 2, 1)
            .stroke(0, 4.4).shot(5, 4.4).volume(7.4),
        P('Buzz Stab Glass').osc1(k8, PULSE10, 9).osc2(k4, 0.2, PULSE10, 8).filter(8.6, 5, 0, 1).highLow(0.4)
            .stroke(0, 4.4).shot(4.8, 4.2).volume(7),
        P('Bell Stab').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 3.7, TRIANGLE).fm().filter(9, 0, 3, 0).stroke(0, 4.6)
            .shot(5.2, 4.8).pedal(PGM, OSC3PITCH, 1.4).pedalPgm(P_FILTER_ENV).volume(7.8),
        P('Glass Stab 16').osc1(k4, SAW, 8).osc2(k4, 7, SAW, 7).closed(2.4, 5, 4).stroke(0, 4.2).held(4.4)
            .byClock(12).volume(7),
        P('Reverse Glass Stab').osc1(k4, SAW, 8).osc2(k2, 0.1, SAW, 6).filter(5, 6, 3, 3).highLow(0.6).climb(5.6, 3)
            .volumeEnv(5.6, 3, 0, 3).retrigger().volume(7),
        P('Shard Stab').noise(6).osc1(k2, PULSE15, 8).filter(9, 4, 0, 1).highLow(1.6).stroke(0, 4.2).shot(4.6, 4.2).volume(7),
        P('Octave Glass Stab').osc1(k4, SQUARE, 8).osc2(k2, 0, PULSE25, 7).filter(6.6, 6, 3, 2.6).stroke(0, 4.8)
            .shot(5.4, 4.8).volume(7),
        'SQL',  # squelches and talkers
        P('Glass Talker').osc1(k4, PULSE25, 8).filter(6.4, 8.4, 3, 0).spacing(1.4).held(4.4).lfo(7.4)
            .pedal(SH, FILTER, 2).volume(7),
        P('Glass Gurgle').osc1(k4, SAW, 8).filter(6, 8.6, 3, 0).spacing(1.6).held(4.4).lfo(8.8).pedal(SH, FILTER, 2.4).volume(7),
        P('Liquid Glass').osc1(k4, TRIANGLE, 9).filter(5.6, 8.8, 6, 0).spacing(1.8).volumeEnv(3, 6, 10, 6).lfo(6.4)
            .pedal(PGM, FILTER, 2.4).pedalPgm(P_SMOOTH).volume(7.6),
        P('Vowel Glass').osc1(k4, SAW, 8).osc2(k4, 0.08, SAW, 7).filter(5.6, 8.2, 3, 0).spacing(1).held(5).lfo(3.6)
            .pedal(TRI, FILTER, 1.6).wheel(PGM, PGMDEST, 6).wheelPgm(P_SMOOTH, TO_SPACING).volume(6.8),
        P('Squelch On Glass').osc1(k4, SAW, 8).filter(4.6, 8.6, 4, 2.6).poles(2, 4).spacing(1.5).stroke(0, 4.8)
            .shot(5.6, 5).volume(7),
        P('Glass Squelch 16').osc1(k4, SAW, 8).filter(4.6, 8.6, 3, 2.4).spacing(1.4).stroke(0, 4).held(4.4)
            .byClock(12).lfo(7, TO_CLOCK).wheel(SH, FILTER, 1.6).volume(7),
        P('Wah Glass').osc1(k2, PULSE35, 7).filter(6, 8.4, 4, 0).highLow(0.4).held(4.6).lfo(5.6).pedal(TRI, FILTER, 2.4).volume(7),
        P('Glass Worm').osc1(k4, SAW, 8).filter(5, 8.8, 5, 0).spacing(-1.2).volumeEnv(2, 6, 10, 5).lfo(7.8)
            .pedal(TRI, FILTER, 1.8).wheel(PGM, PGMDEST, 5).wheelPgm(P_SMOOTH, TO_SPACING).volume(7.2),
        'BUB',  # bubbles
        P('Glass Bubble').osc1(k4, TRIANGLE, 9).filter(8.6, 0, 0, 0).filterEnv(4, 5, 10, 5).shot(4.4, 4.2)
            .pitchEnv(1.4).volume(8.2),
        P('Glass Bubbles').osc1(k4, TRIANGLE, 9).closed().stroke(4, 3).held(4.4).byLfo(6.6).pitchEnv(1.4)
            .wheel(SH, PITCH, 2).volume(8.2),
        P('Champagne').osc1(k2, TRIANGLE, 9).closed().stroke(3.6, 2.8).held(4.4).byLfo(9.2).pitchEnv(1)
            .wheel(SH, PITCH, 3).volume(8.4),
        P('Soda Fizz').osc1(k1, TRIANGLE, 9).noise(2).closed(3.4).stroke(3, 2.6).held(4).byLfo(9.8)
            .wheel(SH, PITCH, 3.6).pedal(PGM, PGMDEST, 6).pedalPgm(P_NOISE, TO_LFO_RATE).volume(8.2),
        P('Singing Bubbles').noise(1).filter(OCTAVE_UP, 10, 10, 0.3).stroke(4, 3.4).held(4.6).byLfo(7)
            .wheel(SH, FILTER, 1.2).volume(8.4),
        P('Bubble Echo').osc1(k4, TRIANGLE, 9).closed().stroke(4, 3).volumeEnv(0, 7.4, 0, 6).byLfo(6.4)
            .pitchEnv(1.4).volume(8.2),
        P('Bubbles Speeding Up').osc1(k4, TRIANGLE, 9).closed().stroke(3.8, 2.8).volumeEnv(7.6, 6, 10, 5).byLfo(5)
            .pitchEnv(1.2).wheel(PGM, PGMDEST, 6).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(8.2),
        P('Bubbles Slowing Down').osc1(k2, TRIANGLE, 9).closed().stroke(3.8, 2.8).shot(7.6, 6).byLfo(5.4)
            .pitchEnv(1.2).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(8.2),
        P('Crystal Bubbles 16').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 3.7, TRIANGLE).fm().closed().stroke(3.6, 3.2)
            .held(4.4).byClock(12).lfo(7, TO_CLOCK).pitchEnv(1).wheel(SH, PITCH, 2.4).volume(8.2),
        'SPN',  # repeats that speed up or slow down
        P('Glass Spin Up').osc1(k4, SAW, 8).filter(6.4, 8, 3, 0).highLow(0.6).volumeEnv(7.6, 6, 10, 4).lfo(3)
            .pedal(SQ, FILTER, 2).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7),
        P('Glass Spin Down').osc1(k2, PULSE25, 8).filter(6.4, 8, 3, 0).highLow(0.6).shot(7.8, 6).lfo(4)
            .pedal(TRI, FILTER, 2.4).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7),
        P('Dropped Marble').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 4.3, TRIANGLE).fm().closed(3.4).stroke(0, 3.4)
            .shot(7.6, 6).byLfo(5).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(8.2),
        P('Marble Roll Up').osc1(k1, TRIANGLE, 9).osc3Silent(k1, 4.3, TRIANGLE).fm().closed(3.4).stroke(0, 3.4)
            .volumeEnv(7.6, 6, 10, 4).byLfo(4.6).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(8.2),
        P('Tremolo Rise Glass').osc1(k2, TRIANGLE, 8).osc2(k2, 7, TRIANGLE, 7).filter(9, 0, 0, 0)
            .volumeEnv(7.4, 6, 10, 5).lfo(4).pedalTo(SQ, TO_LEVEL2).wheel(PGM, PGMDEST, 7)
            .wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.6),
        P('Glass Stutter Fall').osc1(k4, PULSE15, 8).filter(7.6, 7, 3, 0).highLow(0.4).shot(7.6, 6).lfo(6)
            .pedalTo(SQ, TO_LEVEL1).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7),
        'ECH',  # fading echoes
        P('Glass Tick Echo').osc1(k1, TRIANGLE, 9).closed(3.4).stroke(0, 3.2).volumeEnv(0, 7.6, 0, 6).byLfo(6).volume(8.4),
        P('Bell Echo').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 3.7, TRIANGLE).fm().closed(3.4).stroke(0, 4.4)
            .volumeEnv(0, 7.8, 0, 6.4).byLfo(5.4).volume(8.2),
        P('Ping Echo').noise(0).filter(TWO_UP, 9.6, 10, 0).spacing(1.42).stroke(0, 3.6).volumeEnv(0, 7.6, 0, 6.4)
            .byLfo(5.8).opened(TO_NOISE).volume(8.2),
        P('Clang Echo').osc1(k4, TRIANGLE, 9).osc3Silent(k4, 5.7, SQUARE).osc3Free().fm().closed(3.6).stroke(0, 4)
            .volumeEnv(0, 7.6, 0, 6).byLfo(6.2).volume(7.8),
        P('Echo In Thirds').osc1(k2, TRIANGLE, 9).closed().stroke(0, 4).volumeEnv(0, 7.8, 0, 6.4).byClock(36)
            .wheel(SH, PITCH, 1.4).volume(8.2),
        P('Dotted Glass Echo').osc1(k1, TRIANGLE, 8).osc2(k1, 4, TRIANGLE, 6).closed(3.6).stroke(0, 3.8)
            .volumeEnv(0, 7.6, 0, 6).byClock(18).volume(8),
        'VOX',  # voices
        P('Glass Alien Talk').osc1(k4, TRIANGLE, 9).osc3Silent(k4, 2.6, TRIANGLE).osc3Free().fm().filter(8, 5, 2, 0)
            .held(4.6).lfo(7).pedal(SH, OSC3PITCH, 3).wheel(PGM, FILTER, 1.6).wheelPgm(P_SMOOTH).volume(7.4),
        P('Crystal Radio').osc1(k2, TRIANGLE, 9).osc3Silent(k2, 5.5, SQUARE).osc3Free().fm().filter(8.6, 6, 0, 0)
            .highLow(0.4).held(4.4).lfo(6).pedal(PGM, OSC3PITCH, 4).pedalPgm(P_SMOOTH).volume(7.2),
        P('Kaleidoscope').osc1(k2, TRIANGLE, 9).osc2(k1, 3, TRIANGLE, 7).osc3Lfo(k4, 2, TRIANGLE).fm()
            .filter(9, 3, 0, 0).volumeEnv(4, 6, 10, 6).lfo(6.6).pedal(SH, OSC2PITCH, 2).wheel(OSC3, FILTER, 2).volume(7.6),
        P('Glass Morph').osc1(k4, TRIANGLE, 9).osc3Silent(k2, 0, TRIANGLE).fm().filter(8.6, 3, 3, 0)
            .volumeEnv(5, 6, 10, 6).lfo(1.6).pedal(TRI, OSC3PITCH, 2.4).volume(7.6),
        P('Bell Wobble').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 3.7, TRIANGLE).fm().filter(9, 0, 3, 0).shot(7.4, 6.6)
            .lfo(8).pedal(TRI, OSC3PITCH, 0.8).volume(7.8),
    ]


def sand():
    return [
        'STB',  # stabs
        P('Sand Stab').osc1(k8, SAW, 9).osc2(k8, 7, SAW, 7).noise(5).filter(5, 5, 3, 2.6).stroke(0, 4.6)
            .shot(5.2, 4.6).volume(6.6),
        P('Grit Sync Stab').osc1(k8, SAW, 3).osc2(k4, 4, SAW, 9).sync().noise(4).filter(8, 4, 0, 0).stroke(0, 4.6)
            .shot(5, 4.4).pedal(PGM, OSC2PITCH, 2).pedalPgm(P_FILTER_ENV).volume(6.6),
        P('Dust Stab').noise(10).osc1(k16, SQUARE, 8).filter(6, 3, 0, 2).highLow(1.4).stroke(0, 4.2).shot(4.8, 4.2).volume(6.6),
        P('Fuzz Stab').osc1(k16, SQUARE, 10).osc2(k16, 0.2, SAW, 9).filter(4.6, 7, 2, 2.6).stroke(0, 4.8)
            .shot(5.4, 4.8).pedal(PGM, PITCH, 1.4).pedalPgm(P_NOISE).volume(6.4),
        P('Rasp Stab').osc1(k16, PULSE15, 9).noise(5).filter(6, 6, 2, 1.4).highLow(0.2).stroke(0, 4.4).shot(5, 4.4)
            .pedal(PGM, WAVE, 6).pedalPgm(P_NOISE).volume(6.6),
        P('Sand Stab 16').osc1(k8, SAW, 9).osc2(k8, 7, SAW, 7).closed(1.6, 5, 4.4).stroke(0, 4.2).held(4.4)
            .byClock(12).wheel(PGM, PITCH, 1.2).wheelPgm(P_NOISE).volume(6.8),
        P('Reverse Sand Stab').noise(8).osc1(k8, SAW, 8).filter(4, 6, 0, 3).climb(5.6, 3).volumeEnv(5.6, 3, 0, 3)
            .retrigger().volume(6.6),
        P('Scratch Stab').osc1(k16, PULSE15, 9).noise(6).filter(5, 7, 0, 2.4).stroke(0, 4).shot(4.6, 4)
            .pedal(PGM, WAVE, 8).pedalPgm(P_FILTER_ENV).volume(6.6),
        P('Buzz Stab Sand').osc1(k16, PULSE10, 10).osc2(k8, 0.3, PULSE10, 8).noise(3).filter(7, 5, 0, 1)
            .stroke(0, 4.4).shot(4.8, 4.2).volume(6.6),
        'SQL',  # squelches and talkers
        P('Sand Talker').noise(6).osc1(k8, SAW, 8).filter(5.4, 8.4, 0, 0).spacing(1.4).held(4.4).lfo(7.4)
            .pedal(SH, FILTER, 2).volume(6.6),
        P('Dune Gurgle').osc1(k16, SAW, 8).noise(5).filter(4.6, 8.6, 0, 0).spacing(-1).held(4.6).lfo(8.6)
            .pedal(SH, FILTER, 2.4).volume(6.6),
        P('Acid Dust').osc1(k8, SAW, 8).noise(6).filter(4, 8.6, 3, 2.6).stroke(0, 4.8).shot(5.6, 4.6)
            .pedal(PGM, PITCH, 1).pedalPgm(P_NOISE).volume(6.6),
        P('Acid Dust 16').osc1(k8, SAW, 8).noise(5).filter(4, 8.6, 0, 2.4).stroke(0, 4).held(4.4).byClock(12)
            .lfo(7, TO_CLOCK).wheel(SH, FILTER, 1.6).volume(6.6),
        P('Wandering Sand').noise(8).filter(5, 8.8, 0, 0).held(5).lfo(7).pedal(PGM, FILTER, 2.4).pedalPgm(P_SMOOTH)
            .wheel(PGM, PGMDEST, 8).wheelPgm(P_SMOOTH, TO_PAN).volume(6.8),
        P('Sand Wah').noise(9).filter(5.4, 8.4, 0, 0).highLow(0.2).held(4.6).lfo(5.6).pedal(TRI, FILTER, 2.4).volume(6.6),
        P('Dry Vowels').osc1(k16, PULSE25, 9).noise(4).filter(5, 8.4, 0, 0).spacing(1.6).held(5).lfo(4)
            .pedal(TRI, FILTER, 1.6).wheel(PGM, PGMDEST, 6).wheelPgm(P_SMOOTH, TO_SPACING).volume(6.6),
        P('Buried Signal').osc1(k4, SQUARE, 8).noise(8).filter(6.6, 8, 0, 0).highLow(-0.6).held(4.4).lfo(8.4)
            .pedalTo(SQ, TO_LEVEL1).wheel(SH, PITCH, 2).volume(6.8),
        'BUB',  # bubbles
        P('Sand Bubble').noise(9).filter(5, 9.2, 0, 0.8).filterEnv(4, 5, 10, 5).shot(4.4, 4.2).volume(7.4),
        P('Sand Bubbles').noise(0).filter(5, 9.2, 0, 0.8).stroke(4, 3).held(4.4).byLfo(6.6).opened(TO_NOISE)
            .wheel(SH, FILTER, 1.4).volume(7.6),
        P('Dry Pops').noise(0).filter(5.6, 9, 0, 0).stroke(0, 3).held(4).byLfo(8.6).opened(TO_NOISE)
            .wheel(SH, FILTER, 2).volume(7.6),
        P('Dust Boil').noise(8).filter(5, 9.2, 0, 0).held(4.6).lfo(9).pedal(SH, FILTER, 1.6).volume(6.8),
        P('Grain Bubbles').osc1(k8, TRIANGLE, 9).closed().stroke(4, 3).held(4.6).byLfo(7).pitchEnv(1.4)
            .wheel(PGM, PITCH, 1.6).wheelPgm(P_NOISE).volume(7.8),
        P('Sand Bubbles 16').noise(0).filter(5.2, 9.2, 0, 0.8).stroke(3.8, 3.2).held(4.4).byClock(12)
            .lfo(7, TO_CLOCK).opened(TO_NOISE).wheel(SH, FILTER, 1.2).volume(7.6),
        P('Sand Bubbles Faster').noise(0).filter(5, 9.2, 0, 0.8).stroke(3.8, 2.8).volumeEnv(7.6, 6, 10, 5).byLfo(5)
            .opened(TO_NOISE).wheel(PGM, PGMDEST, 6).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.6),
        P('Sand Bubbles Slowing').noise(0).filter(5.4, 9.2, 0, 0.8).stroke(3.8, 2.8).shot(7.6, 6).byLfo(5.4)
            .opened(TO_NOISE).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.6),
        'SPN',  # repeats that speed up or slow down
        P('Sand Spin Up').noise(9).filter(5.6, 8.4, 0, 0).highLow(0.4).volumeEnv(7.6, 6, 10, 4).lfo(3)
            .pedal(SQ, FILTER, 2).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(6.6),
        P('Sand Spin Down').noise(9).osc1(k16, SAW, 6).filter(5.6, 8.4, 0, 0).shot(7.8, 6).lfo(4)
            .pedal(TRI, FILTER, 2.4).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(6.6),
        P('Shaker Speeding Up').noise(0).filter(9, 2, 0, 1).highLow(1.8).poles(2, 2).stroke(0, 3.4)
            .volumeEnv(7.6, 6, 10, 4).byLfo(5).opened(TO_NOISE).wheel(PGM, PGMDEST, 7)
            .wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.4),
        P('Rattle Slowing Down').noise(0).filter(8.6, 5, 0, 0).highLow(0.6).stroke(0, 3).shot(7.8, 6).byLfo(5.4)
            .opened(TO_NOISE).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.4),
        P('Helicopter Dust').noise(9).osc1(k32, SAW, 7).filter(5, 6, 0, 0).volumeEnv(6, 6, 10, 6).lfo(6)
            .pedalTo(TRI, TO_NOISE, 8).wheel(PGM, PGMDEST, 5).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(6.4),
        P('Sand Stutter Fall').osc1(k16, PULSE15, 9).noise(5).filter(6.6, 6, 0, 0).shot(7.6, 6).lfo(6)
            .pedalTo(SQ, TO_LEVEL1).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(6.6),
        'ECH',  # fading echoes
        P('Dust Clap Echo').noise(0).filter(7, 4, 0, 1).highLow(1.2).stroke(0, 3.8).volumeEnv(0, 7.6, 0, 6).byLfo(6)
            .opened(TO_NOISE).volume(7.4),
        P('Sand Tick Echo').noise(0).filter(9, 6, 0, 0).highLow(0.4).stroke(0, 3).volumeEnv(0, 7.6, 0, 6).byLfo(6.6)
            .opened(TO_NOISE).volume(7.6),
        P('Dry Thump Echo').osc1(k16, TRIANGLE, 0).filter(6, 2, 0, 1).stroke(0, 4.2).volumeEnv(0, 7.8, 0, 6.4)
            .byLfo(5.4).opened(TO_LEVEL1).wheel(PGM, PITCH, 1.4).wheelPgm(P_NOISE).volume(7.6),
        P('Sand Echo In Thirds').noise(0).filter(5.4, 9, 0, 0.8).stroke(0, 3.8).volumeEnv(0, 7.8, 0, 6.4).byClock(36)
            .opened(TO_NOISE).volume(7.6),
        P('Dotted Dust Echo').noise(0).filter(7.6, 7, 0, 0).highLow(0.3).stroke(0, 3.6).volumeEnv(0, 7.6, 0, 6)
            .byClock(18).opened(TO_NOISE).volume(7.6),
        P('Gravel Echo').noise(0).filter(7, 2, 0, 2).highLow(2.4).poles(2, 3).stroke(0, 4).volumeEnv(0, 7.6, 0, 6)
            .byLfo(5.8).opened(TO_NOISE).volume(7.4),
        'VOX',  # voices
        P('Sand Alien Talk').osc1(k8, TRIANGLE, 9).osc3Silent(k8, 2.6, TRIANGLE).osc3Free().fm().noise(4)
            .filter(7, 5, 2, 0).held(4.6).lfo(7).pedal(SH, OSC3PITCH, 3).wheel(PGM, FILTER, 1.6).wheelPgm(P_SMOOTH).volume(6.8),
        P('Sand Radio').noise(8).osc1(k2, TRIANGLE, 6).osc3Silent(k1, 5.5, SQUARE).osc3Free().fm()
            .filter(7.4, 7.6, 0, 0).highLow(0.1).volumeEnv(2, 6, 10, 5).lfo(6).pedal(PGM, OSC3PITCH, 4)
            .pedalPgm(P_SMOOTH).volume(6.6),
        P('Grit Morph').osc1(k8, TRIANGLE, 9).osc3Silent(k8, 0, SAW).fm().noise(3).filter(7, 4, 3, 0)
            .volumeEnv(5, 6, 10, 6).lfo(1.6).pedal(TRI, OSC3PITCH, 2.4).volume(6.8),
        P('Heat Haze').osc1(k2, TRIANGLE, 6).noise(5).filter(8.4, 6, 0, 0).highLow(0.8).volumeEnv(7, 6, 10, 7)
            .lfo(8.2).pedal(PGM, PITCH, 0.8).pedalPgm(P_SMOOTH).volume(7.2),
        P('Broken Transmission').osc1(k4, TRIANGLE, 9).osc3Silent(k16, 6, SQUARE).osc3Free().fm().noise(5)
            .filter(7.6, 6, 0, 0).held(4).lfo(9).pedalTo(SH, TO_LEVEL1).wheel(SH, OSC3PITCH, 4).volume(6.8),
    ]


def rain():
    return [
        'STB',  # stabs
        P('Wet Stab').osc1(k8, SAW, 9).osc2(k8, 7, SAW, 7).filter(4.4, 8, 3, 2.6).stroke(0, 4.6).shot(5.2, 4.6).volume(6.8),
        P('Wet Sync Stab').osc1(k8, SAW, 3).osc2(k4, 3, SAW, 9).sync().filter(5, 8, 0, 2).stroke(0, 4.6).shot(5, 4.4)
            .pedal(PGM, OSC2PITCH, 2).pedalPgm(P_FILTER_ENV).volume(6.8),
        P('Squelch Stab').osc1(k8, PULSE25, 9).filter(3.8, 8.8, 2, 3).stroke(0, 4.4).shot(5, 4.4).volume(7),
        P('Splash Stab').noise(8).osc1(k8, TRIANGLE, 8).filter(5, 7, 0, 2.6).highLow(1).stroke(0, 4.4).shot(5, 4.6).volume(6.8),
        P('Vowel Stab').osc1(k8, SAW, 9).filter(4.4, 8.4, 0, 2.4).spacing(1.6).stroke(0, 4.8).shot(5.4, 4.8)
            .pedal(PGM, PGMDEST, 4).pedalPgm(P_FILTER_ENV, TO_SPACING).volume(7),
        P('Wet Stab 16').osc1(k8, SAW, 9).osc2(k8, 7, SAW, 7).filter(2.4, 8.4, 0, 4.4).stroke(0, 4.2).held(4.4)
            .byClock(12).volume(6.8),
        P('Reverse Wet Stab').osc1(k8, SAW, 9).filter(3.4, 8.4, 0, 3).climb(5.6, 3).volumeEnv(5.6, 3, 0, 3)
            .retrigger().volume(7),
        P('Buzz Stab Wet').osc1(k16, PULSE10, 10).osc2(k8, 0.2, PULSE10, 8).filter(4.6, 8.4, 2, 2.4).spacing(1)
            .stroke(0, 4.4).shot(4.8, 4.2).volume(6.8),
        P('Thunder Stab').noise(10).osc1(k32, SAW, 10).filter(3.6, 5, 0, 3).stroke(0, 5).shot(5.8, 5.4).volume(6.4),
        'SQL',  # squelches and talkers
        P('Rain Talker').osc1(k8, SAW, 9).filter(4.6, 8.6, 3, 0).spacing(1.2).held(4.6).lfo(7.4).pedal(SH, FILTER, 2).volume(7),
        P('Rain Gargle').osc1(k8, SAW, 9).filter(4.6, 8.8, 3, 0).spacing(1).held(4.6).lfo(8.8).pedal(TRI, FILTER, 2.4)
            .wheel(PGM, PGMDEST, 6).wheelPgm(P_SMOOTH, TO_SPACING).volume(7),
        P('Acid Rain').osc1(k8, SAW, 9).filter(4, 8.8, 0, 2.6).stroke(0, 4).held(4.6).byLfo(8.4).wheel(SH, PITCH, 2).volume(7),
        P('Acid Rain 16').osc1(k8, SAW, 9).filter(4.4, 8.6, 0, 2.4).stroke(0, 4.2).held(4.6).byClock(12)
            .lfo(7, TO_CLOCK).wheel(SH, FILTER, 1.6).volume(7),
        P('Squelch Rain Loop').osc1(k8, PULSE25, 9).filter(3.8, 8.8, 2, 2.8).stroke(0, 4.6).held(4.6).byLfo(6.4)
            .wheel(SH, FILTER, 1.2).volume(7),
        P('Bubble Stream').osc1(k4, TRIANGLE, 9).filter(5.6, 8.6, 4, 0).held(4).lfo(8.6).pedal(SQ, PITCH, 1.4)
            .wheel(PGM, FILTER, 1.6).wheelPgm(P_SMOOTH).volume(7.6),
        P('Underwater Signal').osc1(k4, TRIANGLE, 9).osc3Lfo(k2, 3, TRIANGLE).filter(4.6, 8.8, 3, 0).spacing(1.2)
            .volumeEnv(3, 6, 10, 6).lfo(7).pedal(OSC3, FILTER, 2.4).wheel(SH, PITCH, 1.4).volume(7.4),
        P('Wet Vowels').osc1(k8, SAW, 9).osc2(k8, 0.1, SAW, 7).filter(4.6, 8.4, 2, 0).spacing(1.6).held(5).lfo(3.6)
            .pedal(TRI, FILTER, 1.6).wheel(PGM, PGMDEST, 6).wheelPgm(P_SMOOTH, TO_SPACING).volume(6.8),
        P('Rain On Tin Roof').noise(0).filter(7, 9.2, 0, 0).stroke(0, 3.4).held(5).byLfo(9.4).opened(TO_NOISE)
            .wheel(SH, FILTER, 2.4).volume(7.8),
        'BUB',  # drops and bubbles
        P('Raindrop').osc1(k2, TRIANGLE, 9).filter(8.6, 0, 0, 0).filterEnv(3.8, 5, 10, 5).shot(4.4, 4.2)
            .pitchEnv(1.2).volume(8.2),
        P('Heavy Drop').osc1(k4, TRIANGLE, 10).filter(6, 8, 0, 1).filterEnv(4.4, 5, 10, 5).shot(5, 4.8).pitchEnv(1.8).volume(8),
        P('Drop In A Cup').noise(1).filter(OCTAVE_UP, 10, 10, 0.4).filterEnv(4, 5, 10, 5).shot(5, 4.6).volume(8.6),
        P('Cave Drip').noise(1).filter(TWO_UP, 10, 10, 0.3).spacing(1.42).stroke(3.6, 6).shot(6.6, 6.2).volume(8.6),
        P('Slow Dripping').osc1(k2, TRIANGLE, 9).closed(3, 8).stroke(4, 3.6).held(5).byLfo(4.4).pitchEnv(1.4)
            .wheel(SH, PITCH, 1).volume(8),
        P('Random Drips').osc1(k2, TRIANGLE, 9).closed(3, 8).stroke(0, 3.8).held(5).byLfo(6.6).wheel(SH, PITCH, 3).volume(8),
        P('Bubbling Puddle').osc1(k4, TRIANGLE, 10).closed(2.6, 8.6).stroke(4, 3).held(4.6).byLfo(8).pitchEnv(1.4)
            .wheel(SH, PITCH, 2.4).volume(7.8),
        P('Drops Speeding Up').osc1(k4, TRIANGLE, 9).closed(2.6, 8).stroke(3.8, 3).volumeEnv(7.6, 6, 10, 5).byLfo(5)
            .pitchEnv(1.2).wheel(PGM, PGMDEST, 6).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.8),
        P('Drops Slowing Down').osc1(k2, TRIANGLE, 9).closed(3, 8).stroke(3.8, 3).shot(7.6, 6).byLfo(5.4)
            .pitchEnv(1.2).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(8),
        'SPN',  # repeats that speed up or slow down
        P('Wet Spin Up').osc1(k8, SAW, 9).filter(4.6, 8.6, 0, 0).volumeEnv(7.6, 6, 10, 4).lfo(3).pedal(SQ, FILTER, 2)
            .wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7),
        P('Wet Spin Down').osc1(k8, PULSE25, 9).filter(4.6, 8.6, 2, 0).spacing(1).shot(7.8, 6).lfo(4)
            .pedal(TRI, FILTER, 2.4).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7),
        P('Rain Getting Faster').noise(0).filter(8, 6, 0, 0).highLow(0.6).stroke(0, 3).volumeEnv(7.8, 6, 10, 5)
            .byLfo(5.6).opened(TO_NOISE).wheel(PGM, PGMDEST, 7).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7.6),
        P('Rain Dying Out').osc1(k1, TRIANGLE, 9).closed(3.4, 6).stroke(0, 3.2).shot(8, 6.4).byLfo(6)
            .wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(8.2),
        P('Paddle Wheel').noise(8).osc1(k16, TRIANGLE, 8).filter(5, 7, 0, 0).volumeEnv(6, 6, 10, 6).lfo(5)
            .pedal(TRI, FILTER, 2.4).wheel(PGM, PGMDEST, 5).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(6.6),
        P('Wet Stutter Fall').osc1(k8, SAW, 9).filter(5, 8.6, 3, 0).spacing(1).shot(7.6, 6).lfo(6)
            .pedalTo(SQ, TO_LEVEL1).wheel(PGM, PGMDEST, 8).wheelPgm(P_AMP_ENV, TO_LFO_RATE).volume(7),
        'ECH',  # fading echoes
        P('Drop Echo').osc1(k2, TRIANGLE, 9).closed(3, 8).stroke(3.6, 3.4).volumeEnv(0, 7.6, 0, 6).byLfo(6)
            .pitchEnv(1.2).volume(8),
        P('Drip Echo In Thirds').osc1(k2, TRIANGLE, 9).closed(3, 8).stroke(3.6, 3.6).volumeEnv(0, 7.8, 0, 6.4)
            .byClock(36).pitchEnv(1.2).volume(8),
        P('Dotted Drop Echo').osc1(k1, TRIANGLE, 9).closed(3.4, 7).stroke(0, 3.6).volumeEnv(0, 7.6, 0, 6).byClock(18)
            .wheel(SH, PITCH, 1.4).volume(8.2),
        P('Splash Echo').noise(0).filter(6, 7, 0, 1).highLow(1).stroke(0, 4).volumeEnv(0, 7.6, 0, 6).byLfo(5.6)
            .opened(TO_NOISE).volume(7.4),
        P('Cave Echo').noise(0).filter(OCTAVE_UP, 9.6, 10, 0).spacing(0.75).stroke(0, 3.8).volumeEnv(0, 8, 0, 6.6)
            .byLfo(5).opened(TO_NOISE).volume(8.2),
        P('Squelch Echo').osc1(k8, SAW, 0).filter(4, 8.8, 0, 2.6).stroke(0, 4.2).volumeEnv(0, 7.6, 0, 6).byLfo(6.2)
            .opened(TO_LEVEL1).volume(7.4),
        'VOX',  # voices
        P('Rain Alien Talk').osc1(k8, TRIANGLE, 9).osc3Silent(k8, 2.6, TRIANGLE).osc3Free().fm().filter(5, 8.4, 2, 0)
            .spacing(1.2).held(4.6).lfo(7).pedal(SH, OSC3PITCH, 3).wheel(PGM, FILTER, 1.6).wheelPgm(P_SMOOTH).volume(7),
        P('Drowned Voice').osc1(k8, SAW, 8).osc3Silent(k16, 0, TRIANGLE).fm().filter(4.4, 8.6, 2, 0).spacing(1.6)
            .volumeEnv(4, 6, 10, 6).lfo(4.6).pedal(PGM, FILTER, 2.4).pedalPgm(P_SMOOTH).volume(7),
        P('Frog Pond').osc1(k16, PULSE15, 0).filter(4.6, 8.8, 0, 1.4).spacing(1.4).stroke(0, 4.4).held(5).byLfo(5.6)
            .opened(TO_LEVEL1).wheel(SH, FILTER, 1.6).volume(7.4),
        P('Wet Morph').osc1(k8, TRIANGLE, 9).osc3Silent(k8, 0, SAW).fm().filter(5, 8.4, 3, 0).volumeEnv(5, 6, 10, 6)
            .lfo(1.6).pedal(TRI, OSC3PITCH, 2.4).volume(7.2),
    ]



def glassMore():
    return [
        'BUZ',  # buzzers: they hum and rattle in place
        P('Bee In A Glass').osc1(k4, SAW, 3).osc2(k2, 2, SAW, 9).sync().filter(9, 5, 0, 0).highLow(0.8).held(4.4)
            .lfo(9.6).pedal(TRI, OSC2PITCH, 2).wheel(PGM, PITCH, 1).wheelPgm(P_SMOOTH).volume(6.8),
        P('Glass Wasp').osc1(k2, PULSE10, 9).filter(9.4, 4, 0, 0).highLow(1).held(4).lfo(10).pedal(SQ, PITCH, 1.2).volume(7),
        P('Crystal Buzz').osc1(k2, TRIANGLE, 9).osc3Silent(k8, 0, SAW).fm().filter(9.4, 0, 3, 0).held(4.6).volume(7.4),
        P('Buzzing Bell').osc1(k2, TRIANGLE, 9).osc3Silent(k16, 7, SQUARE).fm().filter(9, 2, 3, 0).shot(7, 6.4).volume(7.4),
        P('Glass Saw').osc1(k2, SAW, 8).osc2(k2, 0.3, SAW, 8).filter(9.6, 6, 0, 0).highLow(0.4).held(4.6).volume(6.8),
        P('Vibrating Pane').osc1(k8, PULSE10, 9).filter(TWO_UP, 9.6, 10, 0).spacing(1.42).held(5).lfo(10)
            .pedal(SQ, FILTER, 1).volume(7),
        P('Ringing Buzz').noise(1).filter(OCTAVE_UP, 10, 10, 0).held(5).osc3Lfo(k1, 5, SQUARE).pedal(OSC3, FILTER, 2).volume(8.2),
        P('Ringing Buzz Deep').noise(1).filter(AT_KEY, 10, 10, 0).spacing(0.583).held(5).osc3Lfo(k1, 3, SAW)
            .pedal(OSC3, FILTER, 3).volume(8.2),
        P('Neon Tube').osc1(k8, PULSE15, 8).osc2(k4, 0.1, PULSE10, 7).filter(8.6, 7, 0, 0).highLow(0.2).held(5)
            .lfo(10).pedal(SH, WAVE, 2).volume(6.8),
        P('Glass Drill').osc1(k4, SAW, 4).osc2(k1, -3, SAW, 9).sync().filter(9.6, 3, 0, 0).volumeEnv(3, 6, 10, 4)
            .pedal(PGM, OSC2PITCH, 4).pedalPgm(P_AMP_ENV).volume(6.8),
        P('Tuning Fork Buzz').osc1(k2, TRIANGLE, 9).osc2(k2, 0.5, TRIANGLE, 9).filter(9, 0, 0, 0).held(5).lfo(10)
            .pedalTo(SQ, TO_LEVEL2).volume(7.6),
        P('Fly On Window').osc1(k4, PULSE10, 9).filter(9.4, 5, 0, 0).highLow(0.6).held(4).lfo(6)
            .pedal(PGM, PITCH, 2).pedalPgm(P_SMOOTH).wheel(PGM, PGMDEST, 8).wheelPgm(P_SMOOTH, TO_PAN).volume(7),
        P('Glass Mosquito').osc1(k1, SAW, 8).filter(9.8, 3, 0, 0).highLow(1.2).held(4.6).lfo(8.4)
            .pedal(TRI, PITCH, 0.8).wheel(PGM, PITCH, 1.6).wheelPgm(P_SMOOTH).volume(7.2),
        P('Glass Buzz 16').osc1(k4, SAW, 0).osc2(k2, 3, SAW, 0).sync().filter(9, 4, 0, 0).stroke(0, 4).held(4)
            .byClock(12).opened(TO_LEVEL2).volume(7.4),
        P('Glass Engine').osc1(k16, PULSE10, 9).osc2(k8, 7, PULSE10, 7).filter(8.4, 8, 0, 0).highLow(0)
            .volumeEnv(4, 6, 10, 5).lfo(3).pedal(TRI, FILTER, 2).volume(6.8),
        P('Hornets In A Jar').osc1(k4, SAW, 8).osc2(k4, 0.6, SAW, 8).osc3(k4, -0.5, SAW, 8).filter(9.4, 4, 0, 0)
            .highLow(0.8).volumeEnv(5, 6, 10, 6).lfo(8).pedal(PGM, PITCH, 1).pedalPgm(P_SMOOTH).volume(6.4),
        P('Laser Hum').osc1(k4, SAW, 3).osc2(k2, 5, SAW, 9).sync().filter(8.6, 8.6, 0, 0).spacing(1).held(5).lfo(2)
            .pedal(TRI, OSC2PITCH, 4).volume(6.8),
        P('Electric Crystal').osc1(k2, TRIANGLE, 9).osc3Silent(k4, 3.3, PULSE10).osc3Free().fm().filter(9.6, 3, 0, 0)
            .held(4).lfo(9.8).pedal(SH, OSC3PITCH, 4).volume(7.2),
        P('Glass Buzz Falling').osc1(k4, SAW, 3).osc2(k1, 0, SAW, 9).sync().filter(9, 4, 0, 0).highLow(0.6)
            .shot(7, 6.6).pedal(PGM, OSC2PITCH, 8).pedalPgm(P_AMP_ENV).volume(6.8),
        P('Rattling Glass').osc1(k2, TRIANGLE, 9).filter(9.4, 0, 0, 0).held(4).osc3Lfo(k1, 4, SQUARE)
            .pedalTo(OSC3, TO_LEVEL1).volume(8),
        P('Glass Chainsaw').osc1(k16, SAW, 9).osc2(k8, 0.2, PULSE10, 8).filter(7, 8.8, 0, 0).highLow(-0.4).held(4)
            .lfo(10).pedal(SQ, FILTER, 2).wheel(PGM, PITCH, 2).wheelPgm(P_AMP_ENV).volume(6.6),
        P('Singing Wire').noise(1).filter(TWO_UP, 10, 10, 0).held(5).lfo(10).pedal(TRI, FILTER, 1.2).volume(8.4),
        P('Glass Buzz Triplets').osc1(k2, PULSE10, 0).filter(9.4, 5, 0, 0).highLow(0.8).stroke(0, 4.2).held(4)
            .byClock(16).opened(TO_LEVEL1).volume(7.6),
        P('Shiver').osc1(k1, TRIANGLE, 9).osc2(k1, 0.8, TRIANGLE, 9).filter(9.6, 0, 0, 0).volumeEnv(5, 6, 10, 5)
            .lfo(9.4).pedalTo(TRI, TO_PAN, 6).volume(7.6),
        'BEL',  # pings and bells
        P('Crystal Ping').noise(1).filter(TWO_UP, 10, 10, 0).spacing(1.42).volumeEnv(0, 6.4, 0, 6).retrigger().volume(8.4),
        P('Glass Fifth Ping').noise(1).filter(OCTAVE_UP, 10, 10, 0).spacing(0.583).volumeEnv(0, 6.8, 0, 6.4).retrigger().volume(8.4),
        P('Ice Needle').noise(2).filter(7.3, 10, 10, 0).spacing(2.3).volumeEnv(0, 4.8, 0, 4.6).retrigger().volume(8.6),
        P('Falling Crystal').noise(1).filter(TWO_UP, 10, 10, 0.5).spacing(0.75).filterEnv(0, 6.2, 0, 6)
            .volumeEnv(0, 6.6, 0, 6).retrigger().volume(8.4),
        P('Rising Crystal').noise(1).filter(AT_KEY, 10, 10, 0.5).spacing(1.25).filterEnv(6, 4, 10, 6)
            .volumeEnv(0, 6.6, 0, 6).retrigger().volume(8.4),
        P('Wobble Glass').noise(1).filter(OCTAVE_UP, 10, 10, 0).spacing(1.42).volumeEnv(0, 7.6, 0, 7).retrigger()
            .lfo(7.4).pedal(TRI, FILTER, 0.5).volume(8.4),
        P('Glass Bell').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 3.7, TRIANGLE).fm().filter(9, 0, 3, 0)
            .volumeEnv(0, 7, 0, 6.6).retrigger().volume(8),
        P('Bottle Bell').osc1(k4, TRIANGLE, 9).osc3Silent(k2, 5.1, TRIANGLE).fm().filter(8.4, 0, 3, 1)
            .filterEnv(0, 5.6, 0, 5).volumeEnv(0, 6.6, 0, 6.2).retrigger().volume(8),
        P('Chandelier').osc1(k1, TRIANGLE, 8).osc2(k2, 4.1, TRIANGLE, 6).osc3Silent(k1, -2.6, TRIANGLE).fm()
            .filter(9.4, 0, 2, 0).volumeEnv(0, 7.4, 0, 7).retrigger().volume(8),
        P('Frozen Bell').osc1(k2, TRIANGLE, 9).osc2(k1, 0.07, TRIANGLE, 5).osc3Silent(k2, 6.3, TRIANGLE).fm()
            .filter(8.8, 1, 3, 0).volumeEnv(0, 8, 0, 7.4).retrigger().volume(7.8),
        P('Glass Gong').osc1(k8, TRIANGLE, 9).osc3Silent(k4, 1.9, TRIANGLE).fm().filter(7.6, 2, 2, 1.4)
            .filterEnv(0, 7, 0, 6.6).volumeEnv(0, 8.2, 0, 7.6).retrigger().volume(7.6),
        P('Marimba Of Glass').osc1(k4, TRIANGLE, 10).osc3Silent(k1, 0, TRIANGLE).fm().filter(8, 0, 5, 1.6)
            .filterEnv(0, 4.4, 0, 4).volumeEnv(0, 5.6, 0, 5).retrigger().volume(8),
        'HIT',  # shatter
        P('Shatter Burst').noise(8).osc1(k1, TRIANGLE, 8).osc3Silent(k1, 6.2, SQUARE).osc3Free().fm()
            .filter(9.6, 3, 0, 0).highLow(2.2).volumeEnv(0, 6, 0, 5.6).retrigger().lfo(10).pedal(SH, PITCH, 7).volume(6.6),
        P('Window Smash').noise(10).osc1(k2, SQUARE, 6).osc2(k1, 5.7, SQUARE, 6).filter(9, 2, 0, 1)
            .highLow(1.6).filterEnv(0, 5, 0, 5).volumeEnv(0, 5.6, 0, 5.2).retrigger().lfo(9.6).pedal(SH, PITCH, 9).volume(6.2),
        'ATM',  # splinters, chimes, singing glass
        P('Splinter Spray').osc1(k1, TRIANGLE, 0).filter(10, 0, 0, 0).filterEnv(0, 3.4, 0, 3).volumeEnv(0, 6, 10, 5)
            .filterGate(GATE_LFO).lfo(9.6).opened(TO_LEVEL1).wheel(SH, PITCH, 8).volume(8.4),
        P('Slow Wind Chimes').osc1(k1, TRIANGLE, 0).osc3Silent(k1, 4.3, TRIANGLE).fm().filter(9.5, 0, 0, 0)
            .filterEnv(0, 6, 0, 5.6).volumeEnv(0, 6, 10, 6.6).filterGate(GATE_LFO).lfo(5.6).opened(TO_LEVEL1)
            .wheel(SH, PITCH, 4.4).volume(8.4),
        P('Crushed Glass').noise(7).osc1(k1, PULSE10, 7).osc3Silent(k2, 6.8, SQUARE).osc3Free().fm()
            .filter(9.2, 4, 0, 0).highLow(2.6).volumeEnv(0, 6, 10, 4.6).lfo(10).pedal(SH, FILTER, 4).volume(6.4),
        P('Wine Glass Rub').noise(0.6).filter(OCTAVE_UP, 10, 10, 0).volumeEnv(7, 6, 10, 7).lfo(6)
            .pedal(TRI, FILTER, 0.3).volume(8.4),
        P('Glass Harmonica').osc1(k2, TRIANGLE, 7).osc2(k1, 0.04, TRIANGLE, 4).filter(8, 0, 5, 0)
            .volumeEnv(6.4, 6, 10, 6.8).lfo(6.2).pedal(TRI, PITCH, 0.25).volume(8),
        P('Glass Choir').osc1(k4, PULSE25, 7).osc2(k4, 0.09, PULSE35, 7).filter(6.2, 8.2, 6, 0).spacing(1.2)
            .volumeEnv(6.6, 6, 10, 7).lfo(3).pedal(TRI, WAVE, 2).volume(7.4),
    ]


def sandMore():
    return [
        'BUZ',  # buzzers
        P('Sand Hornet').osc1(k8, SAW, 9).filter(7, 5, 0, 0).held(4.4).pedal(PGM, PITCH, 3).pedalPgm(P_NOISE).volume(6.6),
        P('Rattlesnake').noise(9).filter(8.6, 5, 0, 0).highLow(0.6).held(4).osc3Lfo(k1, 3, PULSE)
            .pedalTo(OSC3, TO_NOISE).volume(6.8),
        P('Desert Cicada').noise(8).osc1(k1, PULSE10, 6).filter(9.2, 8, 0, 0).highLow(0.2).held(4.4).lfo(10)
            .pedalTo(SQ, TO_NOISE).wheel(TRI, FILTER, 1).volume(6.8),
        P('Locust Swarm').noise(8).filter(8.4, 9, 0, 0).highLow(0).volumeEnv(6, 6, 10, 6).lfo(10)
            .pedal(SQ, FILTER, 2).wheel(PGM, PGMDEST, 7).wheelPgm(P_SMOOTH, TO_PAN).volume(6.6),
        P('Dry Buzz').osc1(k16, PULSE10, 10).noise(4).filter(6.4, 5, 0, 0).held(4).volume(6.6),
        P('Sand Motor').osc1(k32, SAW, 9).osc2(k32, 7, PULSE15, 8).noise(5).filter(5.6, 6, 0, 0)
            .volumeEnv(3, 6, 10, 5).pedal(PGM, WAVE, 4).pedalPgm(P_NOISE).volume(6.4),
        P('Grinding Wheel').osc1(k8, SAW, 4).osc2(k4, 5, SAW, 9).sync().noise(6).filter(8, 5, 0, 0).highLow(0.4)
            .held(4.4).pedal(PGM, OSC2PITCH, 3).pedalPgm(P_NOISE).volume(6.4),
        P('Dust Drill').osc1(k8, SAW, 4).osc2(k2, 0, SAW, 9).sync().noise(5).filter(8.6, 4, 0, 0)
            .volumeEnv(3, 6, 10, 4).pedal(PGM, OSC2PITCH, 5).pedalPgm(P_AMP_ENV).wheel(PGM, PITCH, 1.6)
            .wheelPgm(P_NOISE).volume(6.4),
        P('Scarab Wings').osc1(k4, PULSE10, 9).noise(5).filter(8.4, 6, 0, 0).highLow(0.4).held(4)
            .osc3Lfo(k1, 5, SQUARE).pedalTo(OSC3, TO_LEVEL1).volume(6.8),
        P('Sand Fuzz Bass').osc1(k32, SQUARE, 10).osc2(k16, 0.2, SAW, 9).noise(4).filter(4.6, 7, 2, 0).held(4.4)
            .pedal(PGM, FILTER, 3).pedalPgm(P_NOISE).volume(6.2),
        P('Broken Speaker').osc1(k16, TRIANGLE, 10).filter(6, 3, 0, 0).held(4).pedal(PGM, PITCH, 5).pedalPgm(P_NOISE)
            .wheel(PGM, PGMDEST, 8).wheelPgm(P_NOISE, TO_LEVEL1).volume(6.8),
        P('Geiger Dust').noise(0).filter(8.4, 6, 0, 0).highLow(0.6).stroke(0, 2.4).held(3.6).byLfo(9.6)
            .opened(TO_NOISE).wheel(PGM, PGMDEST, 10).wheelPgm(P_NOISE, TO_LFO_RATE).volume(7.8),
        P('Sand Buzz 16').osc1(k16, PULSE10, 0).filter(6.6, 6, 0, 2).stroke(0, 4).held(4).byClock(12)
            .opened(TO_LEVEL1).wheel(PGM, PITCH, 2).wheelPgm(P_NOISE).volume(7.2),
        P('Desert Fly').osc1(k4, PULSE10, 9).noise(3).filter(8.6, 5, 0, 0).highLow(0.6).held(4).lfo(6.4)
            .pedal(PGM, PITCH, 2.4).pedalPgm(P_SMOOTH).wheel(PGM, PGMDEST, 8).wheelPgm(P_SMOOTH, TO_PAN).volume(6.8),
        P('Sand Chainsaw').osc1(k16, SAW, 9).osc2(k16, 0.3, PULSE10, 9).noise(6).filter(6, 8, 0, 0).highLow(-0.4)
            .held(4).lfo(10).pedal(SQ, FILTER, 2.4).volume(6.2),
        P('Gritty Hum').osc1(k32, PULSE25, 9).osc2(k16, 0.1, PULSE25, 8).filter(5, 4, 0, 0).volumeEnv(4, 6, 10, 5)
            .pedal(PGM, WAVE, 6).pedalPgm(P_NOISE).volume(6.6),
        P('Sand Buzz Falling').osc1(k8, SAW, 9).noise(5).filter(7, 5, 0, 0).shot(7, 6.6).pedal(PGM, PITCH, 6)
            .pedalPgm(P_AMP_ENV).wheel(PGM, PITCH, 2.6).wheelPgm(P_NOISE).volume(6.4),
        P('Sand Tremor').osc1(k32, SAW, 10).noise(6).filter(4, 6, 0, 0).held(5).osc3Lfo(k2, 4, SQUARE)
            .pedal(OSC3, FILTER, 4).volume(6.2),
        P('Static Dust').noise(9).filter(7.6, 7, 0, 0).highLow(0).held(4).lfo(10).pedalTo(SH, TO_NOISE)
            .wheel(SH, FILTER, 3).volume(6.8),
        P('Dry Sync Buzz').osc1(k16, SAW, 4).osc2(k8, 6, SAW, 9).sync().filter(7.6, 6, 0, 0).held(4.4).lfo(9.8)
            .pedal(SQ, OSC2PITCH, 3).wheel(PGM, PITCH, 1.6).wheelPgm(P_NOISE).volume(6.6),
        P('Termites').osc1(k1, PULSE10, 0).filter(9, 7, 0, 0).highLow(0.3).stroke(0, 2.6).held(4).byLfo(10)
            .opened(TO_LEVEL1).wheel(SH, PITCH, 5).volume(8),
        P('Sand Razor').osc1(k8, PULSE10, 9).osc2(k8, 0.4, PULSE10, 9).noise(3).filter(8.8, 4, 0, 0).highLow(1)
            .held(4).volume(6.6),
        P('Dune Generator').osc1(k32, PULSE10, 10).noise(5).filter(4.6, 8.4, 0, 0).spacing(1.4)
            .volumeEnv(5, 6, 10, 6).lfo(1.4).pedal(TRI, FILTER, 3).volume(6.4),
        P('Gravel Buzz').osc1(k16, SAW, 9).noise(7).filter(6.4, 6, 0, 0).held(4).lfo(9).pedalTo(SQ, TO_NOISE)
            .wheel(SQ, FILTER, 2).volume(6.4),
        'ATM',  # hiss and wind
        P('Pouring Sand').noise(8).filter(8.4, 2, 0, 0).highLow(1).poles(2, 2).volumeEnv(5, 6, 10, 6).lfo(8.6)
            .pedal(PGM, FILTER, 1.4).pedalPgm(P_SMOOTH).volume(6.6),
        P('Hourglass').noise(6).filter(9.2, 3, 0, 0).highLow(0.6).poles(2, 2).volumeEnv(6.6, 6, 10, 6.6).lfo(9.6)
            .pedal(PGM, PGMDEST, 4).pedalPgm(P_NOISE, TO_NOISE).volume(7),
        P('Dune Wind').noise(9).filter(5.6, 7.4, 0, 0).volumeEnv(6.8, 6, 10, 7.2).lfo(3).pedal(PGM, FILTER, 3)
            .pedalPgm(P_SMOOTH).volume(6.4),
        P('Sandstorm').noise(10).osc1(k32, SAW, 6).filter(6.4, 6, 0, 0).highLow(-0.4).volumeEnv(7.2, 6, 10, 7.4)
            .lfo(5.6).pedal(PGM, FILTER, 4).pedalPgm(P_SMOOTH).wheel(PGM, PGMDEST, 6).wheelPgm(P_NOISE, TO_PAN).volume(6),
        P('Singing Sands').noise(2).osc1(k8, TRIANGLE, 5).filter(AT_KEY, 10, 10, 0).spacing(0.25)
            .volumeEnv(7, 6, 10, 7.2).lfo(4).pedal(PGM, PGMDEST, 1.4).pedalPgm(P_SMOOTH, TO_SPACING).volume(7.6),
        P('Sand Swell').noise(9).filter(4, 3, 0, 4.4).highLow(2).filterEnv(8, 6, 10, 7).volumeEnv(7.6, 6, 10, 7).volume(6.4),
        'BUZ',  # grit
        P('Grit Tone').osc1(k8, SAW, 9).filter(6.4, 4, 3, 0).volumeEnv(0, 6, 10, 4.6).pedal(PGM, PITCH, 2.2)
            .pedalPgm(P_NOISE).volume(6.8),
        P('Sandpaper Scrub').noise(9).filter(7.6, 3, 0, 0).highLow(0.8).volumeEnv(0, 6, 10, 4).lfo(6.6)
            .pedal(TRI, FILTER, 3).volume(6.4),
        P('Rasp').osc1(k16, PULSE15, 9).noise(5).filter(6, 6, 2, 0).highLow(0.2).volumeEnv(0, 6, 10, 4.4)
            .pedal(PGM, WAVE, 6).pedalPgm(P_NOISE).volume(6.6),
        P('Dry Throat').osc1(k16, SAW, 8).osc2(k16, 0.3, SAW, 8).filter(5.4, 8.6, 0, 0).spacing(-1)
            .volumeEnv(3, 6, 10, 5).pedal(PGM, FILTER, 3).pedalPgm(P_NOISE).volume(6.6),
        P('Sand In The Gears').osc1(k16, SAW, 5).osc2(k8, 4.4, SAW, 9).sync().noise(4).filter(6.6, 5, 0, 0)
            .volumeEnv(0, 6, 10, 4.4).lfo(8.8).pedal(SH, OSC2PITCH, 5).wheel(PGM, FILTER, 3).wheelPgm(P_NOISE).volume(6.4),
        'ATM',  # creatures of the sand
        P('Dust Devil').noise(8).filter(5, 8.4, 0, 0).highLow(0).volumeEnv(5.4, 6, 10, 6.4).lfo(6.6)
            .pedal(TRI, FILTER, 5).wheel(TRI, PGMDEST, 9).wheelPgm(P_NOISE, TO_PAN).volume(6.4),
        P('Scorpion Rattle').noise(0).filter(9.2, 4, 0, 0).highLow(0.8).poles(2, 2).filterEnv(0, 3, 0, 3)
            .volumeEnv(0, 6, 10, 4).filterGate(GATE_LFO).lfo(9.6).opened(TO_NOISE).volume(7.6),
        P('Snake In Sand').noise(8).filter(8.4, 7, 0, 0).highLow(0.3).volumeEnv(5, 6, 10, 6).lfo(4.4)
            .pedal(TRI, FILTER, 2.4).wheel(TRI, PGMDEST, 8).wheelPgm(P_NOISE, TO_PAN).volume(6.8),
        'RTM',  # rhythms by the clock
        P('Sand Shaker 16').noise(0).filter(9, 2, 0, 1).highLow(1.8).poles(2, 2).filterEnv(0, 3.8, 0, 3)
            .volumeEnv(0, 6, 10, 3.6).filterGate(GATE_CLOCK).clock(12).opened(TO_NOISE).volume(7.4),
        P('Maraca Triplets').noise(0).filter(9.6, 3, 0, 0).highLow(0.9).poles(2, 2).filterEnv(0, 3.2, 0, 3)
            .volumeEnv(0, 6, 10, 3.6).filterGate(GATE_CLOCK).clock(16).opened(TO_NOISE).volume(7.6),
        P('Caravan Bells').osc1(k2, TRIANGLE, 0).osc3Silent(k2, 5.6, TRIANGLE).fm().noise(2).filter(8.6, 3, 0, 0)
            .highLow(1.4).filterEnv(0, 4.8, 0, 4.4).volumeEnv(0, 6, 10, 5).filterGate(GATE_CLOCK).clock(24)
            .opened(TO_LEVEL1).volume(8),
        'ATM',  # sweeps
        P('Sand Phaser').noise(9).filter(5.6, 8.8, 0, 0).spacing(1.6).volumeEnv(4, 6, 10, 6).lfo(2.4)
            .pedal(TRI, FILTER, 5).volume(6.4),
        P('Mirage').osc1(k4, TRIANGLE, 7).osc2(k4, 0.15, TRIANGLE, 7).noise(4).filter(7, 5, 2, 0).highLow(0.6)
            .volumeEnv(6.8, 6, 10, 7.2).lfo(4.6).pedal(TRI, PITCH, 0.6).wheel(PGM, PGMDEST, 8)
            .wheelPgm(P_SMOOTH, TO_PAN).volume(7.2),
        P('Sand Worm Rising').osc1(k32, SAW, 9).osc2(k16, 0.2, SAW, 8).noise(6).filter(2.6, 7.6, 0, 4.4)
            .filterEnv(8.6, 6, 10, 7).volumeEnv(7, 6, 10, 7).pedal(PGM, PITCH, 4).pedalPgm(P_FILTER_ENV).volume(6.2),
    ]


def rainMore():
    return [
        'BUZ',  # buzzers
        P('Wet Wires').osc1(k16, PULSE10, 9).filter(4.6, 9, 0, 0).spacing(1.2).held(4.6).lfo(10).pedal(SH, FILTER, 2).volume(6.8),
        P('Electric Rain').osc1(k4, SAW, 3).osc2(k2, 4, SAW, 9).sync().noise(5).filter(8.6, 5, 0, 0).held(4).lfo(10)
            .pedal(SH, OSC2PITCH, 6).volume(6.4),
        P('Tesla Buzz').osc1(k16, SAW, 9).osc2(k8, 0.3, PULSE10, 9).filter(7.6, 6, 0, 0).highLow(-0.2).held(4).lfo(10)
            .pedalTo(SQ, TO_LEVEL2).wheel(SH, FILTER, 3).volume(6.4),
        P('Short Circuit').osc1(k8, PULSE10, 9).noise(6).filter(8, 7, 0, 0).held(3.6).lfo(9.6).pedalTo(SH, TO_LEVEL1)
            .wheel(SH, PITCH, 4).volume(6.6),
        P('Wet Bass Buzz').osc1(k32, SAW, 10).osc2(k32, 0.15, SAW, 9).filter(4, 8.6, 2, 0).held(4.6).lfo(9.4)
            .pedal(TRI, FILTER, 2).volume(6.4),
        P('Liquid Buzz').osc1(k8, SAW, 9).filter(4.4, 9.2, 3, 0).spacing(1).held(4.6).lfo(10).pedal(TRI, FILTER, 3)
            .wheel(PGM, PGMDEST, 6).wheelPgm(P_SMOOTH, TO_SPACING).volume(6.8),
        P('Mosquito In Rain').osc1(k1, SAW, 8).noise(3).filter(9.6, 3, 0, 0).highLow(1.2).held(4.6).lfo(8.4)
            .pedal(TRI, PITCH, 0.8).wheel(PGM, PITCH, 2).wheelPgm(P_SMOOTH).volume(7),
        P('Dragonfly').osc1(k4, PULSE10, 9).filter(6, 8.6, 4, 0).held(4).osc3Lfo(k1, 5, SQUARE).pedalTo(OSC3, TO_LEVEL1)
            .wheel(PGM, PITCH, 2).wheelPgm(P_SMOOTH).volume(7),
        P('Frog Buzz').osc1(k16, PULSE15, 10).filter(4.6, 9, 0, 0).spacing(1.4).held(4).osc3Lfo(k2, 5, SAW)
            .pedal(OSC3, FILTER, 4).volume(6.8),
        P('Humming Puddle').osc1(k16, TRIANGLE, 10).osc2(k16, 0.4, TRIANGLE, 9).filter(5, 8, 0, 0).held(5).lfo(9.6)
            .pedal(SQ, FILTER, 1.6).volume(7),
        P('Power Line In Rain').osc1(k32, PULSE10, 10).noise(6).filter(7, 3, 0, 0).highLow(1.8)
            .volumeEnv(5, 6, 10, 6).lfo(9.8).pedal(SH, FILTER, 1).volume(6.4),
        P('Wet Sync Buzz').osc1(k8, SAW, 4).osc2(k4, 2, SAW, 9).sync().filter(4.6, 8.8, 0, 0).spacing(0.8).held(4.4)
            .lfo(3).pedal(TRI, OSC2PITCH, 5).volume(6.8),
        P('Storm Generator').osc1(k32, SAW, 10).osc2(k16, 7, SAW, 7).noise(5).filter(4, 7.6, 0, 0)
            .volumeEnv(5.6, 6, 10, 6).lfo(10).pedal(SQ, FILTER, 2).wheel(PGM, PGMDEST, 6).wheelPgm(P_NOISE, TO_PAN).volume(6.2),
        P('Buzz In A Bottle').osc1(k8, PULSE10, 9).filter(AT_KEY, 9.6, 10, 0).spacing(1).held(4.6).lfo(10)
            .pedal(SQ, PITCH, 0.8).volume(7),
        P('Acid Buzz 16').osc1(k16, PULSE10, 0).filter(3.6, 9, 0, 4.6).stroke(0, 4.2).held(4.4).byClock(12)
            .opened(TO_LEVEL1).volume(7.2),
        P('Wet Buzz Triplets').osc1(k8, PULSE15, 0).filter(5, 9.2, 0, 3).spacing(1.2).stroke(0, 4).held(4.4)
            .byClock(16).opened(TO_LEVEL1).lfo(10).wheel(SQ, FILTER, 2).volume(7.2),
        P('Wet Buzz Rising').osc1(k16, SAW, 9).filter(3.4, 9, 0, 4.6).climb(7).volumeEnv(4, 6, 10, 5).lfo(10)
            .pedal(SQ, FILTER, 1.6).wheel(PGM, PITCH, 4).wheelPgm(P_FILTER_ENV).volume(6.8),
        P('Drowned Radio').osc1(k4, TRIANGLE, 9).osc3Silent(k8, 5.5, SAW).osc3Free().fm().filter(5, 9, 0, 0)
            .spacing(1.6).held(4.6).lfo(6).pedal(PGM, FILTER, 4).pedalPgm(P_SMOOTH).wheel(SH, OSC3PITCH, 4).volume(7),
        P('Wasp In The Rain').osc1(k4, SAW, 3).osc2(k2, 1, SAW, 9).sync().noise(4).filter(8.8, 5, 0, 0).highLow(0.8)
            .held(4.4).lfo(6.6).pedal(PGM, OSC2PITCH, 3).pedalPgm(P_SMOOTH).wheel(PGM, PGMDEST, 8)
            .wheelPgm(P_SMOOTH, TO_PAN).volume(6.6),
        P('Thunder Buzz').osc1(k32, SAW, 10).noise(8).filter(3.6, 6, 0, 3).stroke(0, 7).shot(8, 7)
            .osc3Lfo(k2, 3, SQUARE).wheel(OSC3, FILTER, 4).volume(6.2),
        P('Rain Razor').osc1(k8, SAW, 8).osc2(k8, 0.5, SAW, 8).filter(5.6, 9.2, 0, 0).highLow(-1).held(4.4).volume(6.8),
        P('Wet Buzz Falling').osc1(k8, PULSE10, 9).filter(5, 9, 3, 0).spacing(1).shot(7, 6.6).pedal(PGM, PITCH, 7)
            .pedalPgm(P_AMP_ENV).volume(7),
        P('Gurgling Buzz').osc1(k16, SAW, 9).filter(4.4, 9.4, 0, 0).spacing(1).held(4.6).lfo(8.6)
            .pedal(SH, FILTER, 4).wheel(PGM, PGMDEST, 8).wheelPgm(P_NOISE, TO_LEVEL1).volume(6.8),
        P('Neon In Puddle').osc1(k8, PULSE15, 8).osc2(k4, 0.1, PULSE10, 7).noise(3).filter(6, 8.4, 0, 0).spacing(1.6)
            .held(5).lfo(10).pedal(SH, WAVE, 3).volume(6.8),
        'HIT',  # a drop on tin
        P('Drop On Tin').osc1(k2, TRIANGLE, 9).osc3Silent(k1, 4.7, SQUARE).osc3Free().fm().filter(8.6, 4, 0, 1)
            .filterEnv(0, 4.4, 0, 4).volumeEnv(0, 5.2, 0, 4.8).retrigger().volume(7.8),
        'ATM',  # rain as weather
        P('Drizzle').noise(5).filter(9.4, 0, 0, 0).highLow(1).poles(2, 2).volumeEnv(6.6, 6, 10, 6.8).lfo(9.8)
            .pedal(PGM, PGMDEST, 5).pedalPgm(P_NOISE, TO_NOISE).volume(7.2),
        P('Steady Rain').noise(8).filter(8.4, 1, 0, 0).highLow(1.8).poles(2, 2).volumeEnv(6.6, 6, 10, 7).lfo(9.6)
            .pedal(SH, FILTER, 0.8).volume(6.6),
        P('Downpour').noise(10).filter(7.6, 2, 0, 0).highLow(2.6).volumeEnv(6.8, 6, 10, 7).lfo(10)
            .pedal(SH, FILTER, 1.2).wheel(PGM, PGMDEST, 6).wheelPgm(P_NOISE, TO_PAN).volume(6.2),
        P('Rain In The Jungle').noise(8).osc1(k1, TRIANGLE, 0).filter(8.6, 3, 0, 0).highLow(1.4)
            .filterEnv(0, 3.4, 0, 3).volumeEnv(6, 6, 10, 7).filterGate(GATE_LFO).lfo(8.8).opened(TO_LEVEL1)
            .wheel(SH, PITCH, 6).volume(6.8),
        P('Rain Coming').noise(9).filter(4.6, 2, 0, 4.4).highLow(1.6).filterEnv(9, 6, 10, 7.4)
            .volumeEnv(8.6, 6, 10, 7.4).volume(6.4),
        P('Gusty Rain').noise(9).filter(7, 4, 0, 0).highLow(1.2).volumeEnv(6.4, 6, 10, 7).lfo(3.4)
            .pedal(PGM, FILTER, 3).pedalPgm(P_SMOOTH).wheel(PGM, PGMDEST, 7).wheelPgm(P_SMOOTH, TO_PAN).volume(6.6),
        P('Gutter Stream').noise(8).filter(6, 8.4, 0, 0).spacing(0.9).volumeEnv(5.6, 6, 10, 6.6).lfo(8.4)
            .pedal(PGM, FILTER, 2.6).pedalPgm(P_SMOOTH).volume(6.6),
        P('Waterfall Far').noise(9).filter(5.6, 2, 0, 0).highLow(1.6).poles(2, 3).volumeEnv(7.4, 6, 10, 7.4)
            .lfo(0.6).pedal(TRI, FILTER, 0.8).volume(6.6),
        'HIT',  # thunder
        P('Thunder Roll').noise(10).osc1(k32, TRIANGLE, 9).filter(3.6, 3, 0, 2.6).filterEnv(0, 7.6, 0, 7.4)
            .volumeEnv(0, 8.8, 0, 7.8).retrigger().lfo(7).pedal(PGM, FILTER, 3.4).pedalPgm(P_SMOOTH).volume(6.6),
        P('Thunder Crack').noise(10).osc1(k16, SAW, 8).filter(8.6, 2, 0, 3).filterEnv(0, 5.6, 0, 6)
            .volumeEnv(0, 8, 0, 7).retrigger().lfo(9.6).pedal(SH, FILTER, 3).volume(6.2),
        P('Distant Thunder').noise(9).filter(2.8, 4, 0, 1.6).filterEnv(6, 7.6, 0, 7.4).volumeEnv(6, 8.4, 0, 7.6)
            .retrigger().lfo(6).pedal(PGM, FILTER, 2).pedalPgm(P_SMOOTH).volume(7.2),
        'ATM',  # storm
        P('Storm Front').noise(10).osc1(k32, SAW, 7).filter(4.4, 5, 0, 0).highLow(-1).volumeEnv(7.6, 6, 10, 7.6)
            .lfo(4.6).pedal(PGM, FILTER, 4.4).pedalPgm(P_SMOOTH).wheel(PGM, PGMDEST, 7).wheelPgm(P_NOISE, TO_PAN).volume(6),
        P('Monsoon Drone').noise(8).osc1(k32, SAW, 8).osc2(k16, 0.1, SAW, 6).filter(4.6, 6.4, 0, 0)
            .volumeEnv(7, 6, 10, 7.4).lfo(1.4).pedal(TRI, FILTER, 2.4).volume(6.2),
        P('Rainbow Sweep').osc1(k4, SAW, 7).osc2(k4, 0.1, SAW, 7).noise(5).filter(3, 8, 0, 4.8).highLow(1.4)
            .filterEnv(8.4, 8, 0, 7).volumeEnv(4, 6, 10, 7).volume(6.6),
        P('After The Rain').osc1(k1, TRIANGLE, 0).noise(3).filter(9.4, 0, 0, 0).highLow(2).filterEnv(0, 4.6, 0, 4.4)
            .volumeEnv(6, 6, 10, 7).filterGate(GATE_LFO).lfo(3.6).opened(TO_LEVEL1).wheel(SH, PITCH, 3).volume(7.6),
    ]


# Every sound of the bank is chopped: ENV. GATE at ON/EXT, the filter envelope started again by the clock on every
# thirty-second (LFO Clock Divider 6) while the key holds the volume. A sound that already repeats this way is left.
# The others get the filter shut between the steps: the envelope, now a plain on/off shape, opens it to where the
# recipe had it. A singing filter keeps its place (it is the pitch) and is switched by its resonance instead.
KNOB_PER_AMOUNT = 1.95   # CUTOFF knob units one unit of AMOUNT TO FILTER moves the filter


# The chop is not the same on every sound: neighbours differ in speed (LFO Clock Divider 4: thirty-second triplets,
# 6: thirty-seconds, 8: sixteenth triplets, 12: sixteenths) and in shape (a square step, a step with a tail, a tick
# that dies inside its step, a step that swells).
# Every sound gets a chop of its own, no two alike: the speed, the step's attack, decay, sustain and release, and how
# far the filter shuts between the steps (FLOORS: all the way, or left a little open so the step is a wah, not a cut).
DIVIDERS = [6, 12, 4, 8, 3, 9, 16, 6, 12, 8]
ATTACKS = [0, 0, 0, 2.6, 0, 3.4, 0, 3.9, 0, 3]
DECAYS = [3.2, 3.6, 4, 4.4, 4.8, 5.2]
SUSTAINS = [10, 0, 10, 4, 10, 7, 0, 10, 2]
RELEASES = [2.4, 2.8, 3.1, 3.4, 3.7, 4, 4.3]
FLOORS = [0, 0, 0.6, 0, 1.2, 0, 0, 1.8, 0, 0.3, 0]
USED_CHOPS = set()


def chopOf(place):
    step = 0
    while True:
        n = place + step * 7
        made = (DIVIDERS[n % len(DIVIDERS)], ATTACKS[(n // 3) % len(ATTACKS)], DECAYS[(n * 5) % len(DECAYS)],
                SUSTAINS[(n * 2) % len(SUSTAINS)], RELEASES[(n * 3) % len(RELEASES)], FLOORS[n % len(FLOORS)])
        if made not in USED_CHOPS:
            USED_CHOPS.add(made)
            return made
        step += 1


def chop(sound, place):
    def get(key):
        return sound.v.get(key, INIT[key][2])

    if get('env_gate') > 0.5:
        return
    divider, attack, decay, sustain, release, floor = chopOf(place)
    sound.filterGate(GATE_CLOCK).set('lfo_clock_divider', divider).filterEnv(attack, decay, sustain, release)
    singing = get('resonance') >= 9.5 and get('kb_amount') >= 9
    if singing:
        sound.set('filter_env_amount', 0)
        if get('pedal_amount') == 0:
            sound.set('resonance', 6.5).pedal(PGM, PGMDEST, 4).pedalPgm(P_FILTER_ENV, TO_RESONANCE)
        elif get('mw_amount') == 0:
            sound.set('resonance', 6.5).wheel(PGM, PGMDEST, 4).wheelPgm(P_FILTER_ENV, TO_RESONANCE)
        return
    top = min(10.0, get('cutoff') + max(0.0, get('filter_env_amount')) * KNOB_PER_AMOUNT)
    amount = min(5.0, max(0.5, (top - floor) / KNOB_PER_AMOUNT))
    sound.set('cutoff', round(top - amount * KNOB_PER_AMOUNT, 2)).set('filter_env_amount', round(amount, 2))


def text(value):
    return repr(round(value, 4))


def main():
    # A list holds its sounds in sections: a three-letter string opens a section and names its kind. The bank is
    # laid out by kind, in the order of KINDS, glass, sand and rain inside each; the kind goes in front of the name.
    KINDS = ['STB', 'BUZ', 'SQL', 'BUB', 'SPN', 'ECH', 'VOX', 'BEL', 'HIT', 'RTM', 'ATM']
    parts = [glass(), glassMore(), sand(), sandMore(), rain(), rainMore()]
    sounds = []
    for part in parts:
        kind = None
        for item in part:
            if isinstance(item, str):
                kind = item
            else:
                item.kind = kind
                item.name = kind + ' ' + item.name
                assert len(item.name) <= NAME_LENGTH, item.name
                sounds.append(item)
    sounds.sort(key=lambda sound: KINDS.index(sound.kind))
    assert len(sounds) == 256, len(sounds)
    for place, sound in enumerate(sounds):
        chop(sound, place)
    print({kind: sum(1 for sound in sounds if sound.kind == kind) for kind in KINDS})

    names = [s.name for s in sounds]
    assert len(set(names)) == len(names), [n for n in names if names.count(n) > 1]
    taken = set()
    for path in glob.glob(os.path.join(ROOT, 'data', 'banks', '*.wandererbank')):
        if os.path.normpath(path) != os.path.normpath(BANK_FILE):
            taken.update(re.findall(r'<Preset name="([^"]*)"', open(path, encoding='utf-8').read()))
    assert not taken.intersection(names), taken.intersection(names)

    lines = ['<?xml version="1.0" encoding="UTF-8"?>', '', '<WandererBank name="%s">' % BANK_NAME]
    for sound in sounds:
        lines.append('  <Preset name="%s">' % sound.name)
        for key in ORDER:
            if key in sound.v and abs(sound.v[key] - INIT[key][2]) > 1e-6:
                lines.append('    <p id="%s" v="%s"/>' % (key, text(sound.v[key])))
        lines.append('  </Preset>')
    lines.append('</WandererBank>')
    with open(BANK_FILE, 'w', encoding='utf-8', newline='\r\n') as out:
        out.write('\n'.join(lines) + '\n')
    print('written', BANK_FILE, len(sounds))


main()
