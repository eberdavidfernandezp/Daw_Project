#ifndef CLIP_HPP
#define CLIP_HPP

struct Clip {
    int patternID;      // ID del patrón del Channel Rack que debe sonar
    long long startPos; // Posición de inicio en samples
    long long duration; // Cuánto dura el clip en samples
    int trackIndex;     // En qué pista de la Playlist está ubicado
};

#endif