#ifndef DICT_H
#define DICT_H

#include <string>

// Interfaz generica (clase abstracta pura) de un diccionario clave (string) -> valor (V).
template <typename V>
class Dict {
    public:
        // Inserta el par key->value. Lanza std::runtime_error si key ya existe.
        virtual void insert(std::string key, V value) = 0;

        // Devuelve el valor de key. Lanza std::runtime_error si key no existe.
        virtual V search(std::string key) = 0;

        // Elimina el par de key y devuelve su valor. Lanza std::runtime_error si key no existe.
        virtual V remove(std::string key) = 0;

        // Devuelve el numero de pares guardados.
        virtual int entries() = 0;

        virtual ~Dict() = default;
};

#endif
