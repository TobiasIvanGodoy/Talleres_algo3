#include <bits/stdc++.h>
using namespace std;

vector<long long> datos;
vector<vector<pair<int, long long>>> vecindarios;

const long long INF = LLONG_MAX / 4;

vector<int> viajeTD(int inicio, int destino, long long tiempo) {
    vector<long long> anterior(datos[0], INF);

    anterior[inicio] = 0;

    vector<vector<int>> antecesor;
    int i = 0;

    while (i <= datos[0]) {
        vector<int> fila(datos[0], -1);
        antecesor.push_back(fila);
        i += 1;
    }

    int mejor = 0;

    for (int i = 2; i < datos[0] + 1; i++) {
        vector<long long> actual(datos[0], INF);

        for (int v = 0; v < datos[0]; v++) {
            for (const auto& arista : vecindarios[v]) {
                int w = arista.first;
                long long costo = arista.second;

                long long t = anterior[w] + costo;

                if (anterior[w] != INF && t <= tiempo) {
                    if (t < actual[v]) {
                        actual[v] = t;
                        antecesor[i][v] = w;
                    }
                }
            }
        }

        if (actual[destino] <= tiempo) {
            mejor = i;
        }

        anterior = actual;
    }

    vector<int> camino = {destino + 1};
    int v = destino;

    for (int i = mejor; i > 1; i--) {
        v = antecesor[i][v];
        camino.push_back(v + 1);
    }

    reverse(camino.begin(), camino.end());

    return camino;
}

void configurar() {
    int destino = datos[0] - 1;
    long long tiempo = datos[2];

    vector<int> camino = viajeTD(0, destino, tiempo);

    int res1 = camino.size();

    string res2;

    for (int i = 0; i < camino.size(); i++) {
        if (i > 0) {
            res2 += " ";
        }

        res2 += to_string(camino[i]);
    }

    cout << res1 << '\n';
    cout << res2 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    datos.resize(3);
    cin >> datos[0] >> datos[1] >> datos[2];

    int i = 0;

    while (i < datos[0]) {
        vecindarios.push_back({});
        i += 1;
    }

    i = 0;

    while (i < datos[1]) {
        vector<long long> entrada(3);

        cin >> entrada[0] >> entrada[1] >> entrada[2];

        int salida = entrada[0] - 1;
        int llegada = entrada[1] - 1;
        long long peso = entrada[2];

        vecindarios[llegada].push_back({salida, peso});

        i += 1;
    }

    configurar();

    return 0;
}