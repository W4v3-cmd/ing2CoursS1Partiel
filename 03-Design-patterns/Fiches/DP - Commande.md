---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Comportement"
famille: comportement
portée: objet
maîtrise: "à revoir"
aliases:
  - Command
  - Action
tags:
  - fiche
  - design-pattern
---
# 🔁 Commande (Command, Action)
⬆️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> **Encapsuler une requête comme un objet**, pour permettre de gérer une **file d'attente** ou un **historique** de requêtes et d'assurer le traitement des **opérations réversibles** (annuler/refaire).

> [!tip] Je le reconnais quand…
> - il faut **annuler** (undo) ou **refaire** (redo) des actions, garder un **historique**, les **mettre en file** ou les exécuter **plus tard** ;
> - une même action peut être déclenchée depuis un menu, une icône ou un raccourci ;
> - dans un diagramme : une interface avec **une seule méthode** du type `execute()` / `lancer()`, des classes concrètes qui gardent une **référence vers l'objet qui fait le vrai travail**, et une classe qui **stocke une liste** de ces objets puis les exécute.
>
> Exemple du rattrapage : `Sort` (`+lancer()`) = Command ; `Renforcement(a: Arme)` et `FlammeDAnor(p: Personnage)` = ConcreteCommand ; `Arme` et `Personnage` = Receiver ; `Magicien` (`-sorts`, `chargerSort`, `lancerSorts`) = Invoker.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : l'éditeur a un vocabulaire d'opérations (copier, coller, aller à la page…) déclenchables de plusieurs façons, et on veut pouvoir les **défaire**.
2. **La question** : comment déclencher un traitement **sans savoir de quoi il s'agit ni qui l'effectue** ?
3. **La solution** : chaque opération devient **un objet** avec une méthode `execute()`. Celui qui déclenche (l'invocateur) ne connaît que l'interface `Command`. Celui qui fait le travail (le récepteur) est connu **seulement** de la commande concrète.

Métaphore du cours : au restaurant, le serveur écrit la commande sur un ticket et l'envoie en cuisine. Les cuisiniers la traitent plus tard, et le serveur n'a pas besoin de savoir cuisiner.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Command** | interface : `execute()` (et souvent `undo()`) |
| **ConcreteCommand** | lie **un récepteur** et **une action**, et implémente `execute()` en appelant le récepteur |
| **Client** | crée la commande concrète et lui donne son récepteur |
| **Invoker** | stocke la commande et appelle `execute()` (bouton, menu, historique…) |
| **Receiver** | sait **faire** réellement l'opération |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Client
  class Invoker {
    -historique List~Command~
    +executer(c Command) void
    +annuler() void
  }
  class Command {
    <<interface>>
    +execute() void
    +undo() void
  }
  class ConcreteCommand {
    -receiver Receiver
    -etatAvant
    +execute() void
    +undo() void
  }
  class Receiver {
    +action() void
  }
  Invoker o--> "*" Command
  Command <|.. ConcreteCommand
  ConcreteCommand --> Receiver : receiver
  Client ..> ConcreteCommand : crée
  Client ..> Receiver
  note for ConcreteCommand "execute() : receiver.action()"
```
Collaboration : (1) le client crée la commande avec son récepteur, (2) l'invocateur la stocke, (3) l'invocateur appelle `execute()`, (4) la commande appelle le récepteur.

## ☕ Squelette Java
```java
public interface Command {
    void execute();
    void undo();
}

public class Lumiere {                                  // Receiver
    private boolean allumee;
    public void allumer() { allumee = true;  System.out.println("lumière ON"); }
    public void eteindre() { allumee = false; System.out.println("lumière OFF"); }
}

public class AllumerCommande implements Command {       // ConcreteCommand
    private final Lumiere lumiere;
    public AllumerCommande(Lumiere l) { this.lumiere = l; }
    public void execute() { lumiere.allumer(); }
    public void undo() { lumiere.eteindre(); }
}

public class Telecommande {                             // Invoker
    private final java.util.Deque<Command> historique = new java.util.ArrayDeque<>();
    public void appuyer(Command c) { c.execute(); historique.push(c); }
    public void annuler() { if (!historique.isEmpty()) historique.pop().undo(); }
}

public class ClientCommande {
    public static void main(String[] args) {
        Telecommande t = new Telecommande();
        t.appuyer(new AllumerCommande(new Lumiere()));
        t.annuler();
    }
}
```

## 🎯 Exemple concret : l'énigme des bidons (TD5)
Obtenir **4 L** avec un bidon de 3 L et un bidon de 5 L. Actions possibles : **remplir**, **vider**, **transvaser**. L'utilisateur peut **revenir en arrière**, et on affiche à la fin la séquence d'actions retenue.

```mermaid
classDiagram
  direction LR
  class Action {
    <<interface>>
    +executer() void
    +annuler() void
  }
  class Remplir {
    -bidon Bidon
    -avant int
  }
  class Vider {
    -bidon Bidon
    -avant int
  }
  class Transvaser {
    -source Bidon
    -cible Bidon
    -avantSource int
    -avantCible int
  }
  class Bidon {
    -capacite int
    -volume int
    +remplir() void
    +vider() void
    +transvaserVers(b Bidon) void
  }
  class Simulateur {
    -historique Deque~Action~
    +jouer(a Action) void
    +annuler() void
    +afficherSolution() void
  }
  Action <|.. Remplir
  Action <|.. Vider
  Action <|.. Transvaser
  Remplir --> Bidon
  Vider --> Bidon
  Transvaser --> "2" Bidon
  Simulateur o--> "*" Action
```

```java
public class Bidon {                                   // Receiver
    private final String nom;
    private final int capacite;
    private int volume;
    public Bidon(String nom, int capacite) { this.nom = nom; this.capacite = capacite; }
    public void remplir() { volume = capacite; }
    public void vider() { volume = 0; }
    public void transvaserVers(Bidon b) {
        int qte = Math.min(volume, b.capacite - b.volume);
        volume -= qte; b.volume += qte;
    }
    public int getVolume() { return volume; }
    public void setVolume(int v) { volume = v; }       // utile pour annuler
    public String toString() { return nom + "=" + volume + "/" + capacite; }
}

public interface Action {                              // Command
    void executer();
    void annuler();
}

public class Remplir implements Action {
    private final Bidon b; private int avant;
    public Remplir(Bidon b) { this.b = b; }
    public void executer() { avant = b.getVolume(); b.remplir(); }
    public void annuler() { b.setVolume(avant); }      // on mémorise l'état avant
    public String toString() { return "remplir " + b.toString().split("=")[0]; }
}
public class Vider implements Action {
    private final Bidon b; private int avant;
    public Vider(Bidon b) { this.b = b; }
    public void executer() { avant = b.getVolume(); b.vider(); }
    public void annuler() { b.setVolume(avant); }
    public String toString() { return "vider " + b.toString().split("=")[0]; }
}
public class Transvaser implements Action {
    private final Bidon src, dst; private int avantSrc, avantDst;
    public Transvaser(Bidon s, Bidon d) { src = s; dst = d; }
    public void executer() { avantSrc = src.getVolume(); avantDst = dst.getVolume(); src.transvaserVers(dst); }
    public void annuler() { src.setVolume(avantSrc); dst.setVolume(avantDst); }
    public String toString() { return "transvaser " + src.toString().split("=")[0] + "->" + dst.toString().split("=")[0]; }
}

public class Simulateur {                              // Invoker
    private final java.util.Deque<Action> historique = new java.util.ArrayDeque<>();
    public void jouer(Action a) { a.executer(); historique.push(a); }
    public void annuler() { if (!historique.isEmpty()) historique.pop().annuler(); }
    public void afficherSolution() {
        java.util.List<Action> l = new java.util.ArrayList<>(historique);
        java.util.Collections.reverse(l);              // ordre chronologique
        System.out.println("Solution : " + l);
    }
}

public class Main {
    public static void main(String[] args) {
        Bidon b3 = new Bidon("B3", 3), b5 = new Bidon("B5", 5);
        Simulateur s = new Simulateur();
        s.jouer(new Remplir(b5));
        s.jouer(new Vider(b5));            // erreur de l'utilisateur…
        s.annuler();                       // … qu'il annule (B5 revient à 5)
        s.jouer(new Transvaser(b5, b3));   // B5=2, B3=3
        s.jouer(new Vider(b3));            // B3=0
        s.jouer(new Transvaser(b5, b3));   // B5=0, B3=2
        s.jouer(new Remplir(b5));          // B5=5
        s.jouer(new Transvaser(b5, b3));   // B3 a besoin d'1 L -> B5=4
        System.out.println(b3 + " " + b5);
        s.afficherSolution();              // l'action annulée n'apparaît pas
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ **Découple** l'objet qui invoque (bouton, menu, magicien) de celui qui réalise l'opération (récepteur).
- ✅ Les commandes sont des objets « de première classe » : on peut les stocker, les passer en paramètre, les étendre.
- ✅ On peut les regrouper en **macro-commande** (une commande composite, voir [[DP - Composite]]).
- ✅ Ajouter une commande ne modifie pas le code existant.
- ❌ Une classe par action, donc beaucoup de petites classes.

## 🛠️ Variantes d'implémentation
- Commande **simple** (elle délègue tout au récepteur) ou **intelligente** (elle fait tout elle-même, sans récepteur).
- **Undo/redo** : la commande doit **mémoriser l'état avant** (`avant`), et l'invocateur garde une **pile** d'historique (une seconde pile pour le redo).
- Exemples Java : `Runnable`, `javax.swing.AbstractAction`, `UndoableEdit`.

## ⚠️ Pièges d'examen
- L'invocateur ne doit **jamais** appeler directement le récepteur : il ne connaît que `Command`.
- Pour l'annulation, il faut **stocker l'état avant** dans la commande. Faire l'action inverse ne marche pas toujours (un transvasement n'est pas réversible tout seul).
- Ne pas confondre le **Client** (qui crée et configure la commande) et l'**Invoker** (qui l'exécute).

## 🔗 À ne pas confondre avec
- [[DP - Stratégie]] : un objet qui encapsule **un algorithme** interchangeable, alors que la commande encapsule **une requête** (avec son récepteur) qu'on peut stocker et annuler.
- [[DP - Observateur]] : un écouteur (listener) Swing est un observateur, mais `AbstractAction` est une commande.
