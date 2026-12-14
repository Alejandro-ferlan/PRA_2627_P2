#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "../PRA_2627_P1/ListLinked.h"

// Diccionario con tabla hash y encadenamiento: cada cubeta es una ListLinked.
template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;                               // numero de elementos
        int max;                             // numero de cubetas
        ListLinked<TableEntry<V>>* table;    // array de cubetas

        // Cubeta de key: suma de los codigos ASCII de sus caracteres, modulo max.
        int h(std::string key) {
            int suma = 0;
            for (int i = 0; i < (int) key.size(); i++) {
                suma += int(key.at(i));
            }
            return suma % max;
        }

    public:
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        ~HashTable() {
            delete[] table;
        }

        int capacity() {
            return max;
        }

        void insert(std::string key, V value) override {
            int cubeta = h(key);
            if (table[cubeta].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }
            table[cubeta].prepend(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int cubeta = h(key);
            int pos = table[cubeta].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            return table[cubeta].get(pos).value;
        }

        V remove(std::string key) override {
            int cubeta = h(key);
            int pos = table[cubeta].search(TableEntry<V>(key));
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }
            n--;
            return table[cubeta].remove(pos).value;
        }

        int entries() override {
            return n;
        }

        V operator[](std::string key) {
            return search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]" << std::endl;
            out << "==============" << std::endl << std::endl;
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==" << std::endl << std::endl;
                out << th.table[i] << std::endl << std::endl;
            }
            out << "==============" << std::endl;
            return out;
        }
};

#endif
