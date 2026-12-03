#include <iostream>
#include <vector>

using namespace std;

int piramidal(vector<int> lista) {
    int caminoMax = 0;

    for (int i = 0; i < lista.size(); i++) {
        int caminoActual = 0;
        int u = lista[i];

        while (u != -2) {
            u = lista[u];
            caminoActual += 1;
        }

        caminoActual += 1;

        if (caminoActual >= caminoMax) {
            caminoMax = caminoActual;
        }
    }

    return caminoMax;
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;

    vector<int> datos;

    int i = 0;
    while (i < n) {
        int entrada;
        cin >> entrada;
        datos.push_back(entrada - 1);
        i += 1;
    }

    cout << piramidal(datos) << endl;

    return 0;
}

