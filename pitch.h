// Pitch detection (YIN algorithm). Plain C++, no micro:bit dependencies.
#ifndef SOUND_NOTE_PITCH_H
#define SOUND_NOTE_PITCH_H

#include <math.h>
#include <stdint.h>

#define PITCH_SAMPLES 1024  // about 92 ms of sound at 11 kHz
#define PITCH_MAX_LAG 200   // longest period we look for, in samples
#define PITCH_MIN_HZ 75.0f
#define PITCH_MAX_HZ 2100.0f
#define PITCH_THRESHOLD 0.20f // lower = stricter about what counts as a note

// How different is the sound from a copy of itself shifted by `lag` samples?
static inline float pitchDifference(const int16_t *x, int lag, int window) {
    float sum = 0;
    for (int i = 0; i < window; i++) {
        float d = (float)(x[i] - x[i + lag]);
        sum += d * d;
    }
    return sum;
}

// Position of the bottom of the parabola through three points, -0.5..0.5
static inline float pitchParabola(float a, float b, float c) {
    float den = a - 2 * b + c;
    if (den <= 0)
        return 0;
    float p = 0.5f * (a - c) / den;
    return p < -0.5f ? -0.5f : (p > 0.5f ? 0.5f : p);
}

// Returns the frequency in Hz, or 0 if there is no clear note.
static float detectPitch(const int16_t *x, float rate, float minLevel) {
    static float d[PITCH_MAX_LAG + 2];
    const int window = PITCH_SAMPLES - PITCH_MAX_LAG - 2;

    // Too quiet? The microphone signal sits on a constant offset, so remove it.
    float mean = 0, power = 0;
    for (int i = 0; i < PITCH_SAMPLES; i++)
        mean += x[i];
    mean /= PITCH_SAMPLES;
    for (int i = 0; i < PITCH_SAMPLES; i++)
        power += (x[i] - mean) * (x[i] - mean);
    if (power / PITCH_SAMPLES < minLevel * minLevel)
        return 0;

    int minLag = (int)(rate / PITCH_MAX_HZ);
    int maxLag = (int)(rate / PITCH_MIN_HZ) + 1;
    if (minLag < 2)
        minLag = 2;
    if (maxLag > PITCH_MAX_LAG)
        maxLag = PITCH_MAX_LAG;

    // Normalised difference for every candidate period
    float running = 0;
    d[0] = 1;
    for (int lag = 1; lag <= maxLag + 1; lag++) {
        float v = pitchDifference(x, lag, window);
        running += v;
        d[lag] = running > 0 ? v * lag / running : 1;
    }

    // The first deep dip is the period of the note
    int best = 0;
    for (int lag = minLag; lag <= maxLag; lag++) {
        if (d[lag] < PITCH_THRESHOLD) {
            while (lag < maxLag && d[lag + 1] < d[lag])
                lag++;
            best = lag;
            break;
        }
    }
    if (best == 0 || best >= maxLag)
        return 0;

    float period = best + pitchParabola(d[best - 1], d[best], d[best + 1]);

    // High notes have a period of only a few samples. Measuring across several
    // periods and dividing gives a much more precise answer.
    for (int n = 2; n * period < maxLag - 1; n *= 2) {
        int c = (int)(n * period + 0.5f);
        if (d[c - 1] < d[c])
            c--;
        else if (d[c + 1] < d[c])
            c++;
        if (c < 2 || c > maxLag || d[c] > 2 * PITCH_THRESHOLD)
            break;
        period = (c + pitchParabola(d[c - 1], d[c], d[c + 1])) / n;
    }
    return rate / period;
}

#endif
