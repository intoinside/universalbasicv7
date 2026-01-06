#include <stdio.h>
#include <string.h>
#include "pal.h"

static void stdio_print(const char *s) {
    if (s) printf("%s", s);
}

static void stdio_print_error(const char *s) {
    if (s) fprintf(stderr, "%s\n", s);
}

static void stdio_newline(void) {
    printf("\n");
}

static int stdio_get_char(void) {
    return getchar();
}

static char *stdio_input_line(char *buffer, int size) {
    return fgets(buffer, size, stdin);
}

#ifdef _WIN32
#include <windows.h>
#endif

static void stdio_sound_play(int voice, const char *sequence) {
#ifdef _WIN32
    int octave = 4;
    const char *p = sequence;
    // Frequencies for C, C#, D, D#, E, F, F#, G, G#, A, A#, B
    static const float base_freqs[] = {
        261.63f, 277.18f, 293.66f, 311.13f, 329.63f, 349.23f, 
        369.99f, 392.00f, 415.30f, 440.00f, 466.16f, 493.88f
    };

    while (*p) {
        char c = *p;
        int note_idx = -1;

        if (c == ' ') { p++; continue; }
        if (c == 'O' || c == 'o') {
            p++;
            if (*p >= '0' && *p <= '8') octave = *p - '0';
        } else if (c == 'V' || c == 'v') {
            p++; // Ignore volume for Beep
            while (isdigit(*p)) p++;
            p--; 
        } else if (toupper(c) >= 'A' && toupper(c) <= 'G') {
            switch (toupper(c)) {
                case 'C': note_idx = 0; break;
                case 'D': note_idx = 2; break;
                case 'E': note_idx = 4; break;
                case 'F': note_idx = 5; break;
                case 'G': note_idx = 7; break;
                case 'A': note_idx = 9; break;
                case 'B': note_idx = 11; break;
            }
            if (*(p+1) == '#') { note_idx++; p++; }
            else if (*(p+1) == '$') { note_idx--; p++; }

            if (note_idx >= 0 && note_idx < 12) {
                // Calculate frequency based on octave (C4 is index 0)
                // f = f0 * 2^octave_diff
                float freq = base_freqs[note_idx];
                int i;
                if (octave > 4) for (i = 0; i < octave - 4; ++i) freq *= 2.0f;
                else if (octave < 4) for (i = 0; i < 4 - octave; ++i) freq /= 2.0f;

                Beep((DWORD)freq, 200); 
            }
        }
        p++;
    }
#else
    printf("[SOUND Voice %d: %s]\n", voice, sequence);
#endif
}

basic_pal_t pal_stdio = {
    stdio_print,
    stdio_print_error,
    stdio_newline,
    stdio_get_char,
    stdio_input_line,
    NULL,
    stdio_sound_play
};
