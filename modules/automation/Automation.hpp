#ifndef AUTOMATION_HPP
#define AUTOMATION_HPP

#include <vector>

class AutomationCurve {
public:
    // Estructura para los nodos de la curva
    struct Point {
        long long time; // Tiempo en samples
        float value;    // Valor (0.0 a 1.0)
    };
    
    // Añade un punto y mantiene la curva
    void addPoint(long long t, float v) { 
        points.push_back({t, v}); 
        // Nota: En una versión avanzada aquí usaríamos std::sort 
        // para asegurar que los puntos estén en orden cronológico.
    }
    
    // Calcula el valor exacto para un momento dado
    float getValueAt(long long time) {
        if (points.empty()) return 1.0f;
        
        // Si el tiempo es menor al primer punto
        if (time <= points.front().time) return points.front().value;
        
        // Si el tiempo es mayor al último punto
        if (time >= points.back().time) return points.back().value;
        
        // Buscar entre qué puntos estamos para interpolar
        for (size_t i = 1; i < points.size(); ++i) {
            if (time <= points[i].time) {
                // Cálculo de la pendiente (Interpolación Lineal)
                float t = (float)(time - points[i-1].time) / (points[i].time - points[i-1].time);
                return points[i-1].value + t * (points[i].value - points[i-1].value);
            }
        }
        return points[0].value;
    }
    
private:
    std::vector<Point> points;
};

#endif