# encontrar puntos de articulacion en un grafo no dirigido
# un punto de articulacion es un vertice el cual si lo saco obtengo una nueva componente conexa o mas

# recorro en dfs
# si un vertice es la raiz de un arbol y tiene al menos 2 hijos, entonces es punto de articulacion
# si un vertice no es raiz, y alguno de sus hijos no tiene forma de volver a los vertices superiores de v,
# entonces es punto de articulacion


def puntos_de_articulacion(grafo):
    v = grafo.obtener_vertice_aleatorio()
    orden = {v: 0}
    return _puntos_de_articulacion(grafo, v, {}, True, orden, {}, {})


def _puntos_de_articulacion(grafo, v, visitados, es_raiz, orden, mas_bajo, p_art):
    visitados[v] = True
    hijos = 0
    for w in grafo.obtener_adyacentes(v):
        if w not in visitados:
            orden[w] = orden[v] + 1
            hijos += 1
            _puntos_de_articulacion(grafo, w, visitados, False, orden, mas_bajo, p_art)
            if mas_bajo[w] >= orden[v]:
                p_art[v] = True
            mas_bajo[v] = min(mas_bajo[v], mas_bajo[w])
        else:  # hay ciclo, no es punto de articulacion
            mas_bajo[v] = min(mas_bajo[v], orden[w])
    if es_raiz and hijos > 1:
        p_art[v] = True
