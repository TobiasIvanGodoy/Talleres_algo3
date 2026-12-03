
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

const int inf = numeric_limits<int>::max();

int dias;
vector<string> rutina;
vector<int> gimnasio;
vector<int> competencias;
vector<vector<int>> M;

int vacaciones_PD(int i, int j) {
    if (i == dias) {
        return 0;
    }

    if (M[i][j] != -1) {
        return M[i][j];
    }

    int descanso = 1 + vacaciones_PD(i + 1, 0);

    int comp = inf;
    if (competencias[i] == 1 && j != 1) {
        comp = vacaciones_PD(i + 1, 1);
    }

    int gim = inf;
    if (gimnasio[i] == 1 && j != 2) {
        gim = vacaciones_PD(i + 1, 2);
    }

    M[i][j] = min({descanso, comp, gim});
    return M[i][j];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> dias;

    rutina.resize(dias);
    gimnasio.assign(dias, 0);
    competencias.assign(dias, 0);
    M.assign(dias, vector<int>(3, -1));

    for (int i = 0; i < dias; i++) {
        cin >> rutina[i];
    }

    for (int i = 0; i < rutina.size(); i++) {
        if (rutina[i] == "1") {
            competencias[i] = 1;
        } else if (rutina[i] == "2") {
            gimnasio[i] = 1;
        } else if (rutina[i] == "3") {
            competencias[i] = 1;
            gimnasio[i] = 1;
        }
    }

    cout << vacaciones_PD(0, 0) << '\n';

    return 0;
}
