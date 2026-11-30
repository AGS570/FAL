// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <cmath>

using namespace std;

int invertir(int datos,int res){

    if(datos == 0) return res;

    return invertir(datos/10,res *10 + (datos%10));
}
// función que resuelve el problema
pair<int,int> resolver(int datos) {
    int n = datos/10;
    int mod = datos%10;
    
    if(n == 0){
        return {mod,mod};
    }

    pair<int,int> res = resolver(n);

    if (mod >= res.second ){

        return  {res.first*10 + mod, mod};
    }else{return res;}

    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
void resuelveCaso() {
    // leer los datos de la entrada
    
    int datos;
    cin >> datos;
    
    pair<int,int> sol = resolver(datos);
    // escribir sol
    cout << sol.first << endl;
    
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