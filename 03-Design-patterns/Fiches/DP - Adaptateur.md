---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Structure"
famille: structure
portée: classe et objet
maîtrise: "à revoir"
aliases:
  - Adapter
  - Wrapper
tags:
  - fiche
  - design-pattern
---
# 🧱 Adaptateur (Adapter)
⬆️ [[DP - Ch3 Patterns de structure|Ch3 Structure]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Faire correspondre à une **interface donnée** un **objet existant qu'on ne contrôle pas**.

> [!tip] Je le reconnais quand…
> - une classe a **les bonnes données et les bons services mais la mauvaise interface**, et on ne peut pas la modifier (pas les sources, code d'une autre équipe, ancienne API) ;
> - dans un diagramme : une classe **implémente l'interface attendue** et **contient une référence** vers une classe étrangère, et ses méthodes **traduisent** les appels (`getVie()` renvoie `h.getNbCoeurs() * 10`) ;
> - examen 2025-26, question 2 : intégrer des modules écrits pour d'**anciennes versions de l'API** sans modifier leur code. C'est un Adaptateur.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : une bibliothèque d'images très riche (`OffTheShelfPicture`) a une interface incompatible avec celle qu'attend l'éditeur (`Glyph`), et on n'a pas ses sources.
2. **L'idée** : ajouter un **niveau d'indirection** qui traduit d'une interface à l'autre.
3. **La solution** : une classe `Adapter` **conforme à la cible** qui **enveloppe** l'objet incompatible et lui délègue le travail.

Métaphore du cours : l'adaptateur de prise électrique, pour brancher un appareil anglais sur une prise française.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Target** | l'interface attendue par l'application |
| **Client** | travaille avec des objets conformes à `Target` (appelle `request()`) |
| **Adaptee** | a le service recherché, mais avec la mauvaise interface |
| **Adapter** | adapte l'interface d'`Adaptee` à `Target`, et complète ce qu'`Adaptee` ne fait pas |

## 📐 Diagrammes UML : les deux versions à connaître
**Adaptateur d'objet** (par composition), le plus fréquent et le seul vraiment possible en Java pour une classe :
```mermaid
classDiagram
  direction LR
  class Client
  class Target {
    <<interface>>
    +request() void
  }
  class Adapter {
    -adaptee Adaptee
    +request() void
  }
  class Adaptee {
    +specificRequest() void
  }
  Client --> Target
  Target <|.. Adapter
  Adapter --> Adaptee : adaptee
  note for Adapter "request() : adaptee.specificRequest()"
```

**Adaptateur de classe** (par héritage multiple ; en Java : `extends Adaptee implements Target`) :
```mermaid
classDiagram
  direction LR
  class Target {
    <<interface>>
    +request() void
  }
  class Adaptee {
    +specificRequest() void
  }
  class Adapter {
    +request() void
  }
  Target <|.. Adapter
  Adaptee <|-- Adapter
  note for Adapter "request() : this.specificRequest()"
```

## ☕ Squelette Java
```java
public interface Target { void request(); }

public class Adaptee {
    public void specificRequest() { System.out.println("service existant, mauvaise interface"); }
}

// version objet : composition + délégation
public class ObjectAdapter implements Target {
    private final Adaptee adaptee;
    public ObjectAdapter(Adaptee a) { this.adaptee = a; }
    public void request() { adaptee.specificRequest(); }
}

// version classe : héritage de Adaptee + implémentation de Target
public class ClassAdapter extends Adaptee implements Target {
    public void request() { specificRequest(); }
}

public class ClientAdaptateur {
    public static void main(String[] args) {
        Target t1 = new ObjectAdapter(new Adaptee());
        Target t2 = new ClassAdapter();
        t1.request();
        t2.request();
    }
}
```

## 🎯 Exemple concret : l'Hylien dans la Terre du Milieu (rattrapage 2025-26)
Le jeu manipule des `Personnage` (`getNom()`, `getVie()`, `subir(dégâts)`). On veut réutiliser `HylienEoW`, une classe d'un autre jeu qui compte la vie en **cœurs** et possède un bouclier. On ne la modifie pas : `HylienLotR` l'adapte.

```mermaid
classDiagram
  direction LR
  class Personnage {
    <<interface>>
    +getNom() String
    +getVie() int
    +subir(degats int) void
  }
  class HylienLotR {
    -h HylienEoW
    +getNom() String
    +getVie() int
    +subir(degats int) void
  }
  class HylienEoW {
    -nom String
    -nbCoeurs int
    +getNom() String
    +getNbCoeurs() int
    +perdreCoeurs(nb int) void
    +bouclier() boolean
  }
  Personnage <|.. HylienLotR
  HylienLotR --> HylienEoW : h
```

```java
public interface Personnage {
    String getNom();
    int getVie();
    void subir(int degats);
}

// classe existante, venue d'un autre jeu : on n'y touche pas
public class HylienEoW {
    private final String nom;
    private int nbCoeurs;
    private boolean bouclierLeve = false;
    public HylienEoW(String nom, int coeurs) { this.nom = nom; this.nbCoeurs = coeurs; }
    public String getNom() { return nom; }
    public int getNbCoeurs() { return nbCoeurs; }
    public void perdreCoeurs(int nb) { nbCoeurs = Math.max(0, nbCoeurs - nb); }
    public boolean bouclier() { return bouclierLeve; }
    public void leverBouclier(boolean b) { bouclierLeve = b; }
}

// l'adaptateur d'objet
public class HylienLotR implements Personnage {
    private final HylienEoW h;
    public HylienLotR(HylienEoW h) { this.h = h; }
    public String getNom() { return h.getNom(); }
    public int getVie() { return h.getNbCoeurs() * 10; }          // 1 cœur = 10 PV
    public void subir(int degats) {
        if (!h.bouclier()) h.perdreCoeurs(degats / 10);           // traduction des unités
    }
}

public class Main {
    public static void main(String[] args) {
        Personnage link = new HylienLotR(new HylienEoW("Link", 5));
        link.subir(20);
        System.out.println(link.getNom() + " : " + link.getVie() + " PV");   // Link : 30 PV
    }
}
```

## ⚖️ Adaptateur de classe vs adaptateur d'objet (question de cours, rattrapage)
| | Adaptateur de **classe** | Adaptateur d'**objet** |
|---|---|---|
| Mécanisme | héritage **multiple** (hérite de Target et d'Adaptee) | héritage simple + **composition** (délégation) |
| Indirection | aucune, une seule classe en plus | une indirection vers l'objet adapté |
| Redéfinir le comportement d'Adaptee | ✅ facile, c'est une sous-classe | ❌ plus difficile (il faut sous-classer Adaptee) |
| Adapter Adaptee **et ses sous-classes** | ❌ non | ✅ oui, n'importe quel objet de la hiérarchie |
| En Java | seulement si Target est une **interface** | toujours possible, c'est le plus courant |

## ⚠️ Pièges d'examen
- L'adaptateur **implémente la cible** et **contient** l'adapté, pas l'inverse.
- Un objet adapté n'est plus utilisable là où on attend un `Adaptee` : l'adaptateur n'est pas transparent dans les deux sens, sauf s'il est **bidirectionnel** (il implémente alors les deux interfaces).
- Quand on te demande « quel pattern ? », justifie avec les mots « **interface incompatible** » et « **sans modifier le code existant** ».

## 🔗 À ne pas confondre avec
- [[DP - Façade]] : elle **crée une nouvelle** interface simple. L'adaptateur fait coller une interface **existante**.
- [[DP - Décorateur]] : il garde la **même** interface et **ajoute** un comportement. L'adaptateur **change** l'interface.
- [[DP - Procuration]] : même interface, mais pour **contrôler l'accès**.
