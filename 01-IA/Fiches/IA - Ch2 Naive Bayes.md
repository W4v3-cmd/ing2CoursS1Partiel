---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 2
maîtrise: "à revoir"
tags:
  - fiche
  - ia
  - ml
---
# Ch2 · Classifieur bayésien naïf (Naive Bayes) et kNN
⬅️ [[IA - Ch1 Préparation des données et évaluation|Ch1]] · ⬆️ [[IA - 00 Fil rouge|Fil rouge]] · ➡️ [[IA - Ch3 Arbres de décision|Ch3 Arbres]]

📘 [[CyTech/Ing2/S1/IA/ING2_GI_ML_SLIDES_Bayes.pdf|Slides Naive Bayes]] · ✏️ [[CyTech/Ing2/S1/IA/TD3 - Naïve Bayes.pdf|TD3]] · 💻 [[CyTech/Ing2/S1/IA/ING2 GI - Notebook - Naive Bayes.ipynb|Notebook Naive Bayes]]

> [!tip] Rentabilité : élevée
> Partie II de l'Ex1 de l'[[CyTech/Ing2/S1/IA/Examens/2024-2025 - Examen IA Théorie et algorithmes.pdf|examen 2024]] : **exactement** les 4 questions de l'Ex1 du TD3 (quelles probabilités, Bayes, indépendance, conclusion). C'est une méthode à dérouler, toujours la même.

## 1. 🗺️ Panorama

On veut la classe la plus probable sachant les valeurs observées $x = (x_1, \dots, x_p)$ :
$$\hat y = \underset{k}{\operatorname{argmax}}\ P(Y = y_k \mid X = x)$$

| Méthode | Hypothèse sur $P(X \mid Y)$ | Type |
|---|---|---|
| **Naive Bayes** | variables **indépendantes** sachant $Y$ ; uniforme (discret) ou gaussienne (continu) | paramétrique |
| Analyse discriminante | gaussienne, **avec** corrélations | paramétrique |
| **kNN**, noyaux | aucune forme imposée | non paramétrique |

## 2. 🧵 Fil rouge : la méthode en 4 étapes (le format de l'examen)

> [!important] À réciter, puis à appliquer
> **1. Les deux (ou K) probabilités à comparer**
> $$P(Y = \text{oui} \mid X = x) \quad\text{et}\quad P(Y = \text{non} \mid X = x)$$
> **2. Formule de Bayes**
> $$P(Y = y_k \mid X = x) = \frac{P(Y = y_k)\,P(X = x \mid Y = y_k)}{P(X = x)}$$
> Le dénominateur est le même pour toutes les classes : on compare seulement les **numérateurs**.
>
> **3. Hypothèse d'indépendance** des $X_i$ sachant $Y$ :
> $$P(X = x \mid Y = y_k) = \prod_{i=1}^p P(X_i = x_i \mid Y = y_k)$$
> **4. Estimer et conclure** : $P(Y = y_k) \approx \frac{n_k}{n}$, chaque $P(X_i = x_i \mid Y = y_k)$ par une fréquence (discret) ou une densité gaussienne (continu). On prend la classe au plus grand produit.

### Cas discret
$$\hat P(X_i = x_{ij} \mid Y = y_k) = \frac{n_{ijk}}{n_k}$$
où $n_{ijk}$ = nombre d'individus de la classe $k$ ayant la modalité $x_{ij}$, et $n_k$ = effectif de la classe $k$.

**Problème du zéro** : si une modalité n'apparaît jamais dans une classe, $n_{ijk} = 0$ et **tout le produit vaut 0**, quelles que soient les autres variables. On **lisse** (lissage de Laplace) :
$$\hat P(X_i = x_{ij} \mid Y = y_k) = \frac{n_{ijk} + 1}{n_k + m_i}$$
avec $m_i$ le nombre de modalités de $X_i$ (les slides notent ce terme $1 + K$).

### Cas continu
Dans chaque classe, $X_i \mid Y = y_k \sim \mathcal N(\mu_{ik}, \sigma^2_{ik})$, estimés par la moyenne et la variance **du sous-échantillon de la classe** :
$$f_{ik}(x) = \frac{1}{\sigma_{ik}\sqrt{2\pi}}\exp\left(-\frac12\frac{(x - \mu_{ik})^2}{\sigma_{ik}^2}\right)$$
Le classifieur : $\hat y = \operatorname{argmax}_k\ P(Y = y_k)\prod_i f_{ik}(x_i)$. Il y a des $(x - \mu)^2$ dans l'exponentielle : la frontière est **quadratique**.

> [!tip] Calcul plus simple : passer au logarithme
> Comparer $\ln P(y_k) + \sum_i \left[-\ln \sigma_{ik} - \frac{(x_i - \mu_{ik})^2}{2\sigma_{ik}^2}\right]$ (on peut retirer le $-\frac12\ln 2\pi$ commun). Pas de nombres en $10^{-20}$ à la calculatrice.

### Bilan
- ➕ Interprétable, très rapide (big data), robuste même si l'indépendance n'est pas tout à fait vraie, gère les valeurs manquantes, **pas d'hyperparamètre**, pas besoin de centrer-réduire.
- ➖ Séparateur quadratique, parfois trop simple ; estimer une densité en continu reste délicat.

### k plus proches voisins (kNN)
On donne à $x$ la classe **majoritaire parmi ses $k$ voisins les plus proches**. Choix : une distance et $k$ ($k = 1$ sur-apprend, $k$ très grand est trop grossier). Sensible aux variables inutiles et à la dimension (fléau de la dimension). Pas de modèle : apprentissage instantané, mais prédiction lente et gourmande en mémoire.

## 3. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD3 Ex1) : le match de foot
| Domicile | Balance + | Mauvais temps | Précédent gagné | **Gagné** |
|---|---|---|---|---|
| V | V | F | F | **V** |
| F | F | V | V | **V** |
| V | V | V | F | **V** |
| V | V | F | V | **V** |
| F | V | V | V | **F** |
| F | F | V | F | **F** |
| V | F | F | V | **F** |
| V | F | V | F | **F** |

Pronostic pour un match à domicile, balance positive, beau temps, précédent gagné.

> [!success]- Correction
> 1. Comparer $P(G = V \mid x)$ et $P(G = F \mid x)$ avec $x$ = (dom = V, bal = V, mauvais = F, préc = V).
> 2. $P(G = V \mid x) = \frac{P(G=V)\,P(x \mid G=V)}{P(x)}$, idem pour F ; on compare les numérateurs.
> 3. **Comment on obtient chaque fraction.** On sépare le tableau en deux sous-tableaux : les 4 matchs gagnés (lignes 1 à 4) et les 4 perdus (lignes 5 à 8). Dans chaque sous-tableau, on compte les lignes qui ont la **même valeur que le match de samedi**, et on divise par l'effectif du sous-tableau.
>
> | | dom = V | bal = V | mauvais = F | préc = V |
> |---|---|---|---|---|
> | gagnés (4) | lignes 1, 3, 4 → $rac34$ | lignes 1, 3, 4 → $rac34$ | lignes 1, 4 → $rac24$ | lignes 2, 4 → $rac24$ |
> | perdus (4) | lignes 7, 8 → $rac24$ | ligne 5 → $rac14$ | ligne 7 → $rac14$ | lignes 5, 7 → $rac24$ |
>
> Puis on multiplie par la probabilité a priori $P(G = V) = P(G = F) = rac48$ :
> $$G = V : \tfrac48 \times \tfrac34 \times \tfrac34 \times \tfrac24 \times \tfrac24 = \tfrac{9}{128} \approx 0{,}070$$
> $$G = F : \tfrac48 \times \tfrac24 \times \tfrac14 \times \tfrac14 \times \tfrac24 = \tfrac{1}{128} \approx 0{,}008$$
> **Pronostic : victoire**, avec une probabilité estimée $\frac{9}{9+1} = 90\,\%$ (on normalise les deux scores).

### Exercice 2 (TD3 Ex2) : iris, cas continu
Moyennes / variances par classe :

| | longueur $\mu$ | $\sigma^2$ | largeur $\mu$ | $\sigma^2$ |
|---|---|---|---|---|
| setosa | 1,46 | 0,03 | 0,24 | 0,01 |
| versicolor | 4,26 | 0,22 | 1,33 | 0,04 |
| virginica | 5,55 | 0,30 | 2,03 | 0,08 |

Classes prédites pour (2 ; 0,2), (5 ; 1,65), (7 ; 3) ? (classes équiprobables)

> [!success]- Correction
> **Méthode** : pour chaque classe, on écrit la densité de chaque variable avec **sa** moyenne et **sa** variance, on l'évalue en $x$, on multiplie les deux densités et la probabilité a priori ($\frac13$, classes équiprobables). Score de la classe $k$ : $\frac13 f_{1k}(x_1) f_{2k}(x_2)$.
>
> **Détail pour (5 ; 1,65), classe versicolor** :
> - longueur : $f = \frac{1}{\sqrt{2\pi \times 0{,}22}}\exp\left(-\frac{(5 - 4{,}26)^2}{2 \times 0{,}22}\right) = \frac{1}{1{,}176} e^{-1{,}245} = 0{,}245$ ;
> - largeur : $f = \frac{1}{\sqrt{2\pi \times 0{,}04}}\exp\left(-\frac{(1{,}65 - 1{,}33)^2}{2 \times 0{,}04}\right) = \frac{1}{0{,}501} e^{-1{,}28} = 0{,}555$ ;
> - score : $\frac13 \times 0{,}245 \times 0{,}555 = 0{,}045$.
>
> **Classe virginica** : longueur $\frac{1}{1{,}373}e^{-0{,}504} = 0{,}440$ ; largeur $\frac{1}{0{,}709}e^{-0{,}903} = 0{,}572$ ; score $\frac13 \times 0{,}440 \times 0{,}572 = 0{,}084$.
>
> Setosa est hors jeu : $(5 - 1{,}46)^2 / (2 \times 0{,}03) = 209$, et $e^{-209}$ est quasi nul. On peut le dire sans calculer.
>
> Résultats pour les trois iris :
> - **(2 ; 0,2)** : setosa $2{,}2\cdot10^{-2}$, versicolor $6\cdot10^{-13}$, virginica $2\cdot10^{-19}$ → **setosa**.
> - **(5 ; 1,65)** : setosa $\approx 10^{-134}$, versicolor $0{,}045$, virginica $0{,}084$ → **virginica**, de peu : la longueur 5 est plus proche de virginica (5,55, grande variance) et la largeur 1,65 est à 1,6 écart-type de versicolor contre 1,3 pour virginica.
> - **(7 ; 3)** : versicolor $1{,}6\cdot10^{-23}$, virginica $2{,}9\cdot10^{-5}$ → **virginica**.
>
> **Méthode retenue** : écrire la densité de chaque variable dans chaque classe, puis comparer les produits. En log, pour (5 ; 1,65) : versicolor $-3{,}09$ contre virginica $-2{,}48$.

### Exercice 3 (slides) : contrôle fiscal et piège du zéro
| salaire | impôts | étudiant | contrôle |
|---|---|---|---|
| < 30 | < 20 % | oui | négatif |
| 30-50 | < 20 % | non | positif |
| 30-50 | < 20 % | oui | positif |
| 30-50 | > 20 % | non | négatif |
| > 50 | < 20 % | non | positif |

Faut-il contrôler X = (35 ; 6 % ; étudiant) ?

> [!success]- Correction
> Même méthode qu'à l'exercice 1 : sous-tableau des 3 positifs (lignes 2, 3, 5) et des 2 négatifs (lignes 1, 4). Par exemple $P(\text{sal} \in [30;50] \mid +) = \frac23$ (lignes 2 et 3 sur les 3 positifs).
> - Positif (3 sur 5) : $\frac35 \times \frac23 \times \frac33 \times \frac13 = 0{,}133$.
> - Négatif (2 sur 5) : $\frac25 \times \frac12 \times \frac12 \times \frac12 = 0{,}05$.
> **On contrôle.**
>
> ⚠️ La slide écrit $P(\text{nég}) = \frac35$ : c'est une coquille, il n'y a que 2 négatifs sur 5. Le résultat 0,05 correspond bien à $\frac25$.

## 4. 🎯 Exercice d'annale (examen déc. 2024, Ex1 partie II)

14 jours de météo, 9 « jouer = oui » et 5 « non ». Le sportif joue-t-il si X = (nuageux, chaude, normale, vent = oui) ?

| Ensoleillement | Température | Humidité | Vent | Jouer |
|---|---|---|---|---|
| ensoleillé | chaude | haute | non | non |
| ensoleillé | chaude | haute | oui | non |
| nuageux | chaude | haute | non | oui |
| pluvieux | douce | haute | non | oui |
| pluvieux | fraîche | normale | non | oui |
| pluvieux | fraîche | normale | oui | non |
| nuageux | fraîche | normale | oui | oui |
| ensoleillé | douce | haute | non | non |
| ensoleillé | fraîche | normale | non | oui |
| pluvieux | douce | normale | non | oui |
| ensoleillé | douce | normale | oui | oui |
| nuageux | douce | haute | oui | oui |
| nuageux | chaude | normale | non | oui |
| pluvieux | douce | haute | oui | non |

> [!success]- Correction
> 1. Comparer $P(\text{oui} \mid X)$ et $P(\text{non} \mid X)$.
> 2. Bayes : $P(\text{oui} \mid X) = \frac{P(\text{oui})\,P(X \mid \text{oui})}{P(X)}$, idem pour non.
> 3. Indépendance : $P(X \mid \text{oui}) = P(\text{nuageux} \mid \text{oui})\,P(\text{chaude} \mid \text{oui})\,P(\text{normale} \mid \text{oui})\,P(\text{vent} \mid \text{oui})$.
> 4. Comptages :
>
> | | nuageux | chaude | normale | vent = oui |
> |---|---|---|---|---|
> | oui (9) | 4/9 | 2/9 | 6/9 | 3/9 |
> | non (5) | **0/5** | 2/5 | 1/5 | 3/5 |
>
> $$\text{oui} : \tfrac{9}{14} \times \tfrac49 \times \tfrac29 \times \tfrac69 \times \tfrac39 = \tfrac{8}{567} \approx 0{,}0141 \qquad \text{non} : \tfrac{5}{14} \times 0 \times \dots = 0$$
> **Il joue.** Mais le « non » est nul à cause d'un seul zéro (il n'a jamais refusé par temps nuageux) : c'est le moment de dire qu'il faudrait **lisser**. Avec Laplace ($+1$ au numérateur, + nombre de modalités au dénominateur) : oui $\approx 0{,}0155$ contre non $\approx 0{,}0027$. La conclusion ne change pas.

## 5. 🔭 Synthèse

> [!question]- Questions de cours
> - Pourquoi peut-on ignorer le dénominateur $P(X = x)$ ? *(il ne dépend pas de la classe)*
> - Pourquoi « naïf » ? *(on suppose les variables indépendantes sachant la classe)*
> - À quoi sert le lissage ? *(éviter qu'une fréquence nulle annule tout le produit)*
> - Faut-il centrer-réduire avant Naive Bayes ? *(non, la gaussienne s'adapte à chaque variable)*
> - Le notebook vérifie l'indépendance avec une corrélation : est-ce suffisant ? *(non : indépendantes ⇒ non corrélées, mais pas l'inverse, sauf cas gaussien)*
> - Rôle de $k$ dans kNN ? *(k petit : sur-apprentissage ; k grand : modèle trop lisse)*

> [!warning] Pièges classiques
> - Oublier la probabilité a priori $P(Y = y_k)$ dans le produit.
> - Diviser par $n$ au lieu de $n_k$ pour les probabilités conditionnelles.
> - Mettre l'écart-type à la place de la variance dans la gaussienne (le TD donne des **variances**).
> - Conclure sans normaliser quand on demande une probabilité : $\frac{s_{oui}}{s_{oui} + s_{non}}$.
