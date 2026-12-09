---
type: exercice
cours: Design Patterns
pattern: Adaptateur
barème: 4
statut: fait (2,5/4)
---

# Exercice Adaptateur : le téléphone d'Arthur Weasley (4 pts)

Poudlard prévient les familles des élèves par hibou. Mais les parents moldus d'Hermione ne savent pas quoi faire d'une chouette qui tape à leur fenêtre. Arthur Weasley, passionné d'objets moldus, propose d'utiliser un téléphone.

*Poudlard prévient une famille en appelant `envoyer(dest, msg)` sur son messager, sans savoir s'il s'agit d'un hibou ou d'autre chose.*

*Pour prévenir une famille par téléphone, il faut appeler la famille, lui dire le message, puis raccrocher.*

*La classe `TelephoneMoldu` vient du Département des Détournements de l'Artisanat Moldu : on ne peut pas la modifier. On ne veut pas non plus modifier `Poudlard` ni l'interface `Messager`.*

*Poudlard doit pouvoir passer du hibou au téléphone en cours d'exécution.*

## Classes existantes

![[img/Adaptateur - UML énoncé.png]]

## Questions

**a) (0,5 pt)** Quel pattern faut-il utiliser ? Donnez sa catégorie et justifiez votre choix en une phrase.

**b) (1 pt)** Donnez le diagramme UML complet de la solution. Indiquez le rôle de chaque classe dans le pattern.

**c) (1,5 pt)** Écrivez le code Java des nouvelles classes seulement.

**d) (0,5 pt)** Écrivez le client : Poudlard prévient la famille Weasley par le hibou Errol (« Ron est arrivé »), puis passe au téléphone pour prévenir la famille Granger (« Hermione a été nommée préfète »).

**e) (0,5 pt)** Il existe deux variantes de ce pattern. Laquelle avez-vous utilisée ? Pourquoi l'autre est-elle moins adaptée ici, en Java ?
