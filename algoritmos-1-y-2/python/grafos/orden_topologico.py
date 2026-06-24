from clases import Cola
# orden topologico de un grafo dirigido y sin ciclos
# dirigido ya que cada vertice tiene "importancia relativa" al orden en el que estan
# sin ciclos por que sino no tendria solucion
# ej: correlatividades
# bfs basado en grados de entrado
# o un simil bfs


# obtenemos los grados de entrada de cada uno de los vertices del grafo
# encolamos los de grado de entrada 0 en una cola
# vamos desencolando y le restamos grado de entrada a sus adyacentes en 1

# COMPLEJIDAD  = O(v + e)
# funcionamiento:
# creo el dic de grados en el cual los inicio a todos con grado de entrada 0
# luego recorro todos los vertices de nuevo y veo sus adyacentes, a los adyacentes les sumo 1 de grado de entrada
# busco todos los vertices en el dic de orden de entrada, si tienen orden de entrada 0 los encolo
# mientras la cola no este vacia, desencolo y sumo al que desencole a la lista de resultado
# obtengo los adyacentes del mismo y les resto 1 en el dic de orden de entrada
# si ahora el grado de alguno de estos quedo en 0 lo encolo
# si cuando termine, el largo de la lista resultado es igual a la cantidad de vertices del grafo: hay solucion
# osea que el grafo no tiene ciclos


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
    if len(resultado) == len(grafo.obtener_vertices):
        return resultado
    return None  # el grafo tiene algun ciclo






