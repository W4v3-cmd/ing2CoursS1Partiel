---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Structure"
famille: structure
portée: objet
maîtrise: "à revoir"
aliases:
  - Decorator
  - Wrapper
tags:
  - fiche
  - design-pattern
---
# 🧱 Décorateur (Decorator)
⬆️ [[DP - Ch3 Patterns de structure|Ch3 Structure]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> **Attacher dynamiquement des responsabilités supplémentaires** à un objet. Fournir une **alternative flexible à l'héritage** pour étendre des fonctionnalités.

> [!tip] Je le reconnais quand…
> - on veut **ajouter** des options **combinables** (condiments sur un café, bordure + barre de défilement, effets visuels sur une carte) ;
> - « **sans modifier les classes existantes** » + « **pouvoir être combinés** » : c'est quasiment toujours un Décorateur (examen 2025-26, question 9) ;
> - l'héritage produirait une **explosion de classes** (2ⁿ combinaisons pour n options) ;
> - dans un code : des `new` **imbriqués**, comme `new Moka(new Moka(new Cafe()))`.
>
> Exemple de l'API Java : `new BufferedReader(new InputStreamReader(System.in))`.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : décorer des éléments d'interface (bordure, barre de défilement…) avec des décorations mélangeables librement.
2. **Fausse bonne idée n° 1 : l'héritage.** `BorderedComposition`, `ScrolledComposition`, `BorderedAndScrolledComposition`… c'est l'explosion de classes, et c'est figé à la compilation.
3. **Fausse bonne idée n° 2 : des booléens** (`aLait`, `aMoka`…) dans la classe mère. Il faut modifier la classe à chaque nouvelle option, ce qui viole le principe **ouvert-fermé** (TD3, question 3).
4. **La solution** : un décorateur est **un** composant (même interface) qui **a** un composant (celui qu'il décore). Il délègue, puis ajoute son comportement **avant ou après**. On peut empiler autant de couches qu'on veut.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Component** | interface des objets qui peuvent recevoir des responsabilités |
| **ConcreteComponent** | l'objet de base qu'on décore |
| **Decorator** | **implémente** `Component` **et** contient une référence vers un `Component` (l'objet décoré) |
| **ConcreteDecorator** | ajoute une responsabilité, avant ou après l'appel délégué |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  class Component {
    <<interface>>
    +operation() void
  }
  class ConcreteComponent {
    +operation() void
  }
  class Decorator {
    <<abstract>>
    #component Component
    +operation() void
  }
  class ConcreteDecoratorA {
    -addedState
    +operation() void
  }
  class ConcreteDecoratorB {
    +operation() void
    +addedBehavior() void
  }
  Component <|.. ConcreteComponent
  Component <|.. Decorator
  Decorator o--> "1" Component : component
  Decorator <|-- ConcreteDecoratorA
  Decorator <|-- ConcreteDecoratorB
  note for Decorator "operation() : component.operation()"
  note for ConcreteDecoratorB "operation() : super.operation() puis addedBehavior()"
```
Ici, `Component` est une **interface** : `ConcreteComponent` et `Decorator` l'**implémentent**, donc leurs flèches sont en **pointillés** (`implements`). `Decorator` est une **classe abstraite** : `ConcreteDecoratorA/B` en **héritent**, donc leurs flèches sont en **trait plein** (`extends`).

Le point clé : Decorator a **deux** liens vers Component. Le **triangle** (« est un » : il hérite de Component) et le **losange** `component` (« a un » : il enveloppe un Component). C'est cette boucle qui permet l'empilement.

> [!info] Et sur la diapo 91 du cours ?
> Le cours dessine `Component` comme une **classe abstraite** (nom en *italique*) : **toutes** les flèches y sont alors en **trait plein** (`extends`). Les deux versions sont justes. Le cours conseille d'ailleurs l'**interface** en Java. Ce qui compte, c'est que le diagramme et le code disent la même chose.

## ☕ Squelette Java
```java
public interface Component {
    String operation();
}

public class ConcreteComponent implements Component {
    public String operation() { return "base"; }
}

public abstract class Decorator implements Component {  // EST un Component…
    protected final Component component;               // … et A un Component
    public Decorator(Component c) { this.component = c; }
    public String operation() { return component.operation(); }   // délégation
}

public class ConcreteDecoratorA extends Decorator {
    private final String addedState = " +A";
    public ConcreteDecoratorA(Component c) { super(c); }
    public String operation() { return super.operation() + addedState; }
}
public class ConcreteDecoratorB extends Decorator {
    public ConcreteDecoratorB(Component c) { super(c); }
    public String operation() { return addedBehavior() + super.operation(); }
    public String addedBehavior() { return "[B] "; }
}

public class ClientDecorateur {
    public static void main(String[] args) {
        Component c = new ConcreteDecoratorB(new ConcreteDecoratorA(new ConcreteComponent()));
        System.out.println(c.operation());   // [B] base +A
    }
}
```

## 🎯 Exemple concret : les condiments Starbucks (TD3)
Condiments (simple ou double dose) : lait 0,20 · moka 0,30 · soja 0,40 · crème 0,50. Résultat attendu par le TD : « café, moka, moka : 2.35 » et « café, soja, lait : 2.35 ».

```mermaid
classDiagram
  class Boisson {
    <<abstract>>
    +getDescription()* String
    +cout()* double
  }
  class Cafe
  class Chocolat
  class DecorateurCondiment {
    <<abstract>>
    #boisson Boisson
  }
  class Lait {
    +getDescription() String
    +cout() double
  }
  class Moka
  class Soja
  class Creme
  Boisson <|-- Cafe
  Boisson <|-- Chocolat
  Boisson <|-- DecorateurCondiment
  DecorateurCondiment o--> "1" Boisson : boisson
  DecorateurCondiment <|-- Lait
  DecorateurCondiment <|-- Moka
  DecorateurCondiment <|-- Soja
  DecorateurCondiment <|-- Creme
```

```java
public abstract class Boisson {
    public abstract String getDescription();
    public abstract double cout();
}
public class Cafe extends Boisson {
    public String getDescription() { return "café"; }
    public double cout() { return 1.75; }
}
public class Chocolat extends Boisson {
    public String getDescription() { return "boisson chocolatée"; }
    public double cout() { return 3.55; }
}

public abstract class DecorateurCondiment extends Boisson {
    protected final Boisson boisson;
    protected DecorateurCondiment(Boisson b) { this.boisson = b; }
}
public class Lait extends DecorateurCondiment {
    public Lait(Boisson b) { super(b); }
    public String getDescription() { return boisson.getDescription() + ", lait"; }
    public double cout() { return boisson.cout() + 0.20; }
}
public class Moka extends DecorateurCondiment {
    public Moka(Boisson b) { super(b); }
    public String getDescription() { return boisson.getDescription() + ", moka"; }
    public double cout() { return boisson.cout() + 0.30; }
}
public class Soja extends DecorateurCondiment {
    public Soja(Boisson b) { super(b); }
    public String getDescription() { return boisson.getDescription() + ", soja"; }
    public double cout() { return boisson.cout() + 0.40; }
}
public class Creme extends DecorateurCondiment {
    public Creme(Boisson b) { super(b); }
    public String getDescription() { return boisson.getDescription() + ", crème"; }
    public double cout() { return boisson.cout() + 0.50; }
}

public class Main {
    public static void main(String[] args) {
        Boisson b1 = new Moka(new Moka(new Cafe()));      // double dose de moka
        Boisson b2 = new Lait(new Soja(new Cafe()));
        for (Boisson b : new Boisson[]{b1, b2}) {
            System.out.println("- " + b.getDescription() + " : " + String.format("%.2f", b.cout()));
        }
    }
}
```
Nouveau condiment (caramel) = **une** nouvelle classe. On ne touche ni à `Cafe` ni aux autres condiments.

## ⚖️ Avantages / inconvénients
- ✅ Plus flexible que l'héritage (statique) : on décore **à l'exécution** et on combine librement.
- ✅ Évite des classes monolithiques en haut de la hiérarchie.
- ❌ Casse l'**identité** de l'objet : le décorateur n'est pas le même objet que le composant.
- ❌ Beaucoup de petits objets qui se ressemblent, difficiles à déboguer.
- ❌ Un décorateur ne peut pas **ajouter de méthode** visible par le client, puisque l'interface doit rester celle du composant.
- ❌ On ajoute facilement une décoration, mais on ne peut pas en **retirer** une du milieu de la pile.

## ⚠️ Pièges d'examen
- Oublier que le décorateur **est aussi** un composant (`implements`/`extends Component`) : sans ça, pas d'empilement possible.
- Mettre la référence décorée dans les décorateurs concrets au lieu de la classe abstraite `Decorator` (pour éviter de dupliquer).
- Une classe abstraite `Decorator` n'est **pas obligatoire** s'il n'y a qu'**une** seule responsabilité à ajouter.
- Le code client doit montrer l'**imbrication** : `new Collector(new FiltreParalyse(new CarteGraphiquePikachu()))` (examen 2025-26, question 9d).

## 🔗 À ne pas confondre avec
- [[DP - Procuration]] : même structure, mais le proxy **contrôle l'accès** et ne s'empile pas.
- [[DP - Composite]] : même composition récursive, mais il porte sur la **représentation** (un arbre d'éléments traités pareil), alors que le décorateur porte sur l'**ajout de responsabilités**. Un décorateur est un composite « dégénéré » avec un seul enfant.
- [[DP - Adaptateur]] : il **change** l'interface. Le décorateur la **conserve**.
