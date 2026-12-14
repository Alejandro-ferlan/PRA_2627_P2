#include <iostream>
#include <stdexcept>
#include "BSTree.h"

int main() {
    BSTree<int> bst;
    int valores[8] = {15, 7, 3, 11, 9, 18, 21, 20};
    for (int i = 0; i < 8; i++) {
        bst.insert(valores[i]);
        std::cout << "insert(" << valores[i] << ") => size: " << bst.size() << "; bst: " << bst << std::endl;
    }
    std::cout << std::endl;

    try { bst.search(0); } catch (std::runtime_error &e) { std::cout << "search(0) => " << e.what() << std::endl; }
    std::cout << "search(9) => " << bst.search(9) << std::endl;
    try { bst.insert(9); } catch (std::runtime_error &e) { std::cout << "insert(9) => " << e.what() << std::endl; }
    try { bst.remove(50); } catch (std::runtime_error &e) { std::cout << "remove(50) => " << e.what() << std::endl; }
    std::cout << std::endl;

    int quitar[4] = {9, 11, 7, 15};   // hoja, 1 hijo, 2 hijos, raiz
    for (int i = 0; i < 4; i++) {
        bst.remove(quitar[i]);
        std::cout << "remove(" << quitar[i] << ") => size: " << bst.size() << "; bst: " << bst << std::endl;
        bst.insert(quitar[i]);
        std::cout << "insert(" << quitar[i] << ") => size: " << bst.size() << "; bst: " << bst << std::endl;
    }
    return 0;
}
