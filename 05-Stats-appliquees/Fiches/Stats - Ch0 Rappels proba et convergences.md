---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 0
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch0 · Rappels de probabilités et convergences
⬆️ [[Stats - 00 Fil rouge|Fil rouge]] · ➡️ [[Stats - Ch1 Estimation ponctuelle|Ch1 Estimation ponctuelle]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Rappel-Proba-Cvgce-slides-sans-transitions26-27.pdf|Slides]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD0-SI-26-27.pdf|TD0]]

## 1. 🗺️ Panorama

Ce chapitre ne tombe pas seul à l'examen, mais **tous les autres en dépendent**. Il fournit trois choses :
- les **lois usuelles** (espérance, variance) qu'on te demandera de manipuler ;
- les **théorèmes limites** (LGN, TCL) qui justifient presque toutes les approximations du cours ;
- deux **nouvelles lois**, le $\chi^2$ et Student, qui servent dès qu'on ne connaît pas $\sigma$.

## 2. 🧵 Fil rouge : la moyenne empirique $\bar X$

Tout le cours tourne autour de $\bar X = \frac1n \sum X_i$. Il faut savoir trois choses sur elle.

**a) Son espérance et sa variance** (aucune hypothèse de loi, juste i.i.d.) :
$$E(\bar X) = \mu \qquad V(\bar X) = \frac{\sigma^2}{n}$$
La preuve de la variance :
$$V(\bar X) = V\left(\frac1n \sum X_i\right) = \frac{1}{n^2} V\left(\sum X_i\right) = \frac{1}{n^2} \sum V(X_i) = \frac{1}{n^2} \times n\sigma^2 = \frac{\sigma^2}{n}$$
On utilise $V(aX) = a^2 V(X)$ avec $a = \frac1n$ (d'où le $\frac1{n^2}$), puis l'indépendance pour séparer la somme, puis on additionne $n$ fois $\sigma^2$.

**b) Elle converge vers $\mu$** : c'est la **loi des grands nombres**.
- Loi faible : $\bar X \xrightarrow{P} \mu$ (en probabilité).
- Loi forte : $\bar X \xrightarrow{p.s.} \mu$ (presque sûrement).

**c) Sa loi est approximativement normale** : c'est le **théorème central limite**. Si les $X_i$ sont i.i.d. d'espérance $\mu$ et de variance $\sigma^2$ finie :
$$Z = \frac{\bar X - \mu}{\sigma}\sqrt n \xrightarrow{\mathcal L} \mathcal N(0,1)$$
En pratique, on l'applique dès que **$n > 30$**.

> [!important] Le point qui fait la différence
> Si $X$ est **déjà gaussien**, $\bar X \sim \mathcal N(\mu, \sigma^2/n)$ **exactement**, pour tout $n$. Le TCL ne sert alors à rien. Le TCL sert quand $X$ n'est **pas** gaussien et que $n$ est grand.

## 3. 📘 Notions de cours à connaître

### Lois usuelles

| Loi                                | Discrète : $P(X=k)$ · Continue : densité $f(x)$                                                        | $E(X)$         | $V(X)$               |
| ---------------------------------- | -------------------------------------------------------------------------- | -------------- | -------------------- |
| Bernoulli $\mathcal B(p)$          | $P(X=1)=p$                                                                 | $p$            | $p(1-p)$             |
| Binomiale $\mathcal B(n,p)$        | $\binom nk p^k(1-p)^{n-k}$                                                 | $np$           | $np(1-p)$            |
| Poisson $\mathcal P(\lambda)$      | $e^{-\lambda}\frac{\lambda^k}{k!}$                                         | $\lambda$      | $\lambda$            |
| Uniforme $\mathcal U[a,b]$         | $\frac1{b-a}$ sur $[a,b]$                                                  | $\frac{a+b}2$  | $\frac{(b-a)^2}{12}$ |
| Exponentielle $\mathcal E(\theta)$ | $\theta e^{-\theta x}$, $x>0$                                              | $\frac1\theta$ | $\frac1{\theta^2}$   |
| Normale $\mathcal N(\mu,\sigma^2)$ | $\frac{1}{\sigma\sqrt{2\pi}}e^{-\frac12\left(\frac{x-\mu}\sigma\right)^2}$ | $\mu$          | $\sigma^2$           |

> [!warning] Discret ou continu
> Les 3 premières lois sont **discrètes** : on donne $P(X = k)$, une vraie probabilité, et on **additionne**.
> Les 3 dernières sont **continues** : on donne une **densité** $f(x)$, qui n'est pas une probabilité. Pour toute valeur, $P(X = x) = 0$, et une probabilité s'obtient en **intégrant** : $P(a \le X \le b) = \int_a^b f(x)\,dx$. Donc pour une loi continue, $P(X < a) = P(X \le a)$.

### Fonctions de répartition $F(x) = P(X \le x)$

| Loi | $F(x)$ | Comment l'obtenir |
|---|---|---|
| Bernoulli $\mathcal B(p)$ | $0$ si $x < 0$ ; $\ 1-p$ si $0 \le x < 1$ ; $\ 1$ si $x \ge 1$ | somme des $P(X=k)$ pour $k \le x$ |
| Binomiale $\mathcal B(n,p)$ | $\displaystyle\sum_{k \le x} \binom nk p^k (1-p)^{n-k}$ | pas de formule simple : on somme (ou table) |
| Poisson $\mathcal P(\lambda)$ | $\displaystyle\sum_{k \le x} e^{-\lambda}\frac{\lambda^k}{k!}$ | pas de formule simple : on somme (ou table) |
| Uniforme $\mathcal U[a,b]$ | $0$ si $x < a$ ; $\ \dfrac{x-a}{b-a}$ si $a \le x \le b$ ; $\ 1$ si $x > b$ | $\int_a^x \frac{1}{b-a}\,dt$ |
| Exponentielle $\mathcal E(\theta)$ | $0$ si $x < 0$ ; $\ 1 - e^{-\theta x}$ si $x \ge 0$ | $\int_0^x \theta e^{-\theta t}\,dt$ |
| Normale $\mathcal N(\mu,\sigma^2)$ | $F_Z\!\left(\dfrac{x-\mu}{\sigma}\right)$ | pas de formule : on centre-réduit puis **table** de $\mathcal N(0,1)$ |

> [!tip] Les formules qui servent tout le temps
> - $P(X > x) = 1 - F(x)$
> - $P(a < X \le b) = F(b) - F(a)$
> - Loi normale centrée réduite : $F_Z(-z) = 1 - F_Z(z)$ (symétrie), et $P(-t \le Z \le t) = 2F_Z(t) - 1$
> - Exponentielle : $P(X > x) = e^{-\theta x}$, directement
>
> Pour une loi **discrète**, $F$ est en **escalier** (elle saute de $P(X=k)$ en chaque $k$), donc attention à $<$ ou $\le$. Pour une loi **continue**, $F$ est continue et $F'(x) = f(x)$ : la densité est la dérivée de la fonction de répartition.

Pour l'exponentielle, retiens aussi $F(x) = 1 - e^{-\theta x}$, donc $P(X > x) = e^{-\theta x}$, et la propriété **sans mémoire** : $P(X > s+t \mid X > s) = P(X > t)$.

### Les deux lois « statistiques »
- **Khi-deux** : si $X_1,\dots,X_n$ i.i.d. $\mathcal N(0,1)$, alors $\sum X_i^2 \sim \chi^2_n$. $E = n$, $V = 2n$. Toujours positive, non symétrique.
- **Student** : si $U \sim \mathcal N(0,1)$ et $V \sim \chi^2_n$ indépendantes, alors $\dfrac{U}{\sqrt{V/n}} \sim \mathcal T_n$. Symétrique, plus « étalée » que la normale. Quand $n$ est grand ($> 80$ environ), elle se confond avec $\mathcal N(0,1)$.

### Propriétés de l'espérance et de la variance
- $E(aX + bY) = aE(X) + bE(Y)$, toujours.
- $V(aX + b) = a^2 V(X)$ (la constante disparaît, le coefficient passe **au carré**).
- **Toujours** : $V(X+Y) = V(X) + V(Y) + 2\,\text{Cov}(X,Y)$ et $V(X-Y) = V(X) + V(Y) - 2\,\text{Cov}(X,Y)$.
  Si $X$ et $Y$ sont **indépendantes**, $\text{Cov}(X,Y) = 0$, donc $V(X \pm Y) = V(X) + V(Y)$ : les variances s'additionnent **même pour une différence**.
  Forme générale : $V(aX + bY) = a^2V(X) + b^2V(Y) + 2ab\,\text{Cov}(X,Y)$. Attention, $\text{Cov} = 0$ n'entraîne pas l'indépendance.
- $V(X) = E(X^2) - E(X)^2$.

### Inégalités
- **Markov** : $P(|X| \ge a) \le \dfrac{E|X|}{a}$.
- **Bienaymé-Tchebychev** : $P(|X - E(X)| \ge a) \le \dfrac{V(X)}{a^2}$. C'est elle qui démontre la loi faible des grands nombres.

### Les 4 convergences
| Convergence | Définition | Notation |
|---|---|---|
| presque sûre | $P(X_n \to X) = 1$ | $\xrightarrow{p.s.}$ |
| en moyenne quadratique | $E[(X_n - X)^2] \to 0$ | $\xrightarrow{m.q.}$ |
| en probabilité | $\forall \varepsilon,\ P(\lvert X_n - X\rvert \ge \varepsilon) \to 0$ | $\xrightarrow{P}$ |
| en loi | $F_n(x) \to F(x)$ aux points de continuité | $\xrightarrow{\mathcal L}$ |

Implications : **p.s. ⟹ proba** et **m.q. ⟹ proba**, puis **proba ⟹ loi**.

## 4. 🛠️ Méthodes à maîtriser

> [!example] Méthode A : calculer une probabilité avec une loi normale
> 1. Centrer-réduire : $P(X \le a) = P\left(Z \le \frac{a-\mu}{\sigma}\right) = F_Z\left(\frac{a-\mu}{\sigma}\right)$.
> 2. Lire $F_Z$ dans la table. Si l'argument est négatif : $F_Z(-z) = 1 - F_Z(z)$.

> [!example] Méthode B : trouver un $t$ tel que $P(-t \le Z \le t) = 1-\alpha$
> $P(-t \le Z \le t) = 2F_Z(t) - 1 = 1 - \alpha \iff F_Z(t) = 1 - \frac\alpha2$.
> À connaître par cœur : $\alpha = 10\% \to t = 1{,}645$ ; $\alpha = 5\% \to t = 1{,}96$ ; $\alpha = 2\% \to t = 2{,}326$ ; $\alpha = 1\% \to t = 2{,}576$.

> [!example] Méthode C : utiliser le TCL
> 1. Vérifier i.i.d. et $n > 30$.
> 2. Calculer $E(\bar X) = \mu$ et $V(\bar X) = \sigma^2/n$.
> 3. Écrire $Z = \frac{\bar X - \mu}{\sigma/\sqrt n} \approx \mathcal N(0,1)$ et appliquer la méthode A.

## 5. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD0 Ex1) : durée de vie d'un disque dur
La durée de vie $X$ (en années) suit une loi exponentielle de **moyenne 4**.
1. Fonction de répartition, $E(X)$, $\sigma$.
2. $P(X > 4)$ ?
3. $P(X \ge 6 \mid X > 5)$ ?
4. Période de garantie pour remplacer moins de 15 % des disques ?

> [!success]- Correction
> 1. Moyenne $\frac1\theta = 4$ donc $\theta = \frac14$. $F(x) = 1 - e^{-x/4}$ pour $x > 0$. $E(X) = 4$ et $\sigma = \frac1\theta = 4$ ans.
> 2. $P(X > 4) = e^{-4/4} = e^{-1} \approx \mathbf{0{,}368}$.
> 3. Sans mémoire : $P(X \ge 6 \mid X > 5) = P(X > 1) = e^{-1/4} \approx \mathbf{0{,}779}$. Le disque « ne vieillit pas ».
> 4. On veut $P(X \le g) \le 0{,}15$, soit $1 - e^{-g/4} \le 0{,}15 \iff g \le -4\ln(0{,}85) \approx \mathbf{0{,}65 \text{ an}}$, environ **7,8 mois**.
>
> **Méthode retenue** : $\theta$ se déduit de la moyenne, et l'astuce $P(X > x) = e^{-\theta x}$ évite d'intégrer.

### Exercice 2 (TD0 Ex2) : taux de cholestérol
Le taux suit une loi normale. 56 % des gens ont moins de 165 cg, 10 % plus de 180 cg. Combien de personnes soigner sur 10 000 si le seuil de traitement est 182 cg ?

> [!success]- Correction
> On a deux inconnues ($\mu$, $\sigma$) et deux équations :
> - $P(X < 165) = 0{,}56 \iff \frac{165 - \mu}{\sigma} = z_{0,56} = 0{,}151$
> - $P(X > 180) = 0{,}10 \iff \frac{180 - \mu}{\sigma} = z_{0,90} = 1{,}2816$
>
> Par soustraction : $\frac{15}{\sigma} = 1{,}1306$, donc $\sigma \approx 13{,}27$ et $\mu = 165 - 0{,}151 \times 13{,}27 \approx 163{,}0$.
>
> Puis $P(X > 182) = 1 - F_Z\left(\frac{182 - 163}{13{,}27}\right) = 1 - F_Z(1{,}43) \approx 0{,}076$, soit environ **760 personnes**.
>
> **Méthode retenue** : chaque pourcentage donne une équation en lisant la table **à l'envers** (on connaît la probabilité, on cherche le quantile).

### Exercice 3 (TD0 Ex4) : précision de 36 balances
$E(X_i) = 2$, $V(X_i) = \frac1{16}$, $n = 36$ mesures indépendantes.
1. $E(\bar X)$ et $V(\bar X)$ ?
2. Avec le TCL, probabilité que l'erreur $|\bar X - 2|$ soit inférieure à 0,01 ?

> [!success]- Correction
> 1. $E(\bar X) = 2$ et $V(\bar X) = \frac{1/16}{36} = \frac1{576}$, donc $\sigma_{\bar X} = \frac1{24}$.
> 2. $n = 36 > 30$ donc TCL : $Z = \frac{\bar X - 2}{1/24} \approx \mathcal N(0,1)$.
> $P(|\bar X - 2| < 0{,}01) = P(|Z| < 0{,}24) = 2F_Z(0{,}24) - 1 \approx \mathbf{0{,}19}$.
>
> **Interprétation** : seulement 19 % de chances d'avoir une erreur inférieure à 10 g. Il faudrait beaucoup plus de balances pour être précis à ce point.

## 6. 🔭 Synthèse

> [!question]- Questions pour se tester
> - Pourquoi $V(\bar X) = \sigma^2/n$ ? Quelle hypothèse sert ? *(indépendance)*
> - Quand peut-on dire que $\bar X$ suit une loi normale **exactement** ? Approximativement ? *(X gaussien / n > 30)*
> - Quelle convergence la LGN faible donne-t-elle ? *(en probabilité)*
> - Que vaut $t$ pour un niveau de confiance de 95 % ? de 99 % ?
> - Comment construit-on une loi de Student ?

> [!warning] Pièges classiques
> - Écrire $V(3\bar X) = 3V(\bar X)$ au lieu de $9V(\bar X)$.
> - Confondre la moyenne de l'exponentielle ($1/\theta$) avec son paramètre ($\theta$).
> - Utiliser le TCL avec $n < 30$ et une loi non gaussienne.
