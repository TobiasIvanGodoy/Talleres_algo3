#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int n;
int i = 0;

vector<pair<int, int>> aristas;
vector<int> orden;

bool buscar(vector<int>& lista, int x) {

    int izquierda = 0;
    int derecha = lista.size() - 1;

    while (izquierda <= derecha) {

        int medio = (izquierda + derecha) / 2;

        if (lista[medio] == x) {
            return true;
        }
        else if (lista[medio] < x) {
            izquierda = medio + 1;
        }
        else {
            derecha = medio - 1;
        }
    }

    return false;
}

string BFS7(int n, vector<pair<int, int>> E) {

    if (orden[0] != 0) {
        return "no";
    }

    vector<int> estados;
    vector<vector<int>> vecindarios;
    vector<int> grados;

    int i = 0;
    while (i < n) {
        vecindarios.push_back(vector<int>());
        grados.push_back(0);

        if (i == 0) {
            estados.push_back(1);
        }
        else {
            estados.push_back(0);
        }

        i += 1;
    }

    for (auto [v, w] : E) {
        vecindarios[v].push_back(w);
        grados[v] += 1;

        vecindarios[w].push_back(v);
        grados[w] += 1;
    }

    for (vector<int>& vecindario : vecindarios) {
        sort(vecindario.begin(), vecindario.end());
    }

    queue<int> q;
    q.push(0);
    estados[0] = 1;

    i = 1;

    while (!q.empty()) {

        int u = q.front();
        q.pop();

        int j = i;

        while (grados[u] > 0) {

            int w = orden[j];

            if (estados[w] == 0) {

                if (buscar(vecindarios[u], w)) {
                    estados[w] = 1;
                    q.push(w);
                    grados[w] -= 1;
                    grados[u] -= 1;
                }
                else {
                    return "no";
                }
            }

            j += 1;
        }

        i = j;

        estados[u] = 2;
    }

    return "yes";
}

int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    i = 0;

    while (i < n - 1) {

        int salida, llegada;
        cin >> salida >> llegada;

        salida -= 1;
        llegada -= 1;

        aristas.push_back({salida, llegada});

        i += 1;
    }

    for (i = 0; i < n; i++) {
        int x;
        cin >> x;
        orden.push_back(x - 1);
    }

    cout << BFS7(n, aristas) << '\n';

    return 0;
}