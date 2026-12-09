---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 5
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch5 · Tests du khi-deux : adéquation et indépendance
⬅️ [[Stats - Ch4 Comparaison des échantillons|Ch4]] · ⬆️ [[Stats - 00 Fil rouge|Fil rouge]] · ➡️ [[Stats - Ch6 Régression linéaire|Ch6 Régression]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Tests3-Adequatio-khi2-slides-sans-transitions27.pdf|Slides Tests 3]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD5-SI-26-27.pdf|TD5]]

> [!tip] Rentabilité : très bonne
> Le khi-deux tombe dans **4 annales sur 6** (loi de Benford, couleurs de M&M's, filière/politique, livraison/âge). C'est **purement mécanique** : un tableau à remplir, une somme, une lecture de table.

## 1. 🗺️ Panorama

Jusqu'ici, on testait un **paramètre** ($\mu$, $p$). Le khi-deux teste une **distribution entière** :
- **Adéquation** : mes données suivent-elles une loi donnée ? (dé équilibré, Poisson, Benford…)
- **Indépendance** : deux variables **qualitatives** sont-elles liées ? (filière et intérêt politique…)

## 2. 🧵 Fil rouge : une distance entre « observé » et « théorique »

Les deux tests reposent sur la même idée : on construit le tableau des **effectifs qu'on devrait avoir si $H_0$ était vraie**, puis on mesure l'écart avec les effectifs observés.
$$D = \sum \frac{(n_{obs} - n_{théo})^2}{n_{théo}}$$
- $D$ petit : l'observé colle au théorique, on garde $H_0$.
- $D$ grand : trop d'écart pour être du hasard, on valide $H_1$.

Sous $H_0$, $D$ suit une loi du $\chi^2$. La région critique est **toujours unilatérale à droite** : $W = \{D > C\}$, avec $C$ le quantile $1 - \alpha$ du $\chi^2$.

Seules deux choses changent entre les deux tests : **le calcul des effectifs théoriques** et **le nombre de degrés de liberté**.

| | Adéquation | Indépendance |
|---|---|---|
| $H_0$ | $X$ suit la loi $\mathcal L$ | $X$ et $Y$ sont indépendantes |
| $n_{théo}$ | $N \times P(X = x_i)$ | $\dfrac{\text{total ligne} \times \text{total colonne}}{\text{effectif total}}$ |
| ddl | $k - 1$ ($k$ = nombre de classes retenues) | $(p-1)(q-1)$ ($p$ lignes, $q$ colonnes) |

> [!important] La condition qu'on oublie
> Chaque effectif **théorique** doit être **≥ 5**. Sinon, on **regroupe** des classes voisines (et on recompte $k$ après regroupement).

## 3. 📘 Notions de cours à connaître

### Test d'adéquation, étape par étape
1. $H_0$ : l'échantillon suit la loi $\mathcal L$ ; $H_1$ : il ne la suit pas.
2. Calculer les probabilités théoriques $p_i$, puis $n_{i,théo} = N p_i$.
3. Regrouper les classes où $n_{i,théo} < 5$.
4. Calculer chaque terme $\frac{(n_{obs} - n_{théo})^2}{n_{théo}}$, puis la somme $D$.
5. Lire $C$ dans la table du $\chi^2_{k-1}$, comparer, conclure.

> [!info] Paramètre estimé sur l'échantillon
> Si un paramètre de la loi (par exemple $\lambda$ de Poisson, ou $\mu$ et $\sigma$ d'une normale) n'est pas donné mais **estimé à partir des données**, la règle usuelle est de **retirer 1 ddl par paramètre estimé** : ddl $= k - 1 - r$. Les slides ne l'écrivent pas explicitement, mais la question 2 des exercices 1 et 2 du TD5 la vise. Vérifie avec ton prof.

### Test d'indépendance, étape par étape
1. $H_0$ : $X$ et $Y$ indépendantes ; $H_1$ : liées.
2. Tableau théorique : $n_{ij}^{théo} = \frac{n_{i\bullet} \times n_{\bullet j}}{n_{\bullet\bullet}}$. Ça vient de $P(A \cap B) = P(A)P(B)$ quand il y a indépendance.
3. $D = \sum_{i,j} \frac{(n_{ij}^{obs} - n_{ij}^{théo})^2}{n_{ij}^{théo}}$.
4. ddl $= (p-1)(q-1)$, seuil dans la table, conclusion.

**Vérification rapide** : les totaux des lignes et colonnes du tableau théorique sont **les mêmes** que ceux du tableau observé.

### Méthodes graphiques (à connaître de nom)
La **droite de Henry** et le **QQ-plot** : si les points (quantiles observés, quantiles théoriques) sont alignés sur la bissectrice, l'échantillon suit la loi. C'est visuel ; le khi-deux est plus précis.

## 4. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD5 Ex1) : ventes par agent, loi de Poisson
On teste si le nombre de ventes par agent et par mois suit $\mathcal P(1{,}5)$, sur 52 agents ($\alpha = 5\%$).

| Ventes | 0 | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| Agents | 18 | 18 | 8 | 5 | 2 | 1 |

1. Faire le test.
2. Même question sans connaître $\lambda$.

> [!success]- Correction
> **1.** $P(X = k) = e^{-1{,}5}\frac{1{,}5^k}{k!}$, effectifs théoriques $52 \times P(X = k)$ : 11,60 ; 17,40 ; 13,05 ; 6,53 ; 2,45 ; 0,73 (et le reste pour $k \ge 6$).
>
> Les classes 4, 5 et plus ont des effectifs théoriques < 5 : on **regroupe** en « 3 et plus » ($52 \times P(X \ge 3) = 9{,}94$ ; observé $5 + 2 + 1 = 8$).
>
> | Classe | 0 | 1 | 2 | ≥ 3 |
> |---|---|---|---|---|
> | $n_{obs}$ | 18 | 18 | 8 | 8 |
> | $n_{théo}$ | 11,60 | 17,40 | 13,05 | 9,94 |
> | distance | 3,53 | 0,02 | 1,96 | 0,38 |
>
> $D = 5{,}88$. Après regroupement, $k = 4$, ddl $= 3$, seuil $\chi^2_3$ à 5 % : $C = 7{,}815$.
> $D < C$ : on garde $H_0$, **la loi $\mathcal P(1{,}5)$ est compatible** avec les données (p ≈ 0,12).
>
> **2.** On estime $\lambda$ par la moyenne : $\hat\lambda = \bar x = \frac{0 \times 18 + 1 \times 18 + 2 \times 8 + 3 \times 5 + 4 \times 2 + 5 \times 1}{52} = \frac{62}{52} = 1{,}19$.
>
> | Classe | 0 | 1 | 2 | ≥ 3 |
> |---|---|---|---|---|
> | $n_{obs}$ | 18 | 18 | 8 | 8 |
> | $n_{théo}$ | 15,78 | 18,82 | 11,22 | 6,18 |
> | distance | 0,31 | 0,04 | 0,92 | 0,54 |
>
> $D = 1{,}81$. Un paramètre estimé : ddl $= 4 - 1 - 1 = 2$, seuil $C = 5{,}99$. $D < C$ : **la loi de Poisson est bien adaptée**, et l'ajustement est même meilleur avec $\lambda = 1{,}19$.

### Exercice 2 (TD5 Ex3) : médicament d'origine contre générique
| | Origine | Générique | Total |
|---|---|---|---|
| Guérison | 156 | 44 | 200 |
| Non guérison | 44 | 6 | 50 |
| Total | 200 | 50 | 250 |

L'efficacité est-elle indépendante du coût ? ($\alpha = 5\%$)

> [!success]- Correction
> $H_0$ : guérison et type de médicament indépendants ; $H_1$ : liés.
>
> Effectifs théoriques ($\frac{\text{ligne} \times \text{colonne}}{250}$) :
>
> | | Origine | Générique |
> |---|---|---|
> | Guérison | $\frac{200 \times 200}{250} = 160$ | 40 |
> | Non guérison | 40 | 10 |
>
> Tous ≥ 5 : test valide.
> $$D = \frac{(156-160)^2}{160} + \frac{(44-40)^2}{40} + \frac{(44-40)^2}{40} + \frac{(6-10)^2}{10} = 0{,}1 + 0{,}4 + 0{,}4 + 1{,}6 = \mathbf{2{,}5}$$
> ddl $= (2-1)(2-1) = 1$, seuil $C = 3{,}841$. $D < C$ : on garde $H_0$. **L'efficacité ne dépend pas du prix** : le générique est aussi efficace (p ≈ 0,11).

### Exercice 3 (TD5 Ex4) : taille et catégorie socio-professionnelle
| Taille \ CSP | Ouvriers | Employés | Cadres | Total |
|---|---|---|---|---|
| < 165 cm | 325 | 66 | 22 | 413 |
| 165-170 | 488 | 110 | 51 | 649 |
| 170-175 | 636 | 158 | 123 | 917 |
| ≥ 175 | 451 | 146 | 124 | 721 |
| Total | 1900 | 480 | 320 | 2700 |

> [!success]- Correction
> $H_0$ : taille et CSP indépendantes ; $H_1$ : liées.
>
> Effectifs théoriques :
>
> | | Ouvriers | Employés | Cadres |
> |---|---|---|---|
> | < 165 | 290,6 | 73,4 | 48,9 |
> | 165-170 | 456,7 | 115,4 | 76,9 |
> | 170-175 | 645,3 | 163,0 | 108,7 |
> | ≥ 175 | 507,4 | 128,2 | 85,5 |
>
> Contributions à la distance :
>
> | | Ouvriers | Employés | Cadres |
> |---|---|---|---|
> | < 165 | 4,06 | 0,75 | **14,84** |
> | 165-170 | 2,14 | 0,25 | 8,73 |
> | 170-175 | 0,13 | 0,15 | 1,89 |
> | ≥ 175 | 6,26 | 2,48 | **17,39** |
>
> $D = 59{,}1$. ddl $= (4-1)(3-1) = 6$, seuil $C = 12{,}59$. $D \gg C$ : on valide $H_1$, **la taille est liée à la CSP**.
>
> **Lecture du tableau des contributions** : ce sont surtout les cadres qui s'écartent de l'indépendance (moins de petits, plus de grands que prévu).

## 5. 🔭 Synthèse

> [!question]- Questions pour se tester
> - Formule de l'effectif théorique dans un test d'indépendance ? D'où vient-elle ?
> - Nombre de ddl pour un tableau 3 × 4 ? Pour une adéquation à 9 modalités ?
> - Que faire si un effectif théorique vaut 3 ?
> - Pourquoi la région critique est-elle toujours $\{D > C\}$ ?
> - Que change le fait d'estimer $\lambda$ sur l'échantillon ?

> [!warning] Pièges classiques
> - Calculer les ddl **avant** le regroupement des classes.
> - Appliquer la condition « ≥ 5 » aux effectifs **observés** au lieu des effectifs **théoriques**.
> - Diviser par $n_{obs}$ au lieu de $n_{théo}$.
> - Oublier que les totaux du tableau théorique doivent redonner ceux du tableau observé (bonne vérification de calcul).
