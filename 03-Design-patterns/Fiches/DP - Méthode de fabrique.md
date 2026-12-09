---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Création"
famille: création
portée: classe
maîtrise: "à revoir"
aliases:
  - Factory Method
tags:
  - fiche
  - design-pattern
---
# 🏭 Méthode de fabrique (Factory Method)
⬆️ [[DP - Ch2 Patterns de création|Ch2 Création]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Définir une interface pour la création d'un objet, en laissant à ses **sous-classes** le soin de choisir la classe concrète de l'objet à instancier.

> [!tip] Je le reconnais quand…
> - une classe **ne peut pas anticiper** la classe des objets qu'elle doit créer ;
> - une méthode abstraite (souvent `protected`) **retourne un objet** et chaque sous-classe la redéfinit avec un `return new ...()` différent ;
> - le reste de l'algorithme (préparer, configurer, utiliser l'objet) est **commun** et écrit une seule fois dans la classe mère.
>
> Mots-clés d'énoncé : « sans dupliquer le code », « un seul type de … par sous-classe », « ajouter de nouveaux produits sans modifier le code ».

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : du code qui fait `new MotifScrollBar()` est lié à une classe concrète. Le remplacer par des `if (style == MOTIF) … else if …` duplique les conditionnelles partout et viole le principe ouvert-fermé.
2. **L'idée** : on **encapsule ce qui varie**, ici la création. La classe mère écrit l'algorithme et appelle une méthode `create()` abstraite.
3. **La solution** : chaque sous-classe redéfinit `create()`. Ajouter un produit revient à ajouter **une** sous-classe, sans toucher au code existant.

Métaphore du cours : une chaîne de pizzerias suit toujours la même procédure de préparation, mais chaque franchise choisit ses ingrédients.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Product** | interface des objets créés par la méthode de fabrique |
| **ConcreteProduct** | implémente `Product` |
| **Creator** | déclare la méthode de fabrique `factoryMethod(): Product` (et l'utilise dans ses autres méthodes) |
| **ConcreteCreator** | redéfinit la méthode de fabrique pour retourner un `ConcreteProduct` |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Product {
    <<interface>>
  }
  class ConcreteProduct
  class Creator {
    <<abstract>>
    +anOperation() void
    #factoryMethod()* Product
  }
  class ConcreteCreator {
    #factoryMethod() Product
  }
  Product <|.. ConcreteProduct
  Creator <|-- ConcreteCreator
  ConcreteCreator ..> ConcreteProduct : crée
  note for Creator "anOperation() : product = factoryMethod() puis utilise product"
  note for ConcreteCreator "return new ConcreteProduct()"
```

## ☕ Squelette Java
```java
public interface Product {
    String nom();
}

public class ConcreteProductA implements Product {
    public String nom() { return "produit A"; }
}

public abstract class Creator {
    // la méthode de fabrique : abstraite, redéfinie par les sous-classes
    protected abstract Product factoryMethod();

    // l'algorithme commun, écrit une seule fois
    public void anOperation() {
        Product p = factoryMethod();
        System.out.println("Creator utilise " + p.nom());
    }
}

public class ConcreteCreatorA extends Creator {
    @Override
    protected Product factoryMethod() { return new ConcreteProductA(); }
}

public class ClientFabrique {
    public static void main(String[] args) {
        Creator c = new ConcreteCreatorA();
        c.anOperation();
    }
}
```

## 🎯 Exemple concret : les forgerons (rattrapage 2025-26, question 6)
Un forgeron **crée** une arme, **augmente sa puissance**, puis la **donne** au personnage. Chaque forgeron ne sait forger qu'un seul type d'arme, et on doit pouvoir ajouter des armes sans dupliquer ni modifier le code existant.

Correspondance : `Forgeron` = Creator, `creerArme()` = méthode de fabrique, `Arme` = Product, `Epee`/`Arc`/`Hache` = ConcreteProduct.

```mermaid
classDiagram
  direction LR
  class Arme {
    <<abstract>>
    -puissance int
    +addPuissance(x int) void
    +getPuissance() int
  }
  class Forgeron {
    <<abstract>>
    +forger(p PersonnageArme) void
    #creerArme()* Arme
  }
  class ForgeronEpee {
    #creerArme() Arme
  }
  class ForgeronArc {
    #creerArme() Arme
  }
  Arme <|-- Epee
  Arme <|-- Arc
  Arme <|-- Hache
  Forgeron <|-- ForgeronEpee
  Forgeron <|-- ForgeronArc
  Forgeron <|-- ForgeronHache
  Forgeron ..> PersonnageArme : donne l'arme
  PersonnageArme --> "0..1" Arme : arme
```

```java
public abstract class Arme {
    private int puissance;
    public Arme(int puissance) { this.puissance = puissance; }
    public void addPuissance(int x) { puissance += x; }
    public int getPuissance() { return puissance; }
    public String toString() { return getClass().getSimpleName() + "(" + puissance + ")"; }
}
public class Epee extends Arme { public Epee() { super(30); } }
public class Arc extends Arme { public Arc() { super(20); } }
public class Hache extends Arme { public Hache() { super(35); } }

public class PersonnageArme {
    private final String nom;
    private Arme arme;
    public PersonnageArme(String nom) { this.nom = nom; }
    public void setArme(Arme a) { this.arme = a; }
    public String toString() { return nom + " porte " + arme; }
}

public abstract class Forgeron {
    protected abstract Arme creerArme();          // méthode de fabrique

    public void forger(PersonnageArme p) {        // algorithme commun
        Arme a = creerArme();
        a.addPuissance(10);
        p.setArme(a);                              // remplace l'ancienne arme
    }
}
public class ForgeronEpee extends Forgeron {
    protected Arme creerArme() { return new Epee(); }
}
public class ForgeronArc extends Forgeron {
    protected Arme creerArme() { return new Arc(); }
}
public class ForgeronHache extends Forgeron {
    protected Arme creerArme() { return new Hache(); }
}

public class Main {
    public static void main(String[] args) {
        PersonnageArme aragorn = new PersonnageArme("Aragorn");
        PersonnageArme legolas = new PersonnageArme("Legolas");
        PersonnageArme gimli = new PersonnageArme("Gimli");
        new ForgeronEpee().forger(aragorn);
        new ForgeronArc().forger(legolas);
        new ForgeronHache().forger(gimli);
        System.out.println(aragorn + " / " + legolas + " / " + gimli);
    }
}
```
Ajouter une arbalète = une classe `Arbalete` + une classe `ForgeronArbalete`. **Aucune** ligne existante ne change.

## ⚖️ Avantages / inconvénients
- ✅ Le client ne dépend que de l'interface `Product` : il fonctionne avec n'importe quel produit concret.
- ✅ Pas de `new ClasseConcrete()` dans le code client, qui devient plus flexible et réutilisable.
- ❌ Il faut parfois créer une sous-classe de `Creator` **juste** pour instancier un produit particulier.

## 🛠️ Variantes d'implémentation
- `Creator` **abstrait** (pas d'implémentation par défaut) ou **concret** (une implémentation par défaut, redéfinissable).
- Méthode de fabrique **paramétrée** : `create(String type)` avec un `if/else`, qui peut créer plusieurs types de produits.
- Exemple Java : `Iterable.iterator()` est une méthode de fabrique (voir [[DP - Itérateur]]).

## ⚠️ Pièges d'examen
- La méthode de fabrique est une **méthode d'instance** redéfinie par héritage. Une méthode `static` qui fait un `switch` (la « simple factory ») n'est **pas** ce pattern.
- Portée **classe** : il repose sur l'**héritage**. La fabrique abstraite, elle, repose sur la **composition** (portée objet).
- Dans l'UML, n'oublie pas la flèche de dépendance « crée » entre ConcreteCreator et ConcreteProduct.

## 🔗 À ne pas confondre avec
- [[DP - Fabrique abstraite]] : crée une **famille** de produits liés, avec un objet fabrique passé au client. Elle utilise souvent des méthodes de fabrique à l'intérieur.
- Dans l'examen Pokémon, `CarteGraphiqueAbstraite.genererImage()` appelle `#getIllustration()`, que `CarteGraphiquePikachu` redéfinit avec `return new IllustrationPikachu()` : c'est une méthode de fabrique.
