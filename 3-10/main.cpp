// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;


// función que resuelve el problema

bool es_valida(int primer, int sec){
    return primer < sec && primer != sec;
}
bool es_solucion(int k, int ninos,int num, int juguetes){
    return k == ninos-1  ;
}


void resolver(vector<vector<int>> &prefs, vector<bool> &marca, int valor,int &mayor, int juguetes, int ninos, int k, int num) {
    
    

    for(int i =0; i < juguetes; i++){
        if(marca[i] == false){
            valor+= prefs[k][i];
            marca[i] = true;
            num++;
            
            if(es_solucion(k,ninos,num,juguetes)){
                if(valor > mayor) mayor = valor;
            }else{
                resolver(prefs,marca,valor,mayor,juguetes,ninos,k+1,num);
            }


            valor-= prefs[k][i];
            marca[i] = false;
            num--;
        } 
    }
    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    vector<vector<int>> prefs;
    
    int juguetes,ninos;
    cin >> juguetes >> ninos;
    if (! std::cin)
    return false;
    
    vector<bool> marca(juguetes,false);
   int pin;
    for(int i =0; i < ninos;i++){
        vector<int> p;
        for(int j =0; j < juguetes;j++){
            cin >> pin;
            p.push_back(pin);
        }
        prefs.push_back(p);
    }
    int mayor =0;
    resolver(prefs,marca,0,mayor,juguetes,ninos,0,0);
    
    // escribir sol
    cout << mayor << endl;
    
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