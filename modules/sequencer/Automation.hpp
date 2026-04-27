#ifndef AUTOMATION_HPP
#define AUTOMATION_HPP

#include <vector>
#include <algorithm> // <-- ESTA ES LA QUE FALTABA PARA EL std::sort
#include <iostream>

struct AutomationPoint {
    long long pos; // Posición en samples
    float value;   // Valor del parámetro (0.0 a 1.0)
};

class AutomationCurve {
private:
    std::vector<AutomationPoint> points;

public:
    void addPoint(long long pos, float val) {
        points.push_back({pos, val});
        
        // Ahora el compilador encontrará std::sort gracias a <algorithm>
        std::sort(points.begin(), points.end(), [](const AutomationPoint& a, const AutomationPoint& b) {
            return a.pos < b.pos;
        });
    }

    float getValueAt(long long currentPos) {
        if (points.empty()) return 1.0f;
        if (currentPos <= points.front().pos) return points.front().value;
        if (currentPos >= points.back().pos) return points.back().value;

        for (size_t i = 0; i < points.size() - 1; ++i) {
            if (currentPos >= points[i].pos && currentPos <= points[i+1].pos) {
                // Interpolación Lineal (LERP)
                float t = (float)(currentPos - points[i].pos) / (points[i+1].pos - points[i].pos);
                return points[i].value + t * (points[i+1].value - points[i].value);
            }
        }
        return 1.0f;
    }
};

#endif