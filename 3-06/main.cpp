// Nombre del alumno .....
// Usuario del Juez ......


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

// función que resuelve el problema
struct tMarcaje{bool oc; char p;};
struct tpieza{char tipo; int col;};

void procesar_solucion(int &res){
    res++;
}

int diag_asc(int f, int c){
    return f+c;
}

int diag_desc(int f, int c, int tam){
    return c-f+tam-1;
}

bool es_valida(vector<tpieza> &tab,int fila, int col, vector<bool> &cols,vector<bool> &d_asc,vector<bool> &d_desc, int tam){
    return cols[col] == false &&
                d_asc[diag_asc(fila,col)] == false &&
                d_desc[diag_desc(fila,col,tam)] == false;
}

bool es_rota(int fila, int col, vector<vector<bool>>&rotas){
    return rotas[fila][col];
}

bool es_solucion( int torres, int reinas){
    return torres ==0 && reinas == 0;
}

void resolver(vector<tpieza> &tab, int torres, int reinas, vector<bool> &cols,vector<bool> &d_asc,vector<bool> &d_desc,vector<vector<bool>> &rotas, int k, int tam, int &res) {
    
    for(int i =0; i < tam; i++){
        if(!es_rota(k,i,rotas)){
            if(reinas > 0){
                tab.push_back({'r',i});

                
                if(es_valida(tab,k,i,cols,d_asc,d_desc, tam)){
                    if(es_solucion(torres,reinas-1)){
                        procesar_solucion(res);
                    }else{
                        cols[i] = true;
                        d_asc[diag_asc(k,i)] = true;
                        d_desc[diag_desc(k,i,tam)] = true;
                        resolver(tab,torres,reinas-1, cols,d_asc,d_desc,rotas,k+1,tam,res);
                        cols[i] = false;
                        d_asc[diag_asc(k,i)] = false;
                        d_desc[diag_desc(k,i,tam)] = false;
                    }
                }

                tab.pop_back();

            }

            if(torres > 0){
                tab.push_back({'t',i});
                
                
                if(es_valida(tab,k,i,cols,d_asc,d_desc, tam)){
                    cols[i] = true;
                    if(es_solucion(torres-1,reinas)){
                        procesar_solucion(res);
                    }else{
                        resolver(tab,torres-1,reinas, cols,d_asc,d_desc,rotas,k+1,tam,res);
                    }
                    cols[i] = false;
                }
                tab.pop_back();

            }
        }
    }
}

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    // leer los datos de la entrada
    int torres, reinas,casillas,f,c;
    cin >> torres >> reinas >> casillas;
    if (! std::cin)
        return false;
    
    int tam = torres + reinas;
    vector<bool> cols(tam,false),d_asc(tam*2-1,false),d_desc(tam*2-1,false);
    vector<tpieza> tablero;
    vector<vector<bool>> rotas(tam,vector<bool>(tam,false));

    if(casillas != 0){
        for(int i =0; i < casillas; i++){
            cin >> f >> c;
            rotas[f-1][c-1] = true;
        }
    }
    int res =0;
    resolver(tablero, torres,reinas, cols,d_asc,d_desc,rotas,0,tam,res);
    cout << res << endl;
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