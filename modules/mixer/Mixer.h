#ifndef MIXER_CHANNEL_HPP
#define MIXER_CHANNEL_HPP

#include <atomic>
#include <vector>

struct MixerChannel {
    std::atomic<float> volume{1.0f};
    std::atomic<bool> mute{false};

    void process(float* buffer, int numSamples) {
        if (mute.load()) {
            for (int i = 0; i < numSamples; ++i) buffer[i] = 0.0f;
            return;
        }
        float v = volume.load();
        for (int i = 0; i < numSamples; ++i) buffer[i] *= v;
    }
};
#endif