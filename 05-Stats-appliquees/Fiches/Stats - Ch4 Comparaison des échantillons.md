---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 4
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch4 · Tests de comparaison d'échantillons
⬅️ [[Stats - Ch3 Tests statistiques|Ch3]] · ⬆️ [[Stats - 00 Fil rouge|Fil rouge]] · ➡️ [[Stats - Ch5 Khi-deux|Ch5 Khi-deux]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Tests2-CompEch-slides26-27sansT.pdf|Slides Tests 2]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD4-SI-26-27.pdf|TD4]]

## 1. 🗺️ Panorama

Au Ch3, on comparait un échantillon à une **valeur de référence** $\mu_0$. Ici, on compare **des échantillons entre eux** : avant/après un réglage, chaîne 1/chaîne 2, avec ou sans traitement.

La question est toujours : *ces échantillons viennent-ils de la même population ?*

| Situation | Test |
|---|---|
| 2 moyennes, grands échantillons | test $Z$ sur $\bar X - \bar Y$ |
| 2 moyennes, petits échantillons gaussiens de même variance | test $T$ de Student (variance commune) |
| 2 proportions, grands échantillons | test $Z$ avec la proportion commune $f_0$ |
| 2 variances | test $F$ de Fisher |
| $k \ge 3$ moyennes | **ANOVA** (Fisher) |

## 2. 🧵 Fil rouge : la différence $D = \bar X - \bar Y$

Tout repose sur la **différence des moyennes**. Avec deux échantillons **indépendants** :
$$E(D) = \mu_X - \mu_Y \qquad V(D) = \frac{\sigma_X^2}{n_X} + \frac{\sigma_Y^2}{n_Y}$$
Les variances **s'additionnent** (même si on soustrait les moyennes), car $V(-\bar Y) = V(\bar Y)$.

On teste $H_0 : \mu_X - \mu_Y = 0$. Sous $H_0$, $D$ est centrée en 0, et on retombe sur **exactement la méthode du Ch3**, avec $\mu_0 = 0$ :
$$Z = \frac{\bar X - \bar Y}{\sqrt{\dfrac{\sigma_X^2}{n_X} + \dfrac{\sigma_Y^2}{n_Y}}} \sim \mathcal N(0,1) \text{ sous } H_0$$
Région critique : $\{|D| > C\}$ en bilatéral, $\{D > C\}$ si $H_1 : \mu_X > \mu_Y$.

## 3. 📘 Notions de cours à connaître

### Grands échantillons ($n_X, n_Y > 30$)
$\sigma$ inconnus : on les remplace par $s_X^*$ et $s_Y^*$, et $Z$ reste approximativement normale.
$$C = z\sqrt{\frac{s_X^{*2}}{n_X} + \frac{s_Y^{*2}}{n_Y}}$$

### Deux proportions (grands échantillons)
Sous $H_0$, les deux proportions sont égales à une valeur commune, qu'on estime en regroupant tout le monde :
$$f_0 = \frac{n_X f_X + n_Y f_Y}{n_X + n_Y} \qquad Z = \frac{f_X - f_Y}{\sqrt{f_0(1-f_0)\left(\dfrac1{n_X} + \dfrac1{n_Y}\right)}}$$

### Petits échantillons gaussiens de même variance
Variance commune estimée en regroupant (« pooled ») :
$$S^2 = \frac{(n_X - 1)s_X^{*2} + (n_Y - 1)s_Y^{*2}}{n_X + n_Y - 2} \qquad T = \frac{\bar X - \bar Y}{S\sqrt{\dfrac1{n_X} + \dfrac1{n_Y}}} \sim \mathcal T_{n_X + n_Y - 2}$$

### Égalité de deux variances : Fisher
$H_0 : \sigma_X = \sigma_Y$. Variable $K = \dfrac{s_X^{*2}}{s_Y^{*2}} \sim \mathcal F(n_X - 1, n_Y - 1)$.
**Astuce pratique** : mettre la **plus grande** variance au numérateur ($K \ge 1$), et comparer au quantile d'ordre $1 - \frac\alpha2$ de Fisher. Les ddl suivent l'ordre (numérateur, dénominateur).

### ANOVA : $k \ge 3$ échantillons
**Conditions** : échantillons **indépendants**, **gaussiens**, de **même variance** (à vérifier avec Fisher).
$H_0 : \mu_1 = \dots = \mu_k$ contre $H_1$ : au moins une moyenne diffère.

L'idée : on décompose la dispersion totale en deux parts.
$$\underbrace{\sum_{j}\sum_i (x_i^{(j)} - \bar x)^2}_{SC_{tot}} = \underbrace{\sum_j n_j(\bar x^{(j)} - \bar x)^2}_{SC_{inter}\text{ (entre groupes)}} + \underbrace{\sum_j\sum_i (x_i^{(j)} - \bar x^{(j)})^2}_{SC_{intra}\text{ (dans les groupes)}}$$
$$D = \frac{SC_{inter}/(k-1)}{SC_{intra}/(n-k)} \sim \mathcal F(k-1,\ n-k) \text{ sous } H_0$$
Si les groupes diffèrent vraiment, l'écart **entre** groupes domine l'écart **dans** les groupes, et $D$ est grand. $W = \{D > C\}$, avec $C$ le quantile $1-\alpha$ de Fisher.

> [!note] Notation du cours
> Les slides écrivent $V_{inter} = \frac1n\sum n_j(\bar X^{(j)} - \bar X)^2$ et $V_{intra} = \frac1n\sum n_j V^{(j)}$. Le facteur $\frac1n$ se simplifie dans le rapport $D$ : tu peux travailler directement avec les sommes de carrés.

## 4. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD4 Ex1) : deux chaînes de production
100 médicaments par chaîne. Moyennes 10,75 mg et 10,70 mg. Écart-type commun connu $\sigma = 0{,}2$ mg. Test à 1 % : la chaîne 1 produit-elle des médicaments plus dosés ?

> [!success]- Correction
> **Hypothèses** : $H_0 : \mu_1 = \mu_2$ contre $H_1 : \mu_1 > \mu_2$ (unilatéral, on cherche à montrer que la chaîne 1 dose plus).
>
> **Variable** : $D = \bar X_1 - \bar X_2$, $V(D) = \frac{0{,}04}{100} + \frac{0{,}04}{100} = 0{,}0008$, écart-type $0{,}0283$. Grands échantillons : $Z = \frac{D}{0{,}0283} \sim \mathcal N(0,1)$ sous $H_0$.
>
> **Seuil** : $W = \{D > C\}$, $C = 2{,}326 \times 0{,}0283 = \mathbf{0{,}066}$ mg.
>
> **Décision** : $d = 0{,}05 < 0{,}066$, on garde $H_0$. La différence s'explique par les **fluctuations d'échantillonnage** au risque 1 %.
>
> p-valeur : $z = 1{,}77$, $p = P(Z > 1{,}77) \approx 0{,}039 > 0{,}01$. (À 5 %, la conclusion serait inversée : le choix de $\alpha$ compte.)

### Exercice 2 (TD4 Ex2) : efficacité d'une campagne publicitaire
Avant : 19 % de 2 000 personnes connaissent la marque. Après : 230 sur 1 000. La campagne est-elle efficace ? (on prend $\alpha = 5\%$)

> [!success]- Correction
> **Hypothèses** : $H_0 : p_{avant} = p_{après}$ contre $H_1 : p_{après} > p_{avant}$.
>
> $f_{av} = 0{,}19$ (380 personnes), $f_{ap} = 0{,}23$. Proportion commune sous $H_0$ : $f_0 = \frac{380 + 230}{3000} = 0{,}2033$.
>
> Écart-type de la différence sous $H_0$ : $\sqrt{0{,}2033 \times 0{,}7967 \times \left(\frac1{2000} + \frac1{1000}\right)} = 0{,}0156$.
>
> $z = \frac{0{,}23 - 0{,}19}{0{,}0156} = \mathbf{2{,}57} > 1{,}645$ : on valide $H_1$. **La campagne a été efficace** (p-valeur ≈ 0,005, elle le serait même à 1 %).
>
> **Méthode retenue** : pour des proportions, la variance sous $H_0$ se calcule avec la proportion commune $f_0$, pas avec $f_X$ et $f_Y$ séparément.

### Exercice 3 (TD4 Ex3) : vaccin et adjuvants, ANOVA
Quantités d'anticorps :

| Sans adjuvant | Alumine | Phosphates |
|---|---|---|
| 1, 3, 3, 0, 1 | 2, 4, 5, 4, 3, 6 | 1, 4, 2, 3, 3 |

1. Hypothèses pour appliquer l'ANOVA ?
2. Tester l'égalité des variances deux à deux.
3. ANOVA : l'adjuvant a-t-il un effet ?

> [!success]- Correction
> **1.** Les 3 échantillons doivent être **indépendants**, **gaussiens** et de **même variance**.
>
> **2.** Statistiques par groupe :
>
> | | $n_j$ | $\bar x_j$ | $\sum(x - \bar x_j)^2$ | $s_j^{*2}$ |
> |---|---|---|---|---|
> | Sans | 5 | 1,6 | 7,2 | 1,8 |
> | Alumine | 6 | 4,0 | 10,0 | 2,0 |
> | Phosphates | 5 | 2,6 | 5,2 | 1,3 |
>
> Tests de Fisher à 5 % (plus grande variance au numérateur, quantile 0,975) :
> - Alumine/Phosphates : $K = \frac{2{,}0}{1{,}3} = 1{,}54 < F_{0,975}(5,4) = 9{,}36$
> - Sans/Phosphates : $K = \frac{1{,}8}{1{,}3} = 1{,}38 < F_{0,975}(4,4) = 9{,}60$
> - Alumine/Sans : $K = \frac{2{,}0}{1{,}8} = 1{,}11 < F_{0,975}(5,4) = 9{,}36$
>
> Les variances peuvent être considérées comme **égales** : l'ANOVA est applicable.
>
> **3.** $n = 16$, $k = 3$, moyenne globale $\bar x = \frac{45}{16} = 2{,}8125$.
> - $SC_{inter} = 5(1{,}6 - 2{,}81)^2 + 6(4 - 2{,}81)^2 + 5(2{,}6 - 2{,}81)^2 = 16{,}04$
> - $SC_{intra} = 7{,}2 + 10 + 5{,}2 = 22{,}4$
>
> $$D = \frac{16{,}04 / 2}{22{,}4 / 13} = \frac{8{,}02}{1{,}72} = \mathbf{4{,}65}$$
> Seuil : $F_{0,95}(2, 13) = 3{,}81$. Comme $D > C$, on valide $H_1$ : **au moins un groupe diffère** (p-valeur ≈ 0,03).
>
> **Interprétation** : l'ANOVA dit seulement qu'il y a une différence, pas laquelle. Les moyennes suggèrent que c'est l'**alumine** (4,0 contre 1,6 et 2,6) qui augmente la production d'anticorps.

## 5. 🔭 Synthèse

> [!question]- Questions pour se tester
> - Pourquoi $V(\bar X - \bar Y)$ est-elle une **somme** de variances ?
> - Quelle valeur de proportion utilise-t-on dans la variance d'un test d'égalité de proportions ?
> - Quelles sont les 3 conditions de l'ANOVA ?
> - Que mesure le rapport $D$ de l'ANOVA ? Pourquoi $W = \{D > C\}$ est-il unilatéral ?
> - Combien de ddl pour le Student à variance commune ? *($n_X + n_Y - 2$)*

> [!warning] Pièges classiques
> - Écrire $V(D) = V(\bar X) - V(\bar Y)$.
> - Oublier de vérifier l'égalité des variances avant Student à variance commune ou ANOVA.
> - Inverser les ddl de Fisher : **(ddl du numérateur, ddl du dénominateur)**.
> - Conclure « l'alumine est meilleure » directement par l'ANOVA : elle ne dit que « au moins un groupe diffère ».
