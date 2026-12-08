#pragma once
#include <Arduino.h>

enum Son :uint8_t
    {
        RATE = 1,
        TOUCHE = 2,
        COULE = 3,
        START = 4,
        RESET = 5,
        LOSE = 6,
        WIN = 7,
    };

void audio_init(uint8_t volume = 20);

void audio_jouer(Son son); 

void audio_stop();

void audio_volume(uint8_t volume);

void audio_update();

// Retourne le nombre de fichiers vus sur la carte SD (-1 = pas de réponse du module)
int16_t audio_nb_pistes();