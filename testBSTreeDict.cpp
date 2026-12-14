#include <iostream>
#include <stdexcept>
#include "BSTreeDict.h"

int main() {
    BSTreeDict<int> dict;
    std::cout << "dict.entries(): " << dict.entries() << std::endl;
    std::cout << "dict: " << dict << std::endl << std::endl;

    std::string claves[6] = {"c", "f", "a", "b", "d", "e"};
    int valores[6] = {3, 6, 1, 2, 4, 5};
    for (int i = 0; i < 6; i++) {
        std::cout << "dict.insert('" << claves[i] << "', " << valores[i] << ") ..." << std::endl;
        dict.insert(claves[i], valores[i]);
    }
    std::cout << std::endl;
    std::cout << "dict.entries(): " << dict.entries() << std::endl;
    std::cout << "dict: " << dict << std::endl << std::endl;

    std::cout << "dict.search('a'): " << dict.search("a") << std::endl;
    std::cout << "dict['d']: " << dict["d"] << std::endl;
    std::cout << "dict.remove('c'): " << dict.remove("c") << std::endl << std::endl;
    std::cout << "dict.entries(): " << dict.entries() << std::endl;
    std::cout << "dict: " << dict << std::endl << std::endl;

    try { dict.insert("a", 7); } catch (std::runtime_error &e) { std::cout << "dict.insert('a', 7) => std::runtime_error: " << e.what() << std::endl; }
    try { dict.search("j"); } catch (std::runtime_error &e) { std::cout << "dict.search('j') => std::runtime_error: " << e.what() << std::endl; }
    try { dict.remove("c"); } catch (std::runtime_error &e) { std::cout << "dict.remove('c') => std::runtime_error: " << e.what() << std::endl; }
    return 0;
}
