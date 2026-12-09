---
type: fiche
cours: "[[Design Patterns]]"
chapitre: 3
maîtrise: "à revoir"
tags:
  - fiche
  - design-pattern
---
# Ch3 · Patterns de structure
⬅️ [[DP - Ch2 Patterns de création|Ch2]] · ⬆️ [[DP - 00 Fil rouge|Fil rouge]] · ➡️ [[DP - Ch4 Patterns de comportement|Ch4 Comportement]]

📘 [[CyTech/Ing2/S1/DesignPatterns/cours.pdf|Slides]] (p. 54 à 110) · ✏️ [[CyTech/Ing2/S1/DesignPatterns/td3.pdf|TD3 Starbucks]]

## 1. 🗺️ Panorama
Les patterns de structure s'intéressent à la façon dont **classes et objets se composent** pour former des structures plus grandes. Ils :
- permettent de modifier un aspect de la structure **indépendamment** des autres ;
- **réduisent le couplage** (ils découplent l'interface de l'implémentation) ;
- rendent le système plus robuste à un type de changement structurel.

| Pattern | Problème typique | Idée clé |
|---|---|---|
| [[DP - Façade]] | un sous-système trop complexe | **une porte d'entrée simple** |
| [[DP - Adaptateur]] | une interface **incompatible** qu'on ne peut pas modifier | **un traducteur** |
| [[DP - Procuration]] | un objet coûteux, distant ou protégé | **un substitut qui contrôle l'accès** |
| [[DP - Décorateur]] | des options **combinables** à ajouter | **des enveloppes empilables** |
| [[DP - Composite]] | une hiérarchie **partie/tout** | **un arbre traité uniformément** |

## 2. 🧵 Fil rouge : « une enveloppe autour d'un objet »
Quatre de ces patterns **enveloppent** un objet (un *wrapper*) et lui **délèguent** les appels. C'est l'**intention** qui les distingue, et c'est **la** question piège de l'examen :

| | Interface exposée | Ce que fait l'enveloppe | Nombre d'objets enveloppés |
|---|---|---|---|
| **Adaptateur** | **différente** de l'objet enveloppé (celle de la cible) | **traduit** les appels | 1 |
| **Façade** | **nouvelle**, plus simple | **simplifie** et orchestre | **plusieurs** classes |
| **Procuration** | **identique** | **contrôle l'accès** (crée à la demande, vérifie, accède à distance) | 1 |
| **Décorateur** | **identique** | **ajoute** un comportement, et s'**empile** | 1 (mais récursif) |
| **Composite** | **identique** | **délègue à tous ses enfants** | **n** (récursif) |

Les comparaisons à connaître (slides du cours) :
- **Adaptateur vs Façade** : l'adaptateur **réutilise une ancienne interface** et fait travailler ensemble deux interfaces existantes. La façade **définit une nouvelle** interface.
- **Décorateur vs Proxy** : même structure, mais le décorateur **ajoute** des fonctionnalités (composition récursive) alors que le proxy **contrôle l'accès**.
- **Composite vs Décorateur** : même composition récursive, mais le composite porte sur la **représentation** (traiter pareil un élément et un groupe) et le décorateur sur l'**ajout de responsabilités**. Un décorateur est un composite à un seul enfant.

## 3. ✏️ Exercices corrigés

### Exercice 1 : effets visuels combinables (examen 2025-26, question 9, 4,5 points)
> Ajouter **dynamiquement** des effets visuels sur les cartes graphiques, **sans modifier les classes existantes** : un numéro de série pour une édition **collector**, un **filtre coloré translucide** pour l'état du Pokémon (halo violet si empoisonné, grisé si paralysé). Ces effets doivent pouvoir être **combinés**.

> [!success]- (a) Pattern et intention
> **Décorateur** : attacher **dynamiquement** des responsabilités supplémentaires à un objet, comme alternative flexible à l'héritage. Ici, chaque effet est un décorateur de `CarteGraphique` : il appelle `genererImage()` de la carte décorée, puis dessine **par-dessus**. Comme un décorateur est lui-même une `CarteGraphique`, les effets **s'empilent** sans modifier les classes existantes, et sans créer une sous-classe par combinaison.

**(b) Diagramme UML**
```mermaid
classDiagram
  class CarteGraphique {
    <<interface>>
    +genererImage(l int, h int) BufferedImage
    +getCarte() Carte
  }
  class CarteGraphiqueAbstraite {
    <<abstract>>
  }
  class CarteGraphiquePikachu
  class DecorateurCarte {
    <<abstract>>
    #decoree CarteGraphique
    +DecorateurCarte(c CarteGraphique)
    +genererImage(l int, h int) BufferedImage
    +getCarte() Carte
  }
  class Collector {
    -numeroSerie int
    +genererImage(l int, h int) BufferedImage
  }
  class FiltreColore {
    -couleur Color
    +genererImage(l int, h int) BufferedImage
  }
  CarteGraphique <|.. CarteGraphiqueAbstraite
  CarteGraphiqueAbstraite <|-- CarteGraphiquePikachu
  CarteGraphique <|.. DecorateurCarte
  DecorateurCarte o--> "1" CarteGraphique : decoree
  DecorateurCarte <|-- Collector
  DecorateurCarte <|-- FiltreColore
  note for Collector "img = super.genererImage(l, h) puis drawString du numéro"
```

**(c) Implémentation Java** (avec les API de l'annexe du sujet)
```java
import java.awt.Color;
import java.awt.Font;
import java.awt.Graphics2D;
import java.awt.image.BufferedImage;

public class Carte {
    private final String nom;
    public Carte(String nom) { this.nom = nom; }
    public String getNom() { return nom; }
}

public interface CarteGraphique {
    BufferedImage genererImage(int l, int h);
    Carte getCarte();
}

// une carte « existante » (simplifiée), qu'on ne modifie pas
public class CarteGraphiquePikachu implements CarteGraphique {
    private final Carte carte = new Carte("Pikachu");
    public Carte getCarte() { return carte; }
    public BufferedImage genererImage(int l, int h) {
        BufferedImage img = new BufferedImage(l, h, BufferedImage.TYPE_INT_ARGB);
        Graphics2D g = img.createGraphics();
        g.setColor(Color.YELLOW);
        g.fillRect(0, 0, l, h);                 // l'illustration de base
        g.dispose();
        return img;
    }
}

public abstract class DecorateurCarte implements CarteGraphique {
    protected final CarteGraphique decoree;
    protected DecorateurCarte(CarteGraphique c) { decoree = c; }
    public BufferedImage genererImage(int l, int h) { return decoree.genererImage(l, h); }
    public Carte getCarte() { return decoree.getCarte(); }
}

public class Collector extends DecorateurCarte {
    private final int numeroSerie;
    public Collector(CarteGraphique c, int numeroSerie) { super(c); this.numeroSerie = numeroSerie; }
    public BufferedImage genererImage(int l, int h) {
        BufferedImage img = super.genererImage(l, h);       // 1. l'image décorée…
        Graphics2D g = (Graphics2D) img.getGraphics();
        g.setColor(Color.BLACK);
        g.setFont(new Font("SansSerif", Font.BOLD, 12));
        g.drawString("N° " + numeroSerie, 5, img.getHeight() - 5);   // 2. … + le numéro
        g.dispose();
        return img;
    }
}

public class FiltreColore extends DecorateurCarte {
    private final Color couleur;
    public FiltreColore(CarteGraphique c, Color couleurTranslucide) { super(c); couleur = couleurTranslucide; }
    public BufferedImage genererImage(int l, int h) {
        BufferedImage img = super.genererImage(l, h);
        Graphics2D g = (Graphics2D) img.getGraphics();
        g.setColor(couleur);                                 // couleur avec transparence (alpha)
        g.fillRect(0, 0, img.getWidth(), img.getHeight());
        g.dispose();
        return img;
    }
}
```

**(d) Code client : une carte Pikachu collector et paralysée**
```java
public class Main {
    public static void main(String[] args) {
        System.setProperty("java.awt.headless", "true");
        Color gris = new Color(128, 128, 128, 120);          // grisé translucide = paralysé
        CarteGraphique carte = new FiltreColore(new Collector(new CarteGraphiquePikachu(), 42), gris);
        BufferedImage img = carte.genererImage(200, 280);
        Color pixel = new Color(img.getRGB(100, 100), true);
        System.out.println(carte.getCarte().getNom() + " : image " + img.getWidth() + "x" + img.getHeight()
            + ", pixel central = (" + pixel.getRed() + "," + pixel.getGreen() + "," + pixel.getBlue() + ")");
    }
}
```
Le pixel central n'est plus jaune pur (255,255,0) : le filtre gris s'est bien appliqué **par-dessus** l'image collector.

### Exercice 2 : identifier les patterns dans le diagramme de la Terre du Milieu (rattrapage 2025-26, question 3, 3 points)
Dans le diagramme du sujet, on voit notamment :
- une interface `«interface» Personnage` (`getNom`, `getVie`, `combattre`, `subir`, `avancer`) ;
- `Horde`, qui réalise `Personnage`, a un attribut `-membres` (agrégation `1..*` vers `Personnage`) et les méthodes `ajouterMembre`, `retirerMembre`, `getMembre`. Son `combattre(p)` fait `for (Personnage m : membres) if (m.getVie() > 0) m.combattre(p)` ;
- `HylienLotR`, qui réalise `Personnage`, a un attribut `-h: HylienEoW`, et dont les méthodes font `return h.getNbCoeurs() * 10;` et `if (!h.bouclier()) h.perdreCoeurs(dégâts / 10);` ;
- l'interface `«interface» Sort` (`+lancer()`), réalisée par `Renforcement(a: Arme)` (`a.addPuissance(10)`) et `FlammeDAnor(p: Personnage)` (`p.subir(p.getVie() / 2)`), et `Magicien`, qui a `-sorts`, `chargerSort(s)` et `lancerSorts()` (`for (Sort s : sorts) s.lancer(); sorts.clear();`).

> [!success]- Correction (3 patterns)
> 1. **Composite** : Component = `Personnage` ; Composite = `Horde` (attribut `membres`, méthodes `ajouterMembre`/`retirerMembre`/`getMembre`, et les opérations comme `combattre`, `subir`, `getVie` qui délèguent à tous les membres) ; Leaf = `PersonnageArmé` et ses sous-classes (`Hobbit`, `Humain`, `Elfe`, `Nain`, monstres…), `Magicien`, `HylienLotR`.
> 2. **Adaptateur** (d'objet) : Target = `Personnage` ; Adapter = `HylienLotR` ; Adaptee = `HylienEoW` (attribut `h`). Les méthodes traduisent les cœurs en points de vie.
> 3. **Commande** : Command = `Sort` (`lancer()`) ; ConcreteCommand = `Renforcement`, `FlammeDAnor` ; Receiver = `Arme` (pour `Renforcement`) et `Personnage` (pour `FlammeDAnor`) ; Invoker = `Magicien` (attribut `sorts`, `chargerSort`, `lancerSorts`) ; Client = le code qui crée les sorts et les charge.

### Exercice 3 : simplifier le Pokédex (examen 2025-26, question 6, 1 point)
Dans le sujet, `Dresseur` et `Eleveur` sont reliés directement à **plusieurs** classes à l'intérieur du paquetage `Pokédex`.

> [!success]- Correction
> **Façade** : on ajoute **dans** le paquetage une classe `Pokedex` (la façade). `Dresseur` et `Eleveur` ne pointent plus que vers elle, et c'est elle qui pointe vers les classes internes.
> ```mermaid
> classDiagram
>   direction LR
>   class Dresseur
>   class Eleveur
>   class Pokedex {
>     +rechercher(nom String) Fiche
>     +enregistrer(p Pokemon) void
>   }
>   Dresseur --> Pokedex
>   Eleveur --> Pokedex
>   Pokedex --> ClasseInterne1
>   Pokedex --> ClasseInterne2
>   Pokedex --> ClasseInterne3
> ```

### Exercice 4 : Starbucks (TD3)
- **Composite** (les menus) : corrigé complet dans [[DP - Composite]] (affiche exactement `Total : 8.72`).
- **Décorateur** (les condiments) : corrigé complet dans [[DP - Décorateur]] (`café, moka, moka : 2.35`).

> [!question] TD3, Décorateur, question 3 : quels sont les inconvénients de la modélisation avec des booléens (`lait`, `moka`, `soja`, `creme`) ?

> [!success]- Correction
> - Ajouter un condiment (caramel) oblige à **modifier** la classe `Boisson` et son calcul de prix : c'est une violation du principe **ouvert-fermé**.
> - Changer le prix d'un condiment oblige aussi à modifier `Boisson`.
> - Certains condiments n'ont pas de sens pour certaines boissons (du lait dans un thé glacé ?), mais **toutes** les boissons héritent des booléens.
> - Impossible de gérer proprement une **double dose** sans ajouter des compteurs, ce qui complique encore la classe.
> - `Boisson` devient une classe **monolithique** avec plusieurs responsabilités.

### Exercice 5 : adaptateur de classe ou adaptateur d'objet ? (rattrapage 2025-26, question 1, 1 point)
> [!success]- Correction
> L'**adaptateur de classe** hérite **à la fois** de la cible et de la classe adaptée (héritage multiple ; en Java, `extends Adaptee implements Target`). Il n'ajoute aucune indirection et peut **redéfinir** des comportements de l'adapté, mais il ne peut **pas** adapter les sous-classes de l'adapté.
> L'**adaptateur d'objet** implémente la cible et **contient** une instance de l'adapté, à qui il **délègue** (composition). Il peut adapter **toute une hiérarchie** et c'est la forme la plus courante, mais il est plus difficile de redéfinir le comportement de l'adapté. Tableau complet dans [[DP - Adaptateur]].

## 4. 🔭 Synthèse
> [!question]- Questions pour se tester
> - Lesquels de ces 5 patterns gardent **la même interface** que l'objet enveloppé ? *(Procuration, Décorateur, Composite)*
> - Un ami te dit : « mon proxy ajoute une bordure à l'image ». Qu'en penses-tu ? *(c'est un Décorateur : il ajoute une responsabilité)*
> - Où déclarer `add`/`remove` dans un Composite ? Avec quel compromis ? *(Component = transparence, Composite = sûreté)*
> - Pourquoi l'héritage est-il une mauvaise solution pour combiner des décorations ? *(explosion de classes, 2ⁿ combinaisons, statique)*
> - Cite les 4 types de proxy. *(virtuel, distant, protection, référence intelligente, et copy-on-write)*
