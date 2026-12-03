// version optima con almacenamiento O(1), la anterior quedo desechada.

#include <bits/stdc++.h>
using namespace std;

int cantConsultas;

struct Consulta {
    int n;
    vector<int> camino;
    long long a, b;
};

vector<Consulta> consultas;

long long gasBU_optimo(const Consulta& consulta) {
    long long anterior[2] = {consulta.b, LLONG_MAX / 4};
    long long actual[2] = {0, 0};

    long long cruceA = 2 * consulta.a + consulta.b;
    long long cruceB = 2 * consulta.a + 2 * consulta.b;
    long long arriba = 2 * consulta.b + consulta.a;
    long long abajo = consulta.a + consulta.b;

    for (int i = consulta.n - 1; i >= 0; i--) {
        for (int j = 0; j < 2; j++) {
            if (consulta.camino[i] == 0) {
                if (j == 0) {
                    actual[j] = min(
                        anterior[0] + abajo,
                        anterior[1] + cruceA
                    );
                } else {
                    actual[j] = min(
                        anterior[1] + arriba,
                        anterior[0] + cruceB
                    );
                }
            } else {
                if (j == 0) {
                    actual[j] = LLONG_MAX / 4;
                } else {
                    actual[j] = anterior[j] + arriba;
                }
            }
        }

        anterior[0] = actual[0];
        anterior[1] = actual[1];
    }

    return actual[0];
}

void configuracionOptima() {
    for (const Consulta& consulta : consultas) {
        cout << gasBU_optimo(consulta) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> cantConsultas;
    consultas.reserve(cantConsultas);

    for (int l = 0; l < cantConsultas; l++) {
        int n;
        long long a, b;
        string camino;

        cin >> n >> a >> b;
        cin >> camino;

        Consulta consulta;
        consulta.n = n;
        consulta.a = a;
        consulta.b = b;
        consulta.camino.reserve(n);

        for (char c : camino) {
            consulta.camino.push_back(c - '0');
        }

        consultas.push_back(move(consulta));
    }

    configuracionOptima();

    return 0;
}