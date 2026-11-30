// Nombre del alumno ..... Alberto
// Usuario del Juez ...... FAL-E32


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

// función que resuelve el problema


bool es_valida(vector<int> &datos,int &rojas, int &azules, int &verdes,int maxRojas, int maxAzules, int maxVerdes,int k){
    if(k > 0 && datos[k] == 2 && datos[k-1] == 2){
        return false;
    }else if(verdes > azules){
        return false;
    }else if(rojas > maxRojas || verdes > maxVerdes || azules > maxAzules){
        return false;
    }else{
        return true;
    }
}

bool es_final(vector<int> &datos, int n){
    return datos.size() >= n;
}

bool es_solucion(int rojas, int azules, int verdes){
    return(rojas > (azules + verdes));
}
void mostrar_solucion(vector<int>&datos){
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

void insertar_color(vector<int> &datos, int color, int &rojas, int &azules, int &verdes){
    switch(color){
        case 0:
        azules++;
        break;
        case 1:
        rojas++;
        break;
        case 2:
        verdes++;
        break;
    }
    datos.push_back(color);
}

void eliminar_color(vector<int> &datos, int color, int &rojas, int &azules, int &verdes){
    switch(color){
        case 0:
        azules--;
        break;
        case 1:
        rojas--;
        break;
        case 2:
        verdes--;
        break;
    }
    datos.pop_back();
}

void resolver(vector<int>& datos, int k, int n ,int &rojas,int &azules,int &verdes, int maxRojas, int maxAzules, int maxVerdes, bool &found ) {
    int color =0;
    while(color < 3){
        insertar_color(datos,color,rojas,azules,verdes);

        if(es_valida(datos,rojas,azules,verdes,maxRojas,maxAzules,maxVerdes,k)){
            if(es_final(datos,n)){
                if(es_solucion(rojas,azules,verdes)){
                    mostrar_solucion(datos);
                    found = true;
                }
            }else{
                resolver(datos, k+1,n, rojas,azules,verdes,maxRojas,maxAzules,maxVerdes,found);
            }
        }
        eliminar_color(datos,color,rojas,azules,verdes);
        color++;
    }
    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int n, rojas =1 ,azules = 0 ,verdes = 0,maxRojas ,maxAzules,maxVerdes ;
    cin >> n >> maxAzules >>  maxRojas >> maxVerdes;
    if (n == 0)
        return false;
    
    bool found = false;;
    vector<int> sol ;
    sol.push_back(1);
    resolver(sol,1,n, rojas,azules,verdes,maxRojas,maxAzules,maxVerdes, found);
    
    if(!found) cout << "SIN SOLUCION" << endl;
    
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
