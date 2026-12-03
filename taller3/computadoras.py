class UnionFind:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n
 
    def find(self, x):
        if self.parent[x]!= x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]
 
    def union(self, x, y):
        root_x = self.find(x)
        root_y = self.find(y)
        if root_x!= root_y:
            if self.rank[root_x] > self.rank[root_y]:
                self.parent[root_y] = root_x
            elif self.rank[root_x] < self.rank[root_y]:
                self.parent[root_x] = root_y
            else:
                self.parent[root_y] = root_x
                self.rank[root_x] += 1

n = int(input())

V = []
i = 0

while i < n:
    pos = tuple(map(int,input().split()))
    V.append(pos)
    i += 1

r = list(map(int,input().split()))
k = list(map(int,input().split()))

def calcular_arista(u,v,ku,kv):
    metros = abs(u[0]-v[0])+abs(u[1]-v[1])
    factor = ku + kv
    factorizado = metros*factor
    return factorizado

E = []

for i in range(n):
    v = V[i]
    for j in range(i+1, n):
        w = V[j]
        costo = calcular_arista(v,w,k[i],k[j])
        E.append((i,j,costo))

    E.append((i,n,r[i]))

def obtener_peso(arista):
    return arista[2]

E.sort(key=obtener_peso)


presupuesto = 0
ruouters = []

def kruskal(E):

    global presupuesto, ruouters

    T = []
    uf = UnionFind(n+1)

    for (u,v,peso) in E:
        if uf.find(u) != uf.find(v):
            if v != n:
                T.append((u+1,v+1))
            else:
                ruouters.append(u+1)
            uf.union(u,v)
            presupuesto += peso

    return T

conexiones = kruskal(E)


print(presupuesto)

cant_routers = len(ruouters) 
print(cant_routers)

if cant_routers != 0:
    res = " ".join(map(str, ruouters))
    print(res)

cant_conexiones = len(conexiones)
print(cant_conexiones)

for i in conexiones:
    res = " ".join(map(str,i))
    print(res)

