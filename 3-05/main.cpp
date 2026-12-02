// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

// función que resuelve el problema
void mostrar_solucion(vector<char>&datos){
    for(int i =0; i < datos.size();i++){
        cout << datos[i];
    }
    cout <<endl;
}

bool es_valida(vector<char>&datos,char nuevo){
    bool res = true, found = false;
    int i =0;
    while(!found && i < datos.size()-1){
        if(nuevo == datos[i]){
            res = false;
            found = true;
        }
        i++;
    }
    return res;
}

bool es_solucion(vector<char>&datos , int n){
    return datos.size() >= n;
}

void resolver(vector<char>&datos , int ini, int k, int n, int numLetras) {
    char letra = ini;

    while((letra-ini+1) <= numLetras){
        datos.push_back(letra);

        if(es_valida(datos,letra)){
            if(es_solucion(datos,n)){
                mostrar_solucion(datos);
            }else{
                resolver(datos, ini,k+1,n,numLetras);
            }
        }

        letra++;
        datos.pop_back();
    }
    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
     int n , m;
    cin >> m >> n;
    if (! std::cin)
        return false;
    
    vector<char> datos;
    resolver(datos, 'a' , 0,n,m);
    cout << endl;
    // escribir sol
    
    
    return true;
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
    #ifndef DOMJUDGE
     std::ifstream in("datos.txt");
     auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
     #endif 
    
    
    while (resuelveCaso())
        ;

    
    // Para restablecer entrada. Comentar para acepta el reto
     #ifndef DOMJUDGE // para dejar todo como estaba al principio
     std::cin.rdbuf(cinbuf);
     system("PAUSE");
     #endif
    
    return 0;
}