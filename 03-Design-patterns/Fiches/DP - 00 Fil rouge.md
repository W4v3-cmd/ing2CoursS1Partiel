---
type: fiche
cours: "[[Design Patterns]]"
chapitre: 0
maîtrise: "à revoir"
tags:
  - fiche
  - design-pattern
---
# 🧵 Design Patterns : le fil rouge
⬆️ [[Design Patterns]] · ➡️ [[DP - Ch1 Introduction|Ch1 Introduction]]

> [!abstract] Le cours en une phrase
> Un design pattern est une **solution éprouvée à un problème de conception récurrent**. Le cours en présente **14** (tirés des 23 du « Gang of Four »), rangés en 3 familles : **création**, **structure** et **comportement**.

## 1. 🗺️ Panorama : les 14 patterns d'un coup d'œil

| Famille | Pattern | Intention en quelques mots | Signature dans un diagramme |
|---|---|---|---|
| 🏭 Création | [[DP - Méthode de fabrique\|Méthode de fabrique]] | les sous-classes choisissent quoi instancier | méthode abstraite `create(): Product` redéfinie avec `return new …` |
| 🏭 Création | [[DP - Fabrique abstraite\|Fabrique abstraite]] | créer des **familles** cohérentes de produits | interface avec plusieurs `createX()`, une fabrique concrète par famille |
| 🏭 Création | [[DP - Singleton\|Singleton]] | une seule instance, un accès global | attribut `static` de son propre type, constructeur **privé**, `getInstance()` static |
| 🧱 Structure | [[DP - Façade\|Façade]] | une interface **simple** pour un sous-système | une classe d'entrée qui délègue à plusieurs classes internes |
| 🧱 Structure | [[DP - Adaptateur\|Adaptateur]] | faire coller une interface **existante** | implémente la cible + **contient** la classe étrangère et traduit les appels |
| 🧱 Structure | [[DP - Procuration\|Procuration]] | un substitut qui **contrôle l'accès** | même interface que le réel + référence vers lui, souvent créée à la demande |
| 🧱 Structure | [[DP - Décorateur\|Décorateur]] | **ajouter** des responsabilités dynamiquement | **est un** Component **et a un** Component, empilable : `new A(new B(x))` |
| 🧱 Structure | [[DP - Composite\|Composite]] | arbre : traiter pareil un élément et un groupe | **est un** Component et a une **liste** de Component, avec une boucle de délégation |
| 🔁 Comportement | [[DP - Commande\|Commande]] | une **requête devient un objet** (historique, undo) | interface `execute()`, classes qui gardent un récepteur, un invocateur qui stocke |
| 🔁 Comportement | [[DP - Observateur\|Observateur]] | **notifier** automatiquement des abonnés | liste d'`Observer`, `attach`/`detach`/`notify`, `update()` |
| 🔁 Comportement | [[DP - Itérateur\|Itérateur]] | **parcourir** sans connaître la structure | `createIterator()` + `next`/`hasNext` (ou `first`/`isDone`/`currentItem`) |
| 🔁 Comportement | [[DP - Visiteur\|Visiteur]] | **ajouter des opérations** sans modifier les éléments | `accept(Visitor)` dans les éléments, un `visit(X)` par type d'élément |
| 🔁 Comportement | [[DP - État\|État]] | le comportement **change avec l'état** interne | le contexte délègue à `etat`, une classe par état, avec des transitions |
| 🔁 Comportement | [[DP - Stratégie\|Stratégie]] | des **algorithmes interchangeables** | le contexte délègue à `strategie`, une classe par algorithme, avec un setter |

## 2. 🧵 Le fil rouge : « encapsuler ce qui varie »

Les 14 patterns appliquent tous la même idée : **repérer ce qui varie, et l'isoler derrière une interface**, pour que le reste du code n'ait jamais à changer (principe **ouvert-fermé**).

| Ce qui varie… | …est isolé par |
|---|---|
| la classe à instancier | Méthode de fabrique, Fabrique abstraite |
| le nombre d'instances | Singleton |
| l'interface d'un sous-système ou d'une classe existante | Façade, Adaptateur |
| l'accès à un objet | Procuration |
| les responsabilités d'un objet | Décorateur |
| la structure (un élément ou un groupe) | Composite |
| la requête à exécuter | Commande |
| les objets à prévenir | Observateur |
| la façon de parcourir | Itérateur |
| les opérations sur une structure | Visiteur |
| le comportement selon l'état | État |
| l'algorithme | Stratégie |

Les deux outils qui reviennent partout :
- **Préférer la composition à l'héritage** : 12 des 14 patterns reposent sur un objet qui **a** un autre objet et lui **délègue**. Seules la Méthode de fabrique et l'Adaptateur de classe reposent sur l'héritage (portée « classe »).
- **Programmer pour une interface**, pas pour une implémentation : le client ne voit que des types abstraits.

## 3. 🎯 Méthode d'examen

### Format (examen 2025-26 et rattrapage)
- **2 h** (1 h 30 au rattrapage), sur papier, **aucun document**.
- **Questions de cours** (4 à 5 points) : l'intention d'un pattern **avec son diagramme UML**, des « quel pattern permet de… ? », les familles GoF, l'adaptateur de classe contre l'adaptateur d'objet.
- **Identifier des patterns dans un diagramme fourni** (1 à 3 points), en citant **les classes, méthodes et attributs** qui le constituent.
- **Problèmes** (10 à 15 points) découpés **toujours** de la même façon.

### La recette des problèmes en 4 temps (à appliquer mécaniquement)
> [!example] (a) Quel pattern ? Expliquez son intention.
> Nomme le pattern, **récite l'intention**, puis **relie-la à l'énoncé** en une phrase (« ici, ce qui varie est… »).

> [!example] (b) Modélisez le problème en UML.
> Pars du **diagramme générique** du pattern et **renomme** chaque participant avec les classes de l'énoncé. Mets les stéréotypes (`«interface»`), les flèches correctes, les multiplicités, et une **note** sur les méthodes clés.

> [!example] (c) Écrivez l'implémentation Java.
> Traduis le diagramme classe par classe. Les points regardés : l'interface ou la classe abstraite, la **référence** (composition), la **délégation**, et le `@Override` des méthodes clés. Modifie les classes fournies si l'énoncé le demande.

> [!example] (d) Écrivez un code client.
> Un `main` court qui **crée** les objets dans le bon ordre et **déclenche** le scénario demandé, mot pour mot (« crée une carte Pikachu collector et paralysé »).

### Identifier un pattern dans un diagramme
1. Cherche les **attributs du type d'une interface** et les **flèches qui reviennent vers une interface** : c'est là que se cachent les patterns objet.
2. Compare avec les **signatures** du tableau du §1.
3. Réponds sous la forme : « **Pattern X** : Component = `Personnage`, Composite = `Horde` (attribut `membres`, méthodes `ajouterMembre`/`retirerMembre`), Leaf = `Hobbit`, `Elfe`… »

Les exercices corrigés sur les vrais diagrammes d'examen sont dans [[DP - Ch2 Patterns de création|Ch2]] (Pokémon) et [[DP - Ch3 Patterns de structure|Ch3]] / [[DP - Ch4 Patterns de comportement|Ch4]] (Terre du Milieu).

### Rappel de notation UML (mermaid ↔ papier)
| Relation | Sur papier | Sens |
|---|---|---|
| Héritage | trait plein + triangle vide | `B extends A` |
| Réalisation | pointillés + triangle vide | `B implements I` |
| Association | trait plein + flèche | `A` a un attribut de type `B` |
| Agrégation | losange **vide** côté conteneur | contient, sans posséder (partage possible) |
| Composition | losange **plein** côté conteneur | possède (même cycle de vie) |
| Dépendance | pointillés + flèche | utilise ou crée temporairement |

Statique = **souligné** · abstrait = *italique* · `+` public, `-` privé, `#` protégé.

## 4. 🔭 Synthèse : les paires à ne jamais confondre
| Paire | Même chose | Différence d'**intention** |
|---|---|---|
| [[DP - Méthode de fabrique\|Méthode de fabrique]] / [[DP - Fabrique abstraite\|Fabrique abstraite]] | créer sans `new` concret | FM : **un** produit, par **héritage** (portée classe). AF : une **famille**, par **composition** (portée objet) |
| [[DP - Adaptateur\|Adaptateur]] / [[DP - Façade\|Façade]] | une interface devant d'autres classes | l'adaptateur **réutilise** une interface existante, la façade en **crée** une nouvelle, plus simple |
| [[DP - Décorateur\|Décorateur]] / [[DP - Procuration\|Procuration]] | une enveloppe avec une référence et une délégation | le décorateur **ajoute** des responsabilités (et s'empile), le proxy **contrôle l'accès** |
| [[DP - Composite\|Composite]] / [[DP - Décorateur\|Décorateur]] | composition récursive | le composite porte sur la **représentation** (un arbre), le décorateur sur l'**ajout** de responsabilités (un seul enfant) |
| [[DP - Itérateur\|Itérateur]] / [[DP - Visiteur\|Visiteur]] | parcourir une structure | l'itérateur fait **seulement** le parcours, le visiteur fait le parcours **et** une action **par type** |
| [[DP - État\|État]] / [[DP - Stratégie\|Stratégie]] | composition + délégation, même diagramme | l'état change **tout seul** avec des transitions, la stratégie est un **algorithme** choisi de l'extérieur |

> [!question]- Auto-test : quel pattern ? (style des questions de cours de 2025-26)
> 1. Intégrer des modules écrits pour une **ancienne version de l'API** sans modifier leur code → **Adaptateur**
> 2. Un **représentant local** d'un objet stocké sur un serveur distant → **Procuration** (proxy distant)
> 3. **Notifier automatiquement** l'interface quand les PV changent → **Observateur**
> 4. Accéder **séquentiellement** aux éléments sans dévoiler la structure → **Itérateur**
> 5. **Simplifier** l'utilisation d'un ensemble de classes → **Façade**
> 6. **Annuler** les dernières actions de l'utilisateur → **Commande**
> 7. **Ajouter des effets combinables** sans modifier les classes → **Décorateur**
> 8. Des decks **cohérents** (une seule famille de cartes) → **Fabrique abstraite**
> 9. **Une seule instance**, accessible partout → **Singleton**
> 10. Un **groupe** qui doit s'utiliser comme un élément simple → **Composite**
> 11. Ajouter **de nouvelles opérations** sur un arbre sans modifier ses classes → **Visiteur**
> 12. Un objet qui **se comporte différemment** selon qu'il est paralysé, endormi… → **État**
> 13. Changer d'**algorithme** à l'exécution → **Stratégie**
> 14. Chaque sous-classe choisit **quel objet créer** dans un algorithme commun → **Méthode de fabrique**

## 📚 Plan de révision
1. [[DP - Ch1 Introduction|Ch1 Introduction]] : définitions, familles, SOLID (les questions de cours faciles).
2. [[DP - Ch2 Patterns de création|Ch2 Création]] : FM, AF, Singleton, et l'exercice Pokémon.
3. [[DP - Ch3 Patterns de structure|Ch3 Structure]] : Façade, Adaptateur, Proxy, Décorateur, Composite.
4. [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] : Commande, Observateur, Itérateur, Visiteur, État, Stratégie.
5. Pour finir, **refaire les sujets sans regarder** : [[CyTech/Ing2/S1/DesignPatterns/examen.pdf|examen 2025-26]] puis [[CyTech/Ing2/S1/DesignPatterns/rattrapage.pdf|rattrapage]]. Pour chaque pattern, sache refaire **l'UML générique de mémoire**, c'est la base de tout le reste.
