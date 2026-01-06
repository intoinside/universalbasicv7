#include <stdio.h>
#include <string.h>
#include "pal.h"

// C128 implementation using standard I/O (Kernal)

static void c128_print(const char *s) {
    if (s) printf("%s", s);
}

static void c128_print_error(const char *s) {
    // 28 = Red, 156 = Light Blue (Default) - Standard CBM codes
    if (s) printf("%c%s%c\n", 28, s, 154); 
}

static void c128_newline(void) {
    putchar('\n');
}

static int c128_get_char(void) {
    return getchar();
}

static char *c128_input_line(char *buffer, int size) {
    return fgets(buffer, size, stdin);
}

#include <peekpoke.h>

#define SID_BASE 0xD400
#define SID_VOL  (SID_BASE + 24)

static const unsigned int sid_notes_128[] = {
    268, 284, 301, 319, 338, 358, 379, 402, 426, 451, 478, 506
};

static void c128_sid_init(void) {
    int i;
    static int initialized = 0;
    if (initialized) return;
    for (i = 0; i < 25; ++i) POKE(SID_BASE + i, 0);
    POKE(SID_VOL, 15); // Max volume
    initialized = 1;
}

static void c128_sound_play(int voice, const char *sequence) {
    int octave = 4;
    int v_base = (voice - 1) * 7;
    const char *p = sequence;
    
    if (voice < 1 || voice > 3) voice = 1;
    c128_sid_init();
    
    // Set ADSR for the voice
    POKE(SID_BASE + v_base + 5, 0x09); // Attack/Decay
    POKE(SID_BASE + v_base + 6, 0x90); // Sustain/Release

    while (*p) {
        char c = *p;
        int note_idx = -1;
        
        if (c == ' ') { p++; continue; }
        
        if (c == 'O') {
            p++;
            if (*p >= '0' && *p <= '6') octave = *p - '0';
        } else if (c == 'V') {
            p++;
            if (*p >= '0' && *p <= '9') {
                int vol = *p - '0';
                if (*(p+1) >= '0' && *(p+1) <= '9') {
                    vol = vol * 10 + (*(p+1) - '0');
                    p++;
                }
                if (vol > 15) vol = 15;
                POKE(SID_VOL, vol);
            }
        } else if (c >= 'A' && c <= 'G') {
            switch (c) {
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
            
            if (note_idx >= 0) {
                unsigned int freq = sid_notes_128[note_idx] << octave;
                POKE(SID_BASE + v_base + 0, freq & 0xFF);
                POKE(SID_BASE + v_base + 1, freq >> 8);
                POKE(SID_BASE + v_base + 4, 0x11); // Triangle + Gate on
                
                {
                    volatile unsigned int i;
                    for (i = 0; i < 10000; ++i); 
                }
                
                POKE(SID_BASE + v_base + 4, 0x10); // Gate off
            }
        }
        p++;
    }
}

basic_pal_t pal_c128 = {
    c128_print,
    c128_print_error,
    c128_newline,
    c128_get_char,
    c128_input_line,
    NULL,
    c128_sound_play
};
