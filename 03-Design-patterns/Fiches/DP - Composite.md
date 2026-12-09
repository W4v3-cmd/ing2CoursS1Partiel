---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Structure"
famille: structure
portée: objet
maîtrise: "à revoir"
aliases:
  - Composite
  - Composition récursive
tags:
  - fiche
  - design-pattern
---
# 🧱 Composite
⬆️ [[DP - Ch3 Patterns de structure|Ch3 Structure]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> **Composer des objets dans des structures arborescentes** pour représenter des hiérarchies composants/composés. Permettre aux clients de **traiter de la même façon des objets individuels et des groupements** de ces objets.

> [!tip] Je le reconnais quand…
> - il y a une **hiérarchie partie/tout** : un document qui contient des pages qui contiennent des lignes…, un menu qui contient des produits, une horde qui contient des personnages, des dossiers qui contiennent des fichiers ;
> - un « groupe » doit pouvoir s'utiliser **comme un élément simple** ;
> - dans un diagramme : une classe **implémente l'interface** commune **et** a une **agrégation 1..* vers cette même interface**, avec `add` / `remove` / `getChild`, et ses méthodes font une **boucle** `for (x : enfants) x.methode()`.
>
> Exemple du rattrapage : `Horde` implémente `Personnage` et a `-membres: Personnage [1..*]`.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : un document est fait de caractères, d'images, de lignes (suites de glyphes), de colonnes, de pages… Une classe par niveau sans lien entre elles, c'est beaucoup de duplication.
2. **L'idée** : **tout est un glyphe**. Un élément simple et un groupe d'éléments ont **la même interface** (se dessiner, calculer son rectangle…).
3. **La solution** : une classe abstraite `Component`, des **feuilles** (sans enfant) et des **composites** qui stockent des `Component`. Un composite **délègue récursivement** à ses enfants, et le client ne fait jamais la différence.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Component** | interface commune à tous les objets de l'arbre, avec le comportement par défaut |
| **Leaf** | objet primitif, **sans enfant** |
| **Composite** | stocke ses enfants (`List<Component>`), gère `add`/`remove`/`getChild` et **délègue** l'opération à ses enfants |
| **Client** | manipule tout à travers `Component` |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  class Client
  class Component {
    <<abstract>>
    +operation()* void
  }
  class Leaf {
    +operation() void
  }
  class Composite {
    -children List~Component~
    +operation() void
    +add(c Component) void
    +remove(c Component) void
    +getChild(i int) Component
  }
  Client --> Component
  Component <|-- Leaf
  Component <|-- Composite
  Composite o--> "0..*" Component : children
  note for Composite "operation() : pour chaque enfant c, c.operation()"
```
C'est une **agrégation** (losange vide) et non une composition : un même composant peut être partagé.

## ☕ Squelette Java
```java
import java.util.ArrayList;
import java.util.List;

public interface Composant {
    void afficher(String indent);
}

public class Feuille implements Composant {
    private final String nom;
    public Feuille(String nom) { this.nom = nom; }
    public void afficher(String indent) { System.out.println(indent + "- " + nom); }
}

public class Compose implements Composant {
    private final String nom;
    private final List<Composant> enfants = new ArrayList<>();
    public Compose(String nom) { this.nom = nom; }
    public void add(Composant c) { enfants.add(c); }
    public void remove(Composant c) { enfants.remove(c); }
    public Composant getChild(int i) { return enfants.get(i); }
    public void afficher(String indent) {
        System.out.println(indent + "+ " + nom);
        for (Composant c : enfants) c.afficher(indent + "   ");   // délégation récursive
    }
}

public class ClientComposite {
    public static void main(String[] args) {
        Compose page = new Compose("page");
        Compose ligne = new Compose("ligne");
        ligne.add(new Feuille("caractère a"));
        ligne.add(new Feuille("image"));
        page.add(ligne);
        page.add(new Feuille("caractère b"));
        page.afficher("");     // même appel sur une feuille ou sur tout l'arbre
    }
}
```

## 🎯 Exemple concret : les commandes Starbucks (TD3)
Un **menu** (boisson + encas) coûte 10 % de moins que les deux achetés séparément. Résultat attendu par le TD :
```
- menu (boisson chocolatée + muffin) : 5.22
- café : 1.75
- café : 1.75
Total : 8.72
```

```mermaid
classDiagram
  class Produit {
    <<interface>>
    +getNom() String
    +getPrix() double
  }
  class Article {
    -nom String
    -prix double
    +getNom() String
    +getPrix() double
  }
  class Menu {
    -produits List~Produit~
    +ajouter(p Produit) void
    +getNom() String
    +getPrix() double
  }
  class Commande {
    -produits List~Produit~
    +ajouter(p Produit) void
    +afficher() void
  }
  Produit <|.. Article
  Produit <|.. Menu
  Menu o--> "2" Produit : produits
  Commande o--> "*" Produit : produits
```

```java
public interface Produit {
    String getNom();
    double getPrix();
}

public class Article implements Produit {               // feuille
    private final String nom;
    private final double prix;
    public Article(String nom, double prix) { this.nom = nom; this.prix = prix; }
    public String getNom() { return nom; }
    public double getPrix() { return prix; }
}

public class Menu implements Produit {                  // composite
    private final java.util.List<Produit> produits = new java.util.ArrayList<>();
    public void ajouter(Produit p) { produits.add(p); }
    public String getNom() {
        StringBuilder sb = new StringBuilder("menu (");
        for (int i = 0; i < produits.size(); i++) {
            if (i > 0) sb.append(" + ");
            sb.append(produits.get(i).getNom());
        }
        return sb.append(")").toString();
    }
    public double getPrix() {
        double total = 0;
        for (Produit p : produits) total += p.getPrix();   // délégation aux enfants
        return total * 0.9;                                 // remise de 10 %
    }
}

public class Commande {
    private final java.util.List<Produit> produits = new java.util.ArrayList<>();
    public void ajouter(Produit p) { produits.add(p); }
    public void afficher() {
        double total = 0;
        for (Produit p : produits) {                        // traite menus et articles PAREIL
            System.out.println("- " + p.getNom() + " : " + String.format("%.2f", p.getPrix()));
            total += p.getPrix();
        }
        System.out.println("Total : " + String.format("%.2f", total));
    }
}

public class Main {
    public static void main(String[] args) {
        Menu menu = new Menu();
        menu.ajouter(new Article("boisson chocolatée", 3.55));
        menu.ajouter(new Article("muffin", 2.25));
        Commande c = new Commande();
        c.ajouter(menu);
        c.ajouter(new Article("café", 1.75));
        c.ajouter(new Article("café", 1.75));
        c.afficher();
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ Facile d'ajouter de nouveaux types de composants.
- ✅ Le client ne se soucie pas de savoir s'il manipule une feuille ou un composite.
- ✅ Hiérarchies composables récursivement.
- ❌ Difficile de **restreindre le type** des enfants d'un composite (par exemple, un menu qui ne doit contenir qu'une boisson et un encas).

## 🛠️ Le grand choix d'implémentation : transparence ou sûreté
Où déclarer `add`/`remove`/`getChild` ?
- **Dans `Component`** (transparence) : feuilles et composites ont exactement la même interface, mais un client peut appeler `add` sur une feuille, ce qui donne une erreur à l'**exécution**.
- **Dans `Composite`** (sûreté) : l'appel sur une feuille est interdit à la **compilation**, mais il faut savoir si on a un composite.

Le cours recommande de garder la **liste des enfants dans `Composite`**, pour ne pas gaspiller de mémoire dans chaque feuille.

## ⚠️ Pièges d'examen
- Oublier la flèche d'agrégation **du Composite vers Component** (et non vers Leaf) : c'est elle qui permet l'imbrication à l'infini.
- Oublier la **boucle de délégation** dans les méthodes du composite.
- Quand on identifie le pattern dans un diagramme, il faut citer les éléments : Component = `Personnage`, Composite = `Horde` (attribut `membres`, méthodes `ajouterMembre`/`retirerMembre`/`getMembre`), Leaf = `Hobbit`, `Elfe`, `Magicien`…

## 🔗 À ne pas confondre avec
- [[DP - Décorateur]] : même structure récursive, mais le décorateur n'a **qu'un** enfant et sert à **ajouter des responsabilités**. Le composite sert à **représenter un tout**.
- [[DP - Itérateur]] et [[DP - Visiteur]] : on les utilise souvent **pour parcourir** une structure composite.
