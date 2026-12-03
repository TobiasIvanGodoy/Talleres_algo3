#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
using namespace std;

string alfabeto = "abcdefghijklmnopqrstuvwxyz";

int n;
vector<string> palabras;

string SIU() {

    vector<char> vertices;
    vector<pair<char, char>> aristas;

    for (int i = 1; i < palabras.size(); i++) {
        string anterior = palabras[i - 1];
        string actual = palabras[i];

        int j = 0;
        while (j < anterior.length() && j < actual.length()) {
            if (anterior[j] != actual[j]) {
                break;
            }
            j += 1;
        }

        bool salida1 = j == actual.length() && j < anterior.length();

        if (salida1) {
            return "Impossible";
        }

        bool condicion3 = j < anterior.length();

        if (condicion3) {
            if (find(vertices.begin(), vertices.end(), anterior[j]) == vertices.end()) {
                vertices.push_back(anterior[j]);
            }

            if (find(vertices.begin(), vertices.end(), actual[j]) == vertices.end()) {
                vertices.push_back(actual[j]);
            }

            pair<char, char> arista = {anterior[j], actual[j]};

            if (find(aristas.begin(), aristas.end(), arista) == aristas.end()) {
                aristas.push_back(arista);
            }
        }
    }

    vector<vector<char>> vecindarios;
    vector<int> grados;
    int i = 0;

    while (i < vertices.size()) {
        vecindarios.push_back({});
        grados.push_back(0);
        i += 1;
    }

    for (int i = 0; i < vertices.size(); i++) {
        for (pair<char, char> arista : aristas) {
            char v = arista.first;
            char w = arista.second;

            if (vertices[i] == v) {
                vecindarios[i].push_back(w);
                grados[find(vertices.begin(), vertices.end(), w) - vertices.begin()] += 1;
            }
        }
    }

    n = vertices.size();
    vector<char> L;

    queue<char> q;

    for (int i = 0; i < vertices.size(); i++) {
        if (grados[i] == 0) {
            q.push(vertices[i]);
        }
    }

    while (!q.empty()) {
        char u = q.front();
        q.pop();

        L.push_back(u);

        int indiceU = find(vertices.begin(), vertices.end(), u) - vertices.begin();

        for (char v : vecindarios[indiceU]) {
            int indiceV = find(vertices.begin(), vertices.end(), v) - vertices.begin();
            grados[indiceV] -= 1;

            if (grados[indiceV] == 0) {
                q.push(v);
            }
        }
    }

    bool salida2 = L.size() < n;

    if (salida2) {
        return "Impossible";
    }

    string orden = "";

    for (char l : L) {
        orden += l;
    }

    for (char l : alfabeto) {
        if (orden.find(l) == string::npos) {
            orden += l;
        }
    }

    return orden;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    int i = 0;

    while (i < n) {
        string entrada;
        cin >> entrada;
        palabras.push_back(entrada);
        i += 1;
    }

    cout << SIU() << '\n';
}
