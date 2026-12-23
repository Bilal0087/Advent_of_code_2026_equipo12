#ifndef BSTREE
#define BSTREE

#include "BSNode.h"
#include <stdexcept>
#include <ostream>

using namespace std;

template <typename T>
class BSTree{

	private:

int nelem;				// nº de elementos
BSNode<T>* root;			// la raiz del arbol

BSNode<T>* search(BSNode<T>* r, T e) const {	// Busca y devuelve el puntero al nodo del que lleva el elemento e de tipo T si se encuentra en el (sub-)árbol cuya raíz es r

	if(r == nullptr)
		throw runtime_error("Elemento ausente");

	else if(r->elem == e)
		return r;

	else if(e < r->elem)
		return search(r->left, e);

	else 	
		return search(r->right, e);
}


BSNode<T>* insert(BSNode<T>* r, T e){		// Devuelve el nodo que encabeza dicho (sub-)árbol modificado

	if (r == nullptr)
		return new BSNode<T>(e);

	if (e == r->elem)
		throw runtime_error("El elemento ya existe");

	else if (e < r->elem)
		r->left = insert(r->left, e);

	else
		r->right = insert(r->right, e);

	return r;
}


void print_inorder(ostream& out, BSNode<T>* r) const {

	if(r != nullptr)
		print_inorder(out, r->left);
	else
		return;

	out << r->elem << " ";

	if(r->right != nullptr)
		print_inorder(out, r->right);
	else
		return;

	return;
}


T max(BSNode<T>* r) const {

	if(r == nullptr)
		throw runtime_error("Subarbol vacio");

	if(r->right != nullptr)
		return max(r->right);

	return r->elem;
}


BSNode<T>* remove_max(BSNode<T>* r){		// devuelve el puntero a la raíz del subárbol resultante, no al nodo eliminado.

	if(r == nullptr)
		throw runtime_error("Subarbol vacio");

	if(r->right == nullptr){			// Si la raiz no tiene sucesor a la derecha, contiene el elemento maximo

		BSNode<T>* node_max = r;		// puntero del nodo que lleva el elem maximo

		BSNode<T>* nodo_izquierdo_del_max = node_max->left;	// Si el nodo maximo tiene nodo izquierdo lo guardamos, si no sera nullptr

		delete node_max;			// Borramos el nodo que lleva el maximo

		r = nodo_izquierdo_del_max;	// La nueva raiz sera el nodo izquierdo del maximo o nullptr
	}

	else{
		r->right = remove_max(r->right);	// Actualizamos el puntero derecho al regresar de la llamada recursiva
	}

	return r;
}


BSNode<T>* remove(BSNode<T>* r, T e){		/* Elimina el elemento e del (sub-)árbol cuya raíz es r. Devuelve el (raiz) En caso de eliminar un nodo con dos sucesores (izquierdo y derecho), aplicará la política de reemplazo por
						   el elemento máximo del subárbol izquierdo */

	if (r == nullptr)
		throw runtime_error("Elemento no encontrado");

	if (e < r->elem)				// el nodo está a la izquierda
		r->left = remove(r->left, e);

	else if (e > r->elem)				// el nodo está a la derecha
		r->right = remove(r->right, e);

	else {
		// Hemos encontrado el nodo que queremos eliminar.

		if (r->left == nullptr) {
			BSNode<T>* aux = r->right;
			delete r;
			return aux;
		}

		if (r->right == nullptr) {
			BSNode<T>* aux = r->left;
			delete r;
			return aux;
		}

		// Caso con dos hijos.
		r->elem = max(r->left);
		r->left = remove_max(r->left);
	}

	return r;
}


void delete_cascade(BSNode<T>* r){

	if(r == nullptr)
		return;
	else{
		delete_cascade(r->left);
		delete_cascade(r->right);
		delete r;
	}

	return;
}


	public:

BSTree(){		// constructor

	root = nullptr; 
	nelem = 0;
}


int size() const {

	return nelem;
}


T search(T e) const {

	BSNode<T>* nodo;
	nodo = search(root, e);

	return nodo->elem;
}


T operator[](T e) const {		// interfaz del método search

	return search(e);
}


void insert(T e){

	root = insert(root, e);
	nelem++;
}


void remove(T e){

	root = remove(root, e);
	nelem--;
}


friend ostream& operator<<(ostream& out, const BSTree<T>& bst){

	bst.print_inorder(out, bst.root);
	return out;
}


~BSTree(){

	delete_cascade(root);
}


};

#endif
