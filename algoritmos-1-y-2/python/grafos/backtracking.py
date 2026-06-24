# cuando notamos que por una combinacion parcial ya no se puede encontrar la solucion podamos
# en general algoritmos dfs y recursivos
# es una tecnica de diseño, no un algoritmo en especial aca hay ejemplos utiles
# estos son de complejidad exponencial O(2 ^ N), aunque las podas lo mejoran, no cambian su complejidad

# aca la poda esta dada por len(camino) == N:
# cada vez que llamo a ciclo estoy sumando un vertice a camino_actual
# si ya veo que tengo largo n y no hay solucion, descarto y busco en otra
def _ciclo_de_largo_n(grafo, v, origen, n, visitados, camino_actual):
    visitados[v] = True
    if len(camino_actual) == n:
        if origen in grafo.obtener_adyacentes(v):
            return camino_actual
        visitados.pop(v)      # saco v ya que por ese camino no hay solucion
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


# ver si un grafo se puede colorear de k colores sin que se toquen vertices del mismo color
# si K = 2, esto me pregunta por un bipartito y ya tengo otro codigo para eso que es mas rapido

def es_compatible(grafo, v, colores):
    for w in grafo.obtener_adyacentes(v):
        if w in colores and colores[w] == colores[v]:  # si lo visite, y su color es igual a de su adyacente: False
            return False
    return True


def coloreo(grafo, v, colores, color, k):
    colores[v] = color
    if len(colores) == len(grafo.obtener_vertices()):
        if es_compatible(grafo, v, colores):
            return True
        else:
            colores.pop(v)
            return False
    if not es_compatible(grafo, v, colores):  # aca todavia no llegue a poner todos los colores, pero si ya veo
        colores.pop(v)                        # que es imposible, saco lo ultimo que agregue y vuelvo para atras
        return False
    for w in grafo.obtener_adyacentes(v):
        if w in colores:
            continue
        for color_opcion in range(k):
            if coloreo(grafo, v, colores, color_opcion, k):
                return True
    colores.pop(v)
    return False

