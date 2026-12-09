---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 1
maîtrise: "à revoir"
tags:
  - fiche
  - ia
  - ml
---
# Ch1 · Préparation des données et évaluation d'un modèle
⬅️ [[IA - Ch0 Recherche dans un espace d'états|Ch0]] · ⬆️ [[IA - 00 Fil rouge|Fil rouge]] · ➡️ [[IA - Ch2 Naive Bayes|Ch2 Naive Bayes]]

📘 [[CyTech/Ing2/S1/IA/ING2_MI_DM2_Intro_SLIDES.pdf|Slides Généralités sur la classification]] · 💻 [[CyTech/Ing2/S1/IA/TP1 data preprocessing/ING2 - Notebook -- Data preprocessing.ipynb|TP1 Data preprocessing]]

> [!tip] Rentabilité : maximale
> Ce chapitre sert dans **tous** les autres : matrice de confusion, taux d'erreur, sur-apprentissage, base d'apprentissage / validation / test. Dans les sujets de Data Mining d'ING1, la matrice de confusion et « l'erreur d'ajustement » tombent à chaque fois.

## 1. 🗺️ Panorama

Les données forment un tableau : **n lignes** (les individus) et **p colonnes** (les variables). Une variable est **quantitative** (mesure) ou **catégorielle** (modalités : couleur, sexe…).

| Apprentissage | Cible | Tâche | Exemples de méthodes |
|---|---|---|---|
| **Supervisé** | quantitative | régression | régression linéaire, réseau de neurones |
| **Supervisé** | catégorielle | **classification** | Naive Bayes, arbre, forêt, réseau de neurones |
| **Non supervisé** | pas de cible | description, clustering | ACP, règles d'association, k-means, CAH |

Supervisé : on modélise $Y = f(X_1, \dots, X_p) + \varepsilon$ à partir d'exemples **étiquetés**.

Trois façons de classer un nouvel individu :
1. **Estimer $P(Y = y_k \mid X = x)$** et prendre la classe la plus probable : Naive Bayes, kNN, régression logistique.
2. **Seuiller une fonction** $f(X)$ : réseaux de neurones, SVM.
3. **Découper l'espace variable par variable** : arbres, forêts.

## 2. 🧵 Fil rouge : la chaîne de traitement

> [!important] Les 6 étapes du TP1 (à connaître dans l'ordre)
> 1. **Importer** les données et vérifier les dimensions.
> 2. **Type des variables** : liste des numériques (à normaliser) et des catégorielles (à encoder).
> 3. **Distribution de la cible** : les classes sont-elles déséquilibrées ?
> 4. **Découper** en apprentissage / validation / test (70 / 15 / 15 dans le TP).
> 5. **Mettre à l'échelle** les variables numériques.
> 6. **Encoder** les variables catégorielles (one-hot).

### Nettoyage
- Données **manquantes**, **aberrantes**, **extrêmes** (boîte de Tukey).
- Peu d'individus concernés : on **supprime** l'individu ou on **remplace** par une valeur vraisemblable (moyenne, mode).
- Une variable avec trop de valeurs incorrectes : on **supprime la variable**.

### Mise à l'échelle (centrer-réduire)
$$x_i' = \frac{x_i - \bar x}{s}$$
**Pourquoi ?** Une distance calculée sur des variables d'ordres de grandeur différents est écrasée par la plus grande. Exemple du cours : entre l'Argentine et l'Arménie, la distance au carré vaut $1\,440\,278\,405$ avec les 4 variables, et $1\,440\,278\,401$ avec la population seule. Les 3 autres variables ne comptent plus.

> [!warning] Fit sur l'apprentissage, transform partout
> On calcule $\bar x$ et $s$ **sur la base d'apprentissage seulement**, puis on applique la même transformation à la validation et au test (`scaler.fit(xTrain)` puis `scaler.transform(...)`). Sinon, des informations du test fuient dans le modèle.

Méthodes qui ont besoin de données centrées-réduites : celles qui calculent des **distances** ou des **combinaisons linéaires** (ACP, k-means, CAH, kNN, réseaux de neurones). Celles qui n'en ont pas besoin : **arbres de décision** (un seuil reste un seuil) et **Naive Bayes** (la gaussienne normalise déjà). Inutile aussi pour les variables binaires.

### Encodage one-hot (binarisation)
Une variable à $m$ modalités devient $m$ indicatrices 0/1 (`pnd.get_dummies`). Certaines bibliothèques suppriment la dernière, redondante.

> [!warning] Les catégories codées par des nombres
> Un continent codé 1, 2, 3, 4 n'est **pas** une variable quantitative : sa moyenne (2,5) n'a aucun sens. Il faut l'encoder comme une catégorielle.

### Réduire la dimension
- Moins d'**individus** : retirer les hors-norme, échantillonner, faire du clustering.
- Moins de **variables** : supprimer les inutilisables, combiner les corrélées (ACP). Au-delà d'environ 20 variables, la généralisation se dégrade.
- Moins de **modalités** : regrouper les rares, discrétiser une variable continue (quartiles).

## 3. 📏 Évaluer un modèle

### Matrice de confusion
Lignes = vraies classes, colonnes = classes prédites. Sur la diagonale : les bien classés.
$$\text{Taux de bien classés (accuracy)} = \frac{\text{trace}}{n} \qquad \text{Taux d'erreur} = 1 - \text{accuracy}$$
Taux par classe $C_k$ = bien classés de $C_k$ / effectif de $C_k$ (on divise par le total de la **ligne**).

### Cas binaire

| | prédit + | prédit − |
|---|---|---|
| **vrai +** | TP | FN |
| **vrai −** | FP | TN |

| Indicateur | Formule | Se lit |
|---|---|---|
| **Rappel** (sensibilité, TPR) | $\frac{TP}{TP+FN}$ | parmi les vrais positifs, combien sont détectés |
| **Spécificité** (TNR) | $\frac{TN}{TN+FP}$ | parmi les vrais négatifs, combien sont reconnus |
| **Précision** (PPV) | $\frac{TP}{TP+FP}$ | parmi les prédits positifs, combien le sont vraiment |
| **F1-score** | $\frac{2}{\frac1{\text{Préc}} + \frac1{\text{Rappel}}} = \frac{TP}{TP + \frac12(FN+FP)}$ | moyenne harmonique |

### Classes déséquilibrées
5 malades sur 1 000. Un classifieur qui dit « sain » à tout le monde a 0,5 % d'erreur… et ne détecte personne. On utilise alors :
$$\text{Erreur pondérée} : \frac1K \sum_{k=1}^K \frac{\text{bien classés de } C_k}{\text{effectif de } C_k} = \frac12\left(\frac{995}{995} + \frac05\right) = 50\,\%$$
(c'est en fait un taux de bien classés moyen par classe) et le F1-score, qui vaut ici **0**.

### Apprentissage, validation, test
- **Apprentissage** : ajuster les **paramètres** (poids, coefficients, seuils des nœuds).
- **Validation** : choisir les **hyperparamètres** (nombre de neurones, profondeur de l'arbre…).
- **Test** : mesurer la performance sur des données **jamais vues**.

**Erreur d'ajustement** : sur la base d'apprentissage. **Erreur de prévision** : sur de nouvelles données.

**Validation croisée à $p$ blocs** : on découpe en $p$ blocs ; pour chaque bloc, on apprend sur les $p-1$ autres et on prédit le bloc ; l'erreur de prévision est la moyenne $e = \frac{e_1 + \dots + e_p}{p}$.

### Sur-apprentissage
Le modèle apprend les **cas particuliers** au lieu des généralités : erreur d'ajustement très faible, erreur de prévision qui **remonte**. On le détecte en traçant les deux erreurs en fonction de la complexité (profondeur, nombre de neurones) : le bon modèle est au **minimum de l'erreur de prévision**.

## 4. ✏️ Exercices (corrigés)

### Exercice 1 (slides CM1) : iris
Vraies classes et prédictions sur 8 iris :

| vrai | virg. | virg. | vers. | set. | set. | vers. | vers. | virg. |
|---|---|---|---|---|---|---|---|---|
| prédit | virg. | vers. | vers. | set. | set. | vers. | virg. | virg. |

Construire la matrice de confusion, le taux global et les taux par classe.

> [!success]- Correction
> | vrai \ prédit | setosa | versicolor | virginica |
> |---|---|---|---|
> | setosa | **2** | 0 | 0 |
> | versicolor | 0 | **2** | 1 |
> | virginica | 0 | 1 | **2** |
>
> Taux global $= \frac{2+2+2}{8} = 75\,\%$. Par classe : setosa $\frac22 = 100\,\%$, versicolor $\frac23 = 66{,}7\,\%$, virginica $\frac23 = 66{,}7\,\%$.

### Exercice 2 : dépistage (cas binaire)
Sur 200 patients (40 malades), le test détecte 30 malades et déclare malades 20 personnes saines. Calculer rappel, spécificité, précision, F1.

> [!success]- Correction
> $TP = 30$, $FN = 10$, $FP = 20$, $TN = 160 - 20 = 140$.
> - Rappel $= \frac{30}{40} = 0{,}75$ ; spécificité $= \frac{140}{160} = 0{,}875$ ; précision $= \frac{30}{50} = 0{,}6$.
> - $F1 = \frac{30}{30 + \frac12(10+20)} = \frac{30}{45} = 0{,}667$.
> - Accuracy $= \frac{170}{200} = 85\,\%$, qui cache une précision médiocre.
>
> **Méthode retenue** : remplir d'abord le tableau TP / FN / FP / TN, puis appliquer les formules. Rappel et spécificité se lisent par **vraie classe**, la précision par **classe prédite**.

### Exercice 3 (Data Mining ING1, partiel 2025, Ex1 Q2)
Parmi ACP, k-means, arbre de décision, régression linéaire, CAH, lesquelles nécessitent de centrer et réduire ? Pourquoi ?

> [!success]- Correction
> **ACP, k-means, CAH** : oui, elles reposent sur des distances ou des variances, dominées sinon par les variables de grande échelle.
> **Arbre de décision** : non, un test $X \ge a$ ne dépend pas de l'unité.
> **Régression linéaire** : non pour la qualité de l'ajustement (les coefficients absorbent l'échelle), mais utile pour comparer les coefficients entre eux.

## 5. 🔭 Synthèse

> [!question]- Questions de cours
> - Différence entre supervisé et non supervisé, avec un exemple de chaque ? *(cible connue : arbre ; pas de cible : k-means)*
> - Pourquoi calculer la normalisation sur la base d'apprentissage seulement ? *(éviter la fuite d'information du test)*
> - Rôle de la base de validation ? *(choisir les hyperparamètres)*
> - Pourquoi l'accuracy est-elle trompeuse avec des classes déséquilibrées ? *(un classifieur constant a une très bonne accuracy)*
> - Comment détecter le sur-apprentissage ? *(l'erreur de prévision remonte alors que l'erreur d'ajustement baisse)*

> [!warning] Pièges classiques
> - Inverser lignes et colonnes de la matrice de confusion : écris toujours « vrai \ prédit ».
> - Confondre précision ($\frac{TP}{TP+FP}$) et rappel ($\frac{TP}{TP+FN}$).
> - Traiter une catégorielle codée en entiers comme une variable numérique.
> - Normaliser les variables binaires (inutile).
