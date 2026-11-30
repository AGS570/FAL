// Nombre del alumno ..... Alberto
// Usuario del Juez ...... FAL-E32


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

// función que resuelve el problema
void mostrar_datos(vector<int>& datos){
    for(int i =0; i < datos.size();i++){
        switch(datos[i]){
            case 0:
            cout << "azul ";
            break;
            case 1:
            cout << "rojo ";
            break;
            case 2:
            cout << "verde ";
            break;
            default:
            cout << "x ";
            break;
        }
    }
    cout <<endl;
}

void es_valida(vector<int>& datos){

}
bool es_solucion(vector<int>& datos, int n){
    return(datos.size() >= n);
}

void resolver(vector<int>& datos, int k, int n) {
    int cont =0;
    while(cont < 3){
        datos.push_back(cont);
        if(es_solucion(datos,n)){
            mostrar_datos(datos);
        }else{
            resolver(datos,k+1,n);
        }
        cont ++;
        datos.pop_back();
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n;
    cin >> n;
    if (n==0)
        return false;
    
    vector<int> sol;
    resolver(sol,0,n);
    cout <<endl;
     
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
