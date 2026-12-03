#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int alumnos;
    cin >> alumnos;

    vector<long long> consultas(alumnos);
    for (int i = 0; i < alumnos; i++) {
        cin >> consultas[i];
    }

    int res = 0;
    sort(consultas.begin(), consultas.end());

    long long espera = 0;

    for (long long i : consultas) {
        if (espera <= i) {
            res++;
            espera += i;
        }
    }

    cout << res << '\n';

    return 0;
}