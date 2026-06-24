class Pila:
    
    def __init__(self):
        self.items = []
        
    def apilar(self,x):
        self.items.append(x)
        
    def desapilar(self):
        if self.esta_vacia():
            raise ValueError("La pila esta vacia")
        return self.items.pop()
    
    def esta_vacia(self):
        return len(self.items) == 0
    
    def ver_tope(self):
        return self.items[-1]