// Nombre del alumno ..... Alberto
// Usuario del Juez ...... FAL-E32


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>

using namespace std;

// función que resuelve el problema
int resolver(vector<bool>& datos,int k, int ini, int fin, int cont, int minCont) {
    int size = datos.size()-1;

    if(ini < 0 || ini > size || fin < ini || fin > size) return minCont;
    
    if(!datos[ini]) {
        cont = 0;
        return resolver(datos,k,ini+1,ini+1,0,minCont) ;
    } 

    if(datos[fin]){
        cont ++;
        if(cont >= k){
           
            minCont = min(fin-ini+1,resolver(datos,k,ini+1,fin,0, minCont));
            return  minCont;
        } 
    }
    return resolver(datos,k,ini,fin+1,cont, minCont);
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, in,k;
    vector<bool> v;
    cin >> n;
    if (n == -1)
        return false;
    

    for(int i =0; i < n && i < 100; i++){
        cin >> in;
        if(in == 1){
            v.push_back(true);
        }else{
            v.push_back(false);
        }
    }
    cin >> k;
    int sol = resolver(v,k,0,0,0,v.size()+1);
    
    // escribir sol
    cout << sol <<endl;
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
