from mapa import Coord, Mapa
import random

class Pila:
    
    def __init__(self):
        self.pila = []
        self.cant = 0
        
    def apilar(self, elemento):
        self.pila.append(elemento)
        self.cant += 1
        
    def esta_vacia(self):
        return self.cant == 0
    
    def desapilar(self):
        if self.esta_vacia():
            raise IndexError("La pila se encuentra vacia, porfavor ingrese algun elemento.")
        self.pila.pop()
        
    def ver_tope(self):
        if self.esta_vacia():
            raise IndexError("La pila se encuentra vacia, no hay tope.")
        return self.pila[len(self.pila) - 1]

def generar_laberinto(filas, columnas):
    """Generar un laberinto.

    Argumentos:
        filas, columnas (int): Tamaño del mapa

    Devuelve:
        Mapa: un mapa nuevo con celdas bloqueadas formando un laberinto
              aleatorio
    """
    mapa = Mapa(filas, columnas)
    for coord in mapa:
        mapa.bloquear(coord)
    impares = {}
    for coord in mapa:
        f, c = coord
        if f % 2 != 0 and c % 2 != 0 and mapa.es_coord_valida(coord):
            mapa.alternar_bloque(coord)
            impares[coord] = True
    
    visitadas = {}
    visitadas[mapa.origen()] = True
    camino = Pila()
    camino.apilar(mapa.origen())
    coordenada = camino.ver_tope()
    print(impares)
    while visitadas != impares:
        if hay_validas(coordenada,visitadas,mapa) :
            validas = cuales_son_validas(coordenada,visitadas,mapa)
            vecina,intermedia = buscar_vecina_e_intermedia(coordenada,validas)
            camino.apilar(vecina)
            visitadas[vecina] = True
            mapa.alternar_bloque(intermedia)
            coordenada = vecina
    
        else: 
            camino.desapilar()

    return mapa

def hay_validas(coordenada,visitadas,mapa):
    f, c = coordenada
    dic= {0 :Coord(f + 2, c),1 : Coord(f - 2, c),2 : Coord(f, c + 2),3 : Coord(f, c - 2)}
    contador = 0
    for i in range (0,4):
        if dic[i] not in visitadas and mapa.es_coord_valida(dic[i]):
            contador += 1
    if contador > 0:
        return True
    return False
    

def cuales_son_validas(coordenada,visitadas,mapa):
    f, c = coordenada
    dic= {0 :Coord(f + 2, c),1 : Coord(f - 2, c),2 : Coord(f, c + 2),3 : Coord(f, c - 2)}
    dic_validas = {}
    for i in range (0,4):
        if dic[i] not in visitadas and mapa.es_coord_valida(dic[i]):
            dic_validas[i] = dic[i]
    return dic_validas
        
    
def buscar_vecina_e_intermedia(coordenada,validas):
    f, c = coordenada
    dic_intermedias= {0 :Coord(f + 1, c),1 : Coord(f - 1, c),2 : Coord(f, c + 1),3 : Coord(f, c - 1)}
    pos = random.choice(list(validas.keys()))
    vecina = validas[pos]
    intermedia = dic_intermedias[pos]
    return vecina,intermedia
    
    


