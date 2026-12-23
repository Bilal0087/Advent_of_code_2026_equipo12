/* Día 7
El ABB permite buscar un nombre y recuperar su lista de instrucciones.
Si un nombre se repite, añadimos la instrucción a su lista.
Para SHOVEL, montamos un árbol binario según las referencias y lo recorremos en postorden.
Para X, usamos las relaciones en ambos sentidos y combinamos ecuaciones si hace falta.
*/
#include <iostream>
#include "./dependecias/BSTreeDict.h"
#include "./dependecias/ListLinked.h"
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <stdexcept>
#include <vector>
#include <set>
#include <map>

using namespace std;

class Cordenadas{       // Datos de una instrucción
    private:

    string id;
    double x,y;
    bool conocido;

    string tipo;          // at, between o from
    string ref1, ref2;    // Nodos de los que depende
    double dx, dy;        // Desplazamientos

    public:

    Cordenadas(string id = ""){
        this->id = id;
        x = 0;           // Las coordenadas solo se leen cuando conocido es true
        y = 0;
        conocido = false;
        dx = 0;
        dy = 0;
    }

    Cordenadas(string id, double x, double y){
        this->id = id;
        this->x = x;
        this->y = y;
        conocido = true;
        tipo = "at";
        dx = 0;
        dy = 0;
    }

    void setBetween(string ref1, string ref2){
        tipo = "between";
        this->ref1 = ref1;
        this->ref2 = ref2;
    }

    void setFrom(string ref1, double dx, double dy){
        tipo = "from";
        this->ref1 = ref1;
        this->dx = dx;
        this->dy = dy;
    }

    string getId(){
        return id;
    }

    double getX(){
        return x;
    }

    double getY(){
        return y;
    }

    bool esConocido(){
        return conocido;
    }

    string getTipo(){
        return tipo;
    }

    string getRef1(){
        return ref1;
    }

    string getRef2(){
        return ref2;
    }

    double getDX(){
        return dx;
    }

    double getDY(){
        return dy;
    }

    void setCoordenadas(double x, double y){
        this->x = x;
        this->y = y;
        conocido = true;
    }

    // Necesario para el método search de ListLinked
    friend bool operator==(const Cordenadas& A, const Cordenadas& B){
        return A.id == B.id;
    }

};


// Inserta el elemento en la lista correspondiente a su clave.

void almacenar(string id, Cordenadas nodo, BSTreeDict<ListLinked<Cordenadas>*>& diccionario, vector<ListLinked<Cordenadas>*>& listas) {

    ListLinked<Cordenadas>* lista;

    try{
        // search lanza una excepción si la clave no aparece en el ABB.
        lista = diccionario.search(id);
    }
    catch(const runtime_error& e){
        // Si la clave no existe, creamos una nueva lista
        lista = new ListLinked<Cordenadas>;

        listas.push_back(lista);
        diccionario.insert(id, lista);
    }

    // Añadimos la instrucción al final de la lista.
    lista->append(nodo);
}


// Lee una instruccion y almacena su informacion en el ABB
void leer_linea(string linea, BSTreeDict<ListLinked<Cordenadas>*>& diccionario, vector<ListLinked<Cordenadas>*>& listas){

    istringstream flujo(linea);

    string id, palabra, tipo, ref1, ref2;
    double x, y;
    char coma;

    if(!(flujo >> id >> palabra >> tipo))
        return;

    if(tipo == "at"){

        if(!(flujo >> x >> coma >> y) || coma != ',')
            throw runtime_error("Coordenadas incorrectas");

        Cordenadas nodo(id, x, y);
        almacenar(id, nodo, diccionario, listas);
    }

    else if(tipo == "between"){

        if(!(flujo >> ref1 >> palabra >> ref2))
            throw runtime_error("Instruccion between incorrecta");

        Cordenadas nodo(id);
        nodo.setBetween(ref1, ref2);

        almacenar(id, nodo, diccionario, listas);
    }

    else{

        istringstream desplazamiento(tipo);

        if(!(desplazamiento >> x >> coma >> y) || coma != ',')
            throw runtime_error("Desplazamiento incorrecto");

        if(!(flujo >> palabra >> ref1))
            throw runtime_error("Instruccion from incorrecta");

        Cordenadas nodo(id);
        nodo.setFrom(ref1, x, y);

        almacenar(id, nodo, diccionario, listas);
    }
}


// PARTE 1. Cada hijo representa un punto que necesitamos para calcular el padre.
class NodoArbol{
    public:
        Cordenadas elem;
        NodoArbol* left;
        NodoArbol* right;

        NodoArbol(Cordenadas elem, NodoArbol* left = nullptr, NodoArbol* right = nullptr){
            this->elem = elem;
            this->left = left;
            this->right = right;
        }

        ~NodoArbol(){
            delete left;
            delete right;
        }
};


// Buscamos las instrucciones por nombre en el ABB y construimos el árbol de dependencias.
NodoArbol* construir_arbol(string id, BSTreeDict<ListLinked<Cordenadas>*>& diccionario, set<string>& visitando){

    if(visitando.count(id) != 0)
        return nullptr;  // Volveríamos a un punto de la misma rama.

    ListLinked<Cordenadas>* lista;
    try{
        lista = diccionario.search(id);
    }
    catch(const runtime_error&){
        return nullptr;
    }

    // at: conocemos las coordenadas, por lo que este nodo es una hoja.
    for(int i = 0; i < lista->size(); i++){
        Cordenadas nodo = lista->get(i);
        if(nodo.esConocido())
            return new NodoArbol(nodo);
    }

    visitando.insert(id);

    // Si una instrucción no se puede completar, probamos otra con el mismo nombre.
    for(int i = 0; i < lista->size(); i++){
        Cordenadas nodo = lista->get(i);

        // from y between necesitan la primera referencia.
        NodoArbol* left = construir_arbol(nodo.getRef1(), diccionario, visitando);
        if(left == nullptr)
            continue;

        // Solo between necesita una segunda referencia.
        NodoArbol* right = nullptr;
        if(nodo.getTipo() == "between"){
            right = construir_arbol(nodo.getRef2(), diccionario, visitando);
            if(right == nullptr){
                delete left;
                continue;
            }
        }

        visitando.erase(id);
        return new NodoArbol(nodo, left, right);
    }

    visitando.erase(id);
    return nullptr;
}


// Postorden: primero calculamos los hijos y después el padre.
void postorden(NodoArbol* r){
    if(r == nullptr)
        return;

    postorden(r->left);
    postorden(r->right);

    // Las hojas (at) ya tienen sus coordenadas.
    if(r->elem.getTipo() == "from"){
        double x = r->left->elem.getX() + r->elem.getDX();
        double y = r->left->elem.getY() + r->elem.getDY();
        r->elem.setCoordenadas(x, y);
    }
    else if(r->elem.getTipo() == "between"){
        double x = (r->left->elem.getX() + r->right->elem.getX()) / 2;
        double y = (r->left->elem.getY() + r->right->elem.getY()) / 2;
        r->elem.setCoordenadas(x, y);
    }
}


bool calcular(string id, BSTreeDict<ListLinked<Cordenadas>*>& diccionario, set<string>& visitando, Cordenadas& resultado){
    NodoArbol* raiz = construir_arbol(id, diccionario, visitando);
    if(raiz == nullptr)
        return false;

    postorden(raiz);
    resultado = raiz->elem;
    delete raiz;  // El destructor de cada nodo libera sus hijos.
    return true;
}


// PARTE 2

// Busca unas coordenadas ya calculadas
bool obtener(string id, BSTreeDict<Cordenadas>& conocidas, Cordenadas& nodo){

    try{
        nodo = conocidas.search(id);
        return true;
    }
    catch(const runtime_error& e){
        return false;
    }
}


// Guarda unas coordenadas si todavía no eran conocidas
bool guardar(string id, double x, double y, BSTreeDict<Cordenadas>& conocidas){

    Cordenadas nodo;

    if(obtener(id, conocidas, nodo))
        return false;

    conocidas.insert(id, Cordenadas(id, x, y));

    return true;
}


// Por ejemplo, en 2A - B - C = (0,0) guardamos A con 2, B con -1 y C con -1.
struct Ecuacion{
    map<string, double> coef;
    double x = 0, y = 0;

    // Queremos dejar el objetivo solo. Elegimos otro nombre para quitarlo.
    string siguiente(const string& objetivo) const{
        for(auto [nombre, numero] : coef){
            if(nombre != objetivo && numero != 0)
                return nombre;
        }
        return "";
    }
};


// Solo llegamos aquí si con las coordenadas conocidas no ha sido suficiente.
bool combinar_instrucciones(string objetivo, vector<ListLinked<Cordenadas>*>& listas, BSTreeDict<Cordenadas>& conocidas, Cordenadas& resultado){

    map<string, Ecuacion> guardadas;

    for(auto lista : listas){
        for(int j = 0; j < lista->size(); j++){

            Cordenadas nodo = lista->get(j);

            if(nodo.esConocido())
                continue;  // Ya lo hemos guardado en conocidas.

            Ecuacion e;
            if(nodo.getTipo() == "from"){
                // A = B + desplazamiento  -->  A - B = (dx, dy)
                e.coef[nodo.getId()] = 1;
                e.coef[nodo.getRef1()] -= 1;
                e.x = nodo.getDX();
                e.y = nodo.getDY();
            }
            else{
                // A = (B + C) / 2  -->  2A - B - C = (0, 0)
                e.coef[nodo.getId()] = 2;
                e.coef[nodo.getRef1()] -= 1;
                e.coef[nodo.getRef2()] -= 1;
            }

            string nombre = e.siguiente(objetivo);

            while(!nombre.empty()){
                Cordenadas punto;
                double n = e.coef[nombre];

                if(obtener(nombre, conocidas, punto)){
                    // Si conocemos el punto, sustituimos su nombre por sus coordenadas.
                    e.x -= n * punto.getX();
                    e.y -= n * punto.getY();
                }
                else if(guardadas.count(nombre) != 0){
                    // Si tenemos 2A y la otra ecuación tiene A, la restamos dos veces.
                    Ecuacion& otra = guardadas.at(nombre);
                    double veces = n / otra.coef.at(nombre);

                    for(auto [id, numero] : otra.coef)
                        e.coef[id] -= veces * numero;

                    e.x -= veces * otra.x;
                    e.y -= veces * otra.y;
                }
                else{
                    // Es la primera vez que necesitamos quitar este nombre.
                    // Guardamos la ecuación para cuando vuelva a aparecer.
                    guardadas[nombre] = e;
                    break;
                }

                e.coef.erase(nombre);
                nombre = e.siguiente(objetivo);
            }

            // Si solo queda n veces el objetivo, dividimos entre n.
            if(nombre.empty() && e.coef[objetivo] != 0){
                double n = e.coef[objetivo];
                resultado = Cordenadas(objetivo, e.x / n, e.y / n);
                return true;
            }
        }
    }

    return false;
}


// Calcula coordenadas utilizando las instrucciones en ambos sentidos
bool calcular_bidireccional(string objetivo, vector<ListLinked<Cordenadas>*>& listas, Cordenadas& resultado){

    // ABB que almacena las coordenadas que hemos conseguido calcular
    BSTreeDict<Cordenadas> conocidas;

    bool cambio = true;

    // Mientras sigamos descubriendo nuevas coordenadas
    while(cambio){

        cambio = false;

        // Recorremos todas las listas del diccionario
        for(size_t i = 0; i < listas.size(); i++){

            // Recorremos todas las instrucciones de cada lista
            for(int j = 0; j < listas[i]->size(); j++){

                Cordenadas nodo = listas[i]->get(j);

                string id = nodo.getId();

                // Coordenadas proporcionadas directamente
                if(nodo.esConocido()){

                    if(guardar(id, nodo.getX(), nodo.getY(), conocidas))
                        cambio = true;

                    continue;
                }

                Cordenadas A, B, C;

                // Comprobamos qué coordenadas conocemos
                bool conocidoA = obtener(id, conocidas, A);
                bool conocidoB = obtener(nodo.getRef1(), conocidas, B);

                if(nodo.getTipo() == "from"){

                    // Caso 1: conocemos B y buscamos A
                    // A = B + desplazamiento
                    if(!conocidoA && conocidoB){

                        guardar(id,
                                B.getX() + nodo.getDX(),
                                B.getY() + nodo.getDY(),
                                conocidas);

                        cambio = true;
                    }

                    // Caso 2: conocemos A y buscamos B
                    // B = A - desplazamiento
                    else if(conocidoA && !conocidoB){

                        guardar(nodo.getRef1(),
                                A.getX() - nodo.getDX(),
                                A.getY() - nodo.getDY(),
                                conocidas);

                        cambio = true;
                    }
                }

                else if(nodo.getTipo() == "between"){

                    bool conocidoC = obtener(nodo.getRef2(), conocidas, C);

                    // Caso 1: conocemos B y C, buscamos A
                    // A = (B + C) / 2
                    if(!conocidoA && conocidoB && conocidoC){

                        guardar(id,
                                (B.getX() + C.getX()) / 2,
                                (B.getY() + C.getY()) / 2,
                                conocidas);

                        cambio = true;
                    }

                    // Caso 2: conocemos A y C, buscamos B
                    // B = 2*A - C
                    else if(conocidoA && !conocidoB && conocidoC){

                        guardar(nodo.getRef1(),
                                2*A.getX() - C.getX(),
                                2*A.getY() - C.getY(),
                                conocidas);

                        cambio = true;
                    }

                    // Caso 3: conocemos A y B, buscamos C
                    // C = 2*A - B
                    else if(conocidoA && conocidoB && !conocidoC){

                        guardar(nodo.getRef2(),
                                2*A.getX() - B.getX(),
                                2*A.getY() - B.getY(),
                                conocidas);

                        cambio = true;
                    }
                }
            }
        }

        // Comprobamos si ya hemos encontrado el objetivo
        if(obtener(objetivo, conocidas, resultado))
            return true;
    }

    // Si nos hemos quedado sin puntos nuevos, combinamos las instrucciones pendientes.
    return combinar_instrucciones(objetivo, listas, conocidas, resultado);
}


int main(){

    BSTreeDict<ListLinked<Cordenadas>*> diccionario;

    // Guardamos los punteros para liberar la memoria al final
    vector<ListLinked<Cordenadas>*> listas;

    // Guarda los nodos que estamos calculando actualmente
    set<string> visitando;

    ifstream fichero("input.txt");
    string linea;

    if(!fichero.is_open()){
        cout << "No se pudo abrir el fichero" << endl;
        return 1;
    }

    while(getline(fichero, linea)){
        if(!linea.empty()){
            leer_linea(linea, diccionario, listas);
        }
    }

    fichero.close();

    cout << "Claves almacenadas: " << diccionario.entries() << endl;

    Cordenadas resultado;

    // PARTE 1: SHOVEL

    if(calcular("SHOVEL", diccionario, visitando, resultado)){

        cout << "SHOVEL: "
             << setprecision(15)
             << resultado.getX() << ","
             << resultado.getY() << endl;
    }
    else{
        cout << "No se pudieron calcular las coordenadas de SHOVEL" << endl;
    }

    // PARTE 2: X

    if(calcular_bidireccional("X", listas, resultado)){

        cout << "X: "
             << setprecision(15)
             << resultado.getX() << ","
             << resultado.getY() << endl;
    }
    else{
        cout << "No se pudieron calcular las coordenadas" << endl;
    }

    // Liberamos la memoria dinamica de todas las listas
    for(size_t i = 0; i < listas.size(); i++){
        delete listas[i];
    }

    return 0;
}
