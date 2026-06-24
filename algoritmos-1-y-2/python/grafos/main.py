from grafo import Grafo
# import funciones_grafo
import NetStats


def grafo_camino():
    grafo = Grafo(True)
    grafo.agregar_vertice("a")
    grafo.agregar_vertice("b")
    grafo.agregar_vertice("c")
    grafo.agregar_vertice("d")
    grafo.agregar_vertice("e")
    grafo.agregar_vertice("f")

    grafo.agregar_arista("a", "b", 10)
    grafo.agregar_arista("b", "c", 20)
    grafo.agregar_arista("c", "d", 30)
    grafo.agregar_arista("d", "e", 40)
    grafo.agregar_arista("e", "f", 50)
    grafo.agregar_arista("f", "a", 60)
    NetStats.camino_minimo(grafo, ["c", "a"])


def grafo_rango():
    grafo = Grafo(True)
    grafo.agregar_vertice("a")
    grafo.agregar_vertice("b")
    grafo.agregar_vertice("c")
    grafo.agregar_vertice("d")
    grafo.agregar_vertice("e")
    grafo.agregar_vertice("f")
    grafo.agregar_vertice("g")

    grafo.agregar_arista("a", "b")
    grafo.agregar_arista("a", "c")
    grafo.agregar_arista("b", "d")
    grafo.agregar_arista("b", "e")
    grafo.agregar_arista("c", "f")
    grafo.agregar_arista("c", "g")
    NetStats.todos_en_rango(grafo, ["a", 2])


def grafo_diametro():
    grafo = Grafo(True)
    grafo.agregar_vertice("a")
    grafo.agregar_vertice("b")
    grafo.agregar_vertice("c")
    grafo.agregar_vertice("d")
    grafo.agregar_vertice("e")
    grafo.agregar_vertice("f")
    grafo.agregar_vertice("g")
    grafo.agregar_vertice("k")

    grafo.agregar_arista("a", "b")
    grafo.agregar_arista("a", "c")
    grafo.agregar_arista("b", "d")
    grafo.agregar_arista("b", "e")
    grafo.agregar_arista("c", "f")
    grafo.agregar_arista("c", "g")
    grafo.agregar_arista("f", "k")
    NetStats.obtener_diametro(grafo)


def grafo_lectura():
    grafo = Grafo(True)
    grafo.agregar_vertice("a")
    grafo.agregar_vertice("b")
    grafo.agregar_vertice("c")
    grafo.agregar_vertice("d")
    grafo.agregar_vertice("e")
    grafo.agregar_vertice("f")

    grafo.agregar_arista("a", "b", 10)
    grafo.agregar_arista("b", "c", 20)
    grafo.agregar_arista("c", "a", 30)
    grafo.agregar_arista("d", "a", 40)

    NetStats.lectura2am(grafo, ["a", "b", "c"])


def prueba_cfc():
    grafo = Grafo(True)
    grafo.agregar_vertice("a")
    grafo.agregar_vertice("b")
    grafo.agregar_vertice("c")
    grafo.agregar_vertice("d")
    grafo.agregar_vertice("e")
    grafo.agregar_vertice("f")


    grafo.agregar_arista("a", "b")
    grafo.agregar_arista("b", "c")
    grafo.agregar_arista("c", "d")
    grafo.agregar_arista("d", "e")
    grafo.agregar_arista("e", "f")
    grafo.agregar_arista("f", "a")
    print(NetStats.conectividad(grafo, "a"))


def prueba():
    cadena = "hola   a    b   c"
    cadena2 = "a   c    b   k"
    lista = [cadena, cadena2]
    grafo = NetStats.crear_grafo_tsv_prueba(lista)
    print(grafo)


def main():
    grafo_camino()
    grafo_rango()
    grafo_diametro()
    grafo_lectura()
    prueba_cfc()
    prueba()


if __name__ == '__main__':
    main()




