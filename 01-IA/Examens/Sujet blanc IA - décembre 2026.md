---
type: annale
cours: "[[Intelligence Artificielle]]"
année: ING2
semestre: S1
tags:
  - ia
  - annale
  - sujet-blanc
---
# Sujet blanc : IA - théorie et algorithmes
⬆️ [[Intelligence Artificielle]] · 🧵 [[IA - 00 Fil rouge|Fil rouge]]

> [!info] Conditions
> CY-Tech - GSI · 2ème année Ingénieurs - Informatique
> **Durée 2h00.** Aucun document. Calculatrice standard autorisée.
> Barème indicatif : Ex1 5 pts · Ex2 4 pts · Ex3 6 pts · Ex4 5 pts.
> Sujet d'entraînement rédigé sur le modèle des examens de décembre 2024 et de juin 2026.

---

## Exercice 1 (Recherche A\* - Robot livreur sur le campus) — 5 pts

Un robot livre des colis sur le campus. Il part de l'accueil **S** et doit rejoindre la bibliothèque **G**. Les bâtiments intermédiaires sont A, B, C, D et E. Les allées sont à double sens ; le nombre indiqué sur chaque allée est son coût de parcours (temps en minutes).

```mermaid
graph LR
  S((S)) ---|2| A((A))
  S ---|5| B((B))
  A ---|4| C((C))
  A ---|7| D((D))
  B ---|2| D
  C ---|8| G((G))
  D ---|3| G
  C ---|1| E((E))
  E ---|6| G
```

On dispose de deux heuristiques :

| Nœud | S | A | B | C | D | E | G |
|---|---|---|---|---|---|---|---|
| $h_1$ | 7 | 6 | 4 | 6 | 3 | 5 | 0 |
| $h_2$ | 8 | 8 | 9 | 7 | 5 | 6 | 0 |

1. Rappeler la définition d'une heuristique **admissible** et ce qu'elle garantit pour l'algorithme A\*. *(0,5 pt)*
2. Calculer, pour chaque nœud, le coût minimal réel $h^*$ pour atteindre G. En déduire si $h_1$ et $h_2$ sont admissibles. Justifier. *(1,5 pt)*
3. Appliquer l'algorithme A\* avec $h_1$. Donner, à chaque étape, le nœud développé, ses valeurs $g$ et $f$, et le contenu de la file triée. Donner le chemin trouvé et son coût. *(1,5 pt)*
4. Appliquer A\* avec $h_2$. Quel chemin est trouvé ? Est-il optimal ? Expliquer ce qui s'est passé. *(1 pt)*
5. Que devient A\* si l'on prend $h = 0$ pour tous les nœuds ? À quel algorithme vu en cours correspond-il alors ? *(0,5 pt)*

---

## Exercice 2 (Jeux et Minimax) — 4 pts

### Partie I. Le jeu des jetons
*Il y a 5 jetons sur la table. À tour de rôle, chaque joueur retire **1 ou 2** jetons. Le joueur qui retire le **dernier** jeton gagne la partie.* Le joueur 1 (MAX) commence.

1. Définir les états du jeu et donner leur nombre. *(0,5 pt)*
2. Construire l'arbre du jeu à partir de l'état initial (on pourra regrouper les états identiques en un graphe si l'arbre devient trop grand, en le précisant). *(1 pt)*
3. Donner des valeurs aux feuilles (en les justifiant), puis appliquer l'algorithme Minimax. Quel joueur a une stratégie gagnante ? Quel premier coup doit-il jouer ? *(1 pt)*

### Partie II. Élagage Alpha-Beta
On considère l'arbre de jeu suivant (racine MAX, puis MIN, puis MAX, puis les feuilles), avec les feuilles de gauche à droite : **4, 7, 2, 9, 6, 1, 3, 8**.

```mermaid
graph TD
  R["MAX"] --> M1["MIN"]
  R --> M2["MIN"]
  M1 --> X1["MAX (4, 7)"]
  M1 --> X2["MAX (2, 9)"]
  M2 --> X3["MAX (6, 1)"]
  M2 --> X4["MAX (3, 8)"]
```

4. Appliquer l'algorithme Alpha-Beta en parcourant l'arbre de gauche à droite. Indiquer les valeurs de $\alpha$ et $\beta$ aux nœuds visités, les feuilles **non évaluées**, et la valeur de la racine. *(1 pt)*
5. Pourquoi l'ordre d'exploration des fils compte-t-il pour Alpha-Beta ? Dans quel ordre faudrait-il idéalement explorer les coups ? *(0,5 pt)*

---

## Exercice 3 (Arbre de décision & Classifieur bayésien) — 6 pts

Un hôtel souhaite prédire si une réservation sera **annulée** (variable cible : Annule) en fonction de la saison (Saison), du délai entre réservation et séjour (Délai), du canal de réservation (Canal) et de la présence d'enfants (Enfants). L'ensemble d'apprentissage est le suivant :

| # | Saison | Délai | Canal | Enfants | Annule |
|---|---|---|---|---|---|
| 1 | haute | court | site | non | oui |
| 2 | haute | long | agence | oui | non |
| 3 | basse | long | site | non | oui |
| 4 | haute | long | site | non | oui |
| 5 | basse | court | téléphone | oui | non |
| 6 | haute | court | agence | non | non |
| 7 | basse | long | site | oui | oui |
| 8 | haute | long | téléphone | non | oui |
| 9 | basse | court | site | non | non |
| 10 | haute | long | agence | non | non |
| 11 | basse | court | agence | oui | non |
| 12 | haute | court | site | oui | oui |

### Partie I. Arbre de décision
En appliquant l'algorithme CART sur les variables encodées en indicatrices, on obtient l'arbre suivant :

```mermaid
graph TD
  R{"Canal_agence <= 0.5<br/>gini = 0.5 · samples = 12<br/>value = [6, 6]"} -->|True| N1{"Délai_long <= 0.5<br/>gini = 0.375 · samples = 8<br/>value = [2, 6]"}
  R -->|False| F1["gini = 0.0 · samples = 4<br/>value = [4, 0]"]
  N1 -->|True| N2{"Saison_haute <= 0.5<br/>gini = 0.5 · samples = 4<br/>value = [2, 2]"}
  N1 -->|False| F2["gini = 0.0 · samples = 4<br/>value = [0, 4]"]
  N2 -->|True| F3["gini = 0.0 · samples = 2<br/>value = [2, 0]"]
  N2 -->|False| F4["gini = 0.0 · samples = 2<br/>value = [0, 2]"]
```
*(value = [non, oui])*

1. Calculer l'indice de Gini à la racine. *(0,5 pt)*
2. Calculer le gain d'information (indice de Gini) de la variable **Délai** à la racine. *(0,75 pt)*
3. On donne, à la racine : Gain(Saison) ≈ 0,014 et Gain(Enfants) ≈ 0,014. Calculer le gain du test « Canal = agence » utilisé par CART. Expliquer pourquoi c'est lui qui a été choisi. *(1 pt)*
4. Traduire l'arbre en règles de décision (« si … alors … »). Quel est le taux d'erreur sur la base d'apprentissage ? *(0,75 pt)*
5. On considère l'ensemble de test suivant :

| # | Saison | Délai | Canal | Enfants | Annule |
|---|---|---|---|---|---|
| T1 | basse | long | téléphone | non | non |
| T2 | haute | court | agence | oui | non |
| T3 | haute | court | téléphone | non | oui |
| T4 | basse | court | site | oui | oui |
| T5 | haute | long | site | non | oui |

   (a) Donner les prédictions de l'arbre pour T1 à T5. *(0,5 pt)*
   (b) Construire la matrice de confusion et calculer l'accuracy, la précision et le rappel pour la classe « oui ». *(0,75 pt)*
6. Élaguer l'arbre à la profondeur 1 (préciser la classe prédite et sa probabilité dans chaque feuille). Calculer le taux d'erreur de l'arbre élagué sur la base d'apprentissage puis sur la base de test. Commenter. *(0,75 pt)*

### Partie II. Naïve Bayes
On souhaite prédire, avec un classifieur bayésien naïf, si la réservation X = (Saison = basse, Délai = long, Canal = agence, Enfants = non) sera annulée.

7. Écrire les deux probabilités à comparer, les transformer avec la formule de Bayes, puis appliquer l'hypothèse d'indépendance. *(0,5 pt)*
8. Faire l'application numérique. Quel problème rencontre-t-on ? Proposer une solution, l'appliquer et conclure. *(0,5 pt)*

---

## Exercice 4 (Réseaux de neurones) — 5 pts

### Partie I. Architecture
On dispose d'une base d'apprentissage avec 6 variables explicatives et une variable cible à **4 classes**. On construit un perceptron multicouches **avec biais** et une couche cachée de 5 neurones.

1. Combien y a-t-il de neurones sur la couche de sortie ? Quelle fonction d'activation utiliser en sortie ? Pourquoi ? *(0,75 pt)*
2. Combien de paramètres (poids et biais) ce réseau contient-il ? Détailler. *(0,75 pt)*
3. Le nombre de neurones de la couche cachée est-il un paramètre ou un hyperparamètre ? Comment le choisit-on ? *(0,5 pt)*

### Partie II. Apprentissage d'un neurone
Un neurone unique à fonction de Heaviside ($f(z) = 1$ si $z \ge 0$, $0$ sinon) doit apprendre la fonction logique **ET** :

| $x_1$ | $x_2$ | $y$ |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 0 |
| 1 | 0 | 0 |
| 1 | 1 | 1 |

Paramètres initiaux : $w_1 = 0{,}2$, $w_2 = -0{,}4$, $b = 0{,}1$. Taux d'apprentissage $\eta = 0{,}5$. Règle de mise à jour : $w_j \leftarrow w_j + \eta(y - \hat y)x_j$ et $b \leftarrow b + \eta(y - \hat y)$.

4. Effectuer une époque complète (les 4 exemples dans l'ordre du tableau). Donner après chaque exemple la sortie $\hat y$ et les paramètres. *(1,25 pt)*
5. Après cette époque, le neurone classe-t-il correctement les 4 exemples ? Proposer des valeurs $(w_1, w_2, b)$ qui réalisent exactement le ET, et justifier géométriquement. *(0,5 pt)*
6. Peut-on, avec un seul neurone de ce type, apprendre la fonction **OU exclusif** (XOR) ? Justifier. *(0,5 pt)*

### Partie III. Convolution
7. Une image en niveaux de gris de taille 28×28 passe dans une couche convolutive de 8 filtres 3×3, sans padding, stride 1, puis dans un MaxPooling 2×2 (stride 2). Donner la taille de la sortie de chaque couche et le nombre de paramètres de chacune. *(0,75 pt)*

---
📝 Corrigé : envoie tes réponses à Claude dans la discussion IA, la correction est donnée question par question, avec le barème.
