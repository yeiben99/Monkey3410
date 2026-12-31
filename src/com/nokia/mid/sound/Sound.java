package com.nokia.mid.sound;

import java.io.ByteArrayOutputStream;
import javax.sound.sampled.AudioFormat;
import javax.sound.sampled.AudioSystem;
import javax.sound.sampled.Clip;

/** Nokia Smart Messaging (OTA) ringtones rendered as the phone's square-wave buzzer. One sound at a time. */
public class Sound {
    public static final int FORMAT_TONE = 1, FORMAT_WAV = 5;
    public static final int SOUND_PLAYING = 0, SOUND_STOPPED = 1, SOUND_UNINITIALIZED = 3;

    private static final float RATE = 22050;
    private static final AudioFormat FMT = new AudioFormat(RATE, 16, 1, true, false);
    private static final int[] BPM = {25, 28, 31, 35, 40, 45, 50, 56, 63, 70, 80, 90, 100, 112, 125, 140,
            160, 180, 200, 225, 250, 285, 320, 355, 400, 450, 500, 565, 635, 715, 800, 900};
    private static final short VOLUME = 3000;
    private static Clip playing;

    private Clip clip;

    public Sound(byte[] data, int type) {
        if (Boolean.getBoolean("munkiki.mute")) return; // tests
        try {
            byte[] pcm = synth(data);
            clip = AudioSystem.getClip();
            clip.open(FMT, pcm, 0, pcm.length);
        } catch (Exception e) {
            clip = null; // no audio device or unparsable tune: stay silent
        }
    }

    public void play(int loops) {
        if (clip == null) return;
        synchronized (Sound.class) {
            if (playing != null) playing.stop();
            clip.setFramePosition(0);
            clip.loop(loops <= 0 ? Clip.LOOP_CONTINUOUSLY : loops - 1);
            playing = clip;
        }
    }

    public void stop() { if (clip != null) clip.stop(); }
    public void setGain(int gain) {}
    public int getState() { return clip != null && clip.isRunning() ? SOUND_PLAYING : SOUND_STOPPED; }

    /** Parses an OTA "basic song" and renders it to 16-bit PCM. */
    static byte[] synth(byte[] d) {
        Bits b = new Bits(d);
        b.read(8);                  // command count
        b.read(7); b.align();       // <ringing-tone-programming>
        b.read(7);                  // <sound>
        b.read(3);                  // song type
        b.read(8 * b.read(4));      // title (skipped)
        ByteArrayOutputStream out = new ByteArrayOutputStream();
        int bpm = 63, scale = 1, style = 0;
        for (int patterns = b.read(8); patterns > 0; patterns--) {
            b.read(3); b.read(2); b.read(4); // pattern header, id, loop (ignored: game tunes don't loop)
            for (int n = b.read(8); n > 0; n--) {
                switch (b.read(3)) {
                    case 1: {
                        int note = b.read(4), dur = b.read(3), spec = b.read(2);
                        double ms = 240000.0 / bpm / (1 << dur) * new double[]{1, 1.5, 1.75, 2.0 / 3}[spec];
                        double hz = note == 0 || note > 12 ? 0 : 440 * Math.pow(2, scale + (note - 10) / 12.0);
                        tone(out, hz, ms, style == 2 ? 0.5 : style == 1 ? 1 : 0.9);
                        break;
                    }
                    case 2: scale = b.read(2); break;
                    case 3: style = b.read(2); break;
                    case 4: bpm = BPM[b.read(5)]; break;
                    case 5: b.read(4); break; // volume
                    default: return out.toByteArray();
                }
            }
        }
        return out.toByteArray();
    }

    private static void tone(ByteArrayOutputStream out, double hz, double ms, double sounding) {
        int total = (int) (RATE * ms / 1000), on = (int) (total * sounding);
        for (int i = 0; i < total; i++) {
            short s = hz > 0 && i < on ? ((int) (2 * hz * i / RATE) & 1) == 0 ? VOLUME : (short) -VOLUME : 0;
            out.write(s);
            out.write(s >> 8);
        }
    }

    private static final class Bits {
        private final byte[] d;
        private int pos;

        Bits(byte[] d) { this.d = d; }

        int read(int n) {
            int v = 0;
            for (; n > 0; n--, pos++) {
                int i = pos >> 3;
                v = v << 1 | (i < d.length ? d[i] >> (7 - (pos & 7)) & 1 : 0);
            }
            return v;
        }

        void align() { pos = (pos + 7) & ~7; }
    }
}
