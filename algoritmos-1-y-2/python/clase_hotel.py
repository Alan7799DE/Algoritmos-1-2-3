def validar_numero(valor):
    "Si el valor es numérico, lo devuelve. En caso contrario lanza TypeError."
    if not isinstance(valor, (int, float, complex)):
        raise TypeError("{} no es un valor numérico".format(valor))
    return valor

def validar_precio(precio):
    if valor <= 0:
        raise TypeError("el precio no puede ser 0 o inferior")
    return valor

def validar_cadena_no_vacia(cadena):
    if cadena == "":
        raise TypeError("{} no puede ser una cadena vacia".format(cadena))
    
class Hotel:
    def __init__(nombre, ubicación, puntaje, precio):
        self.nombre = validar_cadena_no_vacia(nombre)
        self.ubicacion = validar_cadena_no_vacia(ubicacion)
        self.puntaje = validar_numero(puntaje)
        self.precio = validar_precio(precio)
    
    def __str__(self):
        print("{}-{}-{}-{}".format(self.nombre,self.ubicacion,self.puntaje,self.precio))
        
    def calcular_calidad_precio(self):
        return (10*(self.puntaje**2))/self.precio
    
    def cual_es_mejor(self,otro):
        if calcular_calidad_precio(self) > calcular_calidad_precio(otro):
            print("{} es mejor que {}".format(self,otro))
    
    def __lt__(self,otro):
        return calcular_calidad_precio(self) < calcular_calidad_precio(otro)
    
    def __gt__(self,otro):
        return calcular_calidad_precio(self) > calcular_calidad_precio(otro)
    
            
        
            
    
        
        
        
