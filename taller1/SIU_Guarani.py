from queue import Queue
alfabeto = "abcdefghijklmnopqrstuvwxyz"

n = int(input())

i = 0

palabras = []


while i < n:
    entrada = input()
    palabras.append(entrada)
    i += 1

def SIU():

    vertices = []
    aristas = []
    for i in range(1, len(palabras)):
        anterior = palabras[i-1]
        actual = palabras[i]
        j = 0
        while j < len(anterior) and j < len(actual):
            if anterior[j] != actual[j]:
                break
            j += 1

        salida1 = j == len(actual) and j < len(anterior)

        if salida1:
            return "Impossible"

        condicion3 = j < len(anterior)

        if condicion3:
            if anterior[j] not in vertices:
                vertices.append(anterior[j])
            if actual[j] not in vertices:
                vertices.append(actual[j])

            arista = (anterior[j], actual[j])
            if arista not in aristas:
                aristas.append(arista)

    vecindarios = []
    grados = []
    i = 0
    while i < len(vertices):
        vecindarios.append([])
        grados.append(0)
        i += 1

    for i in range(0, len(vertices)):
        for (v, w) in aristas:
            if vertices[i] == v:
                vecindarios[i].append(w)
                grados[vertices.index(w)] += 1

    n = len(vertices)
    L = []

    q = Queue()

    for i in range(0, len(vertices)):
        if grados[i] == 0:
            q.put(vertices[i])

    while not q.empty():
        u = q.get()
        L.append(u)

        indiceU = vertices.index(u)
        for v in vecindarios[indiceU]:
            indiceV = vertices.index(v)
            grados[indiceV] -= 1
            if grados[indiceV] == 0:
                q.put(v)

    salida2 = len(L) < n

    if salida2:
        return "Impossible"

    orden = ""
    for l in L:
        orden += l

    for l in alfabeto:
        if l not in orden:
            orden += l

    return orden
    
print(SIU())