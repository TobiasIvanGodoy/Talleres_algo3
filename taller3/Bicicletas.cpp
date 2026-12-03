#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int consultas;
    cin >> consultas;

    int i = 0;

    vector<tuple<vector<int>, vector<tuple<int,int,int>>, vector<int>>> datos;

    while (i < consultas) {
        int n, m;
        cin >> n >> m;

        vector<int> vertices(n);
        iota(vertices.begin(), vertices.end(), 0);

        vector<tuple<int,int,int>> aristas;

        int j = 0;
        while (j < m) {
            int u, v, peso;
            cin >> u >> v >> peso;

            auto arista = make_tuple(u-1, v-1, peso);
            aristas.push_back(arista);

            j += 1;
        }

        vector<int> lentitud(n);
        for (int j = 0; j < n; j++) {
            cin >> lentitud[j];
        }

        datos.push_back(make_tuple(vertices, aristas, lentitud));
        i += 1;
    }

    auto juan_y_las_bicis = [](vector<int> V, vector<tuple<int,int,int>> E, vector<int> l) {
        vector<vector<long long>> estados;
        vector<vector<pair<int,int>>> vecindarios;

        int i = 0;
        int n = V.size();
        int d = *max_element(l.begin(), l.end());

        while (i < n) {
            vector<long long> estado(d, LLONG_MAX);
            estados.push_back(estado);
            vecindarios.push_back({});
            i += 1;
        }

        estados[0][l[0]-1] = 0;

        for (auto [v, w, peso] : E) {
            vecindarios[v].push_back({w, peso});
            vecindarios[w].push_back({v, peso});
        }

        priority_queue<
            tuple<long long,int,int>,
            vector<tuple<long long,int,int>>,
            greater<tuple<long long,int,int>>
        > heap;

        heap.push({0, 0, l[0]});

        while (!heap.empty()) {
            auto [distancia, u, velocidad] = heap.top();
            heap.pop();

            if (distancia == estados[u][velocidad-1]) {

                for (auto [v, peso] : vecindarios[u]) {
                    int nueva_velocidad = min(velocidad, l[v]);
                    long long nueva_distancia = distancia + peso * velocidad;

                    if (nueva_distancia < estados[v][nueva_velocidad-1]) {
                        estados[v][nueva_velocidad-1] = nueva_distancia;
                        heap.push({nueva_distancia, v, nueva_velocidad});
                    }
                }
            }
        }

        return *min_element(estados[n-1].begin(), estados[n-1].end());
    };

    for (auto [vertices, aristsa, lentitud] : datos) {
        cout << juan_y_las_bicis(vertices, aristsa, lentitud) << '\n';
    }

    return 0;
}