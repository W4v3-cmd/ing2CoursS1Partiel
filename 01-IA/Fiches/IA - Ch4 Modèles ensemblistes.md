---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 4
maîtrise: "à revoir"
tags:
  - fiche
  - ia
  - ml
---
# Ch4 · Modèles ensemblistes : forêts aléatoires et boosting
⬅️ [[IA - Ch3 Arbres de décision|Ch3]] · ⬆️ [[IA - 00 Fil rouge|Fil rouge]] · ➡️ [[IA - Ch5 Réseaux de neurones|Ch5 Réseaux de neurones]]

📘 [[CyTech/Ing2/S1/IA/Ing_2_MD___Modèles_ensemblistes.pdf|Slides Méthodes ensemblistes]] (Palafox) · [[CyTech/Ing2/S1/IA/ING2_MI_DM2_Tree_SLIDES.pdf|Slides Arbres et forêts]] (fin)

> [!tip] Rentabilité : moyenne
> **Aucune** des 2 annales n'a de question sur les forêts ou le boosting. Mais c'est au programme : vise les **questions de cours** (forêt vs boosting, OOB, importance des variables) et un calcul court d'AdaBoost.

## 1. 🗺️ Panorama

Un arbre profond a un **biais faible** mais une **variance forte** (instable) ; un arbre court (une **souche**, profondeur 1) est stable mais trop grossier (**biais fort**). Plutôt que de choisir, on **combine beaucoup d'arbres**.

| | Forêt aléatoire | Boosting |
|---|---|---|
| Construction | **parallèle** | **séquentielle** |
| Arbres | profonds | courts (souches) |
| Réduit | la **variance** | surtout le **biais** |
| Nombre d'arbres | grand, sans risque | à régler (arrêt précoce) |
| Réglages | peu ($m_{try}$) | nombreux ($\nu$, $M$, profondeur, $\lambda$) |
| Bruit sur les étiquettes | robuste | plus sensible |
| Performance | très bonne par défaut | meilleure si bien réglé |

## 2. 🧵 Fil rouge : moyenner des modèles peu corrélés

> [!important] La formule qui explique tout
> $B$ prédicteurs de variance $\sigma^2$ et de corrélation deux à deux $\rho$ :
> $$\operatorname{Var}\left(\frac1B\sum_{b=1}^B \hat f_b\right) = \rho\,\sigma^2 + \frac{1-\rho}{B}\,\sigma^2$$
> - $B \to \infty$ efface le second terme, mais **il reste $\rho\sigma^2$** : il faut des arbres **décorrélés**.
> - Moyenner ne corrige **pas le biais**.

*Démonstration* : $\operatorname{Var}\left(\sum_b \hat f_b\right) = \sum_b \operatorname{Var}(\hat f_b) + \sum_{b \ne b'} \operatorname{Cov}(\hat f_b, \hat f_{b'}) = B\sigma^2 + B(B-1)\rho\sigma^2$, puis on divise par $B^2$.

## 3. 🌲 Forêts aléatoires (Breiman 2001)

Deux sources d'aléa :
1. **Bagging** (bootstrap aggregating) : chaque arbre apprend sur un **échantillon bootstrap** ($n$ tirages **avec remise**). Seul, c'est le *tree bagging*.
2. **Feature sampling** : à **chaque nœud**, on cherche la meilleure coupure parmi $m_{try}$ variables tirées au hasard (pas une fois par arbre). Avec $m_{try} = p$, on retrouve le bagging.

**Prédiction** : vote majoritaire (classification) ou moyenne (régression). Probabilité d'une classe = proportion d'arbres qui la prédisent.

**Hyperparamètres** : $m_{try} \approx \sqrt p$ en classification, $p/3$ en régression ; feuilles de taille 1 (classif.) ou 5 (régression) ; $B$ **n'est pas à optimiser** : l'erreur se stabilise et augmenter $B$ ne fait pas sur-apprendre (défaut sklearn : 100).

### Erreur out-of-bag (OOB)
Probabilité qu'une observation ne soit pas dans un échantillon bootstrap :
$$\left(1 - \frac1n\right)^n \xrightarrow[n\to\infty]{} e^{-1} \approx 0{,}368$$
Chaque observation est prédite **par les seuls arbres qui ne l'ont pas vue** : $\text{Err}_{OOB} = \frac1n\sum_i \mathbb 1\{\hat y_i^{OOB} \ne y_i\}$. C'est une validation croisée **gratuite**, qui sert à régler $m_{try}$.

### Importance des variables
- **MDI** (baisse moyenne d'impureté) : somme sur les nœuds qui coupent sur la variable de $\frac{n_t}{n} \times \text{gain}(t)$, moyennée sur les arbres. Gratuite, mais calculée sur l'apprentissage et **biaisée vers les variables à nombreux seuils** (une variable de bruit continue peut avoir une importance non nulle).
- **Par permutation** : on mélange la colonne $X_j$ ; importance = hausse de l'erreur OOB. Mesurée sur des données non vues, mais se répartit mal entre variables **corrélées**.

**Bilan** : très bonnes performances, robustes, parallélisables ; mais on perd la lisibilité d'un arbre, pas d'extrapolation en régression, modèles lourds.

## 4. 🚀 Boosting

**Classifieur faible** : à peine meilleur que le hasard ($\varepsilon \le \frac12 - \gamma$), typiquement une souche. Chaque nouveau modèle **corrige les erreurs** des précédents.

### AdaBoost ($y_i \in \{-1, +1\}$)
Poids initiaux $w_i = \frac1n$. Pour $m = 1, \dots, M$ :
1. ajuster $f_m$ sur l'échantillon **pondéré** ;
2. erreur pondérée $\varepsilon_m = \sum_i w_i\,\mathbb 1\{y_i \ne f_m(x_i)\}$ ;
3. poids du classifieur $\alpha_m = \frac12 \ln\frac{1-\varepsilon_m}{\varepsilon_m}$ ;
4. $w_i \leftarrow \frac{w_i}{Z_m} e^{-\alpha_m}$ si bien classé, $\frac{w_i}{Z_m} e^{\alpha_m}$ sinon ($Z_m$ normalise à 1).

Final : $\hat F(x) = \operatorname{sign}\left(\sum_m \alpha_m f_m(x)\right)$. Les mal classés prennent du poids ; un classifieur précis pèse plus dans le vote.

### Gradient boosting (Friedman 2001)
On minimise $\sum_i L(y_i, F(x_i))$ par une **descente de gradient dans l'espace des fonctions** : $F_0$ constant, puis
1. pseudo-résidus $r_{im} = -\frac{\partial L(y_i, F)}{\partial F}\Big|_{F_{m-1}(x_i)}$ ;
2. un **arbre de régression** $f_m$ ajusté sur $(x_i, r_{im})$ ;
3. $F_m = F_{m-1} + \nu f_m$.

Perte quadratique $\frac12(y - F)^2$ : le pseudo-résidu est **le résidu** $y - F$ ; perte absolue : $\text{sign}(y - F)$ ; Huber : compromis robuste. Petit **shrinkage** $\nu$ : moins de sur-apprentissage mais plus d'itérations ; $M$ choisi par **arrêt précoce**.

### XGBoost et LightGBM
- **XGBoost** : pas de **Newton** (utilise aussi la dérivée seconde $h_i$) et **pénalisation** des arbres ($\gamma$ par feuille, $\lambda$ sur les valeurs). Valeur optimale d'une feuille : $w_j^* = -\frac{G_j}{H_j + \lambda}$ (en quadratique : moyenne des résidus rétrécie vers 0). Recherche des coupures parallélisée.
- **LightGBM** : histogrammes (~255 intervalles), croissance **feuille par feuille**, **GOSS** (garder les forts gradients), **EFB** (regrouper les variables creuses exclusives).

## 5. ✏️ Exercices (corrigés)

### Exercice 1 : un tour d'AdaBoost
10 observations, poids $\frac1{10}$. La première souche se trompe sur 3 d'entre elles. Calculer $\varepsilon_1$, $\alpha_1$ et les nouveaux poids.

> [!success]- Correction
> $\varepsilon_1 = 0{,}3$ ; $\alpha_1 = \frac12\ln\frac{0{,}7}{0{,}3} = 0{,}424$.
> Avant normalisation : bien classés $0{,}1\,e^{-0{,}424} = 0{,}0655$, mal classés $0{,}1\,e^{0{,}424} = 0{,}1528$.
> $Z_1 = 7 \times 0{,}0655 + 3 \times 0{,}1528 = 0{,}917$.
> Nouveaux poids : bien classés $\frac{1}{14} \approx 0{,}071$, mal classés $\frac16 \approx 0{,}167$.
>
> **À retenir** : après normalisation, les mal classés pèsent **exactement la moitié** du total ($3 \times \frac16 = 0{,}5$). La souche suivante est donc forcée de s'intéresser à eux.

### Exercice 2 (slides) : importance MDI
Arbre à 8 observations : Petal length (8 obs., gain 0,281), Sepal width (6 obs., gain 0,25), Petal width (4 obs., gain 0,375).

> [!success]- Correction
> Petal length $\frac88 \times 0{,}281 = 0{,}281$ (43 %) ; Sepal width $\frac68 \times 0{,}25 = 0{,}188$ (29 %) ; Petal width $\frac48 \times 0{,}375 = 0{,}188$ (29 %) ; Sepal length 0. Total 0,656.

## 6. 🔭 Synthèse

> [!question]- Questions de cours
> - Pourquoi tirer des variables à chaque nœud dans une forêt ? *(décorréler les arbres : faire baisser ρ)*
> - Augmenter le nombre d'arbres fait-il sur-apprendre une forêt ? Un boosting ? *(forêt : non ; boosting : oui, d'où l'arrêt précoce)*
> - Que vaut à peu près la part d'observations OOB d'un arbre ? *(≈ 36,8 %)*
> - Forêt ou boosting : lequel réduit le biais ? *(boosting)*
> - Que représente le pseudo-résidu en perte quadratique ? *(le résidu y − F)*

> [!warning] Pièges classiques
> - Dire que le bagging réduit le biais : il réduit la **variance**.
> - Tirer les $m_{try}$ variables une fois par arbre au lieu d'à chaque nœud.
> - Oublier de normaliser les poids d'AdaBoost.
