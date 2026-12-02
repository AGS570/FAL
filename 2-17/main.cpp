// Nombre del alumno ..... Alberto
// Usuario del Juez ...... FAL-E32


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

// función que resuelve el problema
pair<bool,vector<int>> resolver(vector<int> &v, int ini, int fin) {
    if(ini == fin ) return{true,{v[ini],v[ini]}};

    int m = (fin + ini)/2;

    pair<bool,vector<int>> iz, der;

    iz = resolver(v, ini,m);
    der = resolver(v,m+1, fin);

    int minTotal = min(iz.second[0], der.second[0]);
    int maxTotal = max(iz.second[1], der.second[1]);

    if(iz.first == true && der.first == true){
        if(iz.second[0] < der.second[0] && iz.second[1] <= der.second[1]){
            return {true, {minTotal, maxTotal}};
        }else{
            return  {false, {minTotal, maxTotal}};
        }
    }else{
        return  {false, {minTotal, maxTotal}};
    }
    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n = -1;
    vector<int> v;

    while(n != 0){
        cin >>n;
        if(n != 0){
            v.push_back(n);
        }
    }
    if (v.empty())
        return false;
    
    pair<bool,vector<int>> sol = resolver(v,0,v.size()-1);
    
    // escribir sol
    if(sol.first) cout << "SI";
    else{cout << "NO";}
    cout << endl;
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
