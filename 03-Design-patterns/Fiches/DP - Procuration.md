---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Structure"
famille: structure
portée: objet
maîtrise: "à revoir"
aliases:
  - Proxy
  - Surrogate
  - Mandataire
tags:
  - fiche
  - design-pattern
---
# 🧱 Procuration (Proxy, Surrogate)
⬆️ [[DP - Ch3 Patterns de structure|Ch3 Structure]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Fournir un **substitut** (le proxy) à un autre objet afin d'en **contrôler les accès** (les opérations qui lui sont appliquées).

> [!tip] Je le reconnais quand…
> - un objet est **coûteux** à créer ou à charger (image, vidéo), et on veut le créer **à la demande** : proxy virtuel ;
> - un objet est **distant** et on veut y accéder comme s'il était local : proxy distant (examen 2025-26, question 3, le Pokémon stocké sur un serveur) ;
> - il faut **vérifier des droits** avant d'accéder à l'objet : proxy de protection ;
> - on veut compter les références, ou charger un objet persistant au premier accès : référence intelligente.
>
> Dans un diagramme : une classe **implémente la même interface** que l'objet réel et **contient une référence vers lui**, souvent `null` au départ.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : les images d'un document sont lourdes. Les charger toutes à l'ouverture ralentit l'éditeur, alors qu'elles ne sont pas toutes visibles.
2. **La contrainte** : l'éditeur ne doit **pas savoir** que l'image est chargée à la demande, et le rendu ne doit pas changer.
3. **La solution** : un **objet intermédiaire** avec la même interface que l'image. Il connaît le nom du fichier, crée la vraie image **au premier besoin** et lui transmet ensuite les requêtes.

Métaphore du cours : un chèque remplace une somme d'argent et peut donner accès au numéraire à tout moment.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Subject** | interface commune à `RealSubject` et `Proxy`, pour qu'un proxy puisse remplacer partout l'objet réel |
| **RealSubject** | l'objet réel représenté |
| **Proxy** | même interface, garde une référence au sujet réel, contrôle l'accès et agit à sa place si besoin |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Client
  class Subject {
    <<interface>>
    +request() void
  }
  class RealSubject {
    +request() void
  }
  class Proxy {
    -realSubject RealSubject
    +request() void
  }
  Client --> Subject
  Subject <|.. RealSubject
  Subject <|.. Proxy
  Proxy --> RealSubject : realSubject
  note for Proxy "si realSubject == null alors le créer, puis realSubject.request()"
```

## ☕ Squelette Java + exemple : proxy virtuel d'image (cours)
```java
public interface Image {
    void afficher();
    String getTaille();
}

public class ImageReelle implements Image {
    private final String fichier;
    public ImageReelle(String fichier) {
        this.fichier = fichier;
        System.out.println("chargement LENT de " + fichier);   // coûteux
    }
    public void afficher() { System.out.println("affichage de " + fichier); }
    public String getTaille() { return "1920x1080"; }
}

public class ImageProxy implements Image {
    private final String fichier;
    private final String taille;          // info connue sans charger l'image
    private ImageReelle image;            // null tant qu'on n'en a pas besoin

    public ImageProxy(String fichier, String taille) { this.fichier = fichier; this.taille = taille; }

    public void afficher() {
        if (image == null) image = new ImageReelle(fichier);   // chargement à la demande
        image.afficher();
    }
    public String getTaille() {
        return (image == null) ? taille : image.getTaille();   // pas besoin de charger
    }
}

public class Main {
    public static void main(String[] args) {
        Image img = new ImageProxy("vacances.jpg", "1920x1080");
        System.out.println("document ouvert, taille réservée : " + img.getTaille()); // aucun chargement
        img.afficher();   // 1er affichage : chargement + affichage
        img.afficher();   // ensuite : affichage direct
    }
}
```

## 🗂️ Les types de proxy (à savoir citer)
| Type | Ce qu'il fait | Exemple |
|---|---|---|
| **Virtuel** | crée ou charge l'objet coûteux à la demande | images d'un document |
| **Distant** (remote) | représentant local d'un objet distant | Java RMI, le Pokémon sur un serveur |
| **De protection** | vérifie les droits avant de transmettre | accès réservé aux admins |
| **Copy-on-write** | diffère la copie jusqu'à la première modification | grosses structures partagées |
| **Référence intelligente** | ajoute un traitement à chaque accès | compteur de références, chargement d'un objet persistant |

Exemples dans l'API Java : `java.lang.reflect.Proxy` (proxy dynamique) et `java.rmi.*`.

## ⚖️ Avantages / inconvénients
- ✅ Ajoute un niveau d'indirection : il peut cacher la distribution, faire des optimisations transparentes ou vérifier les permissions.
- ❌ Le proxy est une simple réplique de l'interface de son sujet, ce qui fait une classe de plus à maintenir.

## ⚠️ Pièges d'examen
- Le proxy implémente **la même interface** que le sujet réel, sinon on ne peut pas le substituer.
- Pour un proxy virtuel, c'est le proxy qui **crée** le sujet réel (`new` dans le proxy). Pour un proxy de protection, on lui **passe** souvent l'objet réel.
- Il faut dire **quel type** de proxy (virtuel, distant, protection…) : ça justifie le choix du pattern.

## 🔗 À ne pas confondre avec
- [[DP - Décorateur]] : même structure (une enveloppe avec une référence et une délégation), mais **intention différente**. Le décorateur **ajoute** des responsabilités et s'empile. Le proxy **contrôle l'accès**.
- [[DP - Adaptateur]] : il **change** l'interface. Le proxy la **garde**.
