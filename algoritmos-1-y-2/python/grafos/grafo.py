# clase grafo, dics de dics
# true como parametro al crear si dirigido
# false no dirigido

class Grafo:

    def __init__(self, tipo):
        self.vertices = {}
        self.cant_vertices = 0
        self.tipo = tipo

    def agregar_vertice(self, clave):
        if clave in self.vertices:
            return False
        self.vertices[clave] = {}
        self.cant_vertices += 1
        return True

    def agregar_arista(self, clave1, clave2, peso=None):
        if self.tipo:
            dic = self.vertices[clave1]
            dic[clave2] = 1
        else:
            if peso is None:
                return False
            dic1 = self.vertices[clave1]
            dic2 = self.vertices[clave2]
            dic1[clave2] = peso
            dic2[clave1] = peso
        return True

    def obtener_peso_arista(self, clave1, clave2):
        dic = self.vertices[clave1]
        if clave2 in dic:
            return dic[clave2]
        return 0

    def son_adyacentes(self, clave1, clave2):
        return clave2 in self.vertices[clave1]

    def obtener_adyacentes(self, clave):
        adyacentes = []
        for v in self.vertices[clave]:
            adyacentes.append(v)
        return adyacentes

    def obtener_vertices(self):
        vertices = []
        for v in self.vertices:
            vertices.append(v)
        return vertices

    def obtener_vertice_aleatorio(self):
        if self.cant_vertices == 0:
            return None
        lista = list(self.vertices.keys())
        return lista[0]

    def __str__(self):
        return str(dict(self.vertices.items()))
















