cantConsultas = int(input())
consultas = []
l = 0

while l < cantConsultas:
    presupuesto = list(map(int, input().split()))
    camino = list(map(int, input()))
    consultas.append((presupuesto[0], camino, presupuesto[1:]))
    l += 1

consulta_actual = ()

#version 1.0 topDown basica por recursión.

M = []

def configurar():
    global M, consulta_actual
    for consulta in consultas:
        consulta_actual = consulta
        M = []
        l = 0
        while l < consulta_actual[0]:
            M.append([None]*2)
            l += 1
    
        print(gasTD(0,0))

def gasTD(i,j):
    global M, consulta_actual
    if i == consulta_actual[0]:
        if j == 0:
            return consulta_actual[2][1]
        else:
            return float('inf')

    cruceA = (2*(consulta_actual[2][0])) + consulta_actual[2][1]
    cruceB = (2*(consulta_actual[2][0])) + (2*(consulta_actual[2][1]))
    arriba = (2*(consulta_actual[2][1])) + consulta_actual[2][0]
    abajo = consulta_actual[2][0] + consulta_actual[2][1]

    if M[i][j] == None:
        if consulta_actual[1][i] == 0:
            if j == 0:
                M[i][j] = min(gasTD(i+1,0)+ abajo, gasTD(i+1,1)+ cruceA)
            elif j == 1:
                M[i][j] = min(gasTD(i+1,1)+ arriba, gasTD(i+1,0)+ cruceB)
        elif consulta_actual[1][i] == 1:
            if j == 0:
                M[i][j] = float('inf')
            elif j == 1:
                M[i][j] = gasTD(i+1,1)+ arriba
    return M[i][j]

#configurar()

#version 2.0 con BU y alamcenamiento O(1), ademas al ser iterativo no se desborda en casos de entradas grandes que hacen muchas llamadas recursivas.

def configuracionOptima():
    global consulta_actual
    for consulta in consultas:
        consulta_actual = consulta
        print(gasBU_optimo(consulta_actual))

def gasBU_optimo(consulta):
    anterior = [consulta[2][1], float('inf')]
    actual = [0,0]
    cruceA = (2*(consulta[2][0])) + consulta[2][1]
    cruceB = (2*(consulta[2][0])) + (2*(consulta[2][1]))
    arriba = (2*(consulta[2][1])) + consulta[2][0]
    abajo = consulta[2][0] + consulta[2][1]

    for i in range(consulta[0]-1,-1,-1):
        for j in range(2):
            if consulta[1][i] == 0:
                if j == 0:
                    actual[j] = min(anterior[0] + abajo, anterior[1] + cruceA)
                else:
                    actual[j] = min(anterior[1] + arriba, anterior[0] + cruceB)
            else:
                if j == 0:
                    actual[j] = float('inf')
                else:
                    actual[j] = anterior[j] + arriba
        anterior = actual.copy()
    return actual[0]

configuracionOptima()