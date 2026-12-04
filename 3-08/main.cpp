// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

bool es_valida(int primer, int sec, string s1, string s2){
    return primer < sec && s1 != s2;
}

bool es_solucion(int nin, vector<pair<int,string>>&res){
    return res.size() == nin*2;
}

void procesar_solucion( vector<pair<int,string>>&res, bool &valid){
    for(int i =0; i < res.size();i++){
        cout << res[i].first << " ";
    }
    cout << endl;
    valid = true;
}
// función que resuelve el problema
void resolver(int jug,int nin, int num, vector<pair<int,string>>&res,vector<string> &tipos, bool &valid) { 

    if (num == nin * 2) {
    procesar_solucion(res,valid);
    }

    for(int i=0; i < jug; i++){
        if(num % 2 == 0){

            res.push_back({i,tipos[i]});
            resolver(jug,nin,num+1,res,tipos,valid);
        }else{
            res.push_back({i,tipos[i]});
            if(es_valida(res[num-1].first,res[num].first,res[num-1].second,res[num].second)){
                if(es_solucion(nin,res)){
                    procesar_solucion(res,valid);
                }else{
                    resolver(jug,nin,num+1,res,tipos,valid);
                }
            }
        }
        res.pop_back();

    }

    
    
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    
    vector<string> tipos;
    int juguetes, ninos;
    cin >> juguetes >> ninos;
    if (! std::cin)
    return false;
    string t;
    for(int i =0; i <  juguetes;i++){
        cin >> t;
        tipos.push_back(t);
    }
    
    vector<pair<int,string>> res;
    bool valid = false;
    resolver(juguetes,ninos,0,res,tipos,valid);
    
    if(!valid) cout << "SIN SOLUCION" << endl;
    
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