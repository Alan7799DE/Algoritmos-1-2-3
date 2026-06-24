class Nodo:
    
    def __init__(self, x = None, y = None):
        
        self.dato = x
        self.prox = y
        
    def __str__(self):
        return "Nodo({},{})".format(self.dato,self.prox)
    
class ListaEnlazada:
    
    def __init__(self,prim = None):
        
        self.prim = prim
        
    def __str__(self):
        if self.prim == None:
            return "[]"
        anterior = self.prim
        actual = anterior.prox
        lista = []
        lista.append(anterior.dato)
        while anterior.prox != None:
            lista.append(actual.dato)
            anterior = actual
            actual = actual.prox
        return "ListaEnlazada{}".format(lista)
            
    def pop(self,pos):
        if pos > largo(self) or largo(self) + pos < 0:
            raise IndexError("la pos se encuentra fuera de la lista")
        if pos == 0 or largo(self) + pos == 0 :
            dato = self.prim.dato
            self.prim = self.prim.prox
            return dato
        if pos > 0 and pos < largo(self):
            anterior = self.prim
            actual = self.prim.prox
            siguiente = actual.prox
            for _ in range(0,pos-1):
                anterior = actual
                actual = siguiente
                siguiente = actual.prox
            dato = actual.dato
            anterior.prox = actual.prox
            return dato
        if pos < 0 and largo(self) + pos > 0:
            anterior = self.prim
            actual = self.prim.prox
            siguente = actual.prox
            for _ in range(0,largo(self) + pos):
                anterior = actual
                actual = siguiente
                siguiente = actual.prox
            dato = actual.dato
            anterior.prox = siguiente
            return dato
        
    def remove(self,x):
        if self.prim == None:
            raise ValueError
        if self.prim.dato == x:
            self.prim == self.prim.prox
        anterior = self.prim
        actual = anterior.prox
        while actual != None and actual.dato != x:
            anterior = actual
            actual = actual.prox
        if actual == None:
            raise ValueError("el valor {} no se encuentra en la lista".format(x))
        if actual.dato == x:
            anterior.prox = actual.prox
            
    def duplicar(self,x):
        anterior = self.prim
        actual = anterior.prox
        if self.prim.dato == x:
            self.prim = Nodo(x)
            self.prim.prox = anterior
            actual = anterior.prox
            
        while actual != None:
            if actual.dato == x:
                nuevo = Nodo(x)
                siguiente = actual.prox
                anterior.prox = actual
                actual.prox = nuevo
                nuevo.prox = siguiente
                anterior = nuevo
                actual = siguiente
            else:
                anterior = actual
                actual = actual.prox
                
    def filter(self,funcion):
        datos = []
        if self.prim == None:
            return ListaEnlazada()
        if funcion(self.prim.dato):
            datos.append(Nodo(self.prim.dato))
        else:
            anterior = self.prim
            actual = anterior.prox
            while actual != None:
                if funcion(actual.dato):
                    datos.append(Nodo(actual.dato))
                anterior = actual
                actual = actual.prox
        if len(datos) == 0:
            return ListaEnlazada()
        for i in range(0,len(datos)-1):
            datos[i].prox = datos[i+1]
        return ListaEnlazada(datos[0])
    
    def invertir(self):
        datos = []
        if self.prim == None:
            return ListaEnlazada()
        else:
            anterior = self.prim
            actual = anterior.prox
            datos.append(Nodo(anterior.dato))
            while actual != None:
                datos.append(Nodo(actual.dato))
                anterior = actual
                actual = anterior.prox
        datos = datos[::-1]
        for i in range(0,len(datos)-1):
            datos[i].prox = datos[i+1]
        return ListaEnlazada(datos[0])
            
    def slice(self,inicio,fin):
        contador = 1
        x = ListaEnlazada()
        anterior = self.prim
        actual = anterior.prox
        while contador != fin:
            anterior = actual
            actual = actual.prox
            contador += 1
        x.prim = self.prim
        self.prim = None
        anterior.prox = None
        return x
    
    def swap(self,n1,n2):
        if self.prim == None:
            raise IndexError("la posicion no existe ya que la lista esta vacia")
        contador = 0
        anterior = self.prim
        actual = anterior.prox
        x = 0
        y = 0
        while actual != None:
            if contador == n1:
                x = anterior.dato
            if contador == n2:
                y = anterior.dato
            contador += 1
            anterior = actual
            actual = actual.prox
        contador = 0
        anterior = self.prim
        actual = anterior.prox
        while actual != None:
            if contador == n1:
                anterior.dato = y
            if contador == n2:
                anterior.dato = x
            anterior = actual
            actual = actual.prox
            contador += 1
            
            
#    def aeiou(self):
#        if self.prim == None:
#            raise ValueError("la lista no contiene ningun elemento")
#        if 
#        anterior = self.prim
#        actual = anterior.prox
#        while actual != None:
#            anterior.dato = anterior.dato + actual.dato
#            anterior.prox = actual.prox
#            actual.prox = None
#            anterior = self.prim
#            actual = self.prim.prox
            
            
            
    def eliminar_posicion(self,lista):
        contador = 0
        if self.prim == None:
            raise ValueError("la lista se encuentra vacia")
        anterior = self.prim
        actual = self.prim.prox
        if 0 in lista:
            anterior = self.prim.prox
            actual = anterior.prox
            contador += 2
        for i in range(0,len(lista)):
            while actual != None:
                if contador == lista[i]:
                    anterior.prox = actual.prox
                    actual.prox = None
                    actual = anterior.prox
                    contador += 2
                    break
                else:
                    anterior = actual
                    actual = actual.prox
                    contador += 1
    
    def downsample(self,k):
        
        if self.prim == None:
            raise ValueError("La lista se encuentra vacia")
        if k == 0 or k ==1:
            self.prim == None
            
        contador = 0
        anterior = self.prim
        actual = anterior.prox
        nodo_resultado = self.prim
        
        while actual != None:
            if contador == k:
                anterior.prox = actual
                anterior = nodo_resultado
                nodo_resultado.prox = actual
                anterior = nodo_resultado
                actual = anterior.prox
                contador = 1
            else:
                contador += 1
                anterior = actual
                actual = actual.prox
                
                
                
                
                
            
                
            
            
        
                
        
        
                
                
                
            
            
            
        
                
                
def largo(self):
    contador = 0
    if self.prim == None:
        return contador
    actual = self.prim
    while actual != None:
        contador += 1
        actual = actual.prox
    return contador

def funcion_para_ej(entero):
    if entero >= 0:
        return True
    return False
n8 = Nodo(8)
n7 = Nodo(7,n8)
n6 = Nodo(6,n7)
n5 = Nodo(5,n6)
n4 = Nodo(4,n5)
n3 = Nodo(3,n4)
n2 = Nodo(2,n3)
n1 = Nodo(1,n2)

x = ListaEnlazada(n1)

x.downsample(3)
print(x)


        