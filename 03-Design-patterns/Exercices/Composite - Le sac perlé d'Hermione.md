---
type: exercice
cours: Design Patterns
pattern: Composite
barème: 5
statut: à faire
---

# Exercice Composite : le sac perlé d'Hermione (5 pts)

En pleine chasse aux Horcruxes, Hermione transporte tout le matériel du trio dans son sac perlé, ensorcelé d'un sortilège d'Extension Indétectable.

*Hermione range dans son sac des objets simples (des livres, des fioles, la cape d'invisibilité…) mais aussi d'autres sacs, comme la trousse de soins, qui contiennent eux-mêmes des objets ou d'autres sacs, sans limite de profondeur.*

*Quand on demande la valeur d'un sac, il renvoie la somme des valeurs (en Gallions) de tout ce qu'il contient, à n'importe quel niveau. Le sac lui-même ne vaut rien.*

*Quand on affiche un sac, il affiche son nom, puis chacun des éléments qu'il contient.*

*Le sorcier doit pouvoir ranger, évaluer et afficher un objet simple ou un sac exactement de la même manière, sans jamais tester le type de ce qu'il manipule.*

## Classes existantes

![[img/Composite - UML énoncé.png]]

Aujourd'hui, `Sorcier` ne peut ranger que des `Objet` : impossible de mettre un sac dans un sac.

## Questions

**a) (0,5 pt)** Quel pattern faut-il utiliser ? Donnez sa catégorie et justifiez votre choix en une phrase.

**b) (1,5 pt)** Donnez le diagramme UML complet de la solution (classes existantes modifiées et nouvelles classes). Indiquez le rôle de chaque classe dans le pattern.

**c) (2 pts)** Écrivez le code Java des nouvelles classes et de `Objet` modifiée. Pour `Sorcier`, indiquez seulement les lignes qui changent.

**d) (0,5 pt)** Écrivez le client : Hermione possède un sac perlé contenant *Histoire de Poudlard* (12 G), la *Cape d'invisibilité* (500 G) et une *Trousse de soins*. La trousse contient de l'*Essence de dictame* (8 G) et des *Bandages* (2 G). Hermione range son sac perlé, on l'affiche, puis on affiche la valeur de son inventaire.

**e) (0,5 pt)** Où avez-vous déclaré la méthode qui ajoute un élément dans un sac ? Donnez un avantage et un inconvénient de ce choix.
