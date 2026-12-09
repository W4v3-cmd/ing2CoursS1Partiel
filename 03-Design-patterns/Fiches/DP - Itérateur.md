---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Comportement"
famille: comportement
portée: objet
maîtrise: "à revoir"
aliases:
  - Iterator
  - Cursor
tags:
  - fiche
  - design-pattern
---
# 🔁 Itérateur (Iterator, Cursor)
⬆️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Fournir un moyen de **parcourir séquentiellement** un agrégat (collection, conteneur) d'éléments **sans connaître sa structure interne**.

> [!tip] Je le reconnais quand…
> - « accéder **de façon séquentielle** aux éléments **sans dévoiler la structure interne** » : la formule de l'examen 2025-26, question 5, est quasiment la définition ;
> - on veut **plusieurs parcours** d'une même structure (infixe, préfixe, postfixe dans le TD6), ou plusieurs parcours **simultanés** ;
> - en Java : `Iterable` (avec la méthode de fabrique `iterator()`) et `Iterator` (`hasNext()`, `next()`), ce qui permet la boucle `for (X x : collection)`.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : la vérification orthographique doit voir **tous** les glyphes du document, dans l'ordre, alors qu'ils sont dispersés dans un arbre (un composite).
2. **L'idée** : sortir le **mécanisme de parcours** de l'agrégat et le mettre dans un objet à part, qui retient **où on en est** (le curseur).
3. **La solution** : l'agrégat fabrique un itérateur (`createIterator()`). Le client utilise toujours la même interface (premier, suivant, courant, fini ?), quelle que soit la structure.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Iterator** | interface d'accès et de parcours : `first()`, `next()`, `isDone()`, `currentItem()` (en Java : `hasNext()`, `next()`) |
| **ConcreteIterator** | suit l'élément courant et calcule le suivant |
| **Aggregate** | interface qui **crée** un itérateur : `createIterator()`, une méthode de fabrique ! |
| **ConcreteAggregate** | retourne l'itérateur concret adapté à sa structure |

## 📐 Diagramme UML (version GoF, à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Client
  class Aggregate {
    <<interface>>
    +createIterator() Iterator
  }
  class ConcreteAggregate {
    -elements
    +createIterator() Iterator
  }
  class Iterator {
    <<interface>>
    +first() void
    +next() void
    +isDone() boolean
    +currentItem() Object
  }
  class ConcreteIterator {
    -courant int
  }
  Client --> Aggregate
  Client --> Iterator
  Aggregate <|.. ConcreteAggregate
  Iterator <|.. ConcreteIterator
  ConcreteAggregate ..> ConcreteIterator : crée
  ConcreteIterator --> ConcreteAggregate : parcourt
  note for ConcreteAggregate "createIterator() : return new ConcreteIterator(this)"
```

## ☕ Squelette Java (version GoF du cours)
```java
public interface MonIterateur<E> {
    void first();
    void next();
    boolean isDone();
    E currentItem();
}

public interface Agregat<E> {
    MonIterateur<E> createIterator();          // méthode de fabrique
}

public class Etagere implements Agregat<String> {
    private final String[] livres;             // structure interne cachée
    public Etagere(String... livres) { this.livres = livres; }

    public MonIterateur<String> createIterator() { return new IterateurEtagere(); }

    private class IterateurEtagere implements MonIterateur<String> {   // classe interne
        private int courant;
        public void first() { courant = 0; }
        public void next() { courant++; }
        public boolean isDone() { return courant >= livres.length; }
        public String currentItem() { return livres[courant]; }
    }
}

public class ClientIterateur {
    public static void main(String[] args) {
        Agregat<String> e = new Etagere("Dune", "Fondation", "Hypérion");
        MonIterateur<String> i = e.createIterator();
        for (i.first(); !i.isDone(); i.next()) {          // le parcours du cours
            System.out.println(i.currentItem());
        }
    }
}
```

## 🎯 Exemple concret : parcours d'un arbre binaire (TD6)
Trois itérateurs pour le même arbre, avec l'API Java (`Iterable<V>` et `Iterator<V>`). Exemple avec le parcours **infixe** (gauche, nœud, droite) :

```mermaid
classDiagram
  direction LR
  class Iterable~V~ {
    <<interface>>
    +iterator() Iterator~V~
  }
  class Iterator~V~ {
    <<interface>>
    +hasNext() boolean
    +next() V
  }
  class Tree~V~ {
    -valeur V
    -gauche Tree~V~
    -droite Tree~V~
    +iterator() Iterator~V~
  }
  class InfixIterator~V~ {
    -pile Deque~Tree~
    +hasNext() boolean
    +next() V
  }
  class PrefixIterator~V~
  class PostfixIterator~V~
  Iterable <|.. Tree
  Iterator <|.. InfixIterator
  Iterator <|.. PrefixIterator
  Iterator <|.. PostfixIterator
  Tree ..> InfixIterator : crée
```

```java
import java.util.ArrayDeque;
import java.util.Deque;
import java.util.Iterator;
import java.util.NoSuchElementException;

public class Tree<V> implements Iterable<V> {
    final V valeur;
    final Tree<V> gauche, droite;
    public Tree(Tree<V> g, V v, Tree<V> d) { gauche = g; valeur = v; droite = d; }
    public Tree(V v) { this(null, v, null); }

    public Iterator<V> iterator() { return new InfixIterator<>(this); }   // parcours par défaut
}

public class InfixIterator<V> implements Iterator<V> {
    private final Deque<Tree<V>> pile = new ArrayDeque<>();
    public InfixIterator(Tree<V> racine) { descendreAGauche(racine); }
    private void descendreAGauche(Tree<V> n) {
        while (n != null) { pile.push(n); n = n.gauche; }
    }
    public boolean hasNext() { return !pile.isEmpty(); }
    public V next() {
        if (!hasNext()) throw new NoSuchElementException();
        Tree<V> n = pile.pop();
        descendreAGauche(n.droite);       // le sous-arbre droit passe après le nœud
        return n.valeur;
    }
}

public class PrefixIterator<V> implements Iterator<V> {
    private final Deque<Tree<V>> pile = new ArrayDeque<>();
    public PrefixIterator(Tree<V> racine) { if (racine != null) pile.push(racine); }
    public boolean hasNext() { return !pile.isEmpty(); }
    public V next() {
        if (!hasNext()) throw new NoSuchElementException();
        Tree<V> n = pile.pop();
        if (n.droite != null) pile.push(n.droite);   // empilé d'abord, donc traité après
        if (n.gauche != null) pile.push(n.gauche);
        return n.valeur;
    }
}

public class Main {
    public static void main(String[] args) {
        //        B
        //      /   \
        //     A     D
        //          / \
        //         C   E
        Tree<String> t = new Tree<>(new Tree<>("A"), "B", new Tree<>(new Tree<>("C"), "D", new Tree<>("E")));
        StringBuilder infixe = new StringBuilder();
        for (String s : t) infixe.append(s);          // for-each grâce à Iterable
        System.out.println("infixe  : " + infixe);    // ABCDE
        StringBuilder prefixe = new StringBuilder();
        Iterator<String> it = new PrefixIterator<>(t);
        while (it.hasNext()) prefixe.append(it.next());
        System.out.println("préfixe : " + prefixe);   // BADCE
    }
}
```
L'itérateur **postfixe** suit le même principe (exercice : gauche, droite, puis nœud ; indice : une pile et un marqueur « déjà visité »).

## ⚖️ Avantages / inconvénients
- ✅ Simplifie l'interface de l'agrégat, qui n'est pas polluée par les méthodes de parcours.
- ✅ Plusieurs parcours **simultanés** sur le même agrégat, chacun avec son curseur.
- ✅ Changer d'algorithme de parcours = changer d'itérateur.
- ✅ **Itération polymorphe** : la même interface pour parcourir des structures différentes.

## 🛠️ Questions d'implémentation (cours)
- **Externe ou interne ?** Externe : le client appelle `next()` (plus flexible). Interne : l'itérateur applique lui-même une opération à chaque élément (plus simple, comme `forEach`).
- **Qui définit le parcours ?** En général l'itérateur. En Java, on en fait une **classe interne** de l'agrégat pour qu'il accède aux attributs privés sans casser l'encapsulation.
- **Modifier l'agrégat pendant le parcours** est dangereux (en Java : `ConcurrentModificationException`). Un itérateur **robuste** le permet.

## ⚠️ Pièges d'examen
- `createIterator()` / `iterator()` **est une méthode de fabrique** : c'est une remarque qui rapporte des points.
- Ne pas exposer la structure (`getListe()`) : tout l'intérêt est de la **cacher**.
- Un itérateur ne sait pas traiter différemment chaque **type** d'élément : il faudrait faire des `instanceof`. Pour ça, c'est le [[DP - Visiteur]].

## 🔗 À ne pas confondre avec
- [[DP - Visiteur]] : l'itérateur fournit le **parcours**. Le visiteur fait le parcours **et** une action **spécifique au type** de chaque élément.
- [[DP - Composite]] : on itère très souvent sur des structures composites.
