---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Création"
famille: création
portée: objet
maîtrise: "à revoir"
aliases:
  - Singleton
tags:
  - fiche
  - design-pattern
---
# 🏭 Singleton
⬆️ [[DP - Ch2 Patterns de création|Ch2 Création]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Garantir qu'une classe n'a **qu'une seule instance** et fournir un **point d'accès global** à cette instance.

> [!tip] Je le reconnais quand…
> - dans un diagramme : un **attribut static du type de la classe elle-même** (souligné en UML), un **constructeur privé** et une méthode **static** `getInstance()` / `getX()` ;
> - dans un énoncé : « une seule instance à tout moment », « facilement accessible aux autres classes ».
>
> Exemples d'examen : `Jeu` dans le diagramme Pokémon (`-jeu: Jeu` souligné, `-Jeu()`, `+getJeu(): Jeu`) et `AnneauUnique` au rattrapage.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : on a besoin d'**une seule** fabrique (cohérence graphique), d'un seul jeu, d'un seul anneau. Plusieurs instances provoqueraient des incohérences ou des écrasements de données.
2. **Les fausses bonnes idées** : une variable globale (n'empêche pas de faire d'autres `new`), une constante dans une interface (anti-pattern), tout en `static` (rigide, pas d'héritage).
3. **La solution** : c'est **la classe elle-même** qui garantit son unicité. Elle **contrôle son constructeur** (privé) et fournit l'accès à l'instance par une méthode de classe.

Métaphore du cours : à chaque instant, il n'existe qu'un seul champion du monde de football.

## 👥 Participants
Une seule classe concrète, **Singleton** :
- `uniqueInstance` : variable **de classe** (`static`) de type `Singleton` ;
- `Singleton()` : constructeur **privé** (ou protégé si on veut des sous-classes) ;
- `Instance()` / `getInstance()` : méthode **de classe** publique, qui crée l'instance au premier appel puis la retourne ;
- `singletonData` et `singletonOperation()` : l'état et le comportement normaux de l'objet.

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  class Singleton {
    -uniqueInstance$ Singleton
    -singletonData
    -Singleton()
    +getInstance()$ Singleton
    +singletonOperation() void
  }
  Singleton --> Singleton : uniqueInstance
  note for Singleton "getInstance() : si uniqueInstance == null alors uniqueInstance = new Singleton(), puis return uniqueInstance"
```
En UML papier, les membres `static` sont **soulignés** : souligne `uniqueInstance` et `getInstance()`.

## ☕ Squelette Java (la version du cours, à savoir par cœur)
```java
public class Singleton {
    private static Singleton uniqueInstance;          // l'unique instance (static)

    private Singleton() { }                           // privé : personne ne peut faire new

    public static Singleton getInstance() {           // point d'accès global (static)
        if (uniqueInstance == null) {
            uniqueInstance = new Singleton();         // créée au premier appel (lazy)
        }
        return uniqueInstance;
    }
}

public class ClientSingleton {
    public static void main(String[] args) {
        Singleton s = Singleton.getInstance();        // jamais new Singleton()
        System.out.println(s == Singleton.getInstance());   // true : c'est la même
    }
}
```
Les **3 éléments** qui rapportent les points : l'attribut `static`, le constructeur `private` et la méthode `static getInstance()`.

> [!info]- Variantes thread-safe (à savoir citer, pas à apprendre par cœur)
> La version ci-dessus n'est **pas thread-safe** : deux threads peuvent passer le test `== null` en même temps et créer deux instances. Deux corrections :
> - **Eager** : créer l'instance dès le chargement de la classe.
>   `private static final Singleton uniqueInstance = new Singleton();` et `getInstance()` fait juste `return uniqueInstance;`
> - **synchronized** : `public static synchronized Singleton getInstance()`. C'est correct, mais coûteux, puisque chaque appel est verrouillé.

## 🎯 Exemple concret : l'Anneau Unique (rattrapage 2025-26, question 4)
La classe `AnneauUnique` du sujet a un attribut `estPorté`, un `porteur` et les méthodes `porter()` et `retirer()`, qui lèvent une exception si personne ne le porte. On la transforme en Singleton.

```mermaid
classDiagram
  class AnneauUnique {
    -instance$ AnneauUnique
    -estPorte boolean
    -porteur Personnage
    -AnneauUnique()
    +getInstance()$ AnneauUnique
    +getPorteur() Personnage
    +setPorteur(p Personnage) void
    +porter() void
    +retirer() void
  }
  AnneauUnique --> "0..1" Personnage : porteur
```

```java
public class Personnage {
    private final String nom;
    public Personnage(String nom) { this.nom = nom; }
    public String getNom() { return nom; }
}

public class AnneauUnique {
    private static AnneauUnique instance;          // l'unique instance
    private boolean estPorte = false;
    private Personnage porteur;

    private AnneauUnique() { }                     // constructeur privé

    public static AnneauUnique getInstance() {
        if (instance == null) instance = new AnneauUnique();
        return instance;
    }

    public Personnage getPorteur() { return porteur; }
    public void setPorteur(Personnage p) { porteur = p; estPorte = false; }

    public void porter() {
        if (porteur == null) throw new IllegalStateException("personne ne porte l'anneau");
        estPorte = true;
        System.out.println(porteur.getNom() + " passe l'Anneau Unique à son doigt");
    }
    public void retirer() {
        if (porteur == null) throw new IllegalStateException("personne ne porte l'anneau");
        estPorte = false;
    }
}

public class Main {
    public static void main(String[] args) {
        Personnage bilbon = new Personnage("Bilbon");
        AnneauUnique anneau = AnneauUnique.getInstance();   // jamais new AnneauUnique()
        anneau.setPorteur(bilbon);
        anneau.porter();
        System.out.println(anneau == AnneauUnique.getInstance());   // true : c'est le même
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ Accès **contrôlé** à l'unique instance.
- ✅ Réduit l'espace de noms (mieux que des variables globales).
- ✅ Peut être **étendu par héritage**, et plus flexible que des méthodes de classe.
- ✅ Permet si besoin un nombre **variable** d'instances, invisible pour les clients.
- ❌ Construction peu naturelle : on n'écrit plus `new Classe()`.

## 🛠️ Singleton et héritage (cours, fabrique de widgets)
- **Méthode 1** : `Instance(String)` choisit la sous-classe à instancier. Les constructeurs des sous-classes ne peuvent pas être privés, et la méthode viole le principe ouvert-fermé.
- **Méthode 2** : chaque sous-classe fournit sa propre méthode `static Instance()`, avec un constructeur privé. Inconvénient : on obtient `null` si on appelle `WidgetFactory.Instance()` avant que la sous-classe ait créé l'instance.

## ⚠️ Pièges d'examen
- Oublier de rendre le **constructeur privé** : c'est la moitié des points.
- Mettre `getInstance()` non `static` : on ne pourrait plus l'appeler sans instance.
- Dans le code client, écrire `new AnneauUnique()` : le correcteur attend `AnneauUnique.getInstance()`.
- Savoir dire pourquoi la version lazy n'est **pas thread-safe** : deux threads peuvent passer le test `== null` en même temps et créer deux instances. Correctifs : version eager ou `synchronized`.

## 🔗 À ne pas confondre avec
- Une classe utilitaire **tout en `static`** (comme `Math`) : pas d'instance, pas d'héritage, pas de polymorphisme.
- Le Singleton est souvent combiné avec la [[DP - Fabrique abstraite]] (une seule fabrique) ou la [[DP - Façade]] (une seule façade).
