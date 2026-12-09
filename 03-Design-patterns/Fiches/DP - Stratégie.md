---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Comportement"
famille: comportement
portée: objet
maîtrise: "à revoir"
aliases:
  - Strategy
  - Policy
tags:
  - fiche
  - design-pattern
---
# 🔁 Stratégie (Strategy)
⬆️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Définir une **famille d'algorithmes**, **encapsuler** chacun d'eux, et les rendre **interchangeables**. Permettre aux algorithmes d'évoluer indépendamment des clients qui les utilisent.

> [!tip] Je le reconnais quand…
> - il existe **plusieurs façons** de faire la même chose (algorithmes de tri, de mise en forme, de compression, comportements d'un joueur ou d'une IA…) et on veut **choisir ou changer à l'exécution** ;
> - une classe contient un gros `if/switch` qui choisit **comment** faire un calcul ;
> - en Java : `Comparator` passé à `sort()`, et `LayoutManager` (`BorderLayout`, `FlowLayout`…) passé à un `Container` (TD7, question 6).

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : il y a plusieurs algorithmes de mise en forme d'un document (retours à la ligne…), aucun n'est le meilleur, et on veut pouvoir en changer.
2. **Fausses bonnes idées** : une méthode `format()` dans `Glyph` (on ne peut ni changer ni ajouter d'algorithme sans modifier `Glyph`) ou une sous-classe de `Glyph` par algorithme (couplage, et impossible de changer à l'exécution).
3. **La solution** : chaque algorithme va dans **sa propre classe**, derrière une interface commune. Le contexte **a** une stratégie (composition) et lui **délègue** le travail. On peut la changer avec un setter.

Métaphore du cours : pour aller à l'aéroport, un voyageur choisit entre plusieurs modes de transport selon le prix, le confort ou le temps de trajet.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Strategy** | interface commune à tous les algorithmes |
| **ConcreteStrategy** | implémente un algorithme |
| **Context** | garde une référence vers une stratégie, lui délègue, et peut lui fournir ses données |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Client
  class Context {
    -strategy Strategy
    +setStrategy(s Strategy) void
    +contextInterface() void
  }
  class Strategy {
    <<interface>>
    +algorithmInterface() void
  }
  class ConcreteStrategyA {
    +algorithmInterface() void
  }
  class ConcreteStrategyB {
    +algorithmInterface() void
  }
  Client ..> ConcreteStrategyA : choisit
  Client --> Context
  Context o--> "1" Strategy : strategy
  Strategy <|.. ConcreteStrategyA
  Strategy <|.. ConcreteStrategyB
  note for Context "contextInterface() : strategy.algorithmInterface()"
```

## ☕ Squelette Java (exemple du cours : la mise en forme)
```java
public interface Formatter { String format(String texte); }

public class FormatMajuscules implements Formatter {
    public String format(String t) { return t.toUpperCase(); }
}
public class FormatTeX implements Formatter {
    public String format(String t) { return "\\textbf{" + t + "}"; }
}

public class DocumentTexte {                         // Context
    private Formatter formatter = new FormatMajuscules();
    public void setFormatter(Formatter f) { formatter = f; }   // changement à l'exécution
    public void afficher(String t) { System.out.println(formatter.format(t)); }
}

public class ClientStrategie {
    public static void main(String[] args) {
        DocumentTexte d = new DocumentTexte();
        d.afficher("design patterns");
        d.setFormatter(new FormatTeX());
        d.afficher("design patterns");
    }
}
```

## 🎯 Exemple concret : pierre-feuille-ciseaux (TD7)
Un `Joueur` a un nom, un score et une **stratégie** pour choisir son coup : aléatoire, toujours le même coup, ou demander à l'utilisateur.

```mermaid
classDiagram
  direction LR
  class Attaque {
    <<enumeration>>
    PIERRE
    FEUILLE
    CISEAUX
    +bat(a Attaque) boolean
  }
  class Joueur {
    -nom String
    -score int
    -strategie Strategie
    +jouer() Attaque
    +ajouterUnPoint() void
    +setStrategie(s Strategie) void
  }
  class Strategie {
    <<interface>>
    +choisir() Attaque
  }
  class StrategieAleatoire {
    -random Random
  }
  class StrategieFixe {
    -coup Attaque
  }
  class StrategieHumaine {
    -scanner Scanner
  }
  Joueur o--> "1" Strategie : strategie
  Strategie <|.. StrategieAleatoire
  Strategie <|.. StrategieFixe
  Strategie <|.. StrategieHumaine
  Strategie ..> Attaque
```

```java
import java.util.Random;
import java.util.Scanner;

public enum Attaque {
    PIERRE, FEUILLE, CISEAUX;
    public boolean bat(Attaque autre) {
        return (this == PIERRE && autre == CISEAUX)
            || (this == CISEAUX && autre == FEUILLE)
            || (this == FEUILLE && autre == PIERRE);
    }
}

public interface Strategie { Attaque choisir(); }

public class StrategieAleatoire implements Strategie {
    private final Random random;
    public StrategieAleatoire(long graine) { random = new Random(graine); }
    public Attaque choisir() { return Attaque.values()[random.nextInt(3)]; }
}
public class StrategieFixe implements Strategie {
    private final Attaque coup;
    public StrategieFixe(Attaque coup) { this.coup = coup; }   // fixée à la création
    public Attaque choisir() { return coup; }
}
public class StrategieHumaine implements Strategie {
    private final Scanner sc = new Scanner(System.in);
    public Attaque choisir() {
        System.out.print("Pierre, feuille ou ciseaux ? ");
        return Attaque.valueOf(sc.nextLine().trim().toUpperCase());
    }
}

public class Joueur {                                         // Context
    private final String nom;
    private int score;
    private Strategie strategie;
    public Joueur(String nom, Strategie s) { this.nom = nom; this.strategie = s; }
    public void setStrategie(Strategie s) { strategie = s; }
    public Attaque jouer() { return strategie.choisir(); }   // délégation
    public void ajouterUnPoint() { score++; }
    public String toString() { return nom + " : " + score; }
}

public class Main {
    public static void main(String[] args) {
        Joueur alice = new Joueur("Alice", new StrategieAleatoire(42));
        Joueur bob = new Joueur("Bob", new StrategieFixe(Attaque.PIERRE));
        for (int manche = 0; manche < 10; manche++) {
            Attaque a = alice.jouer(), b = bob.jouer();
            if (a.bat(b)) alice.ajouterUnPoint();
            else if (b.bat(a)) bob.ajouterUnPoint();
        }
        System.out.println(alice + " / " + bob);
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ Une **alternative à l'héritage** du contexte pour varier les comportements.
- ✅ L'algorithme est séparé du contexte : on peut **changer à l'exécution**, et chaque partie évolue indépendamment.
- ✅ **Élimine les conditionnelles** de choix d'algorithme.
- ✅ On peut proposer des compromis différents (temps ou mémoire).
- ❌ **Augmente le nombre d'objets**.
- ❌ Le client doit **connaître** les stratégies pour choisir la bonne.
- ❌ Toutes les stratégies partagent la même interface, même si certaines n'ont pas besoin de toutes les données, ce qui coûte en communication avec le contexte.

## 🛠️ Comment la stratégie accède aux données ? (cours)
1. Les données sont **passées en paramètres** : `algorithm(Data d)`. Contexte et stratégie sont découplés.
2. Le contexte **se passe lui-même** : `algorithm(Context c)`, et la stratégie lui demande ce dont elle a besoin. C'est un couplage plus fort, et en Java on utilise des classes internes.

## ⚠️ Pièges d'examen
- C'est le **client** qui choisit la stratégie et la donne au contexte (constructeur ou setter), pas la stratégie qui change toute seule. Si l'objet change de comportement **tout seul** selon ce qui lui arrive, c'est [[DP - État]].
- Le contexte **délègue**, il ne contient pas de `switch` sur le type de stratégie.
- TD7, question 6 : `Container` est le contexte, `LayoutManager` la stratégie, et `BorderLayout`/`FlowLayout` les stratégies concrètes. `setLayout()` change la stratégie à l'exécution.

## 🔗 À ne pas confondre avec
- [[DP - État]] : même diagramme, intention différente. **État** = comportement dépendant de l'état interne, avec transitions automatiques. **Stratégie** = algorithme interchangeable, choisi de l'extérieur.
- [[DP - Commande]] : elle encapsule une **requête** (à exécuter, stocker, annuler), pas une **façon de calculer**.
- [[DP - Méthode de fabrique]] : elle fait varier la **création** par héritage. La stratégie fait varier un **algorithme** par composition.
