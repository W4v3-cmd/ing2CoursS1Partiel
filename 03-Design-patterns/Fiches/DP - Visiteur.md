---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Comportement"
famille: comportement
portée: objet
maîtrise: "à revoir"
aliases:
  - Visitor
tags:
  - fiche
  - design-pattern
---
# 🔁 Visiteur (Visitor)
⬆️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Représenter **une opération à effectuer sur les éléments d'une structure** et permettre de **définir une nouvelle opération sans modifier les classes des éléments** sur lesquels il opère.

> [!warning] Question de cours tombée en 2025-26 (2 points)
> « Quelle est l'intention du design pattern Visiteur ? Représentez-le sous la forme d'un diagramme de classes UML. » Il faut connaître l'intention **et** le diagramme par cœur.

> [!tip] Je le reconnais quand…
> - une structure (souvent un [[DP - Composite]]) contient des éléments de **types différents** et on veut leur appliquer **beaucoup d'opérations** différentes (afficher, évaluer, vérifier l'orthographe, exporter…) ;
> - les classes d'éléments **changent rarement**, mais on ajoute **souvent** des opérations ;
> - on veut éviter les `instanceof` et les casts ;
> - dans un diagramme : une méthode `accept(Visitor v)` dans chaque élément, et une interface `Visitor` avec **une méthode `visit` par classe concrète d'élément**.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : la vérification orthographique parcourt le document, mais elle doit traiter un `Character` différemment d'une `Picture`. Avec un [[DP - Itérateur]], il faut des `instanceof` et des casts.
2. **Fausse bonne idée** : ajouter chaque opération (`spellCheck()`, `hyphenate()`…) dans chaque classe d'élément. Chaque nouvelle opération modifie **toutes** les classes, qui deviennent des fourre-tout.
3. **La solution** : mettre l'opération dans un **objet séparé**, le visiteur, avec une méthode `visit` **par type** d'élément. Chaque élément a une méthode `accept(v)` qui fait `v.visit(this)`. Grâce au **double dispatch**, la bonne méthode est choisie sans aucun cast.

Métaphore du cours : quand on appelle un taxi, la compagnie envoie un véhicule. Une fois dedans, ce n'est plus le client qui gère son transport, c'est le taxi.

## 🔑 Le cœur du pattern : le double dispatch
1. Le client appelle `element.accept(visiteur)`. Java choisit l'`accept` selon le **type réel de l'élément** : c'est le 1er dispatch.
2. Dans `accept`, l'élément appelle `visiteur.visit(this)`. Ici `this` a un **type statique précis** (`Character`), donc la surcharge `visit(Character)` est choisie à la compilation, et la redéfinition dans le visiteur concret est choisie à l'exécution : c'est le 2e dispatch.

L'opération exécutée dépend donc de **deux** types : celui de l'élément **et** celui du visiteur.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Visitor** | déclare **une** méthode `visit` par classe de `ConcreteElement` |
| **ConcreteVisitor** | implémente chaque `visit` (un fragment de l'opération par type) et peut **accumuler un état** pendant le parcours |
| **Element** | déclare `accept(Visitor v)` |
| **ConcreteElement** | implémente `accept` en appelant `v.visit(this)` |
| **ObjectStructure** | énumère ses éléments et permet au visiteur de les visiter (souvent un composite) |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  class Client
  class Visitor {
    <<interface>>
    +visitConcreteElementA(e ConcreteElementA) void
    +visitConcreteElementB(e ConcreteElementB) void
  }
  class ConcreteVisitor1 {
    +visitConcreteElementA(e ConcreteElementA) void
    +visitConcreteElementB(e ConcreteElementB) void
  }
  class ConcreteVisitor2 {
    +visitConcreteElementA(e ConcreteElementA) void
    +visitConcreteElementB(e ConcreteElementB) void
  }
  class ObjectStructure
  class Element {
    <<interface>>
    +accept(v Visitor) void
  }
  class ConcreteElementA {
    +accept(v Visitor) void
    +operationA() void
  }
  class ConcreteElementB {
    +accept(v Visitor) void
    +operationB() void
  }
  Client --> Visitor
  Client --> ObjectStructure
  Visitor <|.. ConcreteVisitor1
  Visitor <|.. ConcreteVisitor2
  ObjectStructure o--> "*" Element
  Element <|.. ConcreteElementA
  Element <|.. ConcreteElementB
  note for ConcreteElementA "accept(v) : v.visitConcreteElementA(this)"
```
En Java, on écrit souvent `visit(ConcreteElementA)`, `visit(ConcreteElementB)` par **surcharge**, comme dans le cours.

## ☕ Squelette Java (version du cours, méthodes `void`)
```java
import java.util.ArrayList;
import java.util.List;

public interface Visiteur {
    void visit(Caractere c);
    void visit(Ligne l);
}

public interface Glyphe { void accept(Visiteur v); }

public class Caractere implements Glyphe {
    final char c;
    public Caractere(char c) { this.c = c; }
    public void accept(Visiteur v) { v.visit(this); }            // double dispatch
}

public class Ligne implements Glyphe {                          // structure composite
    final List<Glyphe> enfants = new ArrayList<>();
    public void add(Glyphe g) { enfants.add(g); }
    public void accept(Visiteur v) {
        v.visit(this);
        for (Glyphe g : enfants) g.accept(v);                    // la structure gère le parcours
    }
}

public class CompteurLettres implements Visiteur {               // visiteur avec un état accumulé
    private int lettres, lignes;
    public void visit(Caractere c) { if (Character.isLetter(c.c)) lettres++; }
    public void visit(Ligne l) { lignes++; }
    public String toString() { return lignes + " ligne(s), " + lettres + " lettre(s)"; }
}

public class ClientVisiteur {
    public static void main(String[] args) {
        Ligne l = new Ligne();
        for (char ch : "a1b".toCharArray()) l.add(new Caractere(ch));
        CompteurLettres v = new CompteurLettres();
        l.accept(v);
        System.out.println(v);   // 1 ligne(s), 2 lettre(s)
    }
}
```

## 🎯 Exemple concret : les expressions booléennes (TD6)
`((true Or false) And (Not true))` vaut `false`. On veut **afficher** et **évaluer** une expression, puis pouvoir ajouter d'autres opérations sans toucher aux nœuds. Ici, les visiteurs **retournent** un résultat (`Visiteur<R>`), ce qui est plus pratique pour évaluer.

```mermaid
classDiagram
  class Expr {
    <<interface>>
    +accept(v VisiteurExpr~R~) R
  }
  class Constante {
    +valeur boolean
  }
  class Et {
    +gauche Expr
    +droite Expr
  }
  class Ou {
    +gauche Expr
    +droite Expr
  }
  class Non {
    +operande Expr
  }
  class VisiteurExpr~R~ {
    <<interface>>
    +visit(c Constante) R
    +visit(e Et) R
    +visit(o Ou) R
    +visit(n Non) R
  }
  class Affichage
  class Evaluation
  Expr <|.. Constante
  Expr <|.. Et
  Expr <|.. Ou
  Expr <|.. Non
  Et --> "2" Expr
  Ou --> "2" Expr
  Non --> "1" Expr
  VisiteurExpr <|.. Affichage : R = String
  VisiteurExpr <|.. Evaluation : R = Boolean
```

```java
public interface VisiteurExpr<R> {
    R visit(Constante c);
    R visit(Et e);
    R visit(Ou o);
    R visit(Non n);
}

public interface Expr { <R> R accept(VisiteurExpr<R> v); }

public class Constante implements Expr {
    final boolean valeur;
    public Constante(boolean v) { valeur = v; }
    public <R> R accept(VisiteurExpr<R> v) { return v.visit(this); }
}
public class Et implements Expr {
    final Expr gauche, droite;
    public Et(Expr g, Expr d) { gauche = g; droite = d; }
    public <R> R accept(VisiteurExpr<R> v) { return v.visit(this); }
}
public class Ou implements Expr {
    final Expr gauche, droite;
    public Ou(Expr g, Expr d) { gauche = g; droite = d; }
    public <R> R accept(VisiteurExpr<R> v) { return v.visit(this); }
}
public class Non implements Expr {
    final Expr operande;
    public Non(Expr e) { operande = e; }
    public <R> R accept(VisiteurExpr<R> v) { return v.visit(this); }
}

public class Affichage implements VisiteurExpr<String> {        // ici le VISITEUR gère le parcours
    public String visit(Constante c) { return String.valueOf(c.valeur); }
    public String visit(Et e) { return "(" + e.gauche.accept(this) + " And " + e.droite.accept(this) + ")"; }
    public String visit(Ou o) { return "(" + o.gauche.accept(this) + " Or " + o.droite.accept(this) + ")"; }
    public String visit(Non n) { return "(Not " + n.operande.accept(this) + ")"; }
}
public class Evaluation implements VisiteurExpr<Boolean> {
    public Boolean visit(Constante c) { return c.valeur; }
    public Boolean visit(Et e) { return e.gauche.accept(this) && e.droite.accept(this); }
    public Boolean visit(Ou o) { return o.gauche.accept(this) || o.droite.accept(this); }
    public Boolean visit(Non n) { return !n.operande.accept(this); }
}

public class Main {
    public static void main(String[] args) {
        Expr e = new Et(new Ou(new Constante(true), new Constante(false)), new Non(new Constante(true)));
        System.out.println(e.accept(new Affichage()) + " = " + e.accept(new Evaluation()));
    }
}
```
Ajouter une opération (simplifier, convertir en NAND…) = **un nouveau visiteur**. Aucune classe `Expr` ne change.

## ⚖️ Avantages / inconvénients
- ✅ **Ajouter une opération est facile** : un nouveau visiteur, sans modifier les éléments.
- ✅ Regroupe le code d'une opération dans une seule classe, au lieu de l'éparpiller dans tous les éléments.
- ✅ Peut **accumuler un état** pendant le parcours (compteur, résultat…).
- ✅ Parcourt des éléments de **types différents**, contrairement à un itérateur.
- ❌ **Ajouter un nouveau type d'élément est difficile** : il faut ajouter un `visit` dans l'interface **et** dans **tous** les visiteurs concrets.
- ❌ Les éléments doivent exposer assez d'état public pour que le visiteur travaille, ce qui peut **casser l'encapsulation**.

## 🛠️ Qui gère le parcours ? (cours)
- **La structure** (dans `accept`, comme `Ligne` ci-dessus) : c'est le cas le plus courant, mais le parcours est figé.
- **Le visiteur** (comme `Affichage` ci-dessus) : plus flexible, mais le code de parcours est dupliqué dans chaque visiteur. Utile quand le parcours **dépend des résultats** de l'opération.
- **Un itérateur**, ce qui ramène aux deux cas précédents.

## ⚠️ Pièges d'examen
- L'interface `Visitor` a **une méthode par classe concrète d'élément**, pas une seule méthode générique.
- `accept` doit appeler `v.visit(this)`. Ne pas écrire de `switch` ou d'`instanceof` dans le visiteur, c'est exactement ce que le pattern évite.
- Retenir la **dualité** : avec le Visiteur, il est facile d'ajouter des **opérations** et difficile d'ajouter des **types**. Sans lui, c'est l'inverse.

## 🔗 À ne pas confondre avec
- [[DP - Itérateur]] : il donne seulement l'ordre de parcours, sans action spécifique au type.
- [[DP - Composite]] : c'est la structure visitée, le plus souvent.
