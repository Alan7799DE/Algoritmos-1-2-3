from grafo import Grafo
import heapq


# arbol de tendido minimo
# no existe este concepto para dirigidos ya que no puedo volver
# es un arbol con los mismos vertices, con las minimas aristas para hacerlo conexo y de suma de aristas minima posible
# caracteristicas: grado no dirigido
#                   existe un camino entre 2 vertices (todos) y ademas ese camino es unico
# consecuencias: es conexo
#                no tiene ciclos
#                tiene cant vertices = cant aristas - 1
# si un grafo cumple con 2 de esas consecuencias, por lo tanto cumple la tercer, por lo tanto es un arbol


# empieza en vertice aleatorio
# agarra todas las aristas que salgan de ese vertice y las guarda en un heap
# mientras heap no esta vacio desencolo
# si ambos vertices de la arista fueron visitados, se descarta
# sino, se agrega la arista al arbol y se encolan las aristas del nuevo vertice visitado
# se vuelve a la tercera linea
# pueden existir mas de un arbol de tendido minino, prim solo me dara uno de ellos (depende de donde se empieze)
# complejidad O( E log(V))


def prim(grafo):
    v = grafo.obtener_vertice_aleatorio()
    visitados = {v: True}
    heap = []
    arbol = Grafo(True)
    for w in grafo.obtener_vertices():
        arbol.agregar_vertice(w)
    for x in grafo.obtener_adyacentes(v):
        heapq.heappush(heap, [v, x, grafo.obtener_peso_arista(v, x)])
    while len(heap) != 0:                   # en el peor caso se encolar y desencolan todas las aristas en un heap
        v, w, peso = heapq.heappop(heap)
        if w in visitados:
            continue
        arbol.agregar_arista(v, w, grafo.obtener_peso_arista(v, w))
        visitados[w] = True
        for z in grafo.obtener_adyacentes(w):
            if z not in visitados:
                heapq.heappush(heap, [w, z, grafo.obtener_peso_arista(w, z)])
    return arbol

