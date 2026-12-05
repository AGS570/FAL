// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

void procesar_solucion(int valor,int&min){
    if(min == -1 || valor < min){
        min = valor;
    }
}

bool es_valida(vector<int> &compra, int sup){
    return compra[sup] <= 3;
}

bool es_solucion( int k, int prod, int sups){
    return k == prod-1 || k == 3*sups-1;
}
// función que resuelve el problema
void resolver(vector<vector<int>> &precios,vector<bool> &carro, vector<int>&compra, int valor, int &min, int product, int sups,int k) {

    for(int j = 0; j < sups; j++){
        if(!carro[k]){
            carro[k] = true;
            valor += precios[j][k];
            compra[j]++;

            if(es_valida(compra,j)){
                if(es_solucion(k,product,sups)){
                    procesar_solucion(valor,min);
                }else{
                    resolver(precios,carro,compra,valor,min,product,sups,k+1);
                }
            }
            carro[k] = false;
            valor -= precios[j][k];
            compra[j]--;
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    vector<vector<int>> precios;
    int productos,supers,in;
    cin >> supers >> productos;

    vector<bool> carro(productos,false);
    vector<int> compra(supers,0);

    for(int i =0; i < supers; i++){
        vector<int> p;
        for(int j =0;j < productos;j++){

            cin >> in;
            p.push_back(in);
        }
        precios.push_back(p);
        
    }

    int min = -1;
    resolver(precios,carro,compra,0,min,productos,supers,0);
    // escribir sol
    cout << min << endl;
    
    
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
    #ifndef DOMJUDGE
     std::ifstream in("datos.txt");
     auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
     #endif 
    
    
    int numCasos;
    std::cin >> numCasos;
    for (int i = 0; i < numCasos; ++i)
        resuelveCaso();

    
    // Para restablecer entrada. Comentar para acepta el reto
     #ifndef DOMJUDGE // para dejar todo como estaba al principio
     std::cin.rdbuf(cinbuf);
     system("PAUSE");
     #endif
    
    return 0;
}