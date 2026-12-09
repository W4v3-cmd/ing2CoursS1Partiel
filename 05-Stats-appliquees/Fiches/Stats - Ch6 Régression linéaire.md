---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 6
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch6 · Régression linéaire
⬅️ [[Stats - Ch5 Khi-deux|Ch5]] · ⬆️ [[Stats - 00 Fil rouge|Fil rouge]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/6-RegressionLineaire-slides-sans-transitions27.pdf|Slides Régression]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD6-SI-26-27.pdf|TD6]]

> [!warning] Statut à l'examen
> Absente des 6 annales disponibles, mais présente dans les slides et le TD de cette année. À l'examen, attends-toi surtout à **lire une sortie R** et à faire un petit calcul de moindres carrés.

## 1. 🗺️ Panorama

On veut **expliquer** une variable quantitative $Y$ par une ou plusieurs variables $X^1, \dots, X^p$ :
$$Y_i = \alpha_0 + \alpha_1 X_i^1 + \dots + \alpha_p X_i^p + \varepsilon_i$$
- $Y$ : variable **expliquée** ; $X^j$ : variables **explicatives** (fixées, non aléatoires) ; $\varepsilon_i$ : **résidu** (bruit).
- **Hypothèses sur les résidus** : i.i.d., $E(\varepsilon_i) = 0$, même variance $\sigma^2$, non corrélés, et en général $\varepsilon_i \sim \mathcal N(0, \sigma^2)$.

Lien avec le reste du cours : on **estime** des coefficients (Ch1), on **teste** s'ils sont nuls avec Student (Ch3), et on teste le modèle global avec Fisher (comme l'ANOVA du Ch4).

## 2. 🧵 Fil rouge : décomposer la variabilité de $Y$

Toute la régression tient dans une égalité :
$$\underbrace{\sum (y_i - \bar y)^2}_{\text{variabilité totale}} = \underbrace{\sum (\hat y_i - \bar y)^2}_{\text{expliquée par le modèle}} + \underbrace{\sum \hat\varepsilon_i^2}_{\text{résiduelle}}$$
D'où le **coefficient de détermination** :
$$R^2 = \frac{\text{variabilité expliquée}}{\text{variabilité totale}} \in [0, 1]$$
**La phrase à écrire** : « $100 R^2$ % de la variabilité de $Y$ est expliquée par le modèle linéaire. »

C'est la même idée que l'ANOVA (inter + intra) : un bon modèle laisse peu de variabilité dans les résidus.

## 3. 📘 Notions de cours à connaître

### Régression simple : $Y_i = \beta_0 + \beta_1 X_i + \varepsilon_i$
Méthode des **moindres carrés** : on minimise $\sum (Y_i - \beta_0 - \beta_1 X_i)^2$.
$$\hat\beta_1 = \frac{\text{Cov}(X,Y)}{\text{Var}(X)} = \frac{\sum x_iy_i - n\bar x\bar y}{\sum x_i^2 - n\bar x^2} \qquad \hat\beta_0 = \bar y - \hat\beta_1\bar x$$
Estimateurs sans biais et de variance minimale. Conséquence de la formule de $\hat\beta_0$ : la droite passe par le point moyen $(\bar x, \bar y)$, et **la somme des résidus vaut 0**.

Variance résiduelle (sans biais) : $\hat\sigma^2 = \frac{1}{n-2}\sum \hat\varepsilon_i^2$ (on perd 2 ddl pour les 2 coefficients estimés).

### Régression multiple : $Y = X\beta + \varepsilon$
$X$ est la matrice $n \times (p+1)$ dont la première colonne est remplie de 1. Estimateur : $\hat\beta = ({}^tX X)^{-1}\,{}^tX Y$. Variance résiduelle : $\hat\sigma^2 = \frac{1}{n-p-1}\sum\hat\varepsilon_i^2$.

### Les deux tests à savoir lire
| Test | $H_0$ | Statistique | Loi sous $H_0$ | Où dans R |
|---|---|---|---|---|
| **Un coefficient** | $\alpha_k = 0$ (la variable n'a pas d'effet) | $t = \frac{\hat\alpha_k}{\hat\sigma(\hat\alpha_k)}$ | $\mathcal T_{n-p-1}$ | ligne de la variable, colonne `Pr(>|t|)` |
| **Global** (Fisher) | $\alpha_1 = \dots = \alpha_p = 0$ (le modèle n'explique rien) | $F = \frac{R^2}{1-R^2}\cdot\frac{n-p-1}{p}$ | $\mathcal F(p,\ n-p-1)$ | dernière ligne `F-statistic … p-value` |

### $R^2$ ajusté
$R^2$ **augmente toujours** quand on ajoute une variable, même inutile. Pour comparer des modèles avec un nombre de variables différent, on utilise :
$$R_a^2 = 1 - (1 - R^2)\frac{n-1}{n-p-1}$$

### Lire une sortie `summary(lm(...))` de R
- **Estimate** : $\hat\alpha_k$, le coefficient estimé.
- **Std. Error** : $\hat\sigma(\hat\alpha_k)$, son écart-type estimé.
- **t value** : Estimate / Std. Error, la variable de décision du test $\alpha_k = 0$.
- **Pr(>|t|)** : la p-valeur de ce test. Petite → la variable est significative.
- **Residual standard error** : $\hat\sigma$ (donc $\hat\sigma^2$ = son carré), avec ses ddl $n - p - 1$.
- **Multiple R-squared / Adjusted R-squared** : $R^2$ et $R_a^2$.
- **F-statistic … p-value** : le test global de Fisher.

### Méthodologie (sélection descendante)
1. Vérifier la validité globale (test de Fisher).
2. S'il y a des variables non significatives, **retirer la pire** (plus grande p-valeur) et refaire la régression.
3. Recommencer tant que le modèle s'améliore.
4. Vérifier **graphiquement** les résidus : nuage sans structure, centré sur 0, d'épaisseur constante.

## 4. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD6 Ex1) : salaire et années d'études
$LSAL_i = \beta_0 + \beta_1 ETU_i + \varepsilon_i$ sur $n = 25$ travailleurs. On donne $\sum LSAL = 58{,}2706$, $\sum ETU = 351$, $\sum ETU^2 = 5053$, $\sum ETU \cdot LSAL = 832{,}7709$, $\sum \hat\varepsilon_i^2 = 4{,}814937$.
1. Estimer $\beta_0$ et $\beta_1$.
2. Estimer $\sigma^2$. Que vaut la somme des résidus ?
3. Salaire espéré pour 12 ans d'études ?

> [!success]- Correction
> **1.** $\bar x = \frac{351}{25} = 14{,}04$ et $\bar y = \frac{58{,}2706}{25} = 2{,}3308$.
> - $S_{xy} = 832{,}7709 - 25 \times 14{,}04 \times 2{,}3308 = 14{,}652$
> - $S_{xx} = 5053 - 25 \times 14{,}04^2 = 124{,}96$
>
> $\hat\beta_1 = \frac{14{,}652}{124{,}96} = \mathbf{0{,}1173}$ et $\hat\beta_0 = 2{,}3308 - 0{,}1173 \times 14{,}04 = \mathbf{0{,}685}$.
>
> **2.** $\hat\sigma^2 = \frac{4{,}814937}{25 - 2} = \mathbf{0{,}209}$. La somme des résidus vaut **0** (propriété des moindres carrés avec constante).
>
> **3.** $\widehat{LSAL} = 0{,}685 + 0{,}1173 \times 12 = 2{,}092$. Comme $LSAL$ est le **logarithme** du salaire : $e^{2{,}092} \approx \mathbf{8{,}10}$ dollars de l'heure.
>
> **Interprétation de $\hat\beta_1$** : chaque année d'études ajoute 0,117 au log du salaire, soit environ **+12 %** de salaire ($e^{0{,}117} \approx 1{,}12$).

### Exercice 2 (TD6 Ex2) : iris, régression simple LOPE ~ LAPE
Sortie R : `LAPE` Estimate 2,22994, Std. Error 0,05140, t value 43,39, Pr < 2e-16 ; Intercept 1,08356 ; Residual SE 0,4782 sur 148 ddl ; $R^2 = 0{,}9271$, $R_a^2 = 0{,}9266$ ; F = 1882 sur 1 et 148 ddl, p < 2,2e-16. Le graphe des résidus montre des **paquets** et une tendance à droite.

> [!success]- Correction
> 1. $R^2 = 0{,}9271$ : **92,7 % de la variabilité de la longueur des pétales est expliquée** par leur largeur.
> 2. La dernière p-valeur est celle du **test global de Fisher** ($H_0$ : $\beta_1 = 0$, le modèle n'explique rien). $p < 2{,}2 \cdot 10^{-16}$ : on rejette $H_0$, le modèle est **significatif**.
> 3. Ligne LAPE : $\hat\beta_1 = 2{,}23$ (coefficient), son écart-type estimé $0{,}051$, la statistique $t = \frac{2{,}23}{0{,}051} = 43{,}39$, et la p-valeur du test $H_0 : \beta_1 = 0$. Elle est quasi nulle : **LAPE a un effet significatif** sur LOPE. (En régression simple, ce test équivaut au test global : $43{,}39^2 \approx 1882 = F$.)
> 4. Les résidus ne forment **pas** un nuage homogène : on voit des groupes séparés et une structure (les résidus deviennent négatifs à droite). Les hypothèses (résidus i.i.d., même variance) **ne sont pas vraiment vérifiées**. Explication probable : les 3 espèces d'iris forment 3 groupes différents.
> 5. $\widehat{LOPE} = 1{,}084 + 2{,}230 \times LAPE$. Pour $LAPE = 2{,}5$ : $\widehat{LOPE} = 1{,}084 + 2{,}230 \times 2{,}5 \approx \mathbf{6{,}66}$.

### Exercice 3 (TD6 Ex3) : iris, régression multiple LOPE ~ LAPE + LOSE + LASE
Sortie R : Intercept −0,263 (p = 0,379) ; LAPE 1,447 (p < 2e-16) ; LOSE 0,729 (p < 2e-16) ; LASE −0,646, t = −9,431 (p < 2e-16) ; Residual SE 0,319 sur 146 ddl ; $R^2 = 0{,}968$, $R_a^2 = 0{,}9674$ ; F = 1473 sur 3 et 146 ddl, p < 2,2e-16.

> [!success]- Correction
> 1. **Oui, plus précis.** Avec un nombre de variables différent, on compare les **$R^2$ ajustés** : 0,9674 contre 0,9266. L'écart-type résiduel passe aussi de 0,478 à 0,319.
> 2. **Test global** : $H_0 : \beta_{LAPE} = \beta_{LOSE} = \beta_{LASE} = 0$ contre $H_1$ : au moins un non nul. $p < 2{,}2 \cdot 10^{-16}$ → $H_1$, le modèle est significatif.
>    **Ligne LASE** : $H_0 : \beta_{LASE} = 0$ contre $H_1 : \beta_{LASE} \ne 0$. $t = -9{,}43$, $p < 2 \cdot 10^{-16}$ → LASE a un effet significatif.
> 3. **Signe négatif** : à LAPE et LOSE fixées, une augmentation de 1 mm de la largeur des sépales est associée à une **diminution** de 0,646 mm de la longueur des pétales.
> 4. $\hat\sigma^2 = 0{,}319^2 \approx \mathbf{0{,}102}$ (c'est aussi la variance de $Y$ à $X$ fixé, car $V(Y) = V(\varepsilon) = \sigma^2$).
> 5. **Améliorations possibles** : retirer la constante, non significative ($p = 0{,}379$), selon la méthodologie descendante ; surtout, **ajouter l'espèce** (variable CLASSE), puisque les résidus du modèle précédent montraient des groupes.

## 5. 🔭 Synthèse

> [!question]- Questions pour se tester
> - Écrire la phrase d'interprétation de $R^2 = 0{,}85$.
> - Que teste la p-valeur de la dernière ligne d'une sortie R ? Celle d'une ligne de coefficient ?
> - Pourquoi utiliser $R_a^2$ pour comparer deux modèles ?
> - Combien vaut la somme des résidus ? Pourquoi ?
> - Pourquoi divise-t-on par $n - 2$ (régression simple) pour estimer $\sigma^2$ ?
> - À quoi doit ressembler un bon graphe des résidus ?

> [!warning] Pièges classiques
> - Comparer deux modèles avec le $R^2$ simple alors qu'ils n'ont pas le même nombre de variables.
> - Oublier de repasser à l'exponentielle quand $Y$ est un logarithme.
> - Lire `Residual standard error` comme une variance : c'est un **écart-type**, il faut le mettre au carré.
> - Interpréter un coefficient sans dire « **les autres variables étant fixées** » en régression multiple.
