#include <bits/stdc++.h>
using namespace std;

class UnionFind {
public:
    vector<int> parent;
    vector<int> rank;

    UnionFind(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank.assign(n, 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void union_sets(int x, int y) {
        int root_x = find(x);
        int root_y = find(y);

        if (root_x != root_y) {
            if (rank[root_x] > rank[root_y]) {
                parent[root_y] = root_x;
            }
            else if (rank[root_x] < rank[root_y]) {
                parent[root_x] = root_y;
            }
            else {
                parent[root_y] = root_x;
                rank[root_x]++;
            }
        }
    }
};

int n;

vector<pair<int,int>> V;
vector<long long> r, k;

long long calcular_arista(pair<int,int> u, pair<int,int> v, long long ku, long long kv) {
    long long metros = abs(u.first - v.first) + abs(u.second - v.second);
    long long factor = ku + kv;
    long long factorizado = metros * factor;
    return factorizado;
}

struct Arista {
    int u, v;
    long long peso;
};

vector<Arista> E;

bool obtener_peso(const Arista& a, const Arista& b) {
    return a.peso < b.peso;
}

long long presupuesto = 0;
vector<int> ruouters;

vector<pair<int,int>> kruskal(vector<Arista>& E) {
    vector<pair<int,int>> T;
    UnionFind uf(n+1);

    for (auto [u, v, peso] : E) {
        if (uf.find(u) != uf.find(v)) {
            if (v != n) {
                T.push_back({u+1, v+1});
            }
            else {
                ruouters.push_back(u+1);
            }

            uf.union_sets(u, v);
            presupuesto += peso;
        }
    }

    return T;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    V.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> V[i].first >> V[i].second;
    }

    r.resize(n);
    k.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> r[i];
    }

    for (int i = 0; i < n; i++) {
        cin >> k[i];
    }

    for (int i = 0; i < n; i++) {
        pair<int,int> v = V[i];

        for (int j = i+1; j < n; j++) {
            pair<int,int> w = V[j];
            long long costo = calcular_arista(v, w, k[i], k[j]);
            E.push_back({i, j, costo});
        }

        E.push_back({i, n, r[i]});
    }

    sort(E.begin(), E.end(), obtener_peso);

    vector<pair<int,int>> conexiones = kruskal(E);

    cout << presupuesto << '\n';

    int cant_routers = ruouters.size();
    cout << cant_routers << '\n';

    if (cant_routers != 0) {
        for (int i = 0; i < cant_routers; i++) {
            if (i > 0) cout << ' ';
            cout << ruouters[i];
        }
        cout << '\n';
    }

    int cant_conexiones = conexiones.size();
    cout << cant_conexiones << '\n';

    for (auto [u, v] : conexiones) {
        cout << u << ' ' << v << '\n';
    }

    return 0;
}