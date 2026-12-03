
alumnos = int(input())

consultas = list(map(int, input().split()))

def calcular_frustrados():
    global consultas
    res = 0
    consultas = sorted(consultas)
    espera = 0
    for i in consultas:
        if espera <= i:
            res += 1
            espera += i

    return res

print(calcular_frustrados())