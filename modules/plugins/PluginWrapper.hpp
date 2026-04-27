#ifndef PLUGIN_WRAPPER_HPP
#define PLUGIN_WRAPPER_HPP

#include <iostream>
#include <string>
#include <dlfcn.h> // Librería esencial para Linux (Dynamic Loading)

class PluginWrapper {
private:
    void* handle; // El "manejador" del archivo del plugin

public:
    PluginWrapper(const std::string& path) {
        // RTLD_LAZY significa: "Carga el plugin solo cuando lo necesitemos"
        // Esto ahorra mucha memoria RAM en PCs viejas.
        handle = dlopen(path.c_str(), RTLD_LAZY);

        if (!handle) {
            // Si hay un error, lo imprimimos para saber por qué falló
            std::cerr << "Error cargando plugin: " << dlerror() << std::endl;
        } else {
            std::cout << "Plugin cargado exitosamente desde: " << path << std::endl;
        }
    }

    // El Destructor: Muy importante para no dejar basura en la RAM
    ~PluginWrapper() {
        if (handle) {
            dlclose(handle);
        }
    }
};

#endif