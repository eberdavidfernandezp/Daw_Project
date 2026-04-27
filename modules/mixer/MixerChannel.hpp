#ifndef MIXER_CHANNEL_HPP
#define MIXER_CHANNEL_HPP

#include <cstring>

struct MixerChannel {
    char name[64];
    float volume; 
    float pan;
    bool mute;
    bool solo;
    float peakLevel;

    // --- Cadena de Plugins (Estilo Logic) ---
    // Definimos 8 slots fijos. Cada slot guarda el nombre del plugin.
    char pluginSlots[8][32]; 
    bool pluginEnabled[8];   // Para poder mutear plugins individualmente

    MixerChannel() {
        memset(name, 0, sizeof(name));
        strncpy(name, "Track", 64);
        
        volume = 0.8f;
        pan = 0.0f;
        mute = false;
        solo = false;
        peakLevel = 0.0f;

        // Inicializar slots vacíos
        for (int i = 0; i < 8; i++) {
            memset(pluginSlots[i], 0, 32);
            strncpy(pluginSlots[i], "-", 32); // "-" indica slot vacío
            pluginEnabled[i] = true;
        }
    }
};

#endif