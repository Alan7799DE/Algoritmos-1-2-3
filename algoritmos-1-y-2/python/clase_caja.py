class Caja:
    
    def __init__(self,dic):
        self.dic = dic
        for e in dic:
            if e not in (1,2,5,10,20,50,100,200,500,1000):
                raise ValueError(" denominacion {} no permitida".format(e))
    
    def agregar(self,dic):
        for e in dic:
            if e not in (1,2,5,10,20,50,100,200,500,1000):
                raise ValueError(" denominacion {} no permitida".format(e))
        for e in dic:
            if e in self.dic:
                self.dic[e] = self.dic[e] + dic[e]
            else:
                self.dic[e] = dic[e]
                
    def quitar(self, dic):
        for e in dic:
            if e not in self.dic:
                raise ValueError("Esta denominacion,{}, no se encuentra en la caja".format(e))
            if dic[e] > self.dic[e]:
                raise ValueError("No hay tantos billetes de {} denominacion".format(e))
            else:
                for e in dic:
                    self.dic[e] = self.dic[e] - dic[e]
                    
                            
    def __str__(self):
        return "caja({})".format(self.dic)
                
x = Caja({10: 200, 50: 100})
x.agregar({1000:20})
x.quitar({1000:10})
print(x)

        

    
