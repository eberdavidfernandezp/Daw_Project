#ifndef BUFFER_MANAGER_HPP
#define BUFFER_MANAGER_HPP
#include <vector>

static float audioMonitorBuffer[128];
class BufferManager {
public:
    BufferManager(int numChannels, int bufferSize) 
        : numChannels(numChannels), bufferSize(bufferSize) {
        buffers.resize(numChannels * bufferSize, 0.0f);
    }
    float* getChannelBuffer(int channel) {
        if (channel >= 0 && channel < numChannels) return buffers.data() + (channel * bufferSize);
        return nullptr;
    }
    
private:
    int numChannels, bufferSize;
    std::vector<float> buffers;
};
#endif
