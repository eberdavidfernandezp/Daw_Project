#ifndef PIANO_ROLL_HPP
#define PIANO_ROLL_HPP

#include <vector>
#include <algorithm>

struct Note {
    int midiNote;       // 0-127 (ej. 60 es Do central)
    long long startPos; // En samples
    long long duration; // En samples
    float velocity;     // 0.0 a 1.0 (intensidad)
};

class PianoRoll {
private:
    std::vector<Note> notes;

public:
    void addNote(int midi, long long start, long long dur, float vel) {
        notes.push_back({midi, start, dur, vel});
        // Ordenamos por tiempo de inicio para procesar eficientemente
        std::sort(notes.begin(), notes.end(), [](const Note& a, const Note& b) {
            return a.startPos < b.startPos;
        });
    }

    // Retorna las notas que deben dispararse en este bloque de audio
    void getNotesForRange(long long start, long long end, std::vector<Note>& notesToTrigger) {
        for (const auto& note : notes) {
            if (note.startPos >= start && note.startPos < end) {
                notesToTrigger.push_back(note);
            }
            if (note.startPos >= end) break;
        }
    }
};

#endif