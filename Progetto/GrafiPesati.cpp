#include <sstream>
#include <fstream>   // ifstream, lettura da file
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <utility>

using namespace std;

using GrafoPesato = std::vector<std::vector<std::pair<int, double>>>;
// quindi il grafo per adesso è un vector di vector
GrafoPesato G;

vector<string> nome; // identidicatore -> stringa nodo
unordered_map<string, int> id;// stringa nodo -> identificatore
int N;  // numero nodi
int M; // numero archi

// LETTURA FILE

bool leggiGrafoPesato(const char* nomeFile, bool orientato = false) { //char* è una stringa interpretata come array di caratteri
    ifstream inputcsv(nomeFile); // ho associato la variabile inputcsv al file 
    N = M = 0;
    string linea;
    getline(inputcsv, linea); // così saltiamo l'header, ossia la prima linea, che ci so scritti i nomi

    while(getline(inputcsv, linea)){ // leggo una riga alla volta da nomefile
        M++;
        //cout << linea << endl; 
        // spezza la linea dove "," è il separatore
        stringstream lineacsv(linea);
        string campo;
        int u,v ; 
        // facciamo ora getline 3 volte e non usando un while perché i nodi andranno letti in un modo, mentre il peso in un altro
        // NODO 1
        getline(lineacsv ,campo , ',');
        if (id.count(campo) == 0){
            id[campo] = N++;
            nome.push_back(campo);
            G.emplace_back();
        }
        
        u = id[campo];

        //cout << campo <<  " " << id[campo] << " " << nome[id[campo]];

        // NODO 2
        getline(lineacsv ,campo , ',');
        if (id.count(campo) == 0){
            id[campo] = N++;
            nome.push_back(campo);
            G.emplace_back();
        }

        v = id[campo];

        //cout << campo <<  " " << id[campo] << " " << nome[id[campo]];

        // PESO
        getline(lineacsv ,campo , ',');
        double peso = stod(campo);
        cout << u << " " << v << " " << peso << endl << endl; // ce ne metto due così lascia uno spazio (output più ordinato)
        
        G[u].push_back(make_pair(v,peso));
        if(!orientato)
            G[v].push_back(make_pair(u,peso));
    } // ora lineasv viene trattata come un flusso dove il separatore è una virgola
    cout << endl; // per creare una linea di separazione tra un print e l'altro
    
    return true;

}

// le robe sulle componenti connesse sono prese da 12 grafi
vector <int> componente;
void assegnaComponente(int u, int idc) {
    componente[u] = idc;
    for (auto [v, peso] : G[u])
        if (componente[v] == -1) // v non è ancora visitato 
            assegnaComponente(v, idc);
}

int componentiConnesse() {
    componente.resize(N);
    for (auto u = 0; u < N; ++u)
        componente[u] = -1;
    int numero = 0;
    for (auto u = 0; u < N; ++u)
        if (componente[u] == -1) {
            assegnaComponente(u, numero);
            ++numero;
        }
    return numero;
}

// MAIN 

int main(int argc, char **argv){
    if (argc != 2) {
        cout << "uso: " << argv[0] << " <file_csv_nodo1_nodo2_pesofloat>"<< endl;
        return 1;
    }

    leggiGrafoPesato(argv[1]);

    cout << "numero nodi : " << N << " numero archi : " << M << endl;
    cout << "numero di componenti connesse : " << componentiConnesse() << endl;    
    return 0;
}