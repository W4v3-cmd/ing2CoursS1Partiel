---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 3
maîtrise: "à revoir"
tags:
  - fiche
  - ia
  - ml
---
# Ch3 · Arbres de décision
⬅️ [[IA - Ch2 Naive Bayes|Ch2]] · ⬆️ [[IA - 00 Fil rouge|Fil rouge]] · ➡️ [[IA - Ch4 Modèles ensemblistes|Ch4 Ensemblistes]]

📘 [[CyTech/Ing2/S1/IA/ING2_MI_DM2_Tree_SLIDES.pdf|Slides Arbres et forêts]] · 📝 [[CyTech/Ing1-Bis/S2/DataMining/Sujets/Partiel Data Mining-ING1-GM-MD-2024-2025.pdf|Partiel Data Mining ING1]] (mêmes exercices d'arbres)

> [!tip] Rentabilité : maximale
> Un exercice d'arbre tombe dans **les 2 annales** : Gini à la racine, gain d'un test, lecture d'un arbre scikit-learn, prédiction, élagage, matrice de confusion. Ce sont des calculs courts et sûrs.

## 1. 🗺️ Panorama

Un arbre de décision est un graphe : chaque **nœud** porte un **test** ($X \ge a$ pour une variable numérique, $X = 0/1$ pour une binaire, un groupe de modalités pour une catégorielle) et chaque **feuille** porte une **décision**. Un arbre **binaire** coupe chaque nœud en 2.

- **Frontières** : verticales et horizontales seulement (des rectangles). Une frontière oblique demande beaucoup de nœuds.
- **Prédire** : faire descendre l'individu selon ses valeurs. La feuille donne la classe majoritaire, et la **probabilité** de chaque classe = proportion dans la feuille (feuille [0, 1, 3] : 25 % versicolor, 75 % virginica).

## 2. 🧵 Fil rouge : choisir le test qui purifie le plus

> [!important] L'algorithme (CART) en une phrase
> À chaque nœud, on essaie **tous les tests possibles** (toutes les variables, tous les seuils), on calcule le **gain** de chacun, on garde **le plus grand**, puis on recommence récursivement sur chaque fils jusqu'à un critère d'arrêt.

### Mesures d'impureté (calculées sur la **variable cible** seulement)
Avec $p_i$ la proportion de la classe $i$ dans l'ensemble $E$ :
$$\text{Gini}(E) = \sum_{i=1}^K p_i(1 - p_i) = 1 - \sum_i p_i^2 \qquad \text{Ent}(E) = -\sum_{i=1}^K p_i \log_2 p_i \quad (0 \log 0 = 0)$$
Nulles si le nœud est **pur**, maximales si les classes sont **équiréparties** (Gini max $= 0{,}5$ et entropie max $= 1$ pour 2 classes).

### Gain d'un test
$E$ coupé en $E_1$ et $E_2$, avec $p_j = \frac{|E_j|}{|E|}$ :
$$\text{Gain} = I(E) - p_1\,I(E_1) - p_2\,I(E_2)$$
Pour un test à plus de 2 branches, on somme sur toutes les branches.

> [!tip] Méthode : calculer le gain d'un test, en 4 étapes
> 1. **Impureté du nœud parent** : compter les classes de la cible, en déduire les $p_i$, appliquer Gini ou l'entropie.
> 2. **Séparer** les individus selon le test : un sous-groupe par branche (ex. « Taille = petit », « moyen », « grand »). Noter l'effectif de chaque sous-groupe.
> 3. **Impureté de chaque sous-groupe**, toujours calculée sur la **cible** seulement.
> 4. **Gain** = impureté du parent − somme des (effectif du sous-groupe / effectif du parent) × impureté du sous-groupe.
>
> Pour choisir la racine : faire ces 4 étapes pour **chaque variable**, garder la plus grande. Présente-le en tableau (branche, effectif, répartition des classes, impureté), c'est rapide à relire.

> [!example] Valeurs à connaître pour aller vite (2 classes)
> | répartition | 1/2 | 1/3 | 1/4 | 1/5 | 2/5 | 0 |
> |---|---|---|---|---|---|---|
> | Gini $2p(1-p)$ | 0,5 | 0,444 | 0,375 | 0,32 | 0,48 | 0 |
> | Entropie | 1 | 0,918 | 0,811 | 0,722 | 0,971 | 0 |

### Lire un arbre scikit-learn
`temps_nuageux <= 0.5` sur une variable binaire (one-hot) veut dire « temps **n'est pas** nuageux ». La branche **True** (gauche) = condition vraie = « pas nuageux ». `value = [5, 9]` = effectifs des classes **dans l'ordre alphabétique** (non, oui).

### Critères d'arrêt et élagage
- Arrêts automatiques : nœud pur, plus aucun test possible. Arrêts fixés : effectif minimum d'un nœud, nombre de nœuds, profondeur.
- Un arbre trop profond **sur-apprend** (à la limite, une feuille par individu : erreur d'ajustement nulle, aucune généralisation).
- **Élaguer** = couper des branches : l'erreur d'ajustement **augmente** (ce n'est pas surprenant), mais l'erreur de **prévision** diminue. On choisit le niveau d'élagage où l'erreur de prévision (validation) est minimale.
- Nouvelle feuille après élagage : on **additionne** les effectifs des feuilles regroupées, la classe prédite est la majoritaire.

### Valeurs manquantes : variables de substitution
Si la variable du test manque, on utilise une **variable de substitution** (surrogate) : un test sur une autre variable qui envoie les observations du nœud **du même côté**. On ne devine pas la valeur, seulement le côté. (scikit-learn et XGBoost apprennent plutôt une direction par défaut.)

### Bilan
- ➕ Lisible, pas d'hypothèse de loi, insensible aux échelles et aux points atypiques, gère les données manquantes.
- ➖ Optimisation NP-complète (algorithme glouton, sous-optimal), **instable** (un point change tout l'arbre), tendance à sur-apprendre. Remèdes : élagage et forêts aléatoires ([[IA - Ch4 Modèles ensemblistes|Ch4]]).

## 3. ✏️ Exercices (corrigés)

### Exercice 1 (slides) : covoiturage, critère de l'entropie
| | Âge | Ancienneté | Avis | Cible |
|---|---|---|---|---|
| 1 | jeune | expert | positif | True |
| 2 | jeune | débutant | positif | True |
| 3 | vieux | expert | positif | True |
| 4 | jeune | débutant | négatif | True |
| 5 | vieux | expert | négatif | False |
| 6 | vieux | débutant | négatif | False |

> [!success]- Correction
> Racine : 4 True, 2 False, $\text{Ent} = 0{,}918$.
> - **Âge** : jeune {1, 2, 4} = TTT (0) ; vieux {3, 5, 6} = TFF (0,918). Gain $= 0{,}918 - \frac36 \times 0{,}918 = \mathbf{0{,}459}$.
> - **Ancienneté** : expert {1, 3, 5} = TTF ; débutant {2, 4, 6} = TTF. Gain $= 0{,}918 - 0{,}918 = \mathbf{0}$.
> - **Avis** : positif {1, 2, 3} = TTT ; négatif {4, 5, 6} = TFF. Gain $= \mathbf{0{,}459}$.
>
> Égalité Âge / Avis : on prend Âge (le premier). Branche « vieux » {3, 5, 6} : Avis sépare parfaitement (positif → True, négatif → False).
> ```mermaid
> graph TD
>   A{"Âge ?"} -->|jeune| T1["True (3/3)"]
>   A -->|vieux| B{"Avis ?"}
>   B -->|positif| T2["True (1/1)"]
>   B -->|négatif| F["False (2/2)"]
> ```

### Exercice 2 (Data Mining ING1, partiel 2025, Ex2)
10 animaux, cible Nocturne : 6 oui, 4 non. Taille : petit (4 oui), moyen (2 oui, 1 non), grand (3 non). Gini et entropie de la cible ; gain de Taille avec Gini.

> [!success]- Correction
> $\text{Gini} = 2 \times 0{,}6 \times 0{,}4 = 0{,}48$ ; $\text{Ent} = -(0{,}6\log_2 0{,}6 + 0{,}4\log_2 0{,}4) = 0{,}971$.
> Taille : petit pur (0), grand pur (0), moyen $2 \cdot \frac23 \cdot \frac13 = 0{,}444$.
> $$\text{Gain} = 0{,}48 - \tfrac{3}{10} \times 0{,}444 = \mathbf{0{,}347}$$

## 4. 🎯 Exercices d'annales (corrigés)

### Exercice 3 (examen déc. 2024, Ex1 partie I) : jouer ou pas
Mêmes 14 jours que dans [[IA - Ch2 Naive Bayes|Ch2]] (5 non, 9 oui). L'arbre CART obtenu :

```mermaid
graph TD
  R{"temps nuageux ?<br/>gini 0,459 · [5 non, 9 oui]"} -->|non| H{"humidité normale ?<br/>gini 0,5 · [5, 5]"}
  R -->|oui| O1["OUI · [0, 4]"]
  H -->|non : haute| P{"temps pluvieux ?<br/>[4, 1]"}
  H -->|oui : normale| V{"vent ?<br/>[1, 4]"}
  P -->|non| N1["NON · [3, 0]"]
  P -->|oui| V2{"vent ?<br/>[1, 1]"}
  V2 -->|non| O2["OUI · [0, 1]"]
  V2 -->|oui| N2["NON · [1, 0]"]
  V -->|non| O3["OUI · [0, 3]"]
  V -->|oui| P2{"temps pluvieux ?<br/>[1, 1]"}
  P2 -->|non| O4["OUI · [0, 1]"]
  P2 -->|oui| N3["NON · [1, 0]"]
```

1. Gini à la racine. 2. Comment CART a choisi ce test ? 3. Gain du test. 4. Arbre élagué de profondeur 2. 5. Prédiction pour (nuageux, chaude, normale, vent) avec chaque arbre. 6. Avantage de l'arbre élagué.

> [!success]- Correction
> 1. $\text{Gini} = 1 - \left(\frac{5}{14}\right)^2 - \left(\frac{9}{14}\right)^2 = \frac{90}{196} = \mathbf{0{,}459}$.
> 2. Pour **chaque variable** (encodée en indicatrices) et chaque coupure possible, CART calcule le gain de Gini ; il garde le test au **gain maximal**. Ici « temps = nuageux » (gain 0,102, devant humidité 0,092).
> 3. Fils « pas nuageux » : 10 jours, [5, 5], Gini 0,5. Fils « nuageux » : 4 jours, [0, 4], Gini 0.
> $$\text{Gain} = 0{,}459 - \tfrac{10}{14} \times 0{,}5 - \tfrac{4}{14} \times 0 = \mathbf{0{,}102}$$
> 4. On garde les 2 premiers niveaux, les nœuds de profondeur 2 deviennent des feuilles :
>    - nuageux → **oui** [0, 4] ;
>    - pas nuageux et humidité haute → **non** [4, 1] (80 %) ;
>    - pas nuageux et humidité normale → **oui** [1, 4] (80 %).
> 5. (a) Arbre complet : nuageux → **oui**. (b) Arbre élagué : nuageux → **oui**, avec probabilité $\frac44 = 100\,\%$ (les autres variables ne servent pas).
> 6. Plus simple et lisible, moins sensible au bruit : il généralise mieux (moins de sur-apprentissage), même si son erreur d'ajustement passe de 0 à $\frac{2}{14}$.

### Exercice 4 (rattrapage juin 2026, Ex3) : abonnement premium
| | F | A | T | P | U |
|---|---|---|---|---|---|
| 1 | élevé | jeune | sport | oui | **oui** |
| 2 | faible | jeune | cinéma | non | **non** |
| 3 | moyen | âgé | sport | oui | **oui** |
| 4 | faible | moyen | musique | non | **non** |
| 5 | élevé | moyen | cinéma | oui | **oui** |
| 6 | moyen | âgé | musique | non | **non** |
| 7 | faible | jeune | sport | oui | **oui** |
| 8 | élevé | âgé | musique | non | **non** |
| 9 | moyen | moyen | cinéma | oui | **oui** |
| 10 | faible | moyen | sport | non | **oui** |

Données : Gain(F) ≈ 0,08, Gain(T) ≈ 0,12, Gain(P) ≈ 0,30. Arbre obtenu : `P_oui <= 0.5` (gini 0,48, [4, 6]) ; True (P = non) → `T_sport <= 0.5` ([4, 1]) → [4, 0] non / [0, 1] oui ; False (P = oui) → [0, 5] oui.
Test : 11 (moyen, jeune, sport, oui, **oui**), 12 (faible, âgé, musique, non, **non**), 13 (élevé, moyen, cinéma, non, **oui**), 14 (faible, jeune, musique, non, **non**).

> [!success]- Correction
> 1. Racine [4 non, 6 oui] : $\text{Gini} = 1 - 0{,}16 - 0{,}36 = \mathbf{0{,}48}$.
> 2. **Gain(A)** : jeune {1, 2, 7} = 2 oui 1 non (0,444) ; moyen {4, 5, 9, 10} = 3 oui 1 non (0,375) ; âgé {3, 6, 8} = 1 oui 2 non (0,444).
> $$\text{Gain}(A) = 0{,}48 - 0{,}3 \times 0{,}444 - 0{,}4 \times 0{,}375 - 0{,}3 \times 0{,}444 = 0{,}48 - 0{,}417 = \mathbf{0{,}063}$$
> Le plus grand gain est celui de **P** : P est à la racine.
> 3. (a) Attribut **P**. P = oui : [0, 5], Gini 0 ; P = non : [4, 1], Gini 0,32. Gain $= 0{,}48 - 0{,}5 \times 0{,}32 = \mathbf{0{,}32}$ (l'énoncé arrondit à 0,30). Gini résiduel $= 0{,}16$.
> (b) Toutes les feuilles sont pures : erreur d'apprentissage **0 %**, accuracy **100 %**.
> (d) 11 : P = oui → **oui**. 12 : P = non, pas sport → **non**. 13 : P = non, pas sport → **non**. 14 : P = non, pas sport → **non**.
> (e) Matrice de confusion (vrai \ prédit) :
>
> | | oui | non |
> |---|---|---|
> | **oui** | 1 | 1 |
> | **non** | 0 | 2 |
>
> (f) Précision (classe oui) $= \frac{TP}{TP + FP} = \frac11 = \mathbf{100\,\%}$ (accuracy 75 %, rappel 50 %).
> (g) Élagué après le premier split : **si P = oui alors oui** (5/5) ; **si P = non alors non** (4/5).
> (h) Test avant élagage : 1 erreur sur 4 (25 %). Après : mêmes prédictions (11 oui, 12, 13, 14 non), donc **25 %** aussi. L'élagage simplifie le modèle sans perte sur le test (et l'erreur d'apprentissage passe de 0 à 10 %).

## 5. 🔭 Synthèse

> [!question]- Questions de cours
> - Sur quelle variable calcule-t-on Gini et l'entropie ? *(la cible uniquement)*
> - Comment l'algorithme choisit-il le test d'un nœud ? *(gain maximal parmi toutes les variables et tous les seuils)*
> - Pourquoi l'élagage augmente-t-il l'erreur d'ajustement ? Est-ce grave ? *(l'arbre n'apprend plus les cas particuliers ; non, l'erreur de prévision baisse)*
> - Que faire si une variable du test manque pour un nouvel individu ? *(variable de substitution)*
> - Faut-il centrer-réduire avant un arbre ? *(non)*

> [!warning] Pièges classiques
> - Oublier de **pondérer** les impuretés des fils par leur effectif.
> - Lire `value = [a, b]` dans le mauvais ordre : c'est l'ordre des classes (souvent alphabétique : non, oui).
> - Confondre la branche True (condition `<= 0.5` vraie, donc indicatrice à 0) et False.
> - Utiliser $\ln$ au lieu de $\log_2$ pour l'entropie.
