---
type: fiche
cours: "[[Design Patterns]]"
chapitre: 1
maîtrise: "à revoir"
tags:
  - fiche
  - design-pattern
---
# Ch1 · Introduction aux design patterns
⬅️ [[DP - 00 Fil rouge|Fil rouge]] · ➡️ [[DP - Ch2 Patterns de création|Ch2 Création]]

📘 [[CyTech/Ing2/S1/DesignPatterns/cours.pdf|Slides]] (p. 1 à 16)

## 1. 🗺️ Panorama
Concevoir du logiciel est difficile, et concevoir du logiciel **réutilisable** l'est encore plus. Pourtant, les conceptions réussies présentent des **caractéristiques récurrentes**. Les design patterns les décrivent et les standardisent, pour disposer de **briques de conception réutilisables**.

## 2. 🧵 Fil rouge : qu'est-ce qu'un design pattern ?
> [!abstract] Définition (à savoir par cœur)
> Un design pattern décrit **une solution à un problème général et récurrent de conception dans un contexte particulier**. En français : **patron de conception**.

Ce n'est **pas** :
- une classe ou une bibliothèque (comme les listes ou les tables d'association) ;
- une conception complète et concrète, ni une implémentation. C'est une **description abstraite** de la manière de résoudre un problème, à **adapter** à chaque situation.

### Les 4 éléments d'un pattern
1. **Nom** : court et parlant, il fait partie du vocabulaire de conception.
2. **Problème** et applicabilité : quand l'appliquer (problème + contexte).
3. **Solution** : un schéma (diagrammes UML), les **participants** et leurs relations, responsabilités et collaborations.
4. **Conséquences** : avantages et inconvénients (réutilisation, flexibilité, extensibilité…).

C'est exactement la structure de chaque fiche pattern de ce dossier.

### Pourquoi c'est utile
- Un **vocabulaire commun** : dire « ici, un Observateur » remplace dix minutes d'explication.
- Il **capitalise l'expérience** : des solutions éprouvées, qui facilitent l'implémentation, la maintenance et l'évolution.
- Il facilite l'**apprentissage** : on comprend mieux une architecture décrite en patterns qu'en lisant le code.

### Un peu d'histoire
- **Christopher Alexander** (architecte) invente les patterns pour l'architecture des bâtiments (*A Pattern Language*, 1977).
- **Beck et Cunningham** les appliquent à la programmation objet (OOPSLA 1987).
- **Le « Gang of Four » (GoF)** : Gamma, Helm, Johnson et Vlissides, *Design Patterns: Elements of Reusable Object-Oriented Software* (1994). C'est le **catalogue de 23 patterns**, dont 14 sont au programme.

## 3. 📘 Les bonnes pratiques de conception (citées dans le cours)
- **KISS** : *Keep It Simple, Stupid*.
- **DRY** : *Don't Repeat Yourself*.
- **SOLID** :
  - **S**ingle responsibility : une classe n'a qu'**une** responsabilité.
  - **O**pen/closed : une classe est **ouverte à l'extension** mais **fermée à la modification**. C'est l'argument n° 1 de presque tous les patterns.
  - **L**iskov substitution : on peut remplacer un objet par une instance d'un sous-type sans casser le programme.
  - **I**nterface segregation : mieux vaut plusieurs interfaces spécifiques qu'une seule interface générique.
  - **D**ependency inversion : **dépendre des abstractions**, pas des réalisations concrètes.

## 4. 🗂️ Classification GoF : but et portée
**Le but** (ce que fait le pattern) donne les **3 familles** :

| Famille | But (à savoir expliquer) | Patterns du cours |
|---|---|---|
| **Création** | rendre un système **indépendant de la façon dont ses objets sont créés**, initialisés et configurés. Utile quand les classes à utiliser plus tard ne sont pas encore connues | Méthode de fabrique, Fabrique abstraite, Singleton |
| **Structure** | **composer** des classes et des objets pour former des structures plus grandes, et **réduire le couplage** (découpler interface et implémentation) | Façade, Adaptateur, Procuration, Décorateur, Composite |
| **Comportement** | gérer les **interactions** entre objets et la **répartition des responsabilités**, décrire des flots de contrôle complexes | Commande, Observateur, Itérateur, Visiteur, État, Stratégie |

**La portée** (à quoi s'applique le pattern) :
- **Classe** : relations entre classes et sous-classes (**héritage**), fixées **statiquement** à la compilation. Exemples : **Méthode de fabrique**, **Adaptateur de classe**.
- **Objet** : relations entre objets (**composition**), établies **dynamiquement** et modifiables à l'exécution. Ce sont tous les autres.

## 5. 🛠️ Comment utiliser les design patterns (méthode du cours)
1. **Connaître** les patterns et les problèmes récurrents qu'ils résolvent.
2. Pendant la conception, **identifier** les problèmes qu'un pattern peut résoudre.
3. **Consulter** le pattern.
4. L'**intégrer** correctement : choisir quelles classes jouent les rôles (« stéréotypes ») du pattern, l'**adapter** si besoin, ou **combiner** plusieurs patterns.

### Les autres types de patterns (culture générale)
- **Styles architecturaux** : niveau plus haut que les design patterns (pipes and filters, broker, MVC…).
- **Idiomes de programmation** : niveau plus bas, propres à un langage.
- **Frameworks** : une architecture complète d'application (J2EE…).
- **Anti-patterns** : ce qu'il **ne faut pas** faire.

## 6. ✏️ Questions de cours (corrigées)

> [!question] Rattrapage 2025-26, question 2 (3 points)
> Donnez les trois familles de design patterns (GoF) en expliquant leur but. Pour chacune, citez 2 patterns.

> [!success]- Réponse type
> - **Création** : rendre le système indépendant de la manière dont ses objets sont créés, en encapsulant la connaissance des classes concrètes et en cachant comment les instances sont créées et assemblées. Exemples : **Méthode de fabrique**, **Singleton** (ou Fabrique abstraite).
> - **Structure** : composer des classes et des objets pour former des structures plus importantes, tout en réduisant le couplage entre les classes. Exemples : **Composite**, **Décorateur** (ou Adaptateur, Façade, Procuration).
> - **Comportement** : organiser les interactions entre objets et la répartition des responsabilités, décrire des flots de contrôle complexes. Exemples : **Observateur**, **Stratégie** (ou Commande, Itérateur, Visiteur, État).

> [!question] Qu'est-ce qu'un design pattern ? Quels en sont les éléments ?

> [!success]- Réponse type
> Une solution à un problème général et récurrent de conception dans un contexte particulier. Ses éléments : un **nom**, un **problème** (avec son contexte d'application), une **solution** (participants et collaborations, souvent sous forme de diagramme UML) et des **conséquences** (avantages et inconvénients).

> [!question] Quelle différence entre un pattern de classe et un pattern d'objet ?

> [!success]- Réponse type
> Un pattern de **classe** repose sur l'**héritage** : les relations sont fixées à la compilation (Méthode de fabrique, Adaptateur de classe). Un pattern d'**objet** repose sur la **composition** : les relations sont établies et modifiables à l'exécution, ce qui le rend plus flexible (Fabrique abstraite, Décorateur, Stratégie…).

> [!question] Énoncez le principe ouvert-fermé et citez un pattern qui le met en œuvre.

> [!success]- Réponse type
> Une classe doit être **ouverte à l'extension mais fermée à la modification** : on ajoute un comportement en ajoutant du code, sans modifier le code existant. Exemple : avec le **Décorateur**, un nouveau condiment est une nouvelle classe, et ni `Cafe` ni les autres condiments ne changent. À l'inverse, la solution « booléens » du TD3 viole ce principe.
