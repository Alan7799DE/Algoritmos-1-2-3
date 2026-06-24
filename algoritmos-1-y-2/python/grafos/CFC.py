# componente fuertemente conexa (solo existe este concepto en grafos dirigidos)
# es un subconjunto de vertices desde los cuales desde cualquiera puedo llegar a cualquier otro
# en un no dirigido basta con que que exitan aristas entre ellos para ser conexo, pero en dirigidos puede que
# esten conectados
# en un sentido pero luego me sea imposible volver
# es imposible que un vertice este en 2 componentes fuertemente conexa, ya que si lo estuviera,
# esta seria una misma componente fuertemente conexa
# este algoritmo funciona similar al de punto de articulacion, una componente CFC si desde un hijo
# puedo llegar a su abuelo
# complejidad: O(v + e)

from clases import Pila


def tarjan(grafo):
    v = grafo.obtener_vertice_aleatorio()
    visitados = {}
    pila = Pila()
    apilados = []
    orden = {v: 0}
    mas_bajo = {}
    cfcs = []
    _tarjan_dfs(grafo, v, visitados, pila, apilados, orden, mas_bajo, cfcs)
    return cfcs


def _tarjan_dfs(grafo, v, visitados, pila, apilados, orden, mas_bajo, cfcs):
    visitados[v] = True
    pila.apilar(v)
    apilados.append(v)
    mas_bajo[v] = orden[v]
    for w in grafo.obtener_adyacentes(v):
        if w not in visitados:
            orden[w] = orden[v] + 1
            _tarjan_dfs(grafo, w, visitados, pila, apilados, orden, mas_bajo, cfcs)
            mas_bajo[v] = min(mas_bajo[v], mas_bajo[w])
        else:
            if w in apilados:
                mas_bajo[v] = min(mas_bajo[v], orden[w])
    if mas_bajo[v] == orden[v]:
        nueva_cfc = []
        while True:
            w = pila.desapilar()
            apilados.remove(w)
            nueva_cfc.append(w)
            if w == v:
                break
        cfcs.append(nueva_cfc)





