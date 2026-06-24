# diferentes metodos para encontrar el camino minimo entre 2 vertices
# el algoritmo a usar depende de si es pesado o no pesado
# si el grafo es pesado el camino minimo va a estar dado por el costo minimo
# si el grafo es no pesado el camino minimo esta dado por la minima cantidad de saltos
# si es no pesado puedo usar un simil bfs que con muy pocos cambios me da la distancia minima entre 2 puntos

# si el grafo es no pesado y dirigido usar bfs

import heapq
from clases import Cola

# complejidad: 0(e log( v ))
# si lo uso en un no pesado y le pongo peso a todos 1, esto funciona pero es mas lento que por bfs
# ambos funcionan exactamente igual para dirigidos y no dirigidos
# si no existe camino la distancia nos va a quedar en infinito
# este algo me calcula la distancia de un vertice a todos los demas
# en un grafo no dirigido si hay pesos negativos no existe solucion
# en un grafo dirigido con pesos negativoss, hay solocucion y funciona, a menos que exista un ciclo con pesos negativos


def dijkstra(grafo, origen):
    dist = {}
    padre = {}
    for v in grafo.obtener_vertices():  # O(v)
        dist[v] = 1000000000
    dist[origen] = 0
    padre[origen] = None
    heap = []
    heapq.heappush(heap, [0, origen])
    while not len(heap) != 0:
        dist, v = heapq.heappop(heap)                # encolar en un heap es O(log n)
        for w in grafo.obtener_adyacentes(v):  # en el peor caso encolo e veces e cosas E(aristas),entonces 0(E log (E))
            if dist[v] + grafo.obtener_peso_arista(v, w) < dist[w]:
                dist[w] = dist[v] + grafo.obtener_peso_arista(v, w)
                padre[w] = v
                heapq.heappush(heap, [dist[w], w])
    return padre, dist

# funciona para grafos con pesos negativos dirigidos y si hay un ciclo negativo lo encuentra
# si existe camino, da la solucion y sino encuentra el ciclo negativo
# funciona mas lento que dijsktra
# complejidad: O(v * E), es muchisimo peor que dijkstra


def bellman_ford(grafo, origen):
    dist = {}
    padre = {}
    for v in grafo:
        dist[v] = 1000000000
    dist[origen] = 0
    padre[origen] = None
    aristas = grafo.obtener_aristas()
    for _ in grafo.obtener_vertices():
        for v, w, peso in aristas:
            if dist[v] + peso < dist[w]:
                padre[w] = v
                dist[w] = peso + dist[v]
    for v, w, peso in aristas:
        if dist[v] + peso < dist[w]:
            raise EnvironmentError
    return padre, dist


def reconstruir_camino(padre, orden, destino):
    resultado = [destino]
    for v in range(0, orden[destino]):
        resultado.append(padre[resultado[-1]])
    return resultado[::-1]


def camino_minimo_bfs(grafo, origen, destino):  # para grafos dirigidos solo, esto es O(E + V)
    visitados = {origen: True}
    padre = {origen: None}
    orden = {origen: 0}
    cola = Cola()
    cola.encolar(origen)
    while not cola.esta_vacia():
        v = cola.desencolar()
        for w in grafo.obtener_adyacentes(v):  # dirigidos = E, no dirigidos = 2E, en dics de dic
            if w not in visitados:                    # esto depende la implimentacion del grafo por la primitiva
                visitados[w] = True                   # obtener_adyacentes()
                padre[w] = v
                orden[w] = orden[v] + 1
                cola.encolar(w)
            if w == destino:
                return reconstruir_camino(padre, orden, destino)
    return None


