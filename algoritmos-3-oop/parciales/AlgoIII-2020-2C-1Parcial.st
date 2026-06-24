!classDefinition: #CoffeeShopTest category: 'AlgoIII-2020-2C-1Parcial'!
TestCase subclass: #CoffeeShopTest
	instanceVariableNames: 'billGates adaLovelace alanKay salesSystem'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!CoffeeShopTest methodsFor: 'setUp/tearDown' stamp: 'AT 5/20/2022 18:41:50'!
setUp

	adaLovelace := GoldCustomer named: 'Ada Lovelace'.
	alanKay := SilverCustomer named: 'Alan Kay'.
	billGates := NormalCustomer named: 'Bill Gates'.! !


!CoffeeShopTest methodsFor: 'test objects' stamp: 'AT 5/20/2022 18:56:26'!
combo1

	^Combo1.! !

!CoffeeShopTest methodsFor: 'test objects' stamp: 'AT 5/20/2022 18:56:29'!
combo2

	^Combo2.! !


!CoffeeShopTest methodsFor: 'tests - sales' stamp: 'LL 9/22/2020 21:41:51'!
test01ThereAreNoSalesWhenSalesSystemIsCreated

	salesSystem := CoffeeShopSalesSystem new.

	self assert: (salesSystem salesMadeTo: adaLovelace) isEmpty! !

!CoffeeShopTest methodsFor: 'tests - sales' stamp: 'AT 5/20/2022 18:55:37'!
test02CanQuerySalesByCustomer

	| salesToAdaLovelace |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo1.
	
	salesToAdaLovelace := salesSystem salesMadeTo: adaLovelace.
	self assert: 1 equals: salesToAdaLovelace size.
	self assert: 1 equals: (salesToAdaLovelace count: [ :aProduct | aProduct = self combo1 ])! !

!CoffeeShopTest methodsFor: 'tests - sales' stamp: 'JMB 11/17/2020 21:07:40'!
test03SalesAreDistinguishedByCustomer

	| salesToAdaLovelace salesToAlanKay |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo1.
	salesSystem registerSaleTo: adaLovelace of: self combo1.
	salesSystem registerSaleTo: alanKay of: self combo2.

	salesToAdaLovelace := salesSystem salesMadeTo: adaLovelace.
	self assert: 2 equals: salesToAdaLovelace size.
	self assert: 2 equals: (salesToAdaLovelace count: [ :aProduct | aProduct = self combo1 ]).

	salesToAlanKay := salesSystem salesMadeTo: alanKay.
	self assert: 1 equals: salesToAlanKay size.
	self assert: 1 equals: (salesToAlanKay  count: [ :aProduct | aProduct = self combo2 ])! !


!CoffeeShopTest methodsFor: 'tests - volume sold' stamp: 'LL 9/22/2020 21:41:51'!
test04VolumeSoldToCustomerIsZeroWhenCustomerHasNoSaleRegistered

	| volumeSoldToCustomer |

	salesSystem := CoffeeShopSalesSystem new.

	volumeSoldToCustomer := salesSystem volumeSoldTo: adaLovelace.

	self assert: 0*milliliter equals: volumeSoldToCustomer! !

!CoffeeShopTest methodsFor: 'tests - volume sold' stamp: 'LL 9/22/2020 21:46:19'!
test05VolumeIs_250_WhenOnlyCombo1WasSoldToCustomer

	| volumeSoldToCustomer |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo1.

	volumeSoldToCustomer := salesSystem volumeSoldTo: adaLovelace.

	self assert: 250*milliliter equals: volumeSoldToCustomer ! !

!CoffeeShopTest methodsFor: 'tests - volume sold' stamp: 'LL 9/22/2020 21:46:07'!
test06VolumeIs_100_WhenOnlyCombo2WasSoldToCustomer

	| volumeSoldToCustomer |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo2.

	volumeSoldToCustomer := salesSystem volumeSoldTo: adaLovelace.

	self assert: 100*milliliter equals: volumeSoldToCustomer ! !

!CoffeeShopTest methodsFor: 'tests - volume sold' stamp: 'AT 5/20/2022 19:02:35'!
test07VolumeSoldToCustomerIsTheSumOfAllSoldProducts

	| volumeSoldToCustomer |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo1.
	salesSystem registerSaleTo: adaLovelace of: self combo2.

	volumeSoldToCustomer := salesSystem volumeSoldTo: adaLovelace.

	self assert: (250*milliliter)+(100*milliliter) equals: volumeSoldToCustomer ! !


!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'AT 5/20/2022 20:11:56'!
test08NoRewardExpectedWhenCustomerHasNotBuyAnything

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem rewardOf: adaLovelace ifNone: [ ^self ].
	self failWith: 'No reward expected when customer has not buy anything'! !

!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'LL 9/22/2020 21:41:51'!
test09GoldCustomerGetsRewardedWithOneCombo2With50PercentItsPriceWhenRule1Holds

	| adaLovelaceReward |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo1.
	salesSystem registerSaleTo: adaLovelace of: self combo2.

	adaLovelaceReward := salesSystem rewardOf: adaLovelace ifNone: [ self fail ].

	self assert: 1 equals: adaLovelaceReward quantity.
	self assert: adaLovelaceReward isForCombo2.
	self assert: 60*peso equals: adaLovelaceReward price.
! !

!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'LL 9/22/2020 21:41:51'!
test10SilverCustomerGetsRewardedWithOneCombo2With75PercentItsPriceWhenRule1Holds

	| alaKayReward |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: alanKay of: self combo1.
	salesSystem registerSaleTo: alanKay of: self combo2.

	alaKayReward := salesSystem rewardOf: alanKay ifNone: [ self fail ].

	self assert: 1 equals: alaKayReward quantity.
	self assert: alaKayReward isForCombo2.
	self assert: 120*3/4*peso equals: alaKayReward price.
! !

!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'LL 9/22/2020 21:41:51'!
test11NormalCustomerGetsRewardedWithOneCombo2With90PercentItsPriceWhenRule1Holds

	| billGatesReward |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: billGates of: self combo1.
	salesSystem registerSaleTo: billGates of: self combo2.

	billGatesReward := salesSystem rewardOf: billGates ifNone: [ self fail ].

	self assert: 1 equals: billGatesReward quantity.
	self assert: billGatesReward isForCombo2.
	self assert: 120*9/10*peso equals: billGatesReward price.
! !

!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'LL 9/22/2020 21:41:51'!
test12GoldCustomerGetsRewardedWithOneCombo1At75PesosWhenRule2Holds

	| adaLovelaceReward |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: adaLovelace of: self combo1.
	salesSystem registerSaleTo: adaLovelace of: self combo1.
	salesSystem registerSaleTo: adaLovelace of: self combo2.

	adaLovelaceReward := salesSystem rewardOf: adaLovelace ifNone: [ self fail ].

	self assert: 2 equals: adaLovelaceReward quantity.
	self assert: adaLovelaceReward isForCombo1.
	self assert: 75*peso equals: adaLovelaceReward price.
! !

!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'LL 9/22/2020 21:41:51'!
test13SilverCustomerGetsRewardedWithOneCombo1At83PesosWhenRule2Holds

	| alanKayReward |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: alanKay of: self combo1.
	salesSystem registerSaleTo: alanKay of: self combo1.
	salesSystem registerSaleTo: alanKay of: self combo2.

	alanKayReward := salesSystem rewardOf: alanKay ifNone: [ self fail ].

	self assert: 2 equals: alanKayReward quantity.
	self assert: alanKayReward isForCombo1.
	self assert: 83*peso equals: alanKayReward price.
! !

!CoffeeShopTest methodsFor: 'tests - rewards' stamp: 'LL 9/22/2020 21:41:51'!
test14NormalCustomerGetsRewardedWithOneCombo1At97PesosWhenRule2Holds

	| billGatesReward |

	salesSystem := CoffeeShopSalesSystem new.

	salesSystem registerSaleTo: billGates of: self combo1.
	salesSystem registerSaleTo: billGates of: self combo1.
	salesSystem registerSaleTo: billGates of: self combo2.

	billGatesReward := salesSystem rewardOf: billGates ifNone: [ self fail ].

	self assert: 2 equals: billGatesReward quantity.
	self assert: billGatesReward isForCombo1.
	self assert: 97*peso equals: billGatesReward price.
! !


!classDefinition: #CoffeeShopCustomer category: 'AlgoIII-2020-2C-1Parcial'!
Object subclass: #CoffeeShopCustomer
	instanceVariableNames: 'name type'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!CoffeeShopCustomer methodsFor: 'type' stamp: 'LL 9/21/2020 13:05:10'!
type

	^type! !


!CoffeeShopCustomer methodsFor: 'printing' stamp: 'LL 9/22/2020 18:57:07'!
printOn: aStream

	aStream
		nextPutAll: 'Customer named ';
		nextPutAll: name! !


!CoffeeShopCustomer methodsFor: 'private' stamp: 'AT 5/20/2022 17:55:41'!
name: aName
	name := aName.! !


!classDefinition: #GoldCustomer category: 'AlgoIII-2020-2C-1Parcial'!
CoffeeShopCustomer subclass: #GoldCustomer
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!GoldCustomer methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:39:44'!
rewardPriceForProduct: aProduct
	^aProduct goldPrice.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'GoldCustomer class' category: 'AlgoIII-2020-2C-1Parcial'!
GoldCustomer class
	instanceVariableNames: ''!

!GoldCustomer class methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:06:54'!
named: aName
	^GoldCustomer new name: aName.! !


!classDefinition: #NormalCustomer category: 'AlgoIII-2020-2C-1Parcial'!
CoffeeShopCustomer subclass: #NormalCustomer
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!NormalCustomer methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:40:03'!
rewardPriceForProduct: aProduct
	^aProduct normalPrice.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'NormalCustomer class' category: 'AlgoIII-2020-2C-1Parcial'!
NormalCustomer class
	instanceVariableNames: ''!

!NormalCustomer class methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:08:46'!
named: aName
	^NormalCustomer new name: aName.! !


!classDefinition: #SilverCustomer category: 'AlgoIII-2020-2C-1Parcial'!
CoffeeShopCustomer subclass: #SilverCustomer
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!SilverCustomer methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:40:12'!
rewardPriceForProduct: aProduct
	^aProduct silverPrice.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'SilverCustomer class' category: 'AlgoIII-2020-2C-1Parcial'!
SilverCustomer class
	instanceVariableNames: ''!

!SilverCustomer class methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:08:35'!
named: aName
	^SilverCustomer new name: aName.! !


!classDefinition: #CoffeeShopReward category: 'AlgoIII-2020-2C-1Parcial'!
Object subclass: #CoffeeShopReward
	instanceVariableNames: 'price quantity product'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!CoffeeShopReward methodsFor: 'accessing' stamp: 'LL 9/20/2020 17:54:42'!
price

	^price! !

!CoffeeShopReward methodsFor: 'accessing' stamp: 'LL 9/21/2020 16:31:13'!
quantity

	^quantity ! !


!CoffeeShopReward methodsFor: 'initialization' stamp: 'LL 9/22/2020 19:08:08'!
initializeOf: aProduct at: aPrice quantity: aQuantity

	product := aProduct.
	price := aPrice.
	quantity := aQuantity
	! !


!CoffeeShopReward methodsFor: 'testing' stamp: 'AT 5/20/2022 20:06:50'!
isForCombo1
	
	^product class = Combo1.! !

!CoffeeShopReward methodsFor: 'testing' stamp: 'AT 5/20/2022 20:06:54'!
isForCombo2
	
	^product class = Combo2.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'CoffeeShopReward class' category: 'AlgoIII-2020-2C-1Parcial'!
CoffeeShopReward class
	instanceVariableNames: ''!

!CoffeeShopReward class methodsFor: 'instance creation' stamp: 'LL 9/20/2020 17:53:14'!
of: aComboType at: aPrice quantity: aQuantity

	^self new initializeOf: aComboType at: aPrice quantity: aQuantity
! !


!classDefinition: #CoffeeShopSalesSystem category: 'AlgoIII-2020-2C-1Parcial'!
Object subclass: #CoffeeShopSalesSystem
	instanceVariableNames: 'sales'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!CoffeeShopSalesSystem methodsFor: 'product volume' stamp: 'AT 5/20/2022 19:01:33'!
volumeOf: aProduct

	^aProduct new volume.
	! !


!CoffeeShopSalesSystem methodsFor: 'initialization' stamp: 'LL 9/20/2020 17:17:34'!
initialize

	sales := Dictionary new! !


!CoffeeShopSalesSystem methodsFor: 'selling' stamp: 'AT 5/20/2022 18:49:55'!
registerSaleTo: aCustomer of: aProduct

	| salesToCustomer |

	salesToCustomer := sales at: aCustomer ifAbsentPut: [ OrderedCollection new ].
	salesToCustomer add: aProduct ! !

!CoffeeShopSalesSystem methodsFor: 'selling' stamp: 'AT 5/20/2022 18:50:01'!
salesMadeTo: aCustomer

	^sales at: aCustomer ifAbsent: [ #() ]! !

!CoffeeShopSalesSystem methodsFor: 'selling' stamp: 'AT 5/20/2022 19:15:30'!
volumeSoldTo: aCustomer

	 ^(self salesMadeTo: aCustomer) sum: [ :aProduct | self volumeOf: aProduct ] ifEmpty: [ 0 * milliliter ].! !


!CoffeeShopSalesSystem methodsFor: 'rewarding' stamp: 'AT 5/20/2022 20:13:50'!
rewardOf: aCustomer ifNone: noneBlock 

	| volumeSoldToCustomer |

	volumeSoldToCustomer := self volumeSoldTo: aCustomer.
	^((RewardRule for: volumeSoldToCustomer) createRewardFor: aCustomer).
	! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'CoffeeShopSalesSystem class' category: 'AlgoIII-2020-2C-1Parcial'!
CoffeeShopSalesSystem class
	instanceVariableNames: ''!

!CoffeeShopSalesSystem class methodsFor: 'initialization' stamp: 'LL 9/23/2020 08:50:03'!
initialize

	Smalltalk at: #milliliter put: (BaseUnit named: 'milliliter')! !


!classDefinition: #CoffeeShopSilverCustomer category: 'AlgoIII-2020-2C-1Parcial'!
Object subclass: #CoffeeShopSilverCustomer
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!


!classDefinition: #Combo category: 'AlgoIII-2020-2C-1Parcial'!
Object subclass: #Combo
	instanceVariableNames: 'price goldPrice silverPrice normalPrice volume'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!Combo methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:22:26'!
goldPrice
	^goldPrice.! !

!Combo methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:23:47'!
normalPrice
	^normalPrice.! !

!Combo methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:31:22'!
price
	^price.! !

!Combo methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:23:02'!
silverPrice
	^silverPrice.! !

!Combo methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 18:31:37'!
volume
	^volume.! !


!classDefinition: #Combo1 category: 'AlgoIII-2020-2C-1Parcial'!
Combo subclass: #Combo1
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!Combo1 methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 20:09:24'!
initialize
	price := 150 * peso.
	goldPrice := 75 * peso.
	silverPrice := 83 * peso.
	normalPrice := 97 * peso.
	volume := 250 * milliliter.! !


!classDefinition: #Combo2 category: 'AlgoIII-2020-2C-1Parcial'!
Combo subclass: #Combo2
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!Combo2 methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 20:10:21'!
initialize
	price := 120 * peso.
	goldPrice := price / 2.
	silverPrice := price * 3/4.
	normalPrice := price * 9/10.
	volume := 100 * milliliter.! !


!classDefinition: #RewardRule category: 'AlgoIII-2020-2C-1Parcial'!
Object subclass: #RewardRule
	instanceVariableNames: 'product'
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!RewardRule methodsFor: 'reward creation' stamp: 'AT 5/20/2022 18:12:49'!
createRewardFor: aCustomer 
	
	| price |
	price := aCustomer rewardPriceForProduct: product.
	^CoffeeShopReward of: product at: price quantity: self productQuantity.! !

!RewardRule methodsFor: 'reward creation' stamp: 'LL 9/22/2020 10:51:26'!
productQuantity

	self subclassResponsibility ! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'RewardRule class' category: 'AlgoIII-2020-2C-1Parcial'!
RewardRule class
	instanceVariableNames: ''!

!RewardRule class methodsFor: 'testing' stamp: 'LL 9/22/2020 19:53:22'!
isFor: volumeSoldToCustomer 
		
	self subclassResponsibility ! !


!RewardRule class methodsFor: 'instance creation' stamp: 'AT 5/20/2022 19:39:52'!
for: volumeSoldToCustomer

	^(self subclasses detect: [ :aRuleClass | aRuleClass isFor: volumeSoldToCustomer ]) new.! !


!classDefinition: #AAA category: 'AlgoIII-2020-2C-1Parcial'!
RewardRule subclass: #AAA
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!AAA methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 19:54:58'!
createRewardFor: aCustomer 
	^self invalidNumberType.! !

!AAA methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 19:48:46'!
initiliaze 
	product := Combo1 new.! !

!AAA methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 19:58:32'!
invalidNumberType

	^self error: self class invalidRewardMessage.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'AAA class' category: 'AlgoIII-2020-2C-1Parcial'!
AAA class
	instanceVariableNames: ''!

!AAA class methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 20:05:12'!
invalidRewardMessage
	^'No reward expected when customer has not buy anything'! !

!AAA class methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 19:38:02'!
isFor: volumeSoldToCustomer 

	^volumeSoldToCustomer < (300*milliliter)! !


!classDefinition: #Combo1RewardRule category: 'AlgoIII-2020-2C-1Parcial'!
RewardRule subclass: #Combo1RewardRule
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!Combo1RewardRule methodsFor: 'reward creation' stamp: 'LL 9/22/2020 19:54:35'!
productQuantity
	
	^2! !


!Combo1RewardRule methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 19:49:14'!
initialize
	product := Combo1 new.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'Combo1RewardRule class' category: 'AlgoIII-2020-2C-1Parcial'!
Combo1RewardRule class
	instanceVariableNames: ''!

!Combo1RewardRule class methodsFor: 'testing' stamp: 'LL 9/22/2020 19:53:22'!
isFor: volumeSoldToCustomer 

	^volumeSoldToCustomer > (500*milliliter)! !


!classDefinition: #Combo2RewardRule category: 'AlgoIII-2020-2C-1Parcial'!
RewardRule subclass: #Combo2RewardRule
	instanceVariableNames: ''
	classVariableNames: ''
	poolDictionaries: ''
	category: 'AlgoIII-2020-2C-1Parcial'!

!Combo2RewardRule methodsFor: 'reward creation' stamp: 'LL 9/22/2020 10:23:07'!
productQuantity

	^1! !


!Combo2RewardRule methodsFor: 'as yet unclassified' stamp: 'AT 5/20/2022 19:49:34'!
initialize
	product := Combo2 new.! !

"-- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- "!

!classDefinition: 'Combo2RewardRule class' category: 'AlgoIII-2020-2C-1Parcial'!
Combo2RewardRule class
	instanceVariableNames: ''!

!Combo2RewardRule class methodsFor: 'testing' stamp: 'LL 9/22/2020 19:53:22'!
isFor: volumeSoldToCustomer 

	^volumeSoldToCustomer between: 300*milliliter and: 500*milliliter
	! !

CoffeeShopSalesSystem initialize!