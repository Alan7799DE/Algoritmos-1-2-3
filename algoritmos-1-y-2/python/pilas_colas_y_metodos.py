class Nodo:
    
    def __init__(self, dato = None, prox = None):
        
        self.dato = dato
        self.prox = prox

class Pila:
    
    def __init__(self):
        self.items = []
        
    def apilar(self,x):
        self.items.append(x)
    
    def esta_vacia(self):
        return len(self.items) == 0
        
    def desapilar(self):
        if self.esta_vacia():
            raise ValueError("la pila ya esta vacia")
        return self.items.pop()
    
class Cola:
    
    def __init__(self):
        self.items = []
        
    def encolar(self,x):
        self.items.append(x)
        
    def desencolar(self):
        if esta_vacia():
            raise ValueError("la cola ya esta vacia")
        return self.items.pop(0)
    
    def esta_vacia(self):
        return len(self.items) == 0
    
    
def calcular_producto(x,y = Pila(),resultado = 1):
    if x.esta_vacia() and y.esta_vacia():
        return 0
    if x.esta_vacia() and not y.esta_vacia():
        while not y.esta_vacia():
            auxiliar = y.desapilar()
            x.apilar(auxiliar)
        return resultado
    else:
        dato = x.desapilar()
        y.apilar(dato)
        resultado = resultado * dato
        return calcular_producto(x,y,resultado)
    
hola = Pila()
hola.apilar(10)
hola.apilar(20)
hola.apilar(20)
hola.apilar(-1)

print(calcular_producto(hola))