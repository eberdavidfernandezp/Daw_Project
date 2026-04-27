#ifndef PLUGIN_SCANNER_HPP
#define PLUGIN_SCANNER_HPP

#include <vector>
#include <string>
#include <filesystem>

struct PluginInfo {
    std::string name;
    std::string path;
    std::string category; // "Instrument" o "Effect"
    std::string format;   // "VST3", "CLAP", "LV2"
};

class PluginScanner {
public:
    // Escanea las rutas predeterminadas de Linux
    std::vector<PluginInfo> scanSystem() {
        std::vector<PluginInfo> foundPlugins;
        std::vector<std::string> paths = { "/usr/lib/vst3", "/usr/local/lib/vst3", "~/.clap" };

        for (const auto& path : paths) {
            // Aquí usaríamos la librería <filesystem> para buscar archivos .so o .vst3
            // y extraer sus metadatos (Nombre del autor, tipo de plugin, etc.)
        }
        return foundPlugins;
    }
};

#endif