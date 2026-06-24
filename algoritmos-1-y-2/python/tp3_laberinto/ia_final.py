from mapa import Coord
import random
class IA:
    """
    Inteligencia artificial para resolver un laberinto.

    Se simula un jugador que comienza en la celda de origen, y mediante
    el método avanzar() el jugador hace un movimiento.

    Ejemplo:
        >>> mapa = Mapa(10, 10)
        >>> ia = IA()
        >>> ia.coord_jugador()
        Coord(0, 0)
        >>> while ia.coord_jugador() != mapa.destino()
        ...     ia.avanzar()
        >>> ia.coord_jugador()
        Coord(9, 9)
    """

    def __init__(self, mapa):
        """Constructor.

        Argumentos:
            mapa (Mapa): El mapa con el laberinto a resolver
        """
        self.destino = mapa.destino()
        self.mapa = mapa
        self.visitadas = [mapa.origen()]
        self.recorrido = [mapa.origen()]
        
        
    def coord_jugador(self):
        """Coordenadas del "jugador".

        Devuelve las coordenadas de la celda en la que se encuentra el jugador.

        Devuelve:
            Coord: Coordenadas del "jugador"

        Ejemplo:
            >>> ia = IA(Mapa(10, 10))
            >>> ia.coord_jugador()
            Coord(0, 0)
            >>> ia.avanzar()
            >>> ia.coord_jugador()
            Coord(1, 0)
            >>> ia.avanzar()
            >>> ia.coord_jugador()
            Coord(2, 0)
        """
        return self.recorrido[-1]

    def visitados(self):
        """Celdas visitadas.

        Devuelve:
            secuencia<Coord>: Devuelve la lista (o cualqueir otra secuencia) de
            de celdas visitadas al menos una vez por el jugador desde que
            comenzó la simulación.

        Ejemplo:
            >>> ia = IA(Mapa(10, 10))
            >>> ia.avanzar()
            >>> ia.avanzar()
            >>> ia.avanzar()
            >>> ia.visitados()
            [Coord(0, 0), Coord(1, 0),  Coord(2, 0)]
        """
        return self.recorrido
        

    def camino(self):
        """Camino principal calculado.

        Devuelve:
            secuencia<Coord>: Devuelve la lista (o cualqueir otra secuencia) de
            de celdas que componen el camino desde el origen hasta la posición
            del jugador. Esta lista debe ser un subconjunto de visitados().

        Ejemplo:
            >>> ia = IA(Mapa(10, 10))
            >>> for i in range(6):
            ...     ia.avanzar()
            >>> ia.visitados()
            [Coord(0, 0), Coord(1, 0), Coord(1, 1),  Coord(2, 0),  Coord(3, 0),  Coord(4, 0)]
            >>> ia.camino()
            [Coord(0, 0), Coord(1, 0),  Coord(2, 0),  Coord(3, 0),  Coord(4, 0)]

        Nota:
            La celda actual en la que está el jugador puede no estar en la
            lista devuelta (esto tal vez permite simplificar la
            implementación).
        """
            
        return self.recorrido
    
    def avanzar(self):
        """Avanza un paso en la simulación.

        Si el jugador no está en la celda destino, y hay algún movimiento
        posible hacia una celda no visitada, se efectúa ese movimiento.
        """
        if not finalizar(self.mapa,self.visitadas) and hay_validas(self.mapa,self.visitadas,self.recorrido):
            backtrack(self.mapa,self.recorrido,self.visitadas)
        elif self.mapa.destino() == self.visitadas[-1]:
            return "LLEGO A LA SALIDA"
        else :
            self.recorrido.pop()
            
        

#    def avanzar(self):
#        """Avanza un paso en la simulación.
#
#        Si el jugador no está en la celda destino, y hay algún movimiento
#        posible hacia una celda no visitada, se efectúa ese movimiento.
#        """
#        actual = ia.coord_jugador()
#        validas = ver_validas(mapa,actual,visitadas)
#        if hay_validas(validas):
#            numero_random = random.randrange(0,len(validas))
#            nueva_posicion = validas[numero_random]
#            visitadas.append(nueva_posicion)
#            camino.append(nueva_posicion)
#        else:
#            self.camino.desapilar()
                
def backtrack(mapa,recorrido,visitadas):
    validas = buscar_validas(mapa,visitadas,recorrido)
    numero_random = random.randrange(0,len(validas))
    nueva_posicion = validas[numero_random]
    visitadas.append(nueva_posicion)
    recorrido.append(nueva_posicion)

def buscar_validas(mapa,visitadas,recorrido):
    f, c = recorrido[-1]
    posibles = [Coord(f + 1, c), Coord(f - 1, c), Coord(f, c + 1), Coord(f, c - 1)]
    validas = []
    for e in posibles:
        if no_esta_desbloqueada(mapa,e) and not e in visitadas:
            validas.append(e)
    return validas
    

def hay_validas(mapa,visitadas,recorrido):
    f, c = recorrido[-1]
    posibles = [Coord(f + 1, c), Coord(f - 1, c), Coord(f, c + 1), Coord(f, c - 1)]
    validas = []
    for e in posibles:
        if no_esta_desbloqueada(mapa,e) and not e in visitadas :
            validas.append(e)
    if len(validas) > 0:
        return True
    return False

def finalizar(mapa,visitadas):
    if mapa.destino() == visitadas[-1]:
        return True
    return False
        

def no_esta_desbloqueada(mapa,e):
    for c in mapa:
        if e == c and not c.bloqueada:
            return True
    return False
