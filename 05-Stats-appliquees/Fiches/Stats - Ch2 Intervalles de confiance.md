---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 2
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch2 · Estimation par intervalle de confiance (IDC)
⬅️ [[Stats - Ch1 Estimation ponctuelle|Ch1]] · ⬆️ [[Stats - 00 Fil rouge|Fil rouge]] · ➡️ [[Stats - Ch3 Tests statistiques|Ch3 Tests]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Estimation-par-IDC-slides-sans-transition26-27.pdf|Slides IDC]] · [[CyTech/Ing2/S1/StatsAppliquees/Cours/Recapitulatif-IDC-moyenne.pdf|Récap IDC moyenne]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD2-SI-26-27.pdf|TD2]] · [[CyTech/Ing2/S1/StatsAppliquees/TD/ExosEstim26.pdf|Exos Estim]]

> [!tip] Rentabilité : maximale
> Un IDC (moyenne ou proportion, souvent avec une question sur la taille d'échantillon) tombe dans **6 annales sur 6**.

## 1. 🗺️ Panorama

Une estimation ponctuelle ($\bar x = 176{,}8$) ne dit rien de sa fiabilité. Un IDC donne un **encadrement** et un **niveau de confiance** :
$$P(A \le \theta \le B) = 1 - \alpha$$
- $\alpha$ = risque (5 % par défaut), $1-\alpha$ = niveau de confiance.
- $A$ et $B$ sont des **variables aléatoires** ; sur l'échantillon, elles donnent des nombres $[a, b]$.

**Ce que signifie « 95 % »** : si on refait l'expérience 100 fois, on obtient 100 intervalles différents, dont environ 95 contiennent la vraie valeur. Ce n'est pas $\theta$ qui bouge, c'est l'intervalle.

## 2. 🧵 Fil rouge : la méthode du pivot

Toutes les formules d'IDC se retrouvent avec la même méthode. Si tu la comprends, tu n'as pas besoin d'apprendre les formules.

> [!example] La méthode en 3 étapes
> **Étape 1. Choisir le pivot** : une expression de l'estimateur et de $\theta$ dont la loi est connue **et ne dépend pas de $\theta$** (voir le tableau du [[Stats - 00 Fil rouge|fil rouge]]).
>
> **Étape 2. Lire $t$ dans la table** : $P(-t \le \text{pivot} \le t) = 1 - \alpha$, donc $t$ est le quantile d'ordre $1 - \frac\alpha2$.
>
> **Étape 3. Isoler $\theta$** dans l'encadrement, puis remplacer par les valeurs de l'échantillon.

Exemple complet, $\mu$ avec $\sigma$ connu :
$$1-\alpha = P\left(-t \le \frac{\bar X - \mu}{\sigma}\sqrt n \le t\right) = P\left(\bar X - t\frac{\sigma}{\sqrt n} \le \mu \le \bar X + t\frac{\sigma}{\sqrt n}\right)$$
Sur l'échantillon : $\left[\bar x - t\frac{\sigma}{\sqrt n}\ ;\ \bar x + t\frac{\sigma}{\sqrt n}\right]$.

## 3. 📘 Les formules (toutes issues du pivot)

### IDC d'une moyenne $\mu$ : $\bar x \pm t \cdot \frac{\text{écart-type}}{\sqrt n}$

| Situation | Formule | $t$ lu dans |
|---|---|---|
| $X$ gaussien, $\sigma$ connu | $\bar x \pm t\,\frac{\sigma}{\sqrt n}$ | $\mathcal N(0,1)$, ordre $1-\frac\alpha2$ |
| $X$ gaussien, $\sigma$ inconnu | $\bar x \pm t\,\frac{s^*}{\sqrt n}$ | **Student $\mathcal T_{n-1}$** |
| $X$ non gaussien, $n \ge 30$, $\sigma$ connu | $\bar x \pm t\,\frac{\sigma}{\sqrt n}$ | $\mathcal N(0,1)$ (TCL) |
| $X$ non gaussien, $n$ grand, $\sigma$ inconnu | $\bar x \pm t\,\frac{s^*}{\sqrt n}$ | $\mathcal N(0,1)$ (TCL, $s^* \approx \sigma$) |
| $X$ non gaussien, $n < 30$ | **impossible** | |

### IDC d'une proportion $p$ (condition : $n \ge 30$)
$$\left[f_n - t\sqrt{\frac{f_n(1-f_n)}{n}}\ ;\ f_n + t\sqrt{\frac{f_n(1-f_n)}{n}}\right]$$
Le pivot exact contient $\sqrt{p(1-p)}$, qui dépend de $p$. Pour s'en sortir, on remplace $p$ par $f_n$ **dans les bornes seulement**.

### IDC d'une variance $\sigma^2$ ($X$ gaussien, $\mu$ inconnu)
Pivot : $Y = (n-1)\frac{S^{*2}}{\sigma^2} \sim \chi^2_{n-1}$. La loi n'est **pas symétrique**, donc on lit **deux** valeurs :
$$P(Y \le t_1) = \frac\alpha2 \qquad P(Y \le t_2) = 1 - \frac\alpha2$$
$$\text{IDC} = \left[\frac{(n-1)s^{*2}}{t_2}\ ;\ \frac{(n-1)s^{*2}}{t_1}\right]$$
⚠️ L'inversion des fractions **échange** $t_1$ et $t_2$ : le grand quantile donne la borne inférieure. Pour un IDC de $\sigma$, on prend la racine des bornes.

### Comment varie l'IDC
- **$n$ augmente** : la largeur, proportionnelle à $\frac1{\sqrt n}$, diminue. Pour **diviser la largeur par 2, il faut multiplier $n$ par 4**.
- **$\alpha$ augmente** (confiance plus faible) : $t$ diminue, l'IDC est **plus étroit**. Un IDC à 90 % est plus étroit qu'un IDC à 95 %.
- $\sigma$ connu → table normale ; $\sigma$ inconnu → Student, dont le $t$ est **plus grand**, donc IDC **plus large** (l'incertitude sur $\sigma$ se paie).

### Taille d'échantillon
On veut une demi-largeur (« précision ») inférieure à $e$ : $t\frac{\sigma}{\sqrt n} \le e \iff n \ge \left(\frac{t\sigma}{e}\right)^2$, puis on **arrondit à l'entier supérieur**.

> [!warning] Précision ou amplitude ?
> **Amplitude** = largeur totale $= 2t\frac{\sigma}{\sqrt n}$. **Précision** = demi-largeur $= t\frac{\sigma}{\sqrt n}$. Lis bien l'énoncé et écris clairement laquelle tu utilises.

Pour une proportion sans estimation préalable de $p$ : comme $f(1-f) \le \frac14$ sur $[0,1]$ (maximum en $\frac12$), l'amplitude est majorée par $\frac{t}{\sqrt n}$. C'est l'exercice 3 de l'examen 2025-26 : amplitude $\le 1\%$ à 95 % $\iff n \ge 196^2 = 38\,416$.

## 4. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD2 Ex1) : ciment, Student et khi-deux
$X \sim \mathcal N(\mu,\sigma^2)$, $n = 9$, $\bar x = 19{,}72$, $s^{*2} = 0{,}69$, risque 10 %.
1. IDC symétriques pour $\mu$ et pour $\sigma^2$.
2. On suppose maintenant $\sigma^2 = 0{,}69$ connu. IDC pour $\mu$ ? Comparer.

> [!success]- Correction
> **IDC de $\mu$, $\sigma$ inconnu** : pivot $\frac{\bar X - \mu}{S^*}\sqrt n \sim \mathcal T_8$. Table : $t = 1{,}8595$ (ordre 0,95). $s^* = \sqrt{0{,}69} = 0{,}831$.
> $$19{,}72 \pm 1{,}8595 \times \frac{0{,}831}{3} = 19{,}72 \pm 0{,}515 \Rightarrow \mathbf{[19{,}21\ ;\ 20{,}23]}$$
>
> **IDC de $\sigma^2$** : pivot $8\frac{S^{*2}}{\sigma^2} \sim \chi^2_8$. Table : $t_1 = 2{,}733$ (ordre 0,05) et $t_2 = 15{,}507$ (ordre 0,95).
> $$\left[\frac{8 \times 0{,}69}{15{,}507}\ ;\ \frac{8 \times 0{,}69}{2{,}733}\right] = \mathbf{[0{,}356\ ;\ 2{,}02]}$$
>
> **IDC de $\mu$, $\sigma$ connu** : pivot normal, $t = 1{,}645$.
> $$19{,}72 \pm 1{,}645 \times \frac{0{,}831}{3} = 19{,}72 \pm 0{,}456 \Rightarrow \mathbf{[19{,}26\ ;\ 20{,}18]}$$
>
> **Comparaison** : l'intervalle avec $\sigma$ connu est plus étroit ($1{,}645 < 1{,}8595$). Ne pas connaître $\sigma$ coûte de la précision, surtout quand $n$ est petit.

### Exercice 2 (TD2 Ex2) : sondage et proportion
53 % des 1 502 personnes interrogées sont favorables à l'accueil des réfugiés.
1. IDC de la proportion au risque 5 %.
2. Peut-on dire que la majorité des Français est favorable ?

> [!success]- Correction
> 1. $n = 1502 \ge 30$ : TCL. $t = 1{,}96$, $f_n = 0{,}53$.
> $$0{,}53 \pm 1{,}96\sqrt{\frac{0{,}53 \times 0{,}47}{1502}} = 0{,}53 \pm 0{,}025 \Rightarrow \mathbf{[0{,}505\ ;\ 0{,}555]}$$
> 2. L'intervalle est entièrement au-dessus de 0,5 : au niveau de confiance 95 %, **oui**, la majorité est favorable. Pour une réponse plus rigoureuse, on ferait un test unilatéral $H_0 : p = 0{,}5$ contre $H_1 : p > 0{,}5$ ([[Stats - Ch3 Tests statistiques|Ch3]]) : $z = \frac{0{,}53 - 0{,}5}{\sqrt{0{,}25/1502}} = 2{,}33 > 1{,}645$, ce qui confirme $H_1$.
>
> **Méthode retenue** : la condition $n \ge 30$ doit être citée. On remplace $p$ par $f_n$ dans la racine.

### Exercice 3 (TD2 Ex3) : pièces de 2 € et taille d'échantillon
Poids d'écart-type $\sigma = 0{,}1$ g. Sur 100 pièces, $\bar x = 8{,}55$ g.
1. IDC à 99 % pour le poids moyen.
2. Combien de pièces pour une précision inférieure à 0,01 g ?

> [!success]- Correction
> 1. Loi non précisée, mais $n = 100 \ge 30$ et $\sigma$ connu : TCL, table normale. $t = 2{,}576$ (ordre 0,995).
> $$8{,}55 \pm 2{,}576 \times \frac{0{,}1}{10} = 8{,}55 \pm 0{,}026 \Rightarrow \mathbf{[8{,}524\ ;\ 8{,}576]}$$
> 2. En prenant la précision comme demi-largeur : $2{,}576 \times \frac{0{,}1}{\sqrt n} \le 0{,}01 \iff \sqrt n \ge 25{,}76 \iff n \ge 663{,}5$, soit **$n = 664$ pièces**. (Si on interprète « précision » comme l'amplitude totale : $n \ge 2654$.)
>
> **Méthode retenue** : isoler $n$ dans l'inégalité et arrondir **au-dessus**. Le niveau de confiance reste celui de la question 1.

## 5. 🔭 Synthèse

> [!question]- Questions de cours (tombées aux examens)
> - Un IDC à 90 % est-il plus large ou plus étroit qu'à 95 % ? *(plus étroit)*
> - Que devient un IDC quand $n$ augmente ? quand $\alpha$ augmente ? *(plus étroit dans les deux cas)*
> - Quelle hypothèse faut-il pour un IDC de $\mu$ avec $n = 23$ et $\sigma$ inconnu ? *(X gaussien → Student à 22 ddl)*
> - Condition pour un IDC de proportion ? *(n ≥ 30, pour le TCL)*
> - Pour diviser la largeur par 2, par combien multiplier $n$ ? *(4)*

> [!warning] Pièges classiques
> - Prendre le quantile d'ordre $1-\alpha$ au lieu de $1 - \frac\alpha2$ pour un IDC bilatéral.
> - Utiliser la table normale alors que $\sigma$ est inconnu et $n$ petit (il faut Student à $n-1$ ddl).
> - Inverser $t_1$ et $t_2$ dans l'IDC de variance.
> - Oublier d'arrondir $n$ à l'entier **supérieur**.
> - ⚠️ **Erreur dans le corrigé de déc. 2022 (Ex3 Q3)** : avec $n = 23$, il faut diviser par $\sqrt{23}$, pas par $\sqrt{780}$. Le bon IDC est $162{,}5 \pm 2{,}5083 \times \frac{4}{\sqrt{23}} = 162{,}5 \pm 2{,}09$, soit $[160{,}41\ ;\ 164{,}59]$, et non $[162{,}14\ ;\ 162{,}86]$. Logique : avec 23 personnes au lieu de 780, l'intervalle **doit** être beaucoup plus large.
