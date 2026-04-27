#ifndef SAMPLE_CHANNEL_HPP
#define SAMPLE_CHANNEL_HPP

#include <vector>
#include <string>

class SampleChannel {
private:
    std::vector<float> sampleData; // El audio del sample (WAV) cargado en RAM
    std::vector<bool> steps;       // Los 16 o 32 pasos del secuenciador
    int writeIndex{ -1 };          // Posición actual de reproducción del sample
    bool isTriggered{ false };

public:
    SampleChannel(int numSteps = 16) {
        steps.assign(numSteps, false);
    }

    // Cargar un sample en memoria (Simplificado)
    void loadSample(const std::vector<float>& data) {
        sampleData = data;
    }

    void setStep(int step, bool state) {
        if (step < steps.size()) steps[step] = state;
    }

    /**
     * Esta función la llama el Motor de Audio.
     * Si el transporte dice que es momento de sonar, activamos el puntero.
     */
    void trigger() {
        writeIndex = 0; 
        isTriggered = true;
    }

    void process(float* buffer, int numSamples) {
        if (!isTriggered || sampleData.empty()) return;

        for (int i = 0; i < numSamples; ++i) {
            if (writeIndex < sampleData.size()) {
                buffer[i] += sampleData[writeIndex];
                writeIndex++;
            } else {
                isTriggered = false;
                break;
            }
        }
    }
};

#endif