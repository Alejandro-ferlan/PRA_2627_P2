#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

// Arbol binario de busqueda. Los metodos publicos son lanzaderas de los privados recursivos.
template <typename T>
class BSTree {
    private:
        int nelem;          // numero de elementos
        BSNode<T>* root;    // raiz

        // ---- Busqueda ----
        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("Element not found!");
            } else if (e < n->elem) {
                return search(n->left, e);
            } else if (e > n->elem) {
                return search(n->right, e);
            } else {
                return n;                                // encontrado
            }
        }

        // ---- Insercion ----
        BSNode<T>* insert(BSNode<T>* n, T e) {
            if (n == nullptr) {
                return new BSNode<T>(e);                 // hueco: creo el nodo aqui
            } else if (e == n->elem) {
                throw std::runtime_error("Duplicated element!");
            } else if (e < n->elem) {
                n->left = insert(n->left, e);
            } else {
                n->right = insert(n->right, e);
            }
            return n;                                    // reenganche
        }

        // ---- Recorrido inorden ----
        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if (n != nullptr) {
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        // ---- Eliminacion ----
        BSNode<T>* remove(BSNode<T>* n, T e) {
            if (n == nullptr) {
                throw std::runtime_error("Element not found!");
            } else if (e < n->elem) {
                n->left = remove(n->left, e);
            } else if (e > n->elem) {
                n->right = remove(n->right, e);
            } else {                                     // es este nodo
                if (n->left != nullptr && n->right != nullptr) {
                    // 2 hijos: me sustituye el maximo del subarbol izquierdo
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                } else {
                    // 0 o 1 hijo: me sustituye mi unico hijo (o nullptr)
                    BSNode<T>* borrar = n;
                    n = (n->left != nullptr) ? n->left : n->right;
                    delete borrar;
                }
            }
            return n;
        }

        T max(BSNode<T>* n) const {
            if (n == nullptr) {
                throw std::runtime_error("Element not found!");
            } else if (n->right != nullptr) {
                return max(n->right);                    // todo a la derecha
            } else {
                return n->elem;
            }
        }

        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {                   // soy el maximo
                BSNode<T>* izq = n->left;                // me sustituye mi hijo izquierdo
                delete n;
                return izq;
            } else {
                n->right = remove_max(n->right);
                return n;
            }
        }

        // ---- Destruccion ----
        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;                                // postorden: hijos primero
            }
        }

    public:
        BSTree() {
            root = nullptr;
            nelem = 0;
        }

        ~BSTree() {
            delete_cascade(root);
        }

        int size() const {
            return nelem;
        }

        T search(T e) const {
            return search(root, e)->elem;
        }

        T operator[](T e) const {
            return search(e);
        }

        void insert(T e) {
            root = insert(root, e);
            nelem++;
        }

        void remove(T e) {
            root = remove(root, e);
            nelem--;
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            bst.print_inorder(out, bst.root);
            return out;
        }
};

#endif
