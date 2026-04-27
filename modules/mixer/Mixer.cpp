#include "Mixer.hpp"

Mixer::Mixer(int numChannels, BufferManager& bm) : bufferManager(bm) {
    channels.reserve(numChannels);
    for(int i = 0; i < numChannels; ++i) {
        channels.emplace_back(); 
    }
}

void Mixer::processAllChannels(int numSamples) {
    for (int i = 0; i < (int)channels.size(); ++i) {
        float* buffer = bufferManager.getChannelBuffer(i);
        if (buffer != nullptr) {
            channels[i].process(buffer, numSamples);
        }
    }
}

MixerChannel& Mixer::getChannel(int index) { 
    return channels[index]; 
}