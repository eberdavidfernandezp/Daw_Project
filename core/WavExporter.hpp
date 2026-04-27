#ifndef WAV_EXPORTER_HPP
#define WAV_EXPORTER_HPP

#include <fstream>
#include <vector>
#include <string>

class WavExporter {
public:
    static void save(const std::string& filename, const std::vector<float>& data, int sampleRate) {
        std::ofstream file(filename, std::ios::binary);

        int fileSize = 36 + data.size() * 2;
        int subChunk1Size = 16;
        short audioFormat = 1; // PCM
        short numChannels = 1; // Mono para prueba
        int byteRate = sampleRate * numChannels * 2;
        short blockAlign = numChannels * 2;
        short bitsPerSample = 16;

        file << "RIFF";
        file.write(reinterpret_cast<char*>(&fileSize), 4);
        file << "WAVEfmt ";
        file.write(reinterpret_cast<char*>(&subChunk1Size), 4);
        file.write(reinterpret_cast<char*>(&audioFormat), 2);
        file.write(reinterpret_cast<char*>(&numChannels), 2);
        file.write(reinterpret_cast<char*>(&sampleRate), 4);
        file.write(reinterpret_cast<char*>(&byteRate), 4);
        file.write(reinterpret_cast<char*>(&blockAlign), 2);
        file.write(reinterpret_cast<char*>(&bitsPerSample), 2);
        file << "data";
        int dataSize = data.size() * 2;
        file.write(reinterpret_cast<char*>(&dataSize), 4);

        for (float sample : data) {
            short s = static_cast<short>(sample * 32767.0f);
            file.write(reinterpret_cast<char*>(&s), 2);
        }
    }
};

#endif