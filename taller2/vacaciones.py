from math import inf
dias = int(input())
rutina = input().split()
gimnasio = [0]*dias
competencias = [0]*dias
M=[]
i= 0
while i < dias:
    M.append([None]*3)
    i += 1

for i in range(0,len(rutina)):
    if rutina[i] == "1":
        competencias[i] = 1
    elif rutina[i] == "2":
        gimnasio[i] = 1
    elif rutina[i] == "3":
        competencias[i] = 1
        gimnasio[i] = 1

def vacaciones_PD(i, j):
    global M
    if i == dias:
        return 0

    if M[i][j] != None:
        return M[i][j]

    descanso = 1 + vacaciones_PD(i+1, 0)

    comp = inf
    if competencias[i] == 1 and j != 1:
        comp = vacaciones_PD(i+1, 1)

    gim = inf 
    if gimnasio[i] == 1 and j != 2:
        gim = vacaciones_PD(i+1, 2)

    M[i][j] = min(descanso, comp, gim)
    return M[i][j]


#version 2.0 más optima en espacio, pasa de ocupar O(n) a O(1) al mantener un solo arreglo de longitud 3 en vez de una matriz 3xn. 

def vacaciones_optimo(calendar_comp, calendar_gim, dias):
    siguiente = [0, 0, 0]

    for i in range(dias - 1, -1, -1):
        actual = [0, 0, 0]

        for j in range(3):
            descanso = 1 + siguiente[0]

            competencias = inf
            if calendar_comp[i] == 1 and j != 1:
                competencias = siguiente[1]

            gimnasio = inf
            if calendar_gim[i] == 1 and j != 2:
                gimnasio = siguiente[2]

            actual[j] = min(descanso, competencias, gimnasio)

        siguiente = actual

    return siguiente[0]

print(vacaciones_optimo(competencias, gimnasio, dias))

#print(vacaciones_PD(0,0))