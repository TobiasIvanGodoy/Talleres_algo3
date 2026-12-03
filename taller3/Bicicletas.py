import heapq

consultas = int(input())
i = 0

datos = []

while i < consultas:
    n,m = tuple(map(int, input().split()))
    vertices = list(range(n))
    aristas = []
    j = 0
    while j < m:
        u,v,peso = map(int, input().split())
        arista = (u-1,v-1,peso)
        aristas.append(arista)
        j += 1

    lentitud = list(map(int, input().split()))

    datos.append((vertices, aristas, lentitud))
    i += 1

def juan_y_las_bicis(V,E,l):
    estados = []
    vecindarios = []
    
    i = 0
    n = len(V)
    d = max(l)
    
    while i < n:
        estado = [float('inf')]*d
        estados.append(estado)
        vecindarios.append([])
        i += 1
    
    estados[0][l[0]-1] = 0 

    for (v, w, peso) in E:
        vecindarios[v].append((w, peso))
        vecindarios[w].append((v, peso))
    
    heap = [(0,0,l[0])]

    while heap:
        (distancia, u, velocidad) = heapq.heappop(heap)

        if distancia == estados[u][velocidad-1]:
            
            for (v, peso) in vecindarios[u]:
                nueva_velocidad = min(velocidad, l[v])
                nueva_distancia = distancia + peso * velocidad

                if nueva_distancia < estados[v][nueva_velocidad -1]:
                    estados[v][nueva_velocidad-1] = nueva_distancia
                    heapq.heappush(heap, (nueva_distancia, v, nueva_velocidad))

    return min(estados[n-1])

for (vertices, aristsa, lentitud) in datos:
    print(juan_y_las_bicis(vertices, aristsa, lentitud))
