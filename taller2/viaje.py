datos = list(map(int, input().split()))
i = 0
vecindarios = []
while i < datos[0]:
    vecindarios.append([])
    i += 1

i = 0 

while i < datos[1]:
    entrada = list(map(int, input().split()))
    salida = entrada[0]-1
    llegada = entrada[1]-1
    peso = entrada[2]
    vecindarios[llegada].append((salida, peso)) 
    i += 1

def configurar():
    destino = datos[0]-1
    tiempo = datos[2]
    camino = viajeTD(0, destino, tiempo)
    res1 = len(camino)
    res2 = " ".join(map(str, camino))
    print(res1)
    print(res2)

def viajeTD(inicio, destino, tiempo):
    anterior = [float('inf')]*datos[0]

    anterior[inicio] = 0
    
    antecesor = []
    i = 0
    
    while i <= datos[0]:
        fila = [-1]*datos[0]
        antecesor.append(fila)
        i += 1

    mejor = 0

    for i in range(2, datos[0]+1):
        actual = [float('inf')]*datos[0]
        for v in range(0, datos[0]):
            for (w, costo) in vecindarios[v]:
                t = anterior[w] + costo

                if anterior[w] != float('inf') and t <= tiempo:
                    if t < actual[v]:
                        actual[v] = t
                        antecesor[i][v] = w
        if actual[destino] <= tiempo:
            mejor = i
        
        anterior = actual

    camino = [destino+1]
    v = destino

    for i in range(mejor, 1, -1):
        v = antecesor[i][v]
        camino.append(v+1)

    camino.reverse()

    return camino

configurar()

#Para este problema no resolví como reducir la memoria de la matriz de antecesores :(
#Solo paso la versión en C++, esta excede de los límites.