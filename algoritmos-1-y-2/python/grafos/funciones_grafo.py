from clases import Cola
from clases import Pila


def reconstruir_camino(padre, orden, destino):
    resultado = [destino]
    for v in range(0, orden[destino]):
        resultado.append(padre[resultado[-1]])
    return resultado[::-1]


def camino_minimo_bfs(grafo, origen, destino):  # O(E + V)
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


def distancias_de_vertice(grafo, v):
    dist = {v: 0}
    cola = Cola()
    cola.encolar(v)
    while not cola.esta_vacia():
        actual = cola.desencolar()
        for w in grafo.obtener_adyacentes(actual):
            if w not in dist:
                cola.encolar(w)
                dist[w] = dist[actual] + 1
    return dist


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


def orden_topologico(grafo):
    grado = {}
    for z in grafo.obtener_vertices():
        grado[z] = 0
    for v in grafo.obtener_vertices():
        for w in grafo.obtener_adyacentes(v):
            grado[w] += 1
    cola = Cola()
    for x in grafo.obtener_vertices():
        if grado[x] == 0:
            cola.encolar(x)
    resultado = []
    while not cola.esta_vacia():
        actual = cola.desencolar()
        resultado.append(actual)
        for x in grafo.obtener_adyacentes(actual):
            grado[x] -= 1
            if grado[x] == 0:
                cola.encolar(x)
    if len(resultado) == len(grafo.obtener_vertices()):
        return resultado
    return None  # el grafo tiene algun ciclo


def _ciclo_de_largo_n(grafo, v, origen, n, visitados, camino_actual):
    visitados[v] = True
    if len(camino_actual) == n:
        if origen in grafo.obtener_adyacentes(v):
            return camino_actual
        visitados.pop(v)  # saco v ya que por ese camino no hay solucion
        return None
    for w in grafo.obtener_adyacentes(v):
        if w in visitados:
            continue
        solucion = _ciclo_de_largo_n(grafo, w, origen, n, visitados, camino_actual + [w])
        if solucion is not None:
            return solucion
    visitados.pop(v)  # saco v, por que ya comprobe que por ahi no hay solucion y vuelvo a la recursion
    return None


def ciclo_de_largo_n(grafo, origen, n):
    return _ciclo_de_largo_n(grafo, origen, origen, n, {}, [origen])


def tarjan(grafo, v):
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

