!classDefinition: #CicloReproductivoDeAvispasTest category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
TestCase subclass: #CicloReproductivoDeAvispasTest
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:43:18'!
test01EnElInicioDeLosTiemposHayUnaCantidadDeAvispasVivas

	| unHabitat |
	unHabitat := Habitat conAvispasComeOrugas: 2.	
	self assert: 2 equals: unHabitat cantidadDeAvispasVivas.
	! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:43:26'!
test02EnElInicioDeLosTiemposNoHayHuevosDeAvispas

	| unHabitat |
	unHabitat := Habitat conAvispasComeOrugas: 2.	
	self assert: 0 equals: unHabitat cantidadDeHuevosDeAvispas.! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:43:39'!
test03LasAvispasMuerenAlCambiarDeAño
	| unHabitat |
	unHabitat := Habitat conAvispasComeOrugas: 2.	
	
	unHabitat avanzarUnAño.
	
	self assert: 0 equals: unHabitat cantidadDeAvispasVivas.
	! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:44:52'!
test04AlReproducirseUnaAvispaAlSiguienteAñoGestanUnaAvispaDescendiente
	| unHabitat avispaQueDejaUnHuevo |
	unHabitat := Habitat conAvispasComeOrugas: 2.	
	unHabitat gestarCantidadDeOrugas: 1.
	avispaQueDejaUnHuevo := unHabitat avispas first.
	avispaQueDejaUnHuevo intentarReproducirse.
	
	unHabitat avanzarUnAño.
	
	self assert: 1 equals: unHabitat cantidadDeAvispasVivas.
	! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:47:23'!
test05ReproducirseUnaAvispaAlSiguienteAñoGestanUnaAvispaDescendientePeroNoPuedeGestarNingunaAlOtroAño
	| habitat avispaQueDejaUnaCria |
	habitat := Habitat conAvispasComeOrugas: 2.	
	habitat gestarCantidadDeOrugas: 1.
	avispaQueDejaUnaCria := habitat avispas first.
	avispaQueDejaUnaCria intentarReproducirse.
	
	habitat avanzarUnAño.
	habitat avanzarUnAño.
	
	self assert: 0 equals: habitat cantidadDeAvispasVivas.
	! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:35:59'!
test06AlReproducirseUnaAvispaComeOrugasAlSiguienteAñoGestanUnaDescendienteDeSuFirmaGenetica
	| habitat avispaQueDejaUnHuevo |
	habitat := Habitat conAvispasComeOrugas: 2.	
	habitat gestarCantidadDeOrugas: 1.
	avispaQueDejaUnHuevo := habitat avispas first.
	avispaQueDejaUnHuevo intentarReproducirse.
	
	habitat avanzarUnAño.
	
	self assert: 1 equals: (habitat cantidadDeAvispasVivasCumplanCon: [ : unaAvispa | unaAvispa firmaGenetica = avispaQueDejaUnHuevo firmaGenetica ]).
	! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:37:40'!
test07AlReproducirseUnaAvispaComePolillasAlSiguienteAñoGestanUnaDescendienteDeSuFirmaGenetica
	| habitat avispaQueDejaUnHuevo |
	habitat := Habitat conAvispasComePolillas: 2.	
	habitat gestarCantidadDePolillas: 1.
	avispaQueDejaUnHuevo := habitat avispas first.
	avispaQueDejaUnHuevo intentarReproducirse.
	
	habitat avanzarUnAño.
	
	self assert: 1 equals: (habitat cantidadDeAvispasVivasCumplanCon: [ : unaAvispa | unaAvispa firmaGenetica = avispaQueDejaUnHuevo firmaGenetica ]).
	! !

!CicloReproductivoDeAvispasTest methodsFor: 'tests' stamp: 'JMB 5/20/2022 19:42:22'!
test08AlReproducirseUnaAvispaLadronaAlSiguienteAñoGestanUnaDescendienteDeSuFirmaGenetica
	| habitat avispaQueDejaUnHuevo avispaQueRoba |
	habitat := Habitat conAvispasComeOrugas: 1 ladronas: 	1.
	habitat gestarCantidadDeOrugas: 1.
	avispaQueDejaUnHuevo := (habitat elegirAvispasQueCumplanCon: [: cadaAvispa | cadaAvispa tipo = #tipoComeOrugas]) first.
	avispaQueRoba := (habitat elegirAvispasQueCumplanCon: [: cadaAvispa | cadaAvispa tipo = #tipoLadrona]) first.
	avispaQueDejaUnHuevo intentarReproducirse.
	avispaQueRoba intentarReproducirse.
	
	habitat avanzarUnAño.
	
	self assert: 1 equals: (habitat cantidadDeAvispasVivasCumplanCon: [ : unaAvispa | unaAvispa firmaGenetica = avispaQueRoba firmaGenetica ]).
	! !


!classDefinition: #ReproduccionAvispasTests category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
TestCase subclass: #ReproduccionAvispasTests
	instanceVariableNames: 'habitat avispaAReproducir'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!

!ReproduccionAvispasTests methodsFor: 'avispas come orugas' stamp: 'AT 5/21/2022 17:34:05'!
test01CuandoUnAvispaComeOrugasSeReproducePorPrimeraVezDejaUnHuevo

	avispaAReproducir := self ObtenerUnaAvispaComeOrugasDeUnHabitatconCantidadDeAvispasComeOrugas: 1 yOrugas: 1.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 1 equals: habitat cantidadDeHuevosDeAvispas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come orugas' stamp: 'AT 5/21/2022 17:33:59'!
test02CadaVezQueUnaAvispaComeOrugasSeReproduceDejaUnHuevoMas

	avispaAReproducir := self ObtenerUnaAvispaComeOrugasDeUnHabitatconCantidadDeAvispasComeOrugas: 1 yOrugas: 2.
	avispaAReproducir intentarReproducirse.
	avispaAReproducir intentarReproducirse.
	
	self assert: 2 equals: habitat cantidadDeHuevosDeAvispas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come orugas' stamp: 'AT 5/21/2022 17:33:56'!
test03ParaDejarUnHuevoUnaAvispaComeOrugasReduceLaPoblacionDeUnaOrugaANinguna

	avispaAReproducir := self ObtenerUnaAvispaComeOrugasDeUnHabitatconCantidadDeAvispasComeOrugas: 1 yOrugas: 1.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 0 equals: habitat cantidadDeOrugas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come orugas' stamp: 'AT 5/21/2022 17:34:19'!
test04ParaDejarUnHuevoUnaAvispaComeOrugasDecrementaEnUnoLaPoblacionDeOrugasDelHabitat

	avispaAReproducir := self ObtenerUnaAvispaComeOrugasDeUnHabitatconCantidadDeAvispasComeOrugas: 1 yOrugas: 2.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 1 equals: habitat cantidadDeOrugas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come orugas' stamp: 'AT 5/21/2022 17:34:39'!
test05CuandoNoHayOrugasUnaAvispaComeOrugasNoPuedeDejarHuevos

	avispaAReproducir := self ObtenerUnaAvispaComeOrugasDeUnHabitatconCantidadDeAvispasComeOrugas: 1 yOrugas: 0.
		
	avispaAReproducir intentarReproducirse.
	
	self assert: 0 equals: habitat cantidadDeHuevosDeAvispas.! !


!ReproduccionAvispasTests methodsFor: 'avispas come polillas' stamp: 'AT 5/21/2022 17:10:41'!
ObtenerUnaAvispaComePolillasDeUnHabitatconCantidadDeAvispasComePolillas: comePolillas yOrugas: polillas
	habitat := Habitat conAvispasComePolillas: comePolillas.
	habitat gestarCantidadDePolillas: polillas.
	^((self elegirAvispasComePolillasDe: habitat)first).! !

!ReproduccionAvispasTests methodsFor: 'avispas come polillas' stamp: 'AT 5/21/2022 17:35:03'!
test06CuandoUnaAvispaComePolillasSeReproduceDejaUnHuevo
	
	avispaAReproducir := self ObtenerUnaAvispaComePolillasDeUnHabitatconCantidadDeAvispasComePolillas: 1 yOrugas: 1.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 1 equals: habitat cantidadDeHuevosDeAvispas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come polillas' stamp: 'AT 5/21/2022 17:35:20'!
test07ParaDejarUnHuevoUnaAvispaComePolillasReduceLaPoblacionDeUnaPolillaANinguna

	avispaAReproducir := self ObtenerUnaAvispaComePolillasDeUnHabitatconCantidadDeAvispasComePolillas: 1 yOrugas: 1.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 0 equals: habitat cantidadDePolillas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come polillas' stamp: 'AT 5/21/2022 17:35:35'!
test08ParaDejarUnHuevoUnaAvispaComePolillasDecrementaEnUnoLaPoblacionDePolillasDelHabitat

	avispaAReproducir := self ObtenerUnaAvispaComePolillasDeUnHabitatconCantidadDeAvispasComePolillas: 1 yOrugas: 2.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 1 equals: habitat cantidadDePolillas.! !

!ReproduccionAvispasTests methodsFor: 'avispas come polillas' stamp: 'AT 5/21/2022 17:35:48'!
test09CuandoNoHayPolillasUnaAvispaComePolillasNoPuedeDejarHuevos


	avispaAReproducir := self ObtenerUnaAvispaComePolillasDeUnHabitatconCantidadDeAvispasComePolillas: 1 yOrugas: 0.
	
	avispaAReproducir intentarReproducirse.
	
	self assert: 0 equals: habitat cantidadDeHuevosDeAvispas.! !


!ReproduccionAvispasTests methodsFor: 'firma genetica' stamp: 'JMB 5/20/2022 01:12:57'!
test10CuandoUnaAvispaComeOrugasSeReproduceDejaUnHuevoConSuFirmaGenetica
	| unHabitat unaAvispaAReproducirse |
	unHabitat := Habitat conAvispasComeOrugas: 1.
	unHabitat gestarCantidadDeOrugas: 1.
	unaAvispaAReproducirse := (self elegirAvispasComeOrugasDe: unHabitat) first.
	
	unaAvispaAReproducirse intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaAReproducirse firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'firma genetica' stamp: 'JMB 5/20/2022 01:12:57'!
test11CuandoUnaAvispaComeOrugasAunNoSeReprodujoNoTieneHuevosConSuFirmaGenetica
	| unHabitat unaAvispaAReproducirse |
	unHabitat := Habitat conAvispasComeOrugas: 1.
	unaAvispaAReproducirse := (self elegirAvispasComeOrugasDe: unHabitat) first.
	
	unaAvispaAReproducirse intentarReproducirse.
	
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaAReproducirse firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'firma genetica' stamp: 'JMB 5/20/2022 21:36:24'!
test12CuandoUnaAvispaComePolillasSeReproduceDejaUnHuevoConSuFirmaGenetica
	| unHabitat unaAvispaComePolillas unaAvispaComeOrugas |
	unHabitat := Habitat conAvispasComeOrugas: 1 comePolillas: 1.
	unHabitat gestarCantidadDePolillas: 1.
	unaAvispaComePolillas := (self elegirAvispasComePolillasDe: unHabitat) first.
	unaAvispaComeOrugas := (self elegirAvispasComeOrugasDe: unHabitat) first.
	
	unaAvispaComePolillas intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaComePolillas firmaGenetica).
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaComeOrugas firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'firma genetica' stamp: 'JMB 5/20/2022 01:12:57'!
test13DosAvispasDelMismoTipoDejanHuevosDeLaMismaLineaGenetica
	| unHabitat unaAvispaComeOrugas otraAvispaComeOrugas |
	unHabitat := Habitat conAvispasComeOrugas: 2.
	unHabitat gestarCantidadDeOrugas: 1.
	unaAvispaComeOrugas := (self elegirAvispasComeOrugasDe: unHabitat) first.
	otraAvispaComeOrugas := (self elegirAvispasComeOrugasDe: unHabitat) last.
	
	unaAvispaComeOrugas intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaComeOrugas firmaGenetica).
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: otraAvispaComeOrugas firmaGenetica).! !


!ReproduccionAvispasTests methodsFor: 'avispas ladronas' stamp: 'JMB 5/20/2022 01:14:14'!
test14CuandoUnaAvispaLadronaSeReproduceDejaUnHuevoConSuFirmaGenetica
	| unHabitat unaAvispaASerRobada unaAvispaLadrona |
	unHabitat := Habitat conAvispasComeOrugas: 1 ladronas: 1.
	unHabitat gestarCantidadDeOrugas: 1.
	unaAvispaASerRobada := (self elegirAvispasComeOrugasDe: unHabitat) first.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	unaAvispaASerRobada intentarReproducirse.
	 
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaLadrona firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'avispas ladronas' stamp: 'JMB 5/20/2022 01:14:14'!
test15CuandoUnaAvispaLadronaSeReproduceLeSacaUnHuevoAOtraAvispa
	| unHabitat unaAvispaASerRobada unaAvispaLadrona |
	unHabitat := Habitat conAvispasComeOrugas: 1 ladronas: 1.
	unHabitat gestarCantidadDeOrugas: 1.
	unaAvispaASerRobada := (self elegirAvispasComeOrugasDe: unHabitat) first.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	unaAvispaASerRobada intentarReproducirse.
	 
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaASerRobada firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'avispas ladronas' stamp: 'JMB 5/20/2022 01:14:14'!
test16CuandoUnaAvispaLadronaSeReproduceSoloRobaUnHuevo
	| unHabitat unaAvispaASerRobada unaAvispaLadrona |
	unHabitat := Habitat conAvispasComeOrugas: 1 ladronas: 1.
	unHabitat gestarCantidadDeOrugas: 2.
	unaAvispaASerRobada := (self elegirAvispasComeOrugasDe: unHabitat) first.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	unaAvispaASerRobada intentarReproducirse.
	unaAvispaASerRobada intentarReproducirse.
	 
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaASerRobada firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'avispas ladronas' stamp: 'JMB 5/20/2022 01:14:14'!
test17CuandoUnaAvispaLadronaNoTieneRecursosNoDejaUnHuevo
	| unHabitat unaAvispaLadrona |
	unHabitat := Habitat conAvispasComeOrugas: 1 ladronas: 1.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	 
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaLadrona firmaGenetica).! !


!ReproduccionAvispasTests methodsFor: 'avispas ladronas - selectivas' stamp: 'JMB 5/20/2022 01:14:14'!
test18CuandoUnaAvispaLadronaSeReproduceRobaHuevosDeVariasAvispas
	| unHabitat unaAvispaASerRobada unaAvispaLadrona otraAvispaASerRobada |
	unHabitat := Habitat conAvispasComeOrugas: 1 comePolillas: 1 ladronas: 1.
	unHabitat gestarCantidadDeOrugas: 1.
	unHabitat gestarCantidadDePolillas: 1.
	unaAvispaASerRobada := (self elegirAvispasComeOrugasDe: unHabitat) first.
	otraAvispaASerRobada := (self elegirAvispasComePolillasDe: unHabitat) first.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	unaAvispaASerRobada intentarReproducirse.
	otraAvispaASerRobada intentarReproducirse.
	unaAvispaLadrona intentarReproducirse.
	
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaASerRobada firmaGenetica).
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: otraAvispaASerRobada firmaGenetica).
	self assert: 2 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaLadrona firmaGenetica).
	! !

!ReproduccionAvispasTests methodsFor: 'avispas ladronas - selectivas' stamp: 'JMB 5/20/2022 01:14:14'!
test19CuandoUnaAvispaLadronaSeReproduceNoVuelveARobarDeLaUltimaLineaGeneticaQueYaHaRobado
	| unHabitat unaAvispaASerRobada unaAvispaLadrona |
	unHabitat := Habitat conAvispasComeOrugas: 1 comePolillas: 0 ladronas: 1.
	unHabitat gestarCantidadDeOrugas: 2.
	unaAvispaASerRobada := (self elegirAvispasComeOrugasDe: unHabitat) first.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	unaAvispaASerRobada intentarReproducirse.
	unaAvispaASerRobada intentarReproducirse.
	unaAvispaLadrona intentarReproducirse. 
	
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaLadrona firmaGenetica).
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaASerRobada firmaGenetica).! !

!ReproduccionAvispasTests methodsFor: 'avispas ladronas - selectivas' stamp: 'JMB 5/20/2022 01:14:14'!
test20CuandoUnaAvispaLadronaSeReproduceNoRobaHuevosDeNingunaFirmaGeneticaALaQueLeHayaRobadoPreviamente
	| unHabitat unaAvispaASerRobada unaAvispaLadrona otraAvispaASerRobada |
	unHabitat := Habitat conAvispasComeOrugas: 1 comePolillas: 1 ladronas: 1.
	unHabitat gestarCantidadDeOrugas: 2.
	unHabitat gestarCantidadDePolillas: 2.
	unaAvispaASerRobada := (self elegirAvispasComeOrugasDe: unHabitat) first.
	otraAvispaASerRobada := (self elegirAvispasComePolillasDe: unHabitat) first.
	unaAvispaLadrona := (self elegirAvispasLadronasDe: unHabitat) first.
	unaAvispaASerRobada intentarReproducirse.
	unaAvispaASerRobada intentarReproducirse.
	otraAvispaASerRobada intentarReproducirse.
	unaAvispaLadrona intentarReproducirse.
	unaAvispaLadrona intentarReproducirse.
	
	unaAvispaLadrona intentarReproducirse.
	
	self assert: 1 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaASerRobada firmaGenetica).
	self assert: 0 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: otraAvispaASerRobada firmaGenetica).
	self assert: 2 equals: (unHabitat cantidadDeHuevosConLaFirmaGenetica: unaAvispaLadrona firmaGenetica).
	! !


!ReproduccionAvispasTests methodsFor: 'avispas' stamp: 'AT 5/21/2022 17:06:54'!
ObtenerUnaAvispaComeOrugasDeUnHabitatconCantidadDeAvispasComeOrugas: comeOrugas yOrugas: orugas
	habitat := Habitat conAvispasComeOrugas: comeOrugas.
	habitat gestarCantidadDeOrugas: orugas.
	^((self elegirAvispasComeOrugasDe: habitat)first).

	! !

!ReproduccionAvispasTests methodsFor: 'avispas' stamp: 'JMB 5/20/2022 19:24:17'!
elegirAvispasComeOrugasDe: unHabitat

	^ unHabitat elegirAvispasQueCumplanCon: [: cadaAvispa | cadaAvispa tipo = #tipoComeOrugas]! !

!ReproduccionAvispasTests methodsFor: 'avispas' stamp: 'JMB 5/20/2022 19:24:24'!
elegirAvispasComePolillasDe: unHabitat

	^ unHabitat elegirAvispasQueCumplanCon: [: cadaAvispa | cadaAvispa tipo = #tipoComePolillas]! !

!ReproduccionAvispasTests methodsFor: 'avispas' stamp: 'JMB 5/20/2022 19:24:32'!
elegirAvispasLadronasDe: unHabitat

	^ unHabitat elegirAvispasQueCumplanCon: [: cadaAvispa | cadaAvispa tipo = #tipoLadrona]! !


!classDefinition: #Avispa category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Object subclass: #Avispa
	instanceVariableNames: 'habitat tipo coleccionDeFirmas'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!


!Avispa methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:26:10'!
firmaGenetica
	^self subclassResponsibility.
	! !

!Avispa methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:28:45'!
intentarReproducirse
	^self subclassResponsibility.! !

!Avispa methodsFor: 'as yet unclassified' stamp: 'JMB 5/18/2022 10:28:06'!
tipo
	^tipo! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'Avispa class' category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Avispa class
	instanceVariableNames: ''!

!Avispa class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 16:16:49'!
comeOrugasEnHabitat: unHabitat 
	^ComeOrugas new initializeEn: unHabitat.! !

!Avispa class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 16:17:03'!
comePolillasEnHabitat: unHabitat 
	^ComePolillas new initializeEn: unHabitat.! !

!Avispa class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 17:27:13'!
deFirma: unaFirma enHabitat: unHabitat
	
	^((self subclasses detect: [:subclase | subclase susAvispasTienenEstaFirma: unaFirma]) new )initializeEn: unHabitat.! !

!Avispa class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 16:17:17'!
ladronaEnHabitat: unHabitat 
	^Ladrona new initializeEn: unHabitat.! !


!classDefinition: #ComeOrugas category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Avispa subclass: #ComeOrugas
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!

!ComeOrugas methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:18:08'!
firmaGenetica
	 ^ #'come-orugas'.! !

!ComeOrugas methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:28:40'!
initializeEn: unHabitat
	tipo := #tipoComeOrugas.
	habitat := unHabitat.
	coleccionDeFirmas := OrderedCollection with: self firmaGenetica.! !

!ComeOrugas methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:20:32'!
intentarReproducirse
	(habitat tieneOrugas) ifTrue: [
		habitat tomarUnaOruga.
		habitat dejarUnHuevoDeAvispa: self.
	].! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'ComeOrugas class' category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
ComeOrugas class
	instanceVariableNames: ''!

!ComeOrugas class methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:19:48'!
firmaGenetica
	 ^ #'come-orugas'.! !

!ComeOrugas class methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:22:50'!
susAvispasTienenEstaFirma: unaFirma
	^(self firmaGenetica  = unaFirma).! !


!classDefinition: #ComePolillas category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Avispa subclass: #ComePolillas
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!

!ComePolillas methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:18:29'!
firmaGenetica
	^ #'come-polillas'.! !

!ComePolillas methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:29:02'!
initializeEn: unHabitat
	tipo := #tipoComePolillas.
	habitat := unHabitat.
	coleccionDeFirmas := OrderedCollection with: self firmaGenetica.! !

!ComePolillas methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:20:57'!
intentarReproducirse
	(habitat tienePolillas) ifTrue: [
		habitat tomarUnaPolilla.
		habitat dejarUnHuevoDeAvispa: self.	
	].! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'ComePolillas class' category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
ComePolillas class
	instanceVariableNames: ''!

!ComePolillas class methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:20:03'!
firmaGenetica
	^ #'come-polillas'.! !

!ComePolillas class methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:23:02'!
susAvispasTienenEstaFirma: unaFirma
	^(self firmaGenetica  = unaFirma).! !


!classDefinition: #Ladrona category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Avispa subclass: #Ladrona
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!

!Ladrona methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 16:18:49'!
firmaGenetica
	^ #ladrona.! !

!Ladrona methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:28:50'!
initializeEn: unHabitat
	tipo := #tipoLadrona.
	habitat := unHabitat.
	coleccionDeFirmas := OrderedCollection with: self firmaGenetica.! !

!Ladrona methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:29:58'!
intentarReproducirse
	| firmaRobada |
	(habitat tieneHuevosDeAvispasQueNoSeanDe: coleccionDeFirmas) ifTrue: [
		firmaRobada := habitat robarUnHuevoQueNoSeaDe: coleccionDeFirmas .
		habitat dejarUnHuevoDeAvispa: self.
		coleccionDeFirmas add: firmaRobada.
	].! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'Ladrona class' category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Ladrona class
	instanceVariableNames: ''!

!Ladrona class methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:20:19'!
firmaGenetica
	^ #ladrona.! !

!Ladrona class methodsFor: 'as yet unclassified' stamp: 'AT 5/21/2022 17:23:10'!
susAvispasTienenEstaFirma: unaFirma
	^(self firmaGenetica  = unaFirma).! !


!classDefinition: #Habitat category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Object subclass: #Habitat
	instanceVariableNames: 'avispas cantidadDeOrugas cantidadDePolillas cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!

!Habitat methodsFor: 'initialization' stamp: 'JMB 5/20/2022 01:07:16'!
initializeConAvispas: unasAvispasIniciales
	cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica := Dictionary new.
	cantidadDeOrugas := 0.
	cantidadDePolillas := 0.
	avispas := unasAvispasIniciales! !


!Habitat methodsFor: 'avispas' stamp: 'JMB 5/20/2022 01:09:25'!
avispas
	^ avispas! !

!Habitat methodsFor: 'avispas' stamp: 'JMB 5/17/2022 21:13:53'!
cantidadDeAvispasVivas
	^ avispas size! !

!Habitat methodsFor: 'avispas' stamp: 'JMB 5/20/2022 19:32:35'!
cantidadDeAvispasVivasCumplanCon: bloque 
	^ (self elegirAvispasQueCumplanCon: bloque) size! !

!Habitat methodsFor: 'avispas' stamp: 'JMB 5/20/2022 01:09:01'!
elegirAvispasQueCumplanCon: bloque 
	| indice seleccion avispa |
	seleccion := OrderedCollection new.
	indice := 1.
	[ indice <= avispas size] whileTrue: [
		avispa := avispas at: indice.
		(bloque value: avispa) ifTrue: [
			seleccion add: avispa.
		].
		indice := indice + 1.		
	].
	^ seleccion	! !


!Habitat methodsFor: 'huevos de avispas' stamp: 'JMB 5/18/2022 12:05:53'!
cantidadDeHuevosConLaFirmaGenetica: unaFirmaGenetica
	^ cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica at: unaFirmaGenetica ifAbsent: [ 0 ]! !

!Habitat methodsFor: 'huevos de avispas' stamp: 'JMB 5/18/2022 12:14:19'!
cantidadDeHuevosDeAvispas
	^ cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica values sum: [ : unaCantidadDeHuevos | unaCantidadDeHuevos ] ifEmpty: [ 0 ]! !

!Habitat methodsFor: 'huevos de avispas' stamp: 'JMB 5/18/2022 16:40:25'!
dejarUnHuevoDeAvispa: unaAvispaAAovar
	| cantidadDeHuevos |
	cantidadDeHuevos := self cantidadDeHuevosConLaFirmaGenetica: unaAvispaAAovar firmaGenetica.
	self contabilizar: cantidadDeHuevos + 1 a: unaAvispaAAovar firmaGenetica.! !

!Habitat methodsFor: 'huevos de avispas' stamp: 'JMB 5/18/2022 22:33:05'!
robarUnHuevoQueNoSeaDe: firmasGeneticasExcluidas
	| cantidadDeHuevos unaFirmaGeneticaARobar |
	unaFirmaGeneticaARobar := self firmaGeneticaARobarQueNoSea: firmasGeneticasExcluidas.
	cantidadDeHuevos := self cantidadDeHuevosConLaFirmaGenetica: unaFirmaGeneticaARobar.
	self contabilizar: cantidadDeHuevos - 1 a: unaFirmaGeneticaARobar.
	^ unaFirmaGeneticaARobar! !

!Habitat methodsFor: 'huevos de avispas' stamp: 'JMB 5/18/2022 22:40:38'!
tieneHuevosDeAvispasQueNoSeanDe: unasFirmasGeneticas

	| cantidad firmaGenetica indice |
	cantidad := 0.
	indice := 1.
	[ indice <= unasFirmasGeneticas size] whileTrue: [
		firmaGenetica := unasFirmasGeneticas at: indice.
		cantidad := cantidad + (self cantidadDeHuevosConLaFirmaGenetica: firmaGenetica).
		indice := indice + 1.		
	].
	
	^ self cantidadDeHuevosDeAvispas > cantidad! !


!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 16:41:14'!
cantidadDeOrugas
	^ cantidadDeOrugas! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 11:07:25'!
cantidadDePolillas
	^ cantidadDePolillas! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 09:57:44'!
gestarCantidadDeOrugas: unaCantidadDeOrugasAGestar 
	cantidadDeOrugas := cantidadDeOrugas + unaCantidadDeOrugasAGestar ! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 11:07:45'!
gestarCantidadDePolillas: unaCantidadDePolillasAGestar 
	cantidadDePolillas := cantidadDePolillas + unaCantidadDePolillasAGestar! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 10:06:37'!
tieneOrugas
	^ cantidadDeOrugas > 0! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 11:18:20'!
tienePolillas
	^ cantidadDePolillas > 0! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 09:59:06'!
tomarUnaOruga
	cantidadDeOrugas := cantidadDeOrugas - 1! !

!Habitat methodsFor: 'alimentos de las avispas' stamp: 'JMB 5/18/2022 11:09:15'!
tomarUnaPolilla
	cantidadDePolillas := cantidadDePolillas - 1! !


!Habitat methodsFor: 'ciclo' stamp: 'JMB 5/20/2022 00:14:39'!
avanzarUnAño
	| avispasNuevas cantidad |
	avispasNuevas := OrderedCollection new.
	cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica keys do: [ : unaFirmaGenetica |
		cantidad := 		cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica at: unaFirmaGenetica.
		cantidad timesRepeat: [
			avispasNuevas add: (self nuevaAvispaConFirma: unaFirmaGenetica).
		].
	].
	avispas := avispasNuevas.
	cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica := Dictionary new.! !


!Habitat methodsFor: 'privados' stamp: 'JMB 5/18/2022 16:38:08'!
contabilizar: unaCantidadDeHuevos a: unaFirmaGenetica
	cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica at: unaFirmaGenetica put: unaCantidadDeHuevos! !

!Habitat methodsFor: 'privados' stamp: 'AT 5/21/2022 16:27:47'!
crearArrayConCantidadDeAvispaComeOrugas: comeOrugas cantidadComePolillas: comePolillas cantidadLadrona: ladronas
	
	| unasAvispas |
	unasAvispas := OrderedCollection  new.
	( comeOrugas > 0) ifTrue: [unasAvispas addAll: ((1 to: comeOrugas) collect: [ : each | Avispa comeOrugasEnHabitat: self])].
	(comePolillas > 0 ) ifTrue: [unasAvispas addAll: ((1 to: comePolillas) collect: [ : each | Avispa comePolillasEnHabitat: self])].
	(ladronas > 0 ) ifTrue: [unasAvispas addAll: ((1 to: ladronas) collect: [ : each | Avispa ladronaEnHabitat: self])].
	^unasAvispas.
	! !

!Habitat methodsFor: 'privados' stamp: 'JMB 5/18/2022 22:28:47'!
firmaGeneticaARobarQueNoSea: firmasGeneticasExcluidas
	
	| firmasConHuevosQueNoSonFirmaGeneticaExcluida |
	firmasConHuevosQueNoSonFirmaGeneticaExcluida := cantidadDeHuevosDeAvispasYSuAlimentoPorLineaGenetica keys select: [:firma | 
		(firmasGeneticasExcluidas includes: firma) not and: [(self cantidadDeHuevosConLaFirmaGenetica: firma) > 0]].
	^ firmasConHuevosQueNoSonFirmaGeneticaExcluida first! !

!Habitat methodsFor: 'privados' stamp: 'AT 5/21/2022 17:26:05'!
nuevaAvispaConFirma: unaFirmaGenetica
	
	^Avispa deFirma: unaFirmaGenetica enHabitat: self.
	"unaFirmaGenetica = #'come-orugas' ifTrue: [ ^ Avispa comeOrugasEnHabitat: self].
	unaFirmaGenetica = #'come-polillas' ifTrue: [ ^ Avispa comePolillasEnHabitat: self].	
	unaFirmaGenetica = #ladrona ifTrue: [ ^ Avispa ladronaEnHabitat: self].
	
	self error: 'La firma genetica de avispa no es valida'"! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'Habitat class' category: 'AlgoIII-2022-1C-1Parcial-AvispasYAbejas-P3'!
Habitat class
	instanceVariableNames: ''!

!Habitat class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 17:40:18'!
conAvispasComeOrugas: unaCantidadDeAvispasComeOrugas
	| unasAvispas habitat |
	habitat := self new.
	unasAvispas := habitat crearArrayConCantidadDeAvispaComeOrugas:  unaCantidadDeAvispasComeOrugas cantidadComePolillas:  0 cantidadLadrona: 0.
	^habitat initializeConAvispas: unasAvispas  ! !

!Habitat class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 16:36:11'!
conAvispasComeOrugas: unaCantidadDeAvispasComeOrugas comePolillas: unaCantidadDeAvispasComePolillas 
	| unasAvispas habitat |
	habitat := self new.
	unasAvispas := habitat crearArrayConCantidadDeAvispaComeOrugas: unaCantidadDeAvispasComeOrugas cantidadComePolillas: 	unaCantidadDeAvispasComePolillas 	cantidadLadrona: 0.
	^habitat initializeConAvispas: unasAvispas.! !

!Habitat class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 15:52:22'!
conAvispasComeOrugas: unaCantidadDeAvispasComeOrugas comePolillas: unaCantidadDeAvispasComePolillas ladronas: unaCantidadDeAvispasLadronas 
	| unasAvispas habitat |
	habitat := self new.
	unasAvispas := habitat crearArrayConCantidadDeAvispaComeOrugas:unaCantidadDeAvispasComeOrugas  	cantidadComePolillas:unaCantidadDeAvispasComePolillas cantidadLadrona: unaCantidadDeAvispasLadronas.
	^habitat initializeConAvispas: unasAvispas ! !

!Habitat class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 15:53:09'!
conAvispasComeOrugas: unaCantidadDeAvispasComeOrugas ladronas: unaCantidadDeAvispasLadronas 
	| unasAvispas habitat |
	habitat := self new.
	unasAvispas := habitat crearArrayConCantidadDeAvispaComeOrugas: unaCantidadDeAvispasComeOrugas cantidadComePolillas: 0 cantidadLadrona: 	unaCantidadDeAvispasLadronas.
	^habitat initializeConAvispas: unasAvispas! !

!Habitat class methodsFor: 'instance creation' stamp: 'AT 5/21/2022 15:54:54'!
conAvispasComePolillas: unaCantidadDeAvispasComePolillas
	| unasAvispas habitat |
	habitat := self new.
	unasAvispas := habitat crearArrayConCantidadDeAvispaComeOrugas: 0 cantidadComePolillas: unaCantidadDeAvispasComePolillas  cantidadLadrona: 0.
	^habitat initializeConAvispas: unasAvispas ! !
