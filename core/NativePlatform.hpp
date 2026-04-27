#ifndef NATIVE_PLATFORM_HPP
#define NATIVE_PLATFORM_HPP

#include <vector>
#include <string>

struct NativePlatform {
    // Retorna la lista de archivos arrastrados a la ventana
    static std::vector<std::string>& GetDroppedFiles() { 
        static std::vector<std::string> files; 
        return files; 
    }
    
    // Indica si hay archivos nuevos esperando ser procesados
    static bool HasFiles() { 
        return !GetDroppedFiles().empty(); 
    }
    
    // Limpia la lista después de procesarlos
    static void Clear() { 
        GetDroppedFiles().clear(); 
    }
};

#endif