---
type: fiche
cours: "[[Design Patterns]]"
chapitre: 2
maîtrise: "à revoir"
tags:
  - fiche
  - design-pattern
---
# Ch2 · Patterns de création
⬅️ [[DP - Ch1 Introduction|Ch1]] · ⬆️ [[DP - 00 Fil rouge|Fil rouge]] · ➡️ [[DP - Ch3 Patterns de structure|Ch3 Structure]]

📘 [[CyTech/Ing2/S1/DesignPatterns/cours.pdf|Slides]] (p. 17 à 53) · ✏️ [[CyTech/Ing2/S1/DesignPatterns/td4.pdf|TD4 Labyrinthe]]

## 1. 🗺️ Panorama
Les patterns de création **abstraient l'instanciation** (l'opérateur `new`) :
- ils **encapsulent la connaissance des classes concrètes** utilisées par le système ;
- ils **cachent** comment les instances sont créées et assemblées ;
- le système ne connaît les objets que par leurs **interfaces**.

On gagne en flexibilité sur **ce qui** est créé, **qui** le crée, **comment** et **quand**.

| Pattern | Question à laquelle il répond | Mécanisme |
|---|---|---|
| [[DP - Méthode de fabrique]] | « Quel objet créer ? Les sous-classes décident. » | **héritage** : une méthode redéfinie |
| [[DP - Fabrique abstraite]] | « Comment créer une **famille cohérente** d'objets ? » | **composition** : un objet fabrique |
| [[DP - Singleton]] | « Comment garantir **une seule** instance ? » | constructeur privé + accès statique |

## 2. 🧵 Fil rouge : l'exemple du cours, dans l'ordre
L'éditeur de texte doit supporter plusieurs **look-and-feel** (Motif, Mac…). Les trois patterns s'enchaînent naturellement :
1. `ScrollBar sb = new MotifScrollBar()` **fige** la classe. Des `if (style == MOTIF)` partout, c'est pire. → **Méthode de fabrique** : `ScrollBarCreator.create()`, redéfinie par `MotifScrollBarCreator`…
2. Mais il faut créer **plusieurs** widgets (fenêtres, boutons, barres) **du même** look-and-feel. → **Fabrique abstraite** : `WidgetFactory` avec `createWindow()`, `createScrollBar()`, `createButton()`, et une `MotifWidgetFactory`.
3. On n'a besoin que d'**une seule** fabrique, pour garantir la cohérence graphique. → **Singleton** : `WidgetFactory.Instance()`.

## 3. 📘 Méthode de fabrique ou fabrique abstraite ? (question classique du TD4)
| | Méthode de fabrique | Fabrique abstraite |
|---|---|---|
| Portée | **classe** | **objet** |
| Mécanisme | **héritage** : la sous-classe du créateur choisit | **composition** : on délègue à un objet fabrique |
| Crée | **un** produit | une **famille** de produits liés |
| Changer de variante | instancier une autre sous-classe du créateur | passer une autre fabrique au client |
| Lien entre les deux | | une fabrique abstraite utilise souvent des **méthodes de fabrique** pour chaque produit |
| Point faible | une sous-classe de créateur par produit | ajouter un **type** de produit oblige à modifier toutes les fabriques |

## 4. ✏️ Exercices corrigés

### Exercice 1 : identifier les patterns dans le diagramme Pokémon (examen 2025-26, question 7, 1 point)
Dans le diagramme du JCC Pokémon, on voit :
- `Jeu` avec `-jeu: Jeu` (souligné), `-Jeu()` et `+getJeu(): Jeu` (souligné) ;
- `CarteGraphiqueAbstraite` (en italique) avec `+genererImage(l, h): BufferedImage`, dont le code appelle `getIllustration()`, et `#getIllustration(): Illustration` en italique ;
- `CarteGraphiquePikachu` et `CarteGraphiqueEnergieElectrique`, qui redéfinissent `#getIllustration()` avec `return new IllustrationPikachu()` / `return new IllustrationEnergieElectrique()` ;
- l'interface `Illustration`, implémentée par `IllustrationPikachu` et `IllustrationEnergieElectrique`.

> [!success]- Correction
> 1. **Singleton** : la classe `Jeu`. Attribut statique `jeu: Jeu` (l'unique instance), constructeur **privé** `Jeu()`, méthode statique `getJeu()` (le point d'accès global).
> 2. **Méthode de fabrique** :
>    - Creator = `CarteGraphiqueAbstraite`, avec la méthode de fabrique `getIllustration()` (abstraite, protégée), utilisée dans `genererImage()` ;
>    - ConcreteCreator = `CarteGraphiquePikachu`, `CarteGraphiqueEnergieElectrique` ;
>    - Product = `Illustration` ;
>    - ConcreteProduct = `IllustrationPikachu`, `IllustrationEnergieElectrique`.

### Exercice 2 : des decks cohérents (examen 2025-26, question 10, 4 points)
> On ajoute des versions **fan-art** et des **collaborations** (McDo) des cartes graphiques. Les deux joueurs doivent jouer avec des decks **cohérents** (uniquement des cartes officielles, uniquement fan-art ou uniquement collab), en gardant la séparation entre la logique du jeu et la représentation graphique, **sans duplication de code** lors de l'ajout d'une nouvelle version.

> [!success]- (a) Pattern et intention
> **Fabrique abstraite** : fournir une interface pour créer des **familles d'objets apparentés** sans spécifier leurs classes concrètes. Ici, une famille = **une version** de cartes (officielle, fan-art, McDo). Chaque fabrique concrète ne produit que des cartes de sa version, ce qui **garantit la cohérence** des decks. Ajouter une version = ajouter une fabrique (et ses illustrations), sans toucher au code du jeu.

**(b) Diagramme UML**
```mermaid
classDiagram
  class FabriqueCartes {
    <<interface>>
    +creerPikachu() CarteGraphique
    +creerEnergieElectrique() CarteGraphique
  }
  class FabriqueOfficielle
  class FabriqueFanArt
  class FabriqueMcDo
  class CarteGraphique {
    <<interface>>
    +genererImage(l int, h int) String
    +getCarte() Carte
  }
  class CarteGraphiqueAbstraite {
    <<abstract>>
    -carte Carte
    +genererImage(l int, h int) String
    #getIllustration()* Illustration
  }
  class CartePikachuOfficielle
  class CartePikachuFanArt
  class CartePikachuMcDo
  class Joueur {
    +ajouterCarteAuDeck(c CarteGraphique) void
  }
  FabriqueCartes <|.. FabriqueOfficielle
  FabriqueCartes <|.. FabriqueFanArt
  FabriqueCartes <|.. FabriqueMcDo
  CarteGraphique <|.. CarteGraphiqueAbstraite
  CarteGraphiqueAbstraite <|-- CartePikachuOfficielle
  CarteGraphiqueAbstraite <|-- CartePikachuFanArt
  CarteGraphiqueAbstraite <|-- CartePikachuMcDo
  FabriqueOfficielle ..> CartePikachuOfficielle : crée
  FabriqueFanArt ..> CartePikachuFanArt : crée
  FabriqueMcDo ..> CartePikachuMcDo : crée
  Joueur o--> "0..60" CarteGraphique : deck
  Joueur ..> FabriqueCartes : construit son deck avec
```
(Les cartes Énergie suivent le même schéma : `CarteEnergieOfficielle`, `CarteEnergieFanArt`…)

**(c) Implémentation Java** (simplifiée : `genererImage` renvoie une `String` au lieu d'une `BufferedImage`)
```java
public class Carte {
    private final String nom;
    public Carte(String nom) { this.nom = nom; }
    public String getNom() { return nom; }
}

public interface Illustration { String dessiner(int l, int h); }

public interface CarteGraphique {
    String genererImage(int l, int h);
    Carte getCarte();
}

// le code de génération est écrit UNE fois : pas de duplication entre versions
public abstract class CarteGraphiqueAbstraite implements CarteGraphique {
    private final Carte carte;
    protected CarteGraphiqueAbstraite(Carte c) { carte = c; }
    public Carte getCarte() { return carte; }
    public String genererImage(int l, int h) {
        return carte.getNom() + " : " + getIllustration().dessiner(l, h);
    }
    protected abstract Illustration getIllustration();     // méthode de fabrique
}

public class CartePikachuOfficielle extends CarteGraphiqueAbstraite {
    public CartePikachuOfficielle() { super(new Carte("Pikachu")); }
    protected Illustration getIllustration() { return (l, h) -> "art officiel " + l + "x" + h; }
}
public class CartePikachuFanArt extends CarteGraphiqueAbstraite {
    public CartePikachuFanArt() { super(new Carte("Pikachu")); }
    protected Illustration getIllustration() { return (l, h) -> "fan-art " + l + "x" + h; }
}
public class CartePikachuMcDo extends CarteGraphiqueAbstraite {
    public CartePikachuMcDo() { super(new Carte("Pikachu")); }
    protected Illustration getIllustration() { return (l, h) -> "édition McDo " + l + "x" + h; }
}
public class CarteEnergieOfficielle extends CarteGraphiqueAbstraite {
    public CarteEnergieOfficielle() { super(new Carte("Énergie électrique")); }
    protected Illustration getIllustration() { return (l, h) -> "art officiel " + l + "x" + h; }
}
public class CarteEnergieFanArt extends CarteGraphiqueAbstraite {
    public CarteEnergieFanArt() { super(new Carte("Énergie électrique")); }
    protected Illustration getIllustration() { return (l, h) -> "fan-art " + l + "x" + h; }
}
public class CarteEnergieMcDo extends CarteGraphiqueAbstraite {
    public CarteEnergieMcDo() { super(new Carte("Énergie électrique")); }
    protected Illustration getIllustration() { return (l, h) -> "édition McDo " + l + "x" + h; }
}

public interface FabriqueCartes {                         // AbstractFactory
    CarteGraphique creerPikachu();
    CarteGraphique creerEnergieElectrique();
}
public class FabriqueOfficielle implements FabriqueCartes {
    public CarteGraphique creerPikachu() { return new CartePikachuOfficielle(); }
    public CarteGraphique creerEnergieElectrique() { return new CarteEnergieOfficielle(); }
}
public class FabriqueFanArt implements FabriqueCartes {
    public CarteGraphique creerPikachu() { return new CartePikachuFanArt(); }
    public CarteGraphique creerEnergieElectrique() { return new CarteEnergieFanArt(); }
}
public class FabriqueMcDo implements FabriqueCartes {
    public CarteGraphique creerPikachu() { return new CartePikachuMcDo(); }
    public CarteGraphique creerEnergieElectrique() { return new CarteEnergieMcDo(); }
}

public class Joueur {
    private final String nom;
    private final java.util.List<CarteGraphique> deck = new java.util.ArrayList<>();
    public Joueur(String nom) { this.nom = nom; }
    public void ajouterCarteAuDeck(CarteGraphique c) { deck.add(c); }
    public void montrerDeck() {
        for (CarteGraphique c : deck) System.out.println(nom + " -> " + c.genererImage(300, 420));
    }
}
```

**(d) Code client : jouer avec les cartes officielles**
```java
public class Main {
    public static void main(String[] args) {
        FabriqueCartes fabrique = new FabriqueOfficielle();   // le SEUL endroit où l'on choisit la version
        Joueur sacha = new Joueur("Sacha");
        Joueur ondine = new Joueur("Ondine");
        sacha.ajouterCarteAuDeck(fabrique.creerPikachu());
        sacha.ajouterCarteAuDeck(fabrique.creerEnergieElectrique());
        ondine.ajouterCarteAuDeck(fabrique.creerPikachu());
        sacha.montrerDeck();
        ondine.montrerDeck();
    }
}
```
Pour jouer en fan-art, on change **une seule ligne** : `new FabriqueFanArt()`.

### Exercice 3 : le labyrinthe avec des méthodes de fabrique (TD4)
Même problème que la version fabrique abstraite de [[DP - Fabrique abstraite]], mais avec le pattern **Méthode de fabrique** : c'est le **jeu lui-même** qu'on sous-classe.

```mermaid
classDiagram
  class MazeGame {
    +createMaze() Maze
    #makeRoom(n int) Room
    #makeWall() Wall
    #makeDoor(r1 Room, r2 Room) Door
  }
  class EnchantedMazeGame {
    #makeRoom(n int) Room
    #makeDoor(r1 Room, r2 Room) Door
  }
  class BombedMazeGame {
    #makeRoom(n int) Room
    #makeWall() Wall
  }
  MazeGame <|-- EnchantedMazeGame
  MazeGame <|-- BombedMazeGame
  note for MazeGame "createMaze() appelle les méthodes de fabrique makeRoom, makeWall, makeDoor"
```

```java
public class Room {
    final int n;
    public Room(int n) { this.n = n; }
    public String toString() { return getClass().getSimpleName() + n; }
}
public class EnchantedRoom extends Room { public EnchantedRoom(int n) { super(n); } }
public class RoomWithABomb extends Room { public RoomWithABomb(int n) { super(n); } }
public class Wall { public String toString() { return getClass().getSimpleName(); } }
public class BombedWall extends Wall { }
public class Door {
    final Room a, b;
    public Door(Room a, Room b) { this.a = a; this.b = b; }
    public String toString() { return getClass().getSimpleName() + "(" + a + "-" + b + ")"; }
}
public class MagicDoor extends Door { public MagicDoor(Room a, Room b) { super(a, b); } }

public class MazeGame {
    public java.util.List<Object> createMaze() {          // algorithme commun
        Room r1 = makeRoom(1), r2 = makeRoom(2);
        return java.util.List.of(r1, r2, makeWall(), makeDoor(r1, r2));
    }
    // méthodes de fabrique, avec une implémentation par défaut (Creator concret)
    protected Room makeRoom(int n) { return new Room(n); }
    protected Wall makeWall() { return new Wall(); }
    protected Door makeDoor(Room a, Room b) { return new Door(a, b); }
}
public class EnchantedMazeGame extends MazeGame {
    protected Room makeRoom(int n) { return new EnchantedRoom(n); }
    protected Door makeDoor(Room a, Room b) { return new MagicDoor(a, b); }
}
public class BombedMazeGame extends MazeGame {
    protected Room makeRoom(int n) { return new RoomWithABomb(n); }
    protected Wall makeWall() { return new BombedWall(); }
}

public class TestLabyrinthe {
    public static void main(String[] args) {
        for (MazeGame g : new MazeGame[]{new MazeGame(), new EnchantedMazeGame(), new BombedMazeGame()})
            System.out.println(g.createMaze());
    }
}
```

> [!success]- Q4 du TD4 : propriétés de cette solution, et différence avec la fabrique abstraite
> - ✅ `createMaze()` est écrite **une seule fois**, et chaque variante ne redéfinit que ce qui change.
> - ❌ Il faut **une sous-classe du jeu par variante** : un labyrinthe enchanté **et** miné demanderait encore une autre sous-classe. La création est figée par l'héritage.
> - **Différence** : avec la fabrique abstraite, le jeu **reçoit un objet fabrique** (composition). On peut changer de famille à l'exécution et réutiliser la même fabrique ailleurs, sans sous-classer le jeu.

### Exercice 4 : les forgerons (rattrapage 2025-26, question 6)
Corrigé complet (pattern, UML, Java, client) dans [[DP - Méthode de fabrique]].

### Exercice 5 : l'Anneau Unique en Singleton (rattrapage 2025-26, question 4)
Corrigé complet dans [[DP - Singleton]].

## 5. 🔭 Synthèse
> [!question]- Questions pour se tester
> - Pourquoi `if (style == MOTIF) new MotifScrollBar()` est-il une mauvaise idée ? *(conditionnelles dupliquées, violation d'ouvert-fermé)*
> - Quelle est la portée de la méthode de fabrique ? De la fabrique abstraite ? *(classe / objet)*
> - Quel est le principal inconvénient de la fabrique abstraite ? *(ajouter un nouveau type de produit oblige à modifier toutes les fabriques)*
> - Les 3 éléments indispensables d'un Singleton ? *(attribut static, constructeur privé, méthode static d'accès)*
> - Pourquoi le Singleton paresseux n'est-il pas thread-safe ? Deux corrections ? *(deux threads créent chacun une instance ; version eager ou synchronized)*
> - Quel pattern de création est souvent combiné avec la fabrique abstraite ? *(Singleton)*
