

    // Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

bool es_valida(int prim, int sec, string s1, string s2, int minSat, int sat){
    return prim < sec && s1 != s2 && minSat <= sat;
}

bool es_solucion(int k, int ninos){
    return k+1 == ninos*2;
}

void procesar_solucion(vector<pair<int,string>> &res, bool &valid){
    for(int i=0; i < res.size();i++){
        cout << res[i].first << " ";
    }
    cout << endl;
    valid = true;
}
// función que resuelve el problema
void resolver(vector<string> &tipos, int juguetes, int ninos, int k, vector<pair<int,string>> &res, vector<int>&units,vector<vector<int>> &prefs, bool &valid ,int minSat, int sat, int nin) {
    
    for(int i=0; i <tipos.size();i++){
        if(units[i] >0){
            res.push_back({i,tipos[i]});
            sat += prefs[nin][i];
            units[i]--;
            if(k %2 == 0){
                resolver(tipos,juguetes,ninos,k+1,res,units,prefs,valid,minSat, sat,nin);
            }else{
    
                if(es_valida(res[k-1].first,res[k].first,res[k-1].second,res[k].second, minSat,sat)){
                    if(es_solucion(k,ninos)){
                        procesar_solucion(res,valid);
                    }else{
                         resolver(tipos,juguetes,ninos,k+1,res,units,prefs,valid,minSat, 0,nin+1);
                    }
                }
            }
            units[i]++;
            res.pop_back();
             sat -= prefs[nin][i];
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
   vector<string> tipos;
    vector<int> units;
    int juguetes, ninos, sat;
    cin >> juguetes >> ninos >> sat;
    if (! std::cin)
    return false;
    string t;
    int in;

    for( int i =0; i < juguetes; i++){
        cin >> in;
        units.push_back(in);
    }
    for(int i =0; i <  juguetes;i++){
        cin >> t;
        tipos.push_back(t);
    }


    vector<vector<int>> prefs;
    for(int i = 0; i < ninos; i++){
    vector<int> p;

    for(int j = 0; j < juguetes; j++){
        cin >> in;
        p.push_back(in);
    }

    prefs.push_back(p);
}
    
    vector<pair<int,string>> res;
    bool valid = false;
    resolver(tipos,juguetes,ninos,0,res,units,prefs,valid,sat, 0,0);
    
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