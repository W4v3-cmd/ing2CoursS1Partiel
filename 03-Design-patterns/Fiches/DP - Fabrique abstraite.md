---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Création"
famille: création
portée: objet
maîtrise: "à revoir"
aliases:
  - Abstract Factory
  - Kit
tags:
  - fiche
  - design-pattern
---
# 🏭 Fabrique abstraite (Abstract Factory)
⬆️ [[DP - Ch2 Patterns de création|Ch2 Création]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Fournir une interface pour la création de **familles d'objets apparentés ou interdépendants**, sans qu'il soit nécessaire de spécifier leurs classes concrètes.

> [!tip] Je le reconnais quand…
> - il y a plusieurs **familles** de produits (look-and-feel Motif/Mac, labyrinthe normal/enchanté/miné, cartes officielles/fan-art/collab…) ;
> - il faut **garantir la cohérence** : on ne mélange jamais les produits de deux familles ;
> - on veut **changer de famille entière** en changeant un seul objet (la fabrique).
>
> Mots-clés d'énoncé : « decks cohérents », « uniquement composés de… », « famille de produits », « sans duplication lors de l'ajout d'une nouvelle version ».

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : l'éditeur doit créer des barres de défilement, des fenêtres et des boutons, tous du **même** look-and-feel. Une méthode de fabrique par widget ne suffit pas à garantir la cohérence.
2. **L'idée** : regrouper toutes les créations d'une famille dans **un seul objet**, la fabrique.
3. **La solution** : une interface `WidgetFactory` avec une méthode `createX()` par produit, et une fabrique concrète par famille. Le client reçoit **une** fabrique et ne voit que des interfaces.

Métaphore du cours : pour monter une voiture d'un modèle donné, on récupère tous les éléments (portes, capot…) **du même modèle**, au même endroit.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **AbstractFactory** | déclare une méthode de création par type de produit abstrait |
| **ConcreteFactory** | implémente ces méthodes pour **une** famille |
| **AbstractProduct** | interface d'un type de produit |
| **ConcreteProduct** | produit d'une famille, créé par la fabrique concrète correspondante |
| **Client** | n'utilise **que** `AbstractFactory` et `AbstractProduct` |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  class AbstractFactory {
    <<interface>>
    +createProductA() AbstractProductA
    +createProductB() AbstractProductB
  }
  class ConcreteFactory1
  class ConcreteFactory2
  class AbstractProductA {
    <<interface>>
  }
  class AbstractProductB {
    <<interface>>
  }
  class Client {
    -factory AbstractFactory
  }
  AbstractFactory <|.. ConcreteFactory1
  AbstractFactory <|.. ConcreteFactory2
  AbstractProductA <|.. ProductA1
  AbstractProductA <|.. ProductA2
  AbstractProductB <|.. ProductB1
  AbstractProductB <|.. ProductB2
  ConcreteFactory1 ..> ProductA1 : crée
  ConcreteFactory1 ..> ProductB1 : crée
  ConcreteFactory2 ..> ProductA2 : crée
  ConcreteFactory2 ..> ProductB2 : crée
  Client --> AbstractFactory
  Client ..> AbstractProductA
  Client ..> AbstractProductB
```

## ☕ Squelette Java
```java
public interface AbstractProductA { String nom(); }
public interface AbstractProductB { String nom(); }

public class ProductA1 implements AbstractProductA { public String nom() { return "A1"; } }
public class ProductB1 implements AbstractProductB { public String nom() { return "B1"; } }
public class ProductA2 implements AbstractProductA { public String nom() { return "A2"; } }
public class ProductB2 implements AbstractProductB { public String nom() { return "B2"; } }

public interface AbstractFactory {
    AbstractProductA createProductA();
    AbstractProductB createProductB();
}
public class ConcreteFactory1 implements AbstractFactory {
    public AbstractProductA createProductA() { return new ProductA1(); }
    public AbstractProductB createProductB() { return new ProductB1(); }
}
public class ConcreteFactory2 implements AbstractFactory {
    public AbstractProductA createProductA() { return new ProductA2(); }
    public AbstractProductB createProductB() { return new ProductB2(); }
}

public class ClientFabriqueAbstraite {
    private final AbstractFactory factory;              // composition
    public ClientFabriqueAbstraite(AbstractFactory f) { this.factory = f; }
    public void run() {
        System.out.println(factory.createProductA().nom() + " + " + factory.createProductB().nom());
    }
    public static void main(String[] args) {
        new ClientFabriqueAbstraite(new ConcreteFactory1()).run();   // A1 + B1
        new ClientFabriqueAbstraite(new ConcreteFactory2()).run();   // A2 + B2
    }
}
```

## 🎯 Exemple concret : le labyrinthe (TD4)
Un labyrinthe est fait de **salles**, de **murs** et de **portes**. On veut une version normale, une **enchantée** et une **minée**, sans modifier la manière dont le jeu construit le labyrinthe.

```mermaid
classDiagram
  class MazeFactory {
    +makeMaze() Maze
    +makeRoom(n int) Room
    +makeWall() Wall
    +makeDoor(r1 Room, r2 Room) Door
  }
  class EnchantedMazeFactory {
    +makeRoom(n int) Room
    +makeDoor(r1 Room, r2 Room) Door
  }
  class BombedMazeFactory {
    +makeRoom(n int) Room
    +makeWall() Wall
  }
  class MazeGame {
    +createMaze(f MazeFactory) Maze
  }
  MazeFactory <|-- EnchantedMazeFactory
  MazeFactory <|-- BombedMazeFactory
  Room <|-- EnchantedRoom
  Room <|-- RoomWithABomb
  Door <|-- MagicDoor
  Wall <|-- BombedWall
  MazeGame ..> MazeFactory
```
Ici `MazeFactory` est **concrète** : elle fabrique la famille « normale » par défaut, et chaque sous-classe ne redéfinit que ce qui change.

```java
public class Room {
    private final int numero;
    public Room(int n) { numero = n; }
    public int getNumero() { return numero; }
    public String toString() { return getClass().getSimpleName() + numero; }
}
public class EnchantedRoom extends Room { public EnchantedRoom(int n) { super(n); } }
public class RoomWithABomb extends Room { public RoomWithABomb(int n) { super(n); } }

public class Wall { public String toString() { return getClass().getSimpleName(); } }
public class BombedWall extends Wall { }

public class Door {
    private final Room r1, r2;
    public Door(Room r1, Room r2) { this.r1 = r1; this.r2 = r2; }
    public String toString() { return getClass().getSimpleName() + "(" + r1 + "-" + r2 + ")"; }
}
public class MagicDoor extends Door { public MagicDoor(Room a, Room b) { super(a, b); } }

public class Maze {
    private final java.util.List<Object> elements = new java.util.ArrayList<>();
    public void add(Object o) { elements.add(o); }
    public String toString() { return elements.toString(); }
}

public class MazeFactory {                       // famille « normale » par défaut
    public Maze makeMaze() { return new Maze(); }
    public Room makeRoom(int n) { return new Room(n); }
    public Wall makeWall() { return new Wall(); }
    public Door makeDoor(Room r1, Room r2) { return new Door(r1, r2); }
}
public class EnchantedMazeFactory extends MazeFactory {
    public Room makeRoom(int n) { return new EnchantedRoom(n); }
    public Door makeDoor(Room r1, Room r2) { return new MagicDoor(r1, r2); }
}
public class BombedMazeFactory extends MazeFactory {
    public Room makeRoom(int n) { return new RoomWithABomb(n); }
    public Wall makeWall() { return new BombedWall(); }
}

public class MazeGame {
    // le code de construction est écrit UNE fois et ignore la famille utilisée
    public Maze createMaze(MazeFactory f) {
        Maze m = f.makeMaze();
        Room r1 = f.makeRoom(1), r2 = f.makeRoom(2);
        m.add(r1); m.add(r2); m.add(f.makeWall()); m.add(f.makeDoor(r1, r2));
        return m;
    }
}

public class Main {
    public static void main(String[] args) {
        MazeGame game = new MazeGame();
        System.out.println(game.createMaze(new MazeFactory()));
        System.out.println(game.createMaze(new EnchantedMazeFactory()));
        System.out.println(game.createMaze(new BombedMazeFactory()));
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ Isole le client des classes concrètes : il ne manipule que des interfaces.
- ✅ Changer de famille = changer **un** objet fabrique.
- ✅ Garantit la **cohérence** : une fabrique ne produit qu'une seule famille.
- ❌ **Ajouter un nouveau type de produit est difficile** : il faut modifier l'interface `AbstractFactory` **et** toutes les fabriques concrètes.

## 🛠️ Variantes d'implémentation
- Une seule fabrique concrète est utile à l'exécution, donc on en fait souvent un [[DP - Singleton|Singleton]].
- Une méthode de fabrique par produit, que les sous-classes redéfinissent (méthode 1 du cours, la plus courante).
- La fabrique délègue à des sous-fabriques par produit (méthodes 2 et 3 du cours), ou utilise le pattern Prototype (clonage) quand il y a beaucoup de familles.

## ⚠️ Pièges d'examen
- La question « où est la différence avec la méthode de fabrique ? » (TD4) tombe : FM = **héritage**, une méthode, un produit. AF = **composition**, un objet, une famille.
- Ne pas oublier le **client** dans le diagramme : c'est lui qui reçoit la fabrique (attribut ou paramètre).
- Le code client doit créer la fabrique **une seule fois**, puis passer par elle pour **toutes** les créations.

## 🔗 À ne pas confondre avec
- [[DP - Méthode de fabrique]] : crée **un** produit, et le choix se fait par sous-classe du créateur.
- Dans l'examen Pokémon (question 10), avoir des decks **cohérents** (officiel, fan-art ou collab) appelle une fabrique abstraite `FabriqueCartes` avec `creerCartePikachu()`, `creerCarteEnergie()`… et une fabrique concrète par version.
