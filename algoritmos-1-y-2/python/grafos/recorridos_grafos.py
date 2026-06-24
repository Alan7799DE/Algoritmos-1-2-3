#  funciones para recorrer grafos
from clases import Cola


# recorre solo una compoenente conexa para mas
# hay que agregarle que llame a bfs para cada vertice
# complejidad : O(v + e)
def recorrer_bfs(grafo, origen):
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
    return padre, orden


# dfs puro para recorrer todos los vertices
# de una componente conexa
# comlejidad : O(v + e)
def dfs(grafo, v, visitados, padre, orden):
    visitados[v] = True
    for w in grafo.obtener_adyacentes(v):
        if w not in visitados:
            padre[w] = v
            orden[w] = orden[w] + 1
            dfs(grafo, w, visitados, padre, orden)


# recorre un grafo conexo
def recorrer_dfs(grafo, origen):
    visitados = {}
    padre = {}
    orden = {padre: 0}
    padre[origen] = None
    dfs(grafo, origen, visitados, padre, orden)
    return padre, orden


# recorre un grafo completo sea conexo o no mediante dfs
# misma complejidad que antes
def recorrer_dfs_completo(grafo):
    visitados = {}
    padre = {}
    orden = {}
    for v in grafo.obtener_vertices():
        if v not in visitados:
            padre[v] = None
            orden[v] = 0
            dfs(grafo, v, visitados, padre, orden)
    return padre, orden


def dfs_componentes(grafo, v, visitados):
    for w in grafo.obtener_adyacentes(v):
        if w in visitados:
            continue
        visitados[w] = True
        dfs_componentes(grafo, w, visitados)


def cant_componentes_conexas(grafo):
    contador = 0
    visitados = {}
    for v in grafo.obtener_vertices():
        if v in visitados:
            continue
        visitados[v] = True
        dfs_componentes(grafo, v, visitados)
        contador += 1
    return contador












