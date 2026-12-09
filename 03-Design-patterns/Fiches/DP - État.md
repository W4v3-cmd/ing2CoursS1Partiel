---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Comportement"
famille: comportement
portée: objet
maîtrise: "à revoir"
aliases:
  - State
  - Etat
tags:
  - fiche
  - design-pattern
---
# 🔁 État (State)
⬆️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Permettre de **modifier le comportement d'un objet lorsque son état interne change** (tout se passe comme si l'objet **changeait de classe**).

> [!tip] Je le reconnais quand…
> - un objet a des **états** (Normal, Paralysé, Endormi, Empoisonné ; nouveau document, document existant ; digicode à l'état 0, 1, 2, 3) et **ses méthodes se comportent différemment selon l'état** ;
> - le code naïf est plein de `switch (etat)` / `if (etat == …)` **répétés dans plusieurs méthodes** ;
> - il y a une **machine à états** (TD7, le digicode).
>
> Examen 2025-26, question 8 : le système d'états des Pokémon. Le corrigé détaillé est ci-dessous.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : sauvegarder un document ne se fait pas pareil s'il est nouveau, déjà sur le disque ou récupéré après un crash.
2. **La solution naïve** : une constante (`String` ou `enum`) et des conditionnelles. Les **mêmes** `if/switch` se retrouvent dans plusieurs méthodes, et ajouter un état oblige à modifier **toutes** ces méthodes (violation d'ouvert-fermé).
3. **La solution État** : **chaque branche des conditionnelles devient une classe**. Toutes implémentent une interface `State`. Le contexte garde une référence vers **l'état courant** et lui **délègue** les appels. Changer d'état, c'est remplacer cet objet.

> [!example] Pourquoi c'est mieux qu'un `String` ou un `enum` (question 8a, 1 point)
> - Le comportement de chaque état est **regroupé dans une seule classe**, au lieu d'être éparpillé dans des `switch` répétés dans `peutAttaquer()`, `finDeTour()`, etc.
> - **Ajouter un état** (Brûlé, Confus…) = ajouter **une classe**, sans modifier `Pokemon` ni les autres états (principe ouvert-fermé).
> - Les **transitions** deviennent **explicites** (Paralysé → Normal à la fin du tour), et on élimine les conditionnelles.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Context** | l'interface utilisée par les clients ; garde une référence vers le `ConcreteState` courant et lui délègue les requêtes |
| **State** | interface qui encapsule le comportement associé à un état |
| **ConcreteState** | implémente le comportement d'un état (et souvent décide de la **transition** suivante) |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Context {
    -state State
    +request() void
    +setState(s State) void
  }
  class State {
    <<interface>>
    +handle(c Context) void
  }
  class ConcreteStateA {
    +handle(c Context) void
  }
  class ConcreteStateB {
    +handle(c Context) void
  }
  Context o--> "1" State : state
  State <|.. ConcreteStateA
  State <|.. ConcreteStateB
  note for Context "request() : state.handle(this)"
  note for ConcreteStateA "handle(c) : ... puis c.setState(new ConcreteStateB())"
```

## ☕ Squelette Java (exemple du cours : sauvegarde d'un document)
```java
public interface DocumentState {
    void save(Document d);
}

public class NouveauDocument implements DocumentState {
    public void save(Document d) {
        System.out.println("demander un nom de fichier, puis écrire");
        d.setState(new DocumentExistant());          // transition
    }
}
public class DocumentExistant implements DocumentState {
    public void save(Document d) { System.out.println("écraser le fichier existant"); }
}

public class Document {                              // Context
    private DocumentState state = new NouveauDocument();
    public void setState(DocumentState s) { state = s; }
    public void save() { state.save(this); }         // délégation à l'état courant
}

public class ClientEtat {
    public static void main(String[] args) {
        Document d = new Document();
        d.save();   // 1re fois : comportement « nouveau »
        d.save();   // ensuite : comportement « existant »
    }
}
```

## 🎯 Exemple concret : les états des Pokémon (examen 2025-26, question 8)
- **Normal** : il peut attaquer, et rien ne se passe en fin de tour.
- **Paralysé** : il ne peut pas attaquer au prochain tour, puis redevient Normal.
- **Endormi** : il ne peut pas attaquer ; à chaque fin de tour, il a 50 % de chances de se réveiller.
- **Empoisonné** : il peut attaquer, mais perd 10 PV à chaque fin de tour.

**(b) Diagramme de classes**
```mermaid
classDiagram
  class Pokemon {
    -nom String
    -pv int
    -attaque int
    -etat EtatPokemon
    +setEtat(e EtatPokemon) void
    +peutAttaquer() boolean
    +attaquer(p Pokemon) boolean
    +finDeTour() void
    +getPv() int
    +setPv(pv int) void
  }
  class EtatPokemon {
    <<interface>>
    +peutAttaquer() boolean
    +finDeTour(p Pokemon) void
  }
  class Normal
  class Paralyse
  class Endormi {
    -random Random
  }
  class Empoisonne
  Pokemon o--> "1" EtatPokemon : etat
  EtatPokemon <|.. Normal
  EtatPokemon <|.. Paralyse
  EtatPokemon <|.. Endormi
  EtatPokemon <|.. Empoisonne
  note for Pokemon "peutAttaquer() : return !estKO() && etat.peutAttaquer()"
  note for Paralyse "finDeTour(p) : p.setEtat(new Normal())"
```

**(c) Implémentation Java**
```java
import java.util.Random;

public interface EtatPokemon {
    boolean peutAttaquer();
    void finDeTour(Pokemon p);
}

public class Normal implements EtatPokemon {
    public boolean peutAttaquer() { return true; }
    public void finDeTour(Pokemon p) { }                      // aucun effet
    public String toString() { return "Normal"; }
}

public class Paralyse implements EtatPokemon {
    public boolean peutAttaquer() { return false; }
    public void finDeTour(Pokemon p) { p.setEtat(new Normal()); }   // transition
    public String toString() { return "Paralysé"; }
}

public class Endormi implements EtatPokemon {
    private final Random random = new Random();
    public boolean peutAttaquer() { return false; }
    public void finDeTour(Pokemon p) {
        if (random.nextBoolean()) p.setEtat(new Normal());     // 50 % de chances
    }
    public String toString() { return "Endormi"; }
}

public class Empoisonne implements EtatPokemon {
    public boolean peutAttaquer() { return true; }
    public void finDeTour(Pokemon p) { p.setPv(p.getPv() - 10); }
    public String toString() { return "Empoisonné"; }
}

public class Pokemon {                                         // Context
    private final String nom;
    private int pv;
    private final int attaque;
    private EtatPokemon etat = new Normal();                   // état initial

    public Pokemon(String nom, int pv, int attaque) { this.nom = nom; this.pv = pv; this.attaque = attaque; }

    public void setEtat(EtatPokemon e) { etat = e; }
    public EtatPokemon getEtat() { return etat; }
    public int getPv() { return pv; }
    public void setPv(int pv) { this.pv = Math.max(0, pv); }
    public boolean estKO() { return pv == 0; }

    public boolean peutAttaquer() { return !estKO() && etat.peutAttaquer(); }   // délégation
    public boolean attaquer(Pokemon cible) {
        if (!peutAttaquer()) return false;
        cible.setPv(cible.getPv() - attaque);
        return true;
    }
    public void finDeTour() { etat.finDeTour(this); }                          // délégation
    public String toString() { return nom + " (" + pv + " PV, " + etat + ")"; }
}
```

**(d) Code client** : Pikachu est paralysé, ne peut pas attaquer, puis redevient Normal à la fin de son tour.
```java
public class Main {
    public static void main(String[] args) {
        Pokemon pikachu = new Pokemon("Pikachu", 60, 20);
        Pokemon salameche = new Pokemon("Salamèche", 50, 10);

        pikachu.setEtat(new Paralyse());
        System.out.println(pikachu + " attaque ? " + pikachu.attaquer(salameche));  // false
        pikachu.finDeTour();                                                         // -> Normal
        System.out.println(pikachu + " attaque ? " + pikachu.attaquer(salameche));  // true
        System.out.println(salameche);
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ Sépare les comportements **état par état**, chacun dans sa classe.
- ✅ Ajouter ou supprimer des états et des transitions devient facile.
- ✅ **Élimine les conditionnelles**.
- ✅ Rend les **transitions explicites**.
- ❌ **Augmente le nombre d'objets** (une classe par état).

## 🛠️ Questions d'implémentation (cours)
- **Qui définit les transitions ?** Le `Context` pour les cas simples, ou les `ConcreteState` (plus flexible, mais les états se connaissent entre eux). Ci-dessus, c'est `Paralyse` qui décide de repasser à `Normal`.
- **Quand créer les états ?** À la demande (`new Normal()`, comme ci-dessus) si les changements sont rares, ou **une seule fois à l'avance** (des attributs ou des singletons partagés) s'ils sont fréquents.
- Les états ont souvent besoin d'un accès privilégié au contexte : on leur passe `this`, ou on en fait des classes internes.

## ⚠️ Pièges d'examen
- Le contexte **délègue** (`etat.peutAttaquer()`), il ne fait **pas** de `if (etat instanceof Paralyse)`.
- Penser à l'**état initial** dans le contexte (`= new Normal()`).
- Pour donner aux états accès au contexte, passer `this` en paramètre (`finDeTour(Pokemon p)`).

## 🔗 À ne pas confondre avec
- [[DP - Stratégie]] : le diagramme est **identique** (composition + délégation), mais l'**intention** diffère. Un `State` encapsule un comportement **qui dépend de l'état** et gère les **transitions** (l'objet change d'état tout seul). Une `Strategy` encapsule **un algorithme** choisi de l'extérieur par le client, et les stratégies ne se connaissent pas.
