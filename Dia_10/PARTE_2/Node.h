
#ifndef NODE_H
#define NODE_H

#include <ostream>

template <typename T>
// Nodo de la lista enlazada: guarda un dato y el siguiente nodo.
class Node {
public:
    T data;
    Node<T>* next;

    // Inicializa el dato y el enlace al siguiente nodo.
    Node(T data, Node<T>* next = nullptr)
        : data(data), next(next) {}

    friend std::ostream& operator<<(std::ostream& out,
                                    const Node<T>& node) {
        out << node.data;
        return out;
    }
};

#endif

