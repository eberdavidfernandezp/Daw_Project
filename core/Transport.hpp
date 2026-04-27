#ifndef TRANSPORT_HPP
#define TRANSPORT_HPP

#include <atomic>

struct Transport {
    int sampleRate;
    // Renombrado 'pos' a 'currentSamplePosition' para que el motor lo encuentre
    std::atomic<long long> currentSamplePosition{0}; 
    std::atomic<long long> startMarker{0}; 
    std::atomic<float> bpm{120.0f};
    // Renombrado 'playing' a 'isPlaying' para que el motor lo encuentre
    std::atomic<bool> isPlaying{false};

    Transport(int sr) : sampleRate(sr) {}

    // Actualizado para usar el nuevo nombre interno
    void advance(int samples) {
        currentSamplePosition.fetch_add(samples);
    }

    double beats() const {
        return (currentSamplePosition.load() / (double)sampleRate) * (bpm.load() / 60.0);
    }
    
    double markerBeats() const {
        return (startMarker.load() / (double)sampleRate) * (bpm.load() / 60.0);
    }
};

#endif