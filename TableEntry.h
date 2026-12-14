#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

// Par clave -> valor. Se comparan solo por la clave.
template <typename V>
class TableEntry {
    public:
        std::string key;
        V value;

        TableEntry(std::string key, V value) {
            this->key = key;
            this->value = value;
        }

        TableEntry(std::string key) {
            this->key = key;
        }

        TableEntry() {
            key = "";
        }

        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return !(te1 == te2);
        }

        // Necesarios para el ABB (practica 2, parte 2): orden por clave
        friend bool operator<(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key < te2.key;
        }

        friend bool operator>(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key > te2.key;
        }

        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif
