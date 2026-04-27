#ifndef AUDIO_ANALYZER_HPP
#define AUDIO_ANALYZER_HPP

struct AudioAnalyzer {
    static const int bufferSize = 128;
    float buffer[bufferSize] = {0.0f};
    int writeIndex = 0;

    // Registra un sample
    void pushSample(float sample) {
        buffer[writeIndex] = sample;
        writeIndex = (writeIndex + 1) % bufferSize;
    }

    // Limpia el buffer (llamar cuando se detiene el motor de audio o no hay voces)
    void clear() {
        for (int i = 0; i < bufferSize; i++) buffer[i] = 0.0f;
    }

    const float* getBuffer() const { return buffer; }
    int getBufferSize() const { return bufferSize; }
};

#endif