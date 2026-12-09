---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Comportement"
famille: comportement
portée: objet
maîtrise: "à revoir"
aliases:
  - Observer
  - Publish-Subscribe
  - Listener
tags:
  - fiche
  - design-pattern
---
# 🔁 Observateur (Observer)
⬆️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Définir une **interdépendance de type un à plusieurs**, de telle sorte que si un objet change d'état, **tous ceux qui en dépendent en soient notifiés et mis à jour automatiquement**.

> [!tip] Je le reconnais quand…
> - « **notifier automatiquement** », « **prévenir** », « **mettre à jour** l'affichage quand… change » (examen 2025-26, question 4 : l'interface du Pokédex quand les PV changent) ;
> - un événement doit déclencher des réactions **dans plusieurs classes** dont le nombre peut varier, et on veut **limiter le couplage** (rattrapage, question 5 : l'Œil de Sauron, les Nazgûls, la musique et les graphismes réagissent quand on porte l'anneau) ;
> - MVC : la vue observe le modèle. Les listeners Swing sont des observateurs.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème (MVC)** : plusieurs vues (tableau, graphique, camembert) affichent les mêmes données. Quand les données changent, toutes les vues doivent être à jour.
2. **Le piège** : si le modèle appelle directement chaque vue, on a un **couplage fort**, et ajouter une vue oblige à modifier le modèle.
3. **La solution** : le sujet garde une **liste d'observateurs** qu'il ne connaît que par une interface `update()`. Les observateurs **s'abonnent** eux-mêmes. À chaque changement, le sujet **notifie** tout le monde.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Subject** | connaît ses observateurs (en nombre quelconque), fournit `attach()` / `detach()` / `notify()` |
| **Observer** | interface de mise à jour : `update()` |
| **ConcreteSubject** | garde l'état intéressant et appelle `notify()` quand il change |
| **ConcreteObserver** | garde une référence au sujet si besoin, et implémente `update()` pour rester cohérent avec lui |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  class Subject {
    <<abstract>>
    -observers List~Observer~
    +attach(o Observer) void
    +detach(o Observer) void
    #notifyObservers() void
  }
  class ConcreteSubject {
    -state
    +getState()
    +setState(s) void
  }
  class Observer {
    <<interface>>
    +update(s Subject) void
  }
  class ConcreteObserver {
    -observerState
    +update(s Subject) void
  }
  Subject <|-- ConcreteSubject
  Subject o--> "*" Observer : observers
  Observer <|.. ConcreteObserver
  ConcreteObserver ..> ConcreteSubject : lit l'état
  note for Subject "notifyObservers() : pour chaque o, o.update(this)"
  note for ConcreteSubject "setState() : state = s puis notifyObservers()"
```

## ☕ Squelette Java
```java
import java.util.ArrayList;
import java.util.List;

public interface Observer { void update(Subject s); }

public abstract class Subject {
    private final List<Observer> observers = new ArrayList<>();
    public void attach(Observer o) { observers.add(o); }
    public void detach(Observer o) { observers.remove(o); }
    protected void notifyObservers() {
        for (Observer o : observers) o.update(this);
    }
}

public class Thermometre extends Subject {
    private int temperature;
    public int getTemperature() { return temperature; }
    public void setTemperature(int t) {
        temperature = t;          // d'abord mettre à jour l'état…
        notifyObservers();        // … ensuite notifier
    }
}

public class Afficheur implements Observer {
    public void update(Subject s) {                     // modèle PULL : on lit le sujet
        System.out.println("affichage : " + ((Thermometre) s).getTemperature() + "°C");
    }
}

public class ClientObservateur {
    public static void main(String[] args) {
        Thermometre t = new Thermometre();
        t.attach(new Afficheur());
        t.setTemperature(21);
    }
}
```

## 🎯 Exemple concret : l'Anneau Unique (rattrapage 2025-26, question 5)
Quand le porteur passe l'anneau à son doigt, l'**Œil de Sauron** devient rouge et le regarde, les **Nazgûls** avancent vers lui, et la musique change. On veut limiter le couplage entre `AnneauUnique` et ces classes.

```mermaid
classDiagram
  direction LR
  class AnneauUnique {
    -observateurs List~ObservateurAnneau~
    -porteur Personnage
    +attacher(o ObservateurAnneau) void
    +detacher(o ObservateurAnneau) void
    +porter() void
    -notifier() void
  }
  class ObservateurAnneau {
    <<interface>>
    +anneauPorte(porteur Personnage) void
  }
  class OeilDeSauron {
    -estRouge boolean
    +anneauPorte(porteur Personnage) void
  }
  class Nazgul {
    +anneauPorte(porteur Personnage) void
  }
  class Musique {
    +anneauPorte(porteur Personnage) void
  }
  AnneauUnique o--> "*" ObservateurAnneau : observateurs
  ObservateurAnneau <|.. OeilDeSauron
  ObservateurAnneau <|.. Nazgul
  ObservateurAnneau <|.. Musique
  AnneauUnique --> "0..1" Personnage : porteur
```

```java
public class Personnage {
    private final String nom;
    public Personnage(String nom) { this.nom = nom; }
    public String getNom() { return nom; }
}

public interface ObservateurAnneau {
    void anneauPorte(Personnage porteur);          // modèle PUSH : on envoie l'info utile
}

public class AnneauUnique {                   // le sujet
    private final java.util.List<ObservateurAnneau> observateurs = new java.util.ArrayList<>();
    private Personnage porteur;
    public void attacher(ObservateurAnneau o) { observateurs.add(o); }
    public void detacher(ObservateurAnneau o) { observateurs.remove(o); }
    public void setPorteur(Personnage p) { porteur = p; }
    public void porter() {
        System.out.println(porteur.getNom() + " passe l'Anneau Unique à son doigt");
        notifier();
    }
    private void notifier() {
        for (ObservateurAnneau o : observateurs) o.anneauPorte(porteur);
    }
}

public class OeilDeSauron implements ObservateurAnneau {
    private boolean estRouge;
    public void anneauPorte(Personnage p) {
        estRouge = true;
        System.out.println("L'Œil de Sauron devient rouge et regarde " + p.getNom());
    }
}
public class Nazgul implements ObservateurAnneau {
    public void anneauPorte(Personnage p) { System.out.println("Un Nazgûl avance vers " + p.getNom()); }
}

public class Main {
    public static void main(String[] args) {
        AnneauUnique anneau = new AnneauUnique();
        anneau.attacher(new OeilDeSauron());
        anneau.attacher(new Nazgul());
        anneau.setPorteur(new Personnage("Frodon"));
        anneau.porter();
    }
}
```
`AnneauUnique` ne connaît **aucune** classe concrète d'observateur. Ajouter la musique = une classe `Musique` + un `attacher`.

## 🔄 Push ou pull ? (question d'implémentation classique)
- **Push** : le sujet envoie les données utiles (`update(Data d)`, ici `anneauPorte(porteur)`). C'est simple, mais il peut envoyer des informations superflues.
- **Pull** : le sujet envoie juste « j'ai changé » (`update(Subject s)`) et l'observateur vient lire ce qu'il veut. C'est plus découplé, mais l'observateur doit deviner ce qui a changé.

## ☕ Avec l'API Java (TD5, les fleurs et les pollinisateurs)
`java.util.Observer`/`Observable` sont **dépréciés**. Le TD propose `java.beans` :
```java
import java.beans.PropertyChangeListener;
import java.beans.PropertyChangeSupport;

public class Fleur {
    private final PropertyChangeSupport support = new PropertyChangeSupport(this);  // composition
    private boolean ouverte;
    public void addPropertyChangeListener(PropertyChangeListener l) { support.addPropertyChangeListener(l); }
    public void setOuverte(boolean o) {
        boolean ancien = ouverte; ouverte = o;
        support.firePropertyChange("ouverte", ancien, o);   // notifie les listeners
    }
}

public class DemoBeans {
    public static void main(String[] args) {
        Fleur rose = new Fleur();
        rose.addPropertyChangeListener(e -> System.out.println("L'abeille butine (" + e.getPropertyName() + " = " + e.getNewValue() + ")"));
        rose.setOuverte(true);
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ **Couplage faible** : le sujet ne connaît que l'interface `Observer`. On réutilise les sujets sans les observateurs, et inversement.
- ✅ On ajoute ou retire des observateurs **à chaud**, sans modifier le sujet.
- ✅ Diffusion (broadcast) à tous les abonnés.
- ❌ Risque de **cascades** de mises à jour inattendues et coûteuses, puisque les observateurs s'ignorent entre eux.
- ❌ Avec un simple `update()`, l'observateur doit deviner **ce qui a changé**.

## ⚠️ Pièges d'examen
- Le sujet doit **mettre à jour son état AVANT** de notifier.
- La liste des observateurs est typée par l'**interface** `Observer`, jamais par les classes concrètes.
- Quand un sujet est détruit, on **notifie** les observateurs, on ne les détruit pas.
- Un observateur peut lui-même être un sujet.

## 🔗 À ne pas confondre avec
- [[DP - Commande]] : elle encapsule **une** requête pour **un** récepteur, alors que l'observateur diffuse **un** événement à **plusieurs** abonnés.
- Le Médiateur (hors programme) : un objet central qui coordonne les notifications quand plusieurs sujets doivent changer avant de prévenir les observateurs.
