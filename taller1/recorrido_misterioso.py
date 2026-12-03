from queue import Queue

n = int(input())
i = 0

aristas = []
orden = []

while i < n-1:
    entrada = input()
    numeros = entrada.split()
    salida = int(numeros[0])-1
    llegada = int(numeros[1])-1
    aristas.append((salida, llegada))
    i += 1

ultimaLinea = input().split()

for i in ultimaLinea:
    orden.append(int(i)-1)

def buscar(lista, x):

    izquierda = 0
    derecha = len(lista) - 1

    while izquierda <= derecha:

        medio = (izquierda + derecha) // 2

        if lista[medio] == x:
            return True
        elif lista[medio] < x:
            izquierda = medio + 1
        else:
            derecha = medio - 1

    return False

def BFS7(n, E):

    if orden[0] != 0:
        return "no"

    estados = []
    vecindarios = []
    grados = []

    i = 0
    while i < n:
        vecindarios.append([])
        grados.append(0)

        if i == 0:
            estados.append(1)
        else:
            estados.append(0)

        i += 1

    for (v, w) in E:
        vecindarios[v].append(w)
        grados[v] += 1
        vecindarios[w].append(v)
        grados[w] += 1

    for vecindario in vecindarios:
        vecindario.sort()
    
    q = Queue()
    q.put(0)
    estados[0] = 1

    i = 1

    while not q.empty():

        u = q.get()

        j = i

        while grados[u] > 0:

            w = orden[j]
            if estados[w] == 0: 
                if buscar(vecindarios[u], w):        
                    estados[w] = 1
                    q.put(w)
                    grados[w] -= 1
                    grados[u] -= 1
                else:
                    return "no"
            j += 1

        i = j

        estados[u] = 2

    return "yes"

print(BFS7(n, aristas))