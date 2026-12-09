---
type: fiche
cours: "[[Design Patterns]]"
chapitre: 4
maîtrise: "à revoir"
tags:
  - fiche
  - design-pattern
---
# Ch4 · Patterns de comportement
⬅️ [[DP - Ch3 Patterns de structure|Ch3]] · ⬆️ [[DP - 00 Fil rouge|Fil rouge]]

📘 [[CyTech/Ing2/S1/DesignPatterns/cours.pdf|Slides]] (p. 111 à 172) · ✏️ [[CyTech/Ing2/S1/DesignPatterns/td5.pdf|TD5]] · [[CyTech/Ing2/S1/DesignPatterns/td6.pdf|TD6]] · [[CyTech/Ing2/S1/DesignPatterns/td7.pdf|TD7]]

## 1. 🗺️ Panorama
Les patterns de comportement traitent de l'**interaction** entre classes et objets, et de la **répartition des tâches** : qui fait quoi, qui prévient qui, qui décide de l'algorithme.

| Pattern | Ce qu'on encapsule dans un objet | TD / annale |
|---|---|---|
| [[DP - Commande]] | une **requête** (pour la stocker, la différer, l'annuler) | TD5 bidons · Sort/Magicien (rattrapage) |
| [[DP - Observateur]] | la **liste des objets à prévenir** | TD5 fleurs · Anneau Unique (rattrapage Q5) |
| [[DP - Itérateur]] | la **façon de parcourir** | TD6 arbre binaire |
| [[DP - Visiteur]] | une **opération** sur une structure | TD6 expressions booléennes · question de cours 2025-26 |
| [[DP - État]] | le **comportement lié à un état** | TD7 digicode · Pokémon (examen Q8) |
| [[DP - Stratégie]] | un **algorithme** | TD7 pierre-feuille-ciseaux |

## 2. 🧵 Fil rouge : « transformer un comportement en objet »
Chacun de ces patterns prend quelque chose qui serait normalement **du code dans une méthode** (un appel, une boucle, un `switch`, un algorithme) et en fait **un objet à part entière**. À partir de là, on peut :
- le **stocker** et le **rejouer** (Commande) ;
- **en avoir plusieurs**, ajoutés et retirés à chaud (Observateur) ;
- le **remplacer** à l'exécution (Stratégie, État, Itérateur) ;
- en **ajouter de nouveaux** sans toucher au reste (Visiteur, Commande, Stratégie).

Et presque à chaque fois, on **élimine des conditionnelles** (`if`/`switch`/`instanceof`) au profit du **polymorphisme**.

### Les deux paires à savoir départager (slides du cours)
> [!important] Itérateur vs Visiteur
> L'itérateur fournit **seulement le parcours**. Il convient quand on n'a pas besoin du type des éléments, sinon il faut des `instanceof`.
> Le visiteur est plus général : il fait le **parcours et une action spécifique au type** de chaque élément, grâce au **double dispatch**. On **sépare le parcours des actions**, avec une méthode « faire ça » par type.

> [!important] État vs Stratégie
> Le **même diagramme** : composition + délégation polymorphe.
> - **État** : l'objet `State` encapsule un comportement **dépendant de l'état**, et souvent **les transitions**. L'objet **change d'état tout seul** au fil des appels (Paralysé → Normal en fin de tour).
> - **Stratégie** : l'objet `Strategy` encapsule **un algorithme**. C'est le **client** qui le choisit et le change, et les stratégies ne se connaissent pas entre elles.

## 3. ✏️ Exercices corrigés

### Exercice 1 : le digicode (TD7, État)
Le digicode ouvre la porte quand on tape la séquence **a b c** sur un clavier à 4 touches (a, b, c, d). La machine à états : état 0 (rien de bon), état 1 (« a » reçu), état 2 (« a b » reçu), état 3 (porte ouverte). À tout moment, un **a** relance la séquence (état 1), et une mauvaise touche ramène à l'état 0.

**Q1. La version naïve avec des constantes**
```java
public class DigicodeNaif {
    private static final int E0 = 0, E1 = 1, E2 = 2, E3 = 3;
    private int etat = E0;
    public void appuyer(char c) {
        switch (etat) {
            case E0: etat = (c == 'a') ? E1 : E0; break;
            case E1: etat = (c == 'b') ? E2 : (c == 'a' ? E1 : E0); break;
            case E2:
                if (c == 'c') { etat = E3; System.out.println("porte ouverte (version naïve)"); etat = E0; }
                else etat = (c == 'a') ? E1 : E0;
                break;
            default: etat = E0;
        }
    }
}
```

> [!success]- Q3. Les inconvénients de cette solution
> - Toute la machine à états est dans **un seul gros `switch`** : c'est illisible dès qu'on a plus d'états.
> - Changer la séquence (« a c d c ») oblige à **réécrire** le `switch`, en risquant de casser les transitions existantes (violation d'ouvert-fermé).
> - S'il y avait **plusieurs méthodes** dépendant de l'état (`appuyer`, `afficher`, `reinitialiser`…), le même `switch` serait **dupliqué** dans chacune.
> - Les transitions sont **implicites**, noyées dans des affectations d'entiers.

**Q4. Le diagramme avec le pattern État**
```mermaid
classDiagram
  direction LR
  class Digicode {
    -etat EtatDigicode
    +appuyer(c char) void
    +setEtat(e EtatDigicode) void
    +ouvrir() void
  }
  class EtatDigicode {
    <<interface>>
    +appuyer(d Digicode, c char) void
  }
  class Etat0
  class Etat1
  class Etat2
  Digicode o--> "1" EtatDigicode : etat
  EtatDigicode <|.. Etat0
  EtatDigicode <|.. Etat1
  EtatDigicode <|.. Etat2
  note for Etat2 "c == 'c' : d.ouvrir() puis d.setEtat(new Etat0())"
```

**Q5. L'implémentation**
```java
public interface EtatDigicode {
    void appuyer(Digicode d, char c);
}

public class Etat0 implements EtatDigicode {          // rien de bon reçu
    public void appuyer(Digicode d, char c) {
        if (c == 'a') d.setEtat(new Etat1());
    }
}
public class Etat1 implements EtatDigicode {          // « a » reçu
    public void appuyer(Digicode d, char c) {
        if (c == 'b') d.setEtat(new Etat2());
        else if (c != 'a') d.setEtat(new Etat0());     // « a » : on reste en Etat1
    }
}
public class Etat2 implements EtatDigicode {          // « a b » reçu
    public void appuyer(Digicode d, char c) {
        if (c == 'c') { d.ouvrir(); d.setEtat(new Etat0()); }   // l'état 3 = ouverture
        else if (c == 'a') d.setEtat(new Etat1());
        else d.setEtat(new Etat0());
    }
}

public class Digicode {                                // Context
    private EtatDigicode etat = new Etat0();
    public void setEtat(EtatDigicode e) { etat = e; }
    public void appuyer(char c) { etat.appuyer(this, c); }   // délégation, plus aucun switch
    public void ouvrir() { System.out.println("porte ouverte !"); }
}

public class TestDigicode {
    public static void main(String[] args) {
        Digicode d = new Digicode();
        for (char c : "dabdaabc".toCharArray()) d.appuyer(c);   // ouvre à la fin
        new DigicodeNaif().appuyer('a');
    }
}
```

> [!success]- Q6. Passer à la séquence « a b b a »
> Il suffit de **modifier les transitions dans les classes d'état concernées** et d'**ajouter** un état : `Etat2` (« a b ») passe à `Etat3` sur **b** ; `Etat3` (« a b b ») ouvre la porte sur **a**. `Digicode` **ne change pas**. Chaque état est isolé, donc on sait exactement quelle classe toucher.

### Exercice 2 : les états des Pokémon (examen 2025-26, question 8, 5,5 points)
Corrigé complet dans [[DP - État]] : (a) pourquoi État plutôt qu'un `String` ou un `enum`, (b) l'UML, (c) le Java avec Normal, Paralysé, Endormi (`Random.nextBoolean()`) et Empoisonné, (d) le client Pikachu.

### Exercice 3 : l'Anneau Unique et les ténèbres (rattrapage 2025-26, question 5, 5,5 points)
Corrigé complet dans [[DP - Observateur]] : l'Œil de Sauron et les Nazgûls observent l'anneau.

### Exercice 4 : identifier la Commande dans le diagramme de la Terre du Milieu (rattrapage, question 3)
> [!success]- Correction
> **Commande** : Command = `Sort` (`+lancer()`) ; ConcreteCommand = `Renforcement(a: Arme)` et `FlammeDAnor(p: Personnage)` ; Receiver = `Arme` (`addPuissance`) et `Personnage` (`subir`) ; Invoker = `Magicien` (`-sorts`, `chargerSort(s)`, `lancerSorts()` qui exécute puis vide la liste). Les deux autres patterns du diagramme (Composite et Adaptateur) sont corrigés dans [[DP - Ch3 Patterns de structure|Ch3]].

### Exercice 5 : LayoutManager (TD7, question 6)
> [!success]- Correction
> `java.awt.Container` est le **contexte** ; l'interface `LayoutManager` est la **stratégie** (l'algorithme de placement des composants) ; `BorderLayout`, `FlowLayout`, `GridLayout`… sont les **stratégies concrètes**. `container.setLayout(new FlowLayout())` **change d'algorithme à l'exécution**, et le conteneur **délègue** le placement à son layout sans savoir lequel c'est.

### Exercice 6 : les questions « quel pattern ? » de l'examen 2025-26 (2 points)
> [!success]- Correction
> - **Q2.** Intégrer des modules écrits pour d'anciennes versions de l'API sans modifier leur code → **Adaptateur**.
> - **Q3.** Un représentant local d'un Pokémon stocké sur un serveur distant → **Procuration** (proxy distant).
> - **Q4.** Notifier automatiquement l'interface quand les PV ou l'état changent → **Observateur**.
> - **Q5.** Accéder séquentiellement aux Pokémon sans dévoiler la structure interne → **Itérateur**.
> - **Q1** (intention + UML du Visiteur, 2 points) : à réciter depuis [[DP - Visiteur]].

### Exercices des TD5 et TD6
- TD5 bidons (Commande, avec annulation) → [[DP - Commande]]
- TD5 fleurs et pollinisateurs (Observateur avec `PropertyChangeSupport`) → [[DP - Observateur]]
- TD6 itérateurs infixe et préfixe sur un arbre binaire → [[DP - Itérateur]]
- TD6 afficher et évaluer des expressions booléennes (Visiteur) → [[DP - Visiteur]]
- TD7 pierre-feuille-ciseaux (Stratégie) → [[DP - Stratégie]]

## 4. 🔭 Synthèse
> [!question]- Questions pour se tester
> - Quels sont les 5 participants de la Commande ? Qui crée la commande, qui l'exécute ? *(Command, ConcreteCommand, Client, Invoker, Receiver ; le client crée, l'invocateur exécute)*
> - Modèle push ou pull pour un Observateur : quelle différence ? *(le sujet envoie les données / l'observateur vient les lire)*
> - Pourquoi `createIterator()` est-elle une méthode de fabrique ?
> - Qu'est-ce que le double dispatch ? Dans quel pattern ?
> - Avec le Visiteur, qu'est-ce qui est facile à ajouter ? Difficile ? *(des opérations / des types d'éléments)*
> - État ou Stratégie : un joueur qui peut **choisir** de jouer prudent ou agressif ? Un feu tricolore ? *(Stratégie / État)*
