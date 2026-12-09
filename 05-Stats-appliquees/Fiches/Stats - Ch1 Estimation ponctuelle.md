---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 1
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch1 · Estimation ponctuelle et construction d'estimateurs
⬅️ [[Stats - Ch0 Rappels proba et convergences|Ch0]] · ⬆️ [[Stats - 00 Fil rouge|Fil rouge]] · ➡️ [[Stats - Ch2 Intervalles de confiance|Ch2 IDC]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Estimation-ponctuelle-slides-sans-transition26-27.pdf|Slides estimation]] · [[CyTech/Ing2/S1/StatsAppliquees/Cours/Construction-estimateurs-Slides-ING2-26-27-sans-transition.pdf|Slides construction]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD1-SI-26-27.pdf|TD1]] · [[CyTech/Ing2/S1/StatsAppliquees/TD/ExosEstim26.pdf|Exos Estim]]

> [!tip] Rentabilité : maximale
> Un exercice « estimateur » tombe dans **les 6 annales sur 6**, toujours avec la même trame. C'est la méthode à automatiser en priorité.

## 1. 🗺️ Panorama

On connaît la **forme** de la loi de $X$ (exponentielle, normale, densité donnée…), mais elle dépend d'un paramètre $\theta$ inconnu. On veut approcher $\theta$ à partir de l'échantillon.

- Un **estimateur** $T_n = T(X_1,\dots,X_n)$ est une **variable aléatoire** (il change d'un échantillon à l'autre).
- Une **estimation** est la valeur numérique qu'il prend sur l'échantillon observé.

Le chapitre répond à deux questions : *comment juger si un estimateur est bon ?* (biais, risque quadratique, convergence) et *comment en fabriquer un ?* (moments, maximum de vraisemblance).

## 2. 🧵 Fil rouge : l'exercice type, en 5 étapes

Presque tous les exercices d'examen suivent ce schéma. Apprends-le comme une recette.

> [!example] La recette de l'exercice « estimateur »
> **Étape 0. Calculer $E(X)$ et $V(X)$** si on te le demande : $E(X) = \int x f(x)\,dx$, $E(X^2) = \int x^2 f(x)\,dx$, puis $V(X) = E(X^2) - E(X)^2$.
>
> **Étape 1. Biais.** $b(T) = E(T) - \theta$. Pour $T = \bar X$ : $E(\bar X) = E(X)$. Si $E(X) = c\,\theta$, le biais vaut $(c-1)\theta \ne 0$.
>
> **Étape 2. Débiaiser.** Si $E(\bar X) = c\,\theta$, on prend $T' = \frac1c \bar X$, et alors $E(T') = \theta$. Plus généralement, si $E(\bar X) = a\theta + b$, on inverse : $T' = \frac{\bar X - b}{a}$.
>
> **Étape 3. Convergence en probabilité.** Par la **loi des grands nombres**, $\bar X \xrightarrow{P} E(X)$. Une fonction continue conserve la convergence, donc $T' = g(\bar X) \xrightarrow{P} g(E(X)) = \theta$.
>
> **Étape 4. Risque quadratique.** $R_\theta(T) = V(T) + b(T)^2$. Si $T'$ est sans biais : $R_\theta(T') = V(T') = \frac1{c^2} V(\bar X) = \frac{V(X)}{c^2\, n}$.
>
> **Étape 5. Convergence en moyenne quadratique.** Si $R_\theta(T') \to 0$ quand $n \to \infty$, alors $T'$ converge en m.q. vers $\theta$.

C'est exactement l'exercice 2 de l'examen 2025-26 (loi de Pareto), l'exercice 2 de déc. 2022, celui de déc. 2023, etc.

## 3. 📘 Notions de cours à connaître

### Les qualités d'un estimateur
| Qualité | Définition | Ce qu'il faut vérifier |
|---|---|---|
| **Sans biais** | $E(T_n) = \theta$ | erreur nulle « en moyenne » |
| **Asymptotiquement sans biais** | $b(T_n) \to 0$ | |
| **Risque quadratique** | $R_\theta(T_n) = E[(T_n - \theta)^2] = V(T_n) + b(T_n)^2$ | à minimiser |
| **Convergent** (en m.q.) | $R_\theta(T_n) \to 0$ | |
| **Plus efficace** | entre deux sans biais, celui de plus petite variance | |

> [!info] Biaisé mais meilleur ?
> Oui, c'est possible (question de cours du rattrapage 24-25) : un estimateur biaisé peut avoir un **risque quadratique plus petit** qu'un estimateur sans biais. Le critère final, c'est le risque quadratique.

### Les estimateurs usuels
| Paramètre | Estimateur | Biais | Risque quadratique |
|---|---|---|---|
| $p$ (proportion) | $F_n = \bar X$ | sans biais | $\frac{p(1-p)}{n}$ |
| $\mu$ (moyenne) | $\bar X$ | sans biais | $\frac{\sigma^2}{n}$ |
| $\sigma^2$ (variance) | $S^2 = \frac1n\sum (X_i - \bar X)^2$ | **biaisé** : $E(S^2) = \frac{n-1}{n}\sigma^2$ | |
| $\sigma^2$ (variance) | $S^{*2} = \frac1{n-1}\sum (X_i - \bar X)^2 = \frac{n}{n-1}S^2$ | **sans biais** | |

> [!example]- Démonstration (déjà demandée à l'examen) : $E(S^2) = \frac{n-1}{n}\sigma^2$
> On écrit $S^2 = \frac1n \sum X_i^2 - \bar X^2$. Donc
> $$E(S^2) = \frac1n \sum E(X_i^2) - E(\bar X^2)$$
> Or $E(X_i^2) = V(X_i) + E(X_i)^2 = \sigma^2 + \mu^2$ et $E(\bar X^2) = V(\bar X) + E(\bar X)^2 = \frac{\sigma^2}{n} + \mu^2$.
> $$E(S^2) = \sigma^2 + \mu^2 - \frac{\sigma^2}{n} - \mu^2 = \frac{n-1}{n}\sigma^2 \ne \sigma^2$$

### Construire un estimateur
**Méthode des moments.** On exprime $\theta$ en fonction des moments théoriques $m_k = E(X^k)$, puis on remplace chaque $m_k$ par le moment empirique $M_k = \frac1n\sum X_i^k$. Exemple : pour $\mathcal N(\mu,\sigma^2)$, on retrouve $\hat\mu = \bar X$ et $\hat\sigma^2 = M_2 - M_1^2 = S^2$.

**Maximum de vraisemblance (EMV).**
1. Vraisemblance : $L(\theta) = \prod_{i=1}^n f_\theta(x_i)$ (ou $\prod P_\theta(X = x_i)$ dans le cas discret).
2. Log-vraisemblance : $\ell(\theta) = \ln L(\theta)$ (les produits deviennent des sommes).
3. Résoudre $\ell'(\theta) = 0$, vérifier $\ell''(\theta) < 0$.

> [!example]- Exemple d'EMV : loi exponentielle
> $L(\theta) = \theta^n e^{-\theta\sum x_i}$, donc $\ell(\theta) = n\ln\theta - \theta\sum x_i$.
> $\ell'(\theta) = \frac n\theta - \sum x_i = 0 \iff \theta = \frac{n}{\sum x_i} = \frac1{\bar x}$.
> $\ell''(\theta) = -\frac{n}{\theta^2} < 0$ : c'est bien un maximum. EMV : $\hat\theta = \frac1{\bar X}$.
> Remarque : cet EMV est **biaisé** (voir l'exercice 3 ci-dessous). Un EMV peut être biaisé.

**Information de Fisher et borne de Cramér-Rao.** $I_n(\theta) = E\left[\left(\frac{\partial \ell}{\partial\theta}\right)^2\right] = n I_1(\theta)$. Pour tout estimateur sans biais (si le support ne dépend pas de $\theta$) : $V(T) \ge \frac1{I_n(\theta)}$. En cas d'égalité, l'estimateur est **efficace**.

## 4. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD1 Ex3) : la trame type
$X$ de densité $f(x,\theta) = \frac2\theta\left(1 - \frac x\theta\right)$ sur $[0,\theta]$. On donne $E(X) = \frac\theta3$ et $V(X) = \frac{\theta^2}{18}$. Estimateur $T_n = \bar X$.
1. Biais de $T_n$ ? Peut-on l'éliminer ?
2. Convergence en probabilité de l'estimateur modifié.
3. Risque quadratique et convergence en m.q.

> [!success]- Correction
> 1. $E(T_n) = E(X) = \frac\theta3$, donc $b(T_n) = \frac\theta3 - \theta = -\frac{2\theta}3 \ne 0$ : **biaisé**. On le corrige avec $T'_n = 3\bar X$ : $E(T'_n) = 3 \times \frac\theta3 = \theta$, **sans biais**.
> 2. LGN : $\bar X \xrightarrow{P} E(X) = \frac\theta3$. La fonction $x \mapsto 3x$ est continue, donc $T'_n = 3\bar X \xrightarrow{P} \theta$.
> 3. Sans biais, donc $R_\theta(T'_n) = V(3\bar X) = 9\,V(\bar X) = 9 \times \frac{\theta^2}{18n} = \frac{\theta^2}{2n} \xrightarrow[n\to\infty]{} 0$. Donc $T'_n$ **converge en moyenne quadratique** vers $\theta$.
>
> **Méthode retenue** : biais → coefficient correcteur → LGN → $V(a\bar X) = a^2 V(X)/n$ → limite.

### Exercice 2 (TD1 Ex2) : comparer des estimateurs
Deux médecins examinent $n_1 = 40$ et $n_2 = 60$ personnes. Proportions observées $X_1$ et $X_2$.
1. $X_1$, $X_2$ sont-ils sans biais ? indépendants ?
2. Même question pour $T_3 = \frac{X_1 + X_2}2$ et $T_4 = \frac{2X_1 + 3X_2}5$.
3. Lequel des 4 a le plus faible risque quadratique ?
4. Médecin 1 : 25 atteints sur 40. Médecin 2 : 38 sur 60. Meilleure estimation de $p$ ?

> [!success]- Correction
> 1. Ce sont des fréquences empiriques : $E(X_1) = E(X_2) = p$, **sans biais**. Les deux échantillons sont tirés indépendamment, donc $X_1$ et $X_2$ sont **indépendants**. On a $V(X_1) = \frac{p(1-p)}{40}$ et $V(X_2) = \frac{p(1-p)}{60}$.
> 2. Par linéarité, $E(T_3) = \frac{p+p}2 = p$ et $E(T_4) = \frac{2p + 3p}5 = p$ : **tous les deux sans biais**.
> 3. Tous sans biais, donc on compare les variances (on note $q = 1-p$) :
>    - $V(T_3) = \frac14\left(\frac{pq}{40} + \frac{pq}{60}\right) = \frac{pq}{96}$
>    - $V(T_4) = \frac1{25}\left(4\frac{pq}{40} + 9\frac{pq}{60}\right) = \frac{pq}{100}$
>
>    Classement : $\frac{pq}{100} < \frac{pq}{96} < \frac{pq}{60} < \frac{pq}{40}$. **$T_4$ est le meilleur.**
> 4. $T_4 = \frac{2X_1 + 3X_2}{5} = \frac{40X_1 + 60X_2}{100}$ : c'est la proportion calculée sur les 100 personnes réunies. Estimation : $\frac{25 + 38}{100} = \mathbf{0{,}63}$.
>
> **Méthode retenue** : pour comparer des estimateurs sans biais, on compare leurs variances. Pondérer par la taille des échantillons est toujours optimal.

### Exercice 3 (Exos Estim Ex4) : estimateur de $\theta$ pour une exponentielle
$X \sim \mathcal E(\theta)$, $E(X) = \frac1\theta$, $V(X) = \frac1{\theta^2}$. On donne $E\left(\frac1{\bar X}\right) = \frac{n\theta}{n-1}$ et $E\left(\frac1{\bar X^2}\right) = \frac{n^2\theta^2}{(n-1)(n-2)}$.
1. Montrer que $\bar X$ est sans biais pour $\frac1\theta$. En déduire un estimateur sans biais $T_n$ de $\theta$.
2. Convergence en probabilité de $T_n$.
3. Risque quadratique et convergence en m.q.

> [!success]- Correction
> 1. $E(\bar X) = E(X) = \frac1\theta$ : sans biais pour $\frac1\theta$. Le réflexe naïf $\frac1{\bar X}$ est **biaisé**, car $E\left(\frac1{\bar X}\right) = \frac{n}{n-1}\theta \ne \theta$. On corrige : $T_n = \frac{n-1}{n}\cdot\frac1{\bar X}$, et alors $E(T_n) = \theta$.
> 2. LGN : $\bar X \xrightarrow{P} \frac1\theta$. La fonction $x \mapsto \frac1x$ est continue en $\frac1\theta > 0$, donc $\frac1{\bar X} \xrightarrow{P} \theta$. Comme $\frac{n-1}{n} \to 1$, $T_n \xrightarrow{P} \theta$.
> 3. $R_\theta(T_n) = V(T_n) = E(T_n^2) - \theta^2 = \frac{(n-1)^2}{n^2}\cdot\frac{n^2\theta^2}{(n-1)(n-2)} - \theta^2 = \frac{(n-1)\theta^2}{n-2} - \theta^2 = \frac{\theta^2}{n-2} \to 0$. **Convergence en m.q.**
>
> **Méthode retenue** : $E\left(\frac1{\bar X}\right) \ne \frac1{E(\bar X)}$. Quand l'estimateur n'est pas linéaire en $\bar X$, on passe par $E(T^2)$ pour la variance.

## 5. 🔭 Synthèse

> [!question]- Questions de cours (tombées aux examens)
> - Donner un estimateur biaisé et un sans biais, en précisant le paramètre. *($S^2$ pour $\sigma^2$ / $\bar X$ pour $\mu$)*
> - Que peut signifier « $T_n$ est convergent » ? *(convergence en proba, p.s. ou m.q. vers la constante $\theta$)*
> - Avec quel outil montre-t-on la convergence en proba ? en m.q. ? *(LGN / $R_\theta \to 0$)*
> - Un estimateur biaisé peut-il être préféré ? *(oui si son risque quadratique est plus petit)*
> - Écrire la décomposition du risque quadratique.

> [!warning] Pièges classiques
> - Oublier le **carré** : $V(a\bar X) = a^2 V(\bar X)$.
> - Oublier que $V(\bar X) = V(X)/n$ et écrire $V(X)$.
> - Pour comparer deux estimateurs **biaisés**, comparer les variances ne suffit pas : il faut $V + b^2$.
> - Un moment infini (comme $E(X^4) = +\infty$ pour la loi de Pareto de l'examen 25-26) empêche de calculer le risque quadratique : on ne peut pas garantir la qualité de l'estimateur.
> - Avec $T_2 = \max(X_i)$ (rattrapage 2024), le biais $\to 0$ et le risque est en $\frac1{n^2}$ : il converge **plus vite** qu'un estimateur en $\frac1n$.
