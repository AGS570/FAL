// Nombre del alumno ..... Alberto
// Usuario del Juez ...... FAL-E32


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

// función que resuelve el problema
void mostrar_solucion(vector<int>& datos){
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

bool es_valida(vector<int>& datos, int k){
    if(k>0 && datos[k] == 2 && datos[k-1] == 2){
        return false;
    }
    return true;
}

bool es_solucion(vector<int>& datos, int n){
    return datos.size() >= n;
}

void resolver(vector<int>& datos, int k, int n) {

    if(es_solucion(datos,n)){
        mostrar_solucion(datos);
        return;
    }

    int cont = 0;
    while(cont < 3){
        datos.push_back(cont);
        if(es_valida(datos,k)){

            if(es_solucion(datos,n)){
                mostrar_solucion(datos);
            }else{
                resolver(datos,k+1,n);
            }
        }
        datos.pop_back();
        cont ++;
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
    sol.push_back(1);
    resolver(sol,1,n);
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
