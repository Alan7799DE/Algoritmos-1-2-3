class Nodo:
    
    def __init__(self, dato = None, prox = None):
        
        self.dato = dato
        self.prox = prox

class LE:
    
    def __init__(self):
        
        self.prim = None
        
def es_multiplo(i,k):
    if type(i/k) is int:
        return True
    return False
        
        

def downsample(self, k):
    anterior = self.primero
    actual = anterior.prox
    siguiente = actual.prox
    while actual != None:
        for i in range(0,k):
            actual = siguiente
            siguiente = siguiente.prox
        anterior.prox = actual
        actual = siguiente        
    
    
            
            
        




        
    
                
            
            
            
                    
    