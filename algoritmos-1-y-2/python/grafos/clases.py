# clases nodo, pila, cola y lista enlazada

class _Nodo:
    def __init__(self, dato=None, prox=None):
        self.dato = dato
        self.prox = prox

    def ver_lista(self, nodo):
        while nodo is not None:
            print(self.dato)
            nodo = nodo.prox

    def __str__(self):
        return str(self.dato)


class _IteradorListaEnlazada:

    def __init__(self, prim):
        self.actual = prim

    def __next__(self):
        if self.actual is None:
            raise StopIteration()

        dato = self.actual.dato
        self.actual = self.actual.prox
        return dato


class ListaEnlazada:

    def __init__(self):
        self.prim = None
        self.len = 0

    def pop(self, i=None):
        if i is None:
            self.len = self.len - 1
        if i < 0 or i >= self.len:
            raise IndexError("Índice fuera de rango")
        if i == 0:
            dato = self.prim.dato
            self.prim = self.prim.prox
        else:
            # Buscar los nodos en las posiciones (i-1) e (i)
            n_ant = self.prim
            n_act = n_ant.prox
            for _ in range(1, i):
                n_ant = n_act
                n_act = n_act.prox
            dato = n_act.dato
            n_ant.prox = n_act.prox
        self.len -= 1
        return dato

    def remove(self, x):
        if self.prim is None:
            raise ValueError("La lista está vacía")
        if self.prim.dato == x:
            self.prim = self.prim.prox
        else:
            n_ant = self.prim
            n_act = self.prim.prox
            while n_act is not None and n_act.dato != x:
                n_ant = n_act
                n_act = n_act.prox
            if n_act is None:
                raise ValueError("El valor no esta en la lista")
            # Descartar el nodo
            n_ant.prox = n_act.prox
        self.len -= 1

    def insert(self, i, x):
        if i < 0 or i > self.len:
            raise IndexError("Posición inválida")

        nuevo = _Nodo(x)

        if i == 0:
            nuevo.prox = self.prim
            self.prim = nuevo
        else:
            # Buscar el nodo anterior a la posición deseada
            n_ant = self.prim
            for _ in range(1, i):
                n_ant = n_ant.prox
            # intercalar el nuevo nodo
            nuevo.prox = n_ant.prox
            n_ant.prox = nuevo
        self.len += 1

    def __iter__(self):
        """Devuelve un iterador de la lista."""
        return _IteradorListaEnlazada(self.prim)

    def __str__(self):
        s = "LE("
        actual = self.prim
        while actual is not None:
            s += str(actual.dato) + ","
            actual = actual.prox
            s += ")"


class Pila:

    def __init__(self):
        """Crea una pila vacía."""
        self.items = []

    def esta_vacia(self):
        """Devuelve True si la lista está vacía, False si no."""
        return len(self.items) == 0

    def apilar(self, x):
        """Apila el elemento x."""
        self.items.append(x)

    def desapilar(self):
        """Devuelve el elemento tope y lo elimina de la pila.
            Si la pila está vacía levanta una excepción."""
        if self.esta_vacia():
            raise IndexError("La pila está vacía")
        return self.items.pop()


class Cola:

    def __init__(self):
        """Crea una cola vacía."""
        self.primero = None
        self.ultimo = None

    def encolar(self, x):
        """Encola el elemento x."""
        nuevo = _Nodo(x)
        if self.ultimo is not None:
            self.ultimo.prox = nuevo
            self.ultimo = nuevo
        else:
            self.primero = nuevo
            self.ultimo = nuevo

    def desencolar(self):
        """Desencola el primer elemento y devuelve su valor.
            Si la cola está vacía, levanta ValueError."""
        if self.primero is None:
            raise ValueError("La cola está vacía")
        valor = self.primero.dato
        self.primero = self.primero.prox
        if not self.primero:
            self.ultimo = None
        return valor

    def esta_vacia(self):
        """Devuelve True si la cola esta vacía, False si no."""
        return self.primero is None




