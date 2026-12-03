n = int(input())

datos = []

i = 0
while i < n:
    entrada = int(input())
    datos.append(entrada -1)
    i += 1

def piramidal(lista):
    caminoMax = 0
    for i in range(0, len(lista)):
        caminoActual = 0
        u = lista[i]
        while u != -2:
            u = lista[u]
            caminoActual += 1
        caminoActual += 1
        if (caminoActual >= caminoMax):
            caminoMax = caminoActual
        
    return caminoMax

print(piramidal(datos))