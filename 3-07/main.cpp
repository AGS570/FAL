// Nombre del alumno ..... Alberto
// Usuario del Juez ...... FAL-E32


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;


// función que resuelve el problema

bool es_solucion(int fila, int col, int dim){
    return fila == dim -1 && col == dim-1;
}

bool es_valida(int fila, int col, int dim){
    if(fila < 0 || col < 0 || fila >= dim || col >= dim) return false;
    return true;
}

void procesar_solucion(int &res){
    res++;
}
void resolver(int fila, int col,int dim, int&res,vector<vector<bool>> &visit, vector<pair<int,int>> &dirs) {
    if(dim < 3){return ;}
    
    if(es_solucion(fila,col,dim)){
        procesar_solucion(res);
        return;}
    
    int x,y;
    //revisamos las 8 posibles formas de moverse;
    for(int i =0; i  < 8; i++){
        x = fila + dirs[i].first;
        y = col + dirs[i].second;
        if(es_valida(x,y,dim)){
            if(!visit[x][y]){
                visit[x][y] = true;
                if(es_solucion(x,y,dim)){
                    procesar_solucion(res);
                }else{
                    resolver(x,y,dim,res,visit,dirs);
                }
                visit[x][y] = false;
            }
        }
    }
    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int dim, x,y;
    cin >> dim >> x >> y;
    if (dim ==0)
        return false;
    
    vector<pair<int,int>> dirs = {
    {-1, 2}, {1, 2},
    {2, 1}, {-2, 1},
    {-2, -1}, {-1, -2},
    {2, -1}, {1, -2}
};
    
    vector<vector<bool>> visit(dim,vector<bool>(dim,false));
    int res =0;
    visit[x][y]= true;

    resolver(x,y,dim,res, visit,dirs);
    
    cout << res <<endl;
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
