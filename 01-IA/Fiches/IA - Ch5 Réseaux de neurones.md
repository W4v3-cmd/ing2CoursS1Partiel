---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 5
maîtrise: "à revoir"
tags:
  - fiche
  - ia
  - ml
---
# Ch5 · Réseaux de neurones (perceptron multicouches)
⬅️ [[IA - Ch4 Modèles ensemblistes|Ch4]] · ⬆️ [[IA - 00 Fil rouge|Fil rouge]] · ➡️ [[IA - Ch6 CNN|Ch6 CNN]]

📘 [[CyTech/Ing2/S1/IA/ING2_GI_IA_SLIDES_NN.pdf|Slides Réseaux de neurones]] · 💻 [[CyTech/Ing2/S1/IA/ING2 - Notebook - Neural Network NN.ipynb|Notebook NN (Keras)]]

> [!tip] Rentabilité : élevée
> Un exercice dans **les 2 annales** : en 2024, 6 questions de cours sur l'architecture (activations, nombre de sorties, nombre de poids) ; en 2026, la mise à jour des poids d'un neurone à la main. Courts et faciles si on connaît les règles ci-dessous.

## 1. 🗺️ Panorama

Couche d'entrée ($x_1, \dots, x_p$) → couche(s) cachée(s) → couche de sortie.

| Cible | Neurones de sortie | Activation de sortie | Une sortie représente |
|---|---|---|---|
| binaire (0/1) | **1** | **sigmoïde** | $P(Y = 1 \mid x)$ |
| $K > 2$ classes | **$K$** | **softmax** | $P(Y = C_k \mid x)$ |
| continue | 1 | identité | la valeur prédite (hors programme) |

**Classe prédite** : en binaire, 1 si $P > 0{,}5$ ; en multi-classes, la classe de plus grande probabilité (**argmax**).

## 2. 🧵 Fil rouge : un neurone = combinaison linéaire + activation

> [!important] Le neurone formel
> $$\Sigma = w_0 + \sum_{i=1}^p w_i x_i \qquad\text{sortie} = f(\Sigma)$$
> Les poids $w_i$ donnent l'**inclinaison** de l'hyperplan $\Sigma = 0$, le biais $w_0$ sa **position**.

| Activation | Formule | Valeurs | Dérivée |
|---|---|---|---|
| Heaviside | $1$ si $x \ge 0$, sinon $0$ | {0, 1} | (non dérivable) |
| sigmoïde | $\frac{1}{1 + e^{-x}}$ | $]0, 1[$ | $\sigma(1 - \sigma)$ |
| tanh | $\frac{e^{2x} - 1}{e^{2x} + 1}$ | $]-1, 1[$ | $1 - \tanh^2$ |
| ReLU | $\max(0, x)$ | $[0, +\infty[$ | $\mathbb 1_{x > 0}$ |
| softmax | $\frac{e^{z_k}}{\sum_j e^{z_j}}$ | somme = 1 | (sortie multi-classes) |

### Du perceptron au perceptron multicouches
- Un neurone ou une couche de sortie seule (perceptron) = **frontière linéaire**. Il ne sait pas résoudre un problème non linéairement séparable (le XOR).
- **Perceptron multicouches** : une couche cachée de $N$ neurones, activation **quelconque** (sigmoïde, tanh, ReLU…) ; la sortie utilise **softmax** ($K > 2$) ou **sigmoïde** (2 classes). $N$ ne dépend pas de $K$.
- **Approximation universelle** (Cybenko 1989) : **une seule couche cachée** suffit pour approcher toute fonction régulière avec la précision voulue.
- **Parcimonie** (Hornik 1994) : le nombre de paramètres croît proportionnellement au nombre d'entrées (mieux qu'un polynôme).

### Compter les poids
Entre deux couches de $a$ et $b$ neurones : $a \times b$ poids, **+ $b$** s'il y a des biais.
$$\text{MLP } p \to N \to K : \quad (p+1)N + (N+1)K \text{ avec biais}, \qquad pN + NK \text{ sans biais}$$

## 3. 🏋️ Apprentissage

### Fonctions de coût
Sur $n$ exemples, avec $p(x_i, w)$ la sortie du réseau :
- **Erreur quadratique** : $E(w) = \frac12\sum_i \sum_k (y_{ik} - p_k(x_i, w))^2$.
- **Entropie croisée** : binaire $-\sum_i \left[y_i \ln p(x_i) + (1 - y_i)\ln(1 - p(x_i))\right]$ ; multi-classes $-\sum_i \sum_k y_{ik} \ln p_k(x_i)$ (c'est le log de la vraisemblance, comme en régression logistique).

> [!question]- Pourquoi utiliser la **probabilité** $p(x,w)$ et pas la **classe prédite** $\hat y$ dans le coût ?
> Avec $\hat y$, un point mal classé compte 1 et un point bien classé 0, même s'il est tout près de la frontière : le coût est en escalier, son gradient est nul. Avec $p$, le coût est **continu** et dérivable, et il donne **plus de poids aux points proches de la frontière**. En multi-classes, coder la classe par $1, 2, 3$ fausserait aussi les écarts ($(3-1)^2 = 4$ contre $(2-1)^2 = 1$) : on code en **one-hot**.

### Descente de gradient et rétropropagation
$$w^{(t+1)} = w^{(t)} - \alpha\,\nabla E(w^{(t)})$$
La **rétropropagation** calcule ce gradient efficacement : propager l'exemple vers l'avant, calculer l'erreur en sortie, remonter les « deltas » couche par couche, modifier les poids.

> [!example] La règle du delta (perceptron multicouches, coût quadratique)
> Notations : $\Sigma_j = \sum_i w_{ij} x_i$, $Z_j = f(\Sigma_j)$, $T_k = \sum_j w'_{jk} Z_j$, sortie $p_k = g(T_k)$.
> - **Couche de sortie** : $\delta_k = -(y_k - g(T_k))\,g'(T_k)$, puis $\Delta w'_{jk} = -\alpha\,\delta_k\,Z_j$.
> - **Couche cachée** : $\delta_j = \left(\sum_k \delta_k\,w'_{jk}\right) f'(\Sigma_j)$, puis $\Delta w_{ij} = -\alpha\,\delta_j\,x_i$.
>
> Le delta caché **récupère les deltas de sortie** pondérés par les poids qui les relient : c'est la « rétro »-propagation.

> [!info]- D'où viennent ces formules (dérivation en chaîne, annexe des slides)
> On veut $\frac{\partial E}{\partial w}$ pour chaque poids, avec $E = \frac12\sum_k (y_k - g(T_k))^2$. On suit le chemin du poids jusqu'à l'erreur et on multiplie les dérivées le long du chemin (règle de la chaîne).
>
> **Poids de sortie $w'_{jk}$** : il n'agit que sur $T_k = \sum_j w'_{jk}Z_j$.
> $$\frac{\partial E}{\partial w'_{jk}} = \underbrace{\frac{\partial E}{\partial T_k}}_{-(y_k - g(T_k))\,g'(T_k)\ =\ \delta_k} \times \underbrace{\frac{\partial T_k}{\partial w'_{jk}}}_{Z_j} = \delta_k Z_j$$
> (dériver $\frac12(y_k - g(T_k))^2$ donne $-(y_k - g(T_k))\,g'(T_k)$ : le 2 de l'exposant annule le $\frac12$, et le signe moins vient de la dérivée de $-g(T_k)$.)
>
> **Poids caché $w_{ij}$** : il agit sur $\Sigma_j$, donc sur $Z_j$, donc sur **toutes** les sorties $T_k$. On somme sur les $k$ :
> $$\frac{\partial E}{\partial w_{ij}} = \sum_k \underbrace{\frac{\partial E}{\partial T_k}}_{\delta_k}\ \underbrace{\frac{\partial T_k}{\partial Z_j}}_{w'_{jk}}\ \underbrace{\frac{\partial Z_j}{\partial \Sigma_j}}_{f'(\Sigma_j)}\ \underbrace{\frac{\partial \Sigma_j}{\partial w_{ij}}}_{x_i} = \underbrace{\Big(\sum_k \delta_k w'_{jk}\Big) f'(\Sigma_j)}_{\delta_j}\ x_i$$
>
> Puis la descente de gradient : $\Delta w = -\alpha \frac{\partial E}{\partial w}$. Dérivées utiles : sigmoïde $g' = g(1-g)$, tanh $f' = 1 - f^2$.

**Versions** : online (exemple par exemple), batch (toute la base), mini-batch (paquets). Une **époque** = un passage complet sur la base ; il en faut plusieurs.

**Convergence** :
- $\alpha$ trop petit : lent ; trop grand : les poids oscillent. On le fait souvent décroître.
- Initialiser les poids **au hasard** près de 0 et **différents** d'un neurone à l'autre (sinon ils apprennent tous la même chose). Le résultat dépend de l'initialisation.
- **Centrer-réduire les entrées**, sinon les poids n'ont pas de sens commun.
- Gradient qui s'annule sur les plateaux de la sigmoïde (**vanishing gradient**) : ReLU règle le problème.

### Sur-apprentissage et hyperparamètres
- **Weight decay** : $E'(w) = E(w) + \tau\,\frac12\sum w^2$. $\tau$ trop grand : poids écrasés vers 0, modèle qui ignore les données ; trop petit : sans effet. (Équivaut à la *ridge regression* pour un modèle linéaire.)
- **Paramètres** = les poids (descente de gradient). **Hyperparamètres** = nombre de couches, de neurones, taux d'apprentissage : choisis sur la **base de validation** (grille, hypercube latin).

## 4. ✏️ Exercices (corrigés)

### Exercice 1 (slides) : coûts en binaire
4 exemples : $y = (0, 1, 1, 0)$, sorties $p = (0{,}49 ; 0{,}90 ; 0{,}51 ; 0{,}55)$. Erreur quadratique et entropie croisée ?

> [!success]- Correction
> Quadratique : $\frac12(0{,}49^2 + 0{,}1^2 + 0{,}49^2 + 0{,}55^2) = \frac12(0{,}24 + 0{,}01 + 0{,}24 + 0{,}30) = \mathbf{0{,}40}$.
> Entropie croisée : $-[\ln 0{,}51 + \ln 0{,}90 + \ln 0{,}51 + \ln 0{,}45] = \mathbf{2{,}25}$.
> Le 4ᵉ exemple ($p = 0{,}55$ pour $y = 0$) est mal classé mais proche de la frontière : il coûte un peu, pas « 1 ».

### Exercice 2 : propagation avant puis un pas de rétropropagation
Entrée $x = (1, 2)$, 2 neurones cachés tanh, 1 sortie sigmoïde, $y = 1$, $\alpha = 0{,}5$.
Neurone caché 1 : $w = (0{,}5 ; -0{,}2)$, biais $0{,}1$. Neurone caché 2 : $w = (-0{,}3 ; 0{,}4)$, biais 0. Sortie : $w' = (1 ; -2)$, biais $0{,}5$.

> [!success]- Correction
> **Méthode** : (1) propager vers l'avant couche par couche en notant $\Sigma$, $Z$, $T$, $p$ ; (2) calculer le delta de sortie ; (3) en déduire les deltas cachés ; (4) appliquer $\Delta w = -\alpha \times \delta \times$ (entrée du poids). L'« entrée du poids » est $Z_j$ pour un poids de sortie, $x_i$ pour un poids caché, et 1 pour un biais.
>
> **Avant** : $\Sigma_1 = 0{,}5 - 0{,}4 + 0{,}1 = 0{,}2$, $Z_1 = \tanh 0{,}2 = 0{,}197$ ; $\Sigma_2 = -0{,}3 + 0{,}8 = 0{,}5$, $Z_2 = 0{,}462$.
> $T = 0{,}197 - 2 \times 0{,}462 + 0{,}5 = -0{,}227$ ; $p = \sigma(-0{,}227) = \mathbf{0{,}444}$ → classe 0, alors que $y = 1$.
>
> **Delta de sortie** : $g'(T) = p(1-p) = 0{,}247$ ; $\delta = -(1 - 0{,}444) \times 0{,}247 = -0{,}137$.
> $\Delta w'_1 = -\alpha\delta Z_1 = +0{,}014$ ; $\Delta w'_2 = +0{,}032$ ; $\Delta b' = -\alpha\delta = +0{,}069$.
>
> **Deltas cachés** : $\delta_1 = \delta \times 1 \times (1 - Z_1^2) = -0{,}132$ ; $\delta_2 = \delta \times (-2) \times (1 - Z_2^2) = +0{,}216$.
> $\Delta w_{11} = -\alpha\delta_1 x_1 = +0{,}066$, $\Delta w_{21} = +0{,}132$ ; $\Delta w_{12} = -0{,}108$, $\Delta w_{22} = -0{,}216$.
>
> **Lecture** : tous les changements poussent $T$ vers le haut, donc $p$ vers 1. Le neurone 2 (relié par un poids négatif) voit ses poids **baisser**.

## 5. 🎯 Exercices d'annales (corrigés)

### Exercice 3 (examen déc. 2024, Ex2)
Cible à 3 classes, 5 variables explicatives, réseau **sans biais**, 3 neurones cachés.

> [!success]- Correction
> 1. Entrée → cachée : **n'importe quelle** activation (sigmoïde, tanh, ReLU…).
> 2. Cachée → sortie : **softmax** (3 classes, les sorties doivent sommer à 1).
> 3. **3 neurones** de sortie, un par classe.
> 4. Une sortie = **$P(Y = C_k \mid x)$**, la probabilité que l'entrée soit de la classe $C_k$.
> 5. On attribue la classe de **plus grande probabilité** (argmax).
> 6. $5 \times 3 + 3 \times 3 = \mathbf{24}$ poids (sans biais).

### Exercice 4 (rattrapage juin 2026, Ex4) : un neurone Heaviside
$f(z) = 1$ si $z \ge 0$, sinon 0. $w_1 = 0{,}5$, $w_2 = -0{,}8$, $b = 0{,}2$, $\eta = 0{,}3$. Règle : $w_j \leftarrow w_j + \eta(y - \hat y)x_j$, $b \leftarrow b + \eta(y - \hat y)$.
Exemples : (0,7 ; 1,5) → $y = 1$ ; (−1 ; 0,3) → $y = 0$.

> [!success]- Correction
> 1. $\hat y$ est la **classe prédite** (0 ou 1) : le neurone dit de quel côté de la droite $w_1x_1 + w_2x_2 + b = 0$ se trouve le point.
> 2. $\hat y = f(w_1 x_1 + w_2 x_2 + b)$.
> 3. Exemple 1 : $z = 0{,}35 - 1{,}2 + 0{,}2 = -0{,}65 < 0$, donc $\hat y = 0$ (erreur, $y = 1$).
> 4. $y - \hat y = 1$ : $w_1 = 0{,}5 + 0{,}3 \times 0{,}7 = \mathbf{0{,}71}$ ; $w_2 = -0{,}8 + 0{,}3 \times 1{,}5 = \mathbf{-0{,}35}$ ; $b = 0{,}2 + 0{,}3 = \mathbf{0{,}5}$.
> 5. Exemple 2 : $z = -0{,}71 - 0{,}105 + 0{,}5 = -0{,}315 < 0$, $\hat y = 0 = y$ : **pas de mise à jour**.
> 6. Les paramètres $(0{,}71 ; -0{,}35 ; 0{,}5)$ conviennent : exemple 1, $z = 0{,}497 - 0{,}525 + 0{,}5 = 0{,}472 \ge 0$ → 1 ✅ ; exemple 2 → 0 ✅.
>
> **Méthode retenue** : si $\hat y = y$, on ne touche à rien. Sinon, on ajoute $\pm\eta x$ : le neurone « se rapproche » de l'exemple mal classé.

## 6. 🔭 Synthèse

> [!question]- Questions de cours
> - Pourquoi un perceptron sans couche cachée ne suffit-il pas toujours ? *(frontière linéaire seulement)*
> - Que dit le théorème d'approximation universelle ? *(une couche cachée suffit pour approcher toute fonction régulière)*
> - Pourquoi softmax en sortie ? *(probabilités positives qui somment à 1)*
> - Paramètre ou hyperparamètre : le nombre de neurones ? les poids ? *(hyper ; paramètres)*
> - Pourquoi initialiser les poids au hasard et différemment ? *(sinon tous les neurones apprennent la même chose)*
> - À quoi sert le weight decay ? *(limiter la taille des poids contre le sur-apprentissage)*

> [!warning] Pièges classiques
> - Oublier les biais (ou les compter alors que l'énoncé dit « sans biais »).
> - Mettre $K$ sorties pour un problème binaire au lieu d'une seule sigmoïde (les deux marchent, mais le cours attend 1 sortie).
> - Se tromper de signe : on avance **contre** le gradient.
> - Dans la règle du perceptron, mettre à jour même quand l'exemple est bien classé.
