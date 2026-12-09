---
type: fiche
cours: "[[Design Patterns]]"
chapitre: "Structure"
famille: structure
portée: objet
maîtrise: "à revoir"
aliases:
  - Facade
tags:
  - fiche
  - design-pattern
---
# 🧱 Façade (Facade)
⬆️ [[DP - Ch3 Patterns de structure|Ch3 Structure]] · 🧵 [[DP - 00 Fil rouge|Fil rouge]]

> [!abstract] Intention (à réciter mot pour mot)
> Fournir une **interface unifiée et de plus haut niveau** à un ensemble d'interfaces d'un sous-système (un groupe de classes), afin de le rendre **plus facile à utiliser**.

> [!tip] Je le reconnais quand…
> - un énoncé parle de **simplifier** l'utilisation d'un ensemble de classes pour des utilisateurs (« dresseurs, éleveurs… ») ;
> - dans un diagramme, de **nombreuses flèches** partent des clients vers l'intérieur d'un paquetage : on les remplace par **une seule** classe d'entrée ;
> - exemple Java du cours : `JOptionPane.showMessageDialog()` cache `JLabel`, `JPanel`, `JButton`…
>
> Examen 2025-26, question 6 : redessiner le diagramme Pokédex avec une classe `Façade` dans le paquetage. Dresseur et Éleveur ne pointent plus que vers elle, et c'est elle qui pointe vers les classes internes.

## 🧵 Le fil rouge : du problème à la solution
1. **Le problème** : une bibliothèque d'images a beaucoup de classes, des interfaces puissantes mais de bas niveau, et plus de fonctions qu'il n'en faut. Chaque client dépend de nombreuses classes internes, ce qui rend tout changement de bibliothèque douloureux.
2. **L'idée** : ajouter une **porte d'entrée** unique qui offre la vue simple dont la plupart des clients ont besoin.
3. **La solution** : une classe `Facade` qui sait quelles classes du sous-système traitent chaque requête, et qui leur **délègue** le travail.

> [!important] La façade n'ajoute **aucune** fonctionnalité
> Elle simplifie l'accès, c'est tout. Les clients avancés peuvent toujours passer derrière la façade.

## 👥 Participants
| Participant | Rôle |
|---|---|
| **Facade** | regroupe les méthodes simples, sait à quelles classes du sous-système déléguer |
| **Classes du sous-système** | font le vrai travail, traitent les requêtes de la façade et **ne la connaissent pas** (aucune référence vers elle) |

## 📐 Diagramme UML (à savoir refaire)
```mermaid
classDiagram
  direction LR
  class Client
  class Facade {
    +operationSimple() void
  }
  class ClasseA {
    +etape1() void
  }
  class ClasseB {
    +etape2() void
  }
  class ClasseC {
    +etape3() void
  }
  Client --> Facade
  Facade --> ClasseA
  Facade --> ClasseB
  Facade --> ClasseC
  ClasseA --> ClasseB
  note for ClasseC "ClasseA, ClasseB, ClasseC = le sous-système (un paquetage en UML papier)"
```
Les flèches vont **de la façade vers** le sous-système, jamais l'inverse.

## ☕ Squelette Java + exemple : bibliothèque d'images (cours)
```java
// --- sous-système complexe (on ne le modifie pas)
public class Decodeur {
    public int[] decoder(String fichier) { System.out.println("décodage de " + fichier); return new int[]{1, 2, 3}; }
}
public class Transformateur {
    public int[] tourner(int[] pixels, int degres) { System.out.println("rotation " + degres + "°"); return pixels; }
    public int[] agrandir(int[] pixels, double facteur) { System.out.println("zoom x" + facteur); return pixels; }
}
public class Encodeur {
    public void encoder(int[] pixels, String fichier) { System.out.println("écriture de " + fichier); }
}

// --- la façade : une interface simple de haut niveau
public class ImageFacade {
    private final Decodeur decodeur = new Decodeur();
    private final Transformateur transfo = new Transformateur();
    private final Encodeur encodeur = new Encodeur();

    public void rotate(String fichier) {
        int[] px = decodeur.decoder(fichier);
        px = transfo.tourner(px, 90);
        encodeur.encoder(px, fichier);
    }
    public void zoom(String fichier) {
        int[] px = decodeur.decoder(fichier);
        px = transfo.agrandir(px, 2.0);
        encodeur.encoder(px, fichier);
    }
}

public class Main {
    public static void main(String[] args) {
        ImageFacade f = new ImageFacade();
        f.rotate("photo.jpg");   // une seule ligne au lieu de 3 classes à connaître
    }
}
```

## ⚖️ Avantages / inconvénients
- ✅ Cache l'implémentation du sous-système, qui devient plus facile à utiliser.
- ✅ **Couplage faible** entre le sous-système et ses clients : on peut modifier l'intérieur sans toucher aux clients.
- ✅ N'empêche pas les clients avancés d'accéder aux classes internes.
- ❌ Peut faire perdre des fonctionnalités si elle est trop restrictive.
- ❌ N'empêche pas les clients d'accéder aux classes internes : c'est aussi un inconvénient, le cours le cite des deux côtés.

## 🛠️ Variantes d'implémentation
- Façade **abstraite** avec une sous-classe par implémentation du sous-système : le couplage est encore plus faible.
- Une seule façade suffit en général à l'exécution, donc on en fait souvent un [[DP - Singleton]].
- Systèmes en couches : **une façade par point d'entrée** de chaque couche.

## ⚠️ Pièges d'examen
- Ajouter de la logique métier dans la façade : elle ne fait que **déléguer**, en traduisant si nécessaire.
- Faire pointer les classes internes vers la façade : elles ne la connaissent pas.

## 🔗 À ne pas confondre avec
- [[DP - Adaptateur]] : l'adaptateur **réutilise une interface qui existe déjà** (la cible imposée). La façade **définit une nouvelle** interface, plus simple.
