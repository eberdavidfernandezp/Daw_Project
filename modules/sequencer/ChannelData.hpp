#ifndef CHANNEL_DATA_HPP
#define CHANNEL_DATA_HPP

#include <vector>
#include <string>
#include <cstring>

struct ChannelData {
    char name[64];
    std::vector<bool> steps;
    float volume = 0.8f;
    float pan = 0.0f;
    int mixerTrack = 0;
    bool solo = false;
    bool mute = false;

    ChannelData(const char* n, int initialSteps = 16) {
        strncpy(name, n, 64);
        steps.assign(initialSteps, false);
    }
};

#endif