#ifndef PLAYLIST_HPP
#define PLAYLIST_HPP

#include <vector>
#include <algorithm>
#include "Clip.hpp"
#include "../core/Transport.hpp"

class Playlist {
private:
    std::vector<Clip> clips; // Lista de todos los clips en la canción
    
public:
    // Añadir un bloque a la línea de tiempo
    void addClip(int patternID, long long start, long long dur, int track) {
        clips.push_back({patternID, start, dur, track});
        
        // Mantener los clips ordenados por tiempo mejora la eficiencia de búsqueda
        std::sort(clips.begin(), clips.end(), [](const Clip& a, const Clip& b) {
            return a.startPos < b.startPos;
        });
    }

    /**
     * Busca qué clips deben estar sonando en la posición actual.
     */
    void getActiveClips(long long currentSamplePos, std::vector<int>& activePatternIDs) {
        activePatternIDs.clear();

        for (const auto& clip : clips) {
            // Si la posición actual está dentro del rango del clip
            if (currentSamplePos >= clip.startPos && 
                currentSamplePos < (clip.startPos + clip.duration)) {
                activePatternIDs.push_back(clip.patternID);
            }
            
            // Como están ordenados, si el clip empieza después de donde estamos, 
            // no hace falta seguir buscando en la lista. (Optimización O(n) -> O(log n))
            if (clip.startPos > currentSamplePos) break;
        }
    }
};

#endif