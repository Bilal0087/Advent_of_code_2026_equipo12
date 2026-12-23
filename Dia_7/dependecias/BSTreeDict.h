#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

using namespace std;


template <typename V>
class BSTreeDict: public Dict<V> {

    private:
     BSTree<TableEntry<V>>* tree;

    public:
     BSTreeDict(){
            tree = new BSTree<TableEntry<V>>();
        }

        ~BSTreeDict(){
            delete tree;
        }

        void insert(string key, V value) override {
            tree->insert(TableEntry<V>(key, value));
        }

        V search(string key) override {
            return tree->search(TableEntry<V>(key)).value;
        }

        V remove(string key) override {
            V valor = search(key);

            tree->remove(TableEntry<V>(key));

            return valor;
        }

        int entries() override {
            return tree->size();
        }

        V operator[](string key){
            return search(key);
        }

        friend ostream& operator<<(ostream& out, const BSTreeDict<V>& bs){
            out << *(bs.tree);
            return out;
        }

};

#endif
