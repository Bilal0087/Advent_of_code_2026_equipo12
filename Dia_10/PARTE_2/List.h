
#ifndef LIST_H
#define LIST_H

template <typename T>
// Interfaz comun para las implementaciones de listas.
class List {
public:
    // Inserta un elemento en la posicion indicada.
    virtual void insert(int pos, T e) = 0;
    // Añade un elemento al final.
    virtual void append(T e) = 0;
    // Añade un elemento al principio.
    virtual void prepend(T e) = 0;

    // Duplica los elementos de la lista.
    virtual void duplicate_list()=0;

    // Elimina y devuelve el elemento de una posicion.
    virtual T remove(int pos) = 0;
    // Devuelve el elemento de una posicion.
    virtual T get(int pos) = 0;
    // Busca un elemento y devuelve su posicion.
    virtual int search(T e) = 0;

    // Indica si la lista esta vacia.
    virtual bool empty() = 0;
    // Devuelve el numero de elementos.
    virtual int size() = 0;

    virtual ~List() = default;
};

#endif

