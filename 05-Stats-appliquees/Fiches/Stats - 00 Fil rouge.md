---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 0
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# 🧵 Stats inférentielles : le fil rouge
⬆️ [[Statistiques appliquées & modélisation]] · ➡️ [[Stats - Ch0 Rappels proba et convergences|Ch0 Rappels]]

> [!abstract] Le cours en une phrase
> On n'observe qu'un **échantillon**, et on veut dire quelque chose de fiable sur la **population** entière : donner une valeur (estimation), un encadrement (intervalle de confiance) ou trancher entre deux hypothèses (test).

## 1. 🗺️ Panorama : l'histoire du cours

Tout le semestre raconte une seule histoire, en 6 épisodes :

| # | Chapitre | La question qu'on se pose | L'outil clé |
|---|---|---|---|
| 0 | [[Stats - Ch0 Rappels proba et convergences\|Rappels]] | Comment se comporte $\bar X$ quand $n$ grandit ? | LGN, TCL, lois $\chi^2$ et Student |
| 1 | [[Stats - Ch1 Estimation ponctuelle\|Estimation ponctuelle]] | Quelle valeur donner à $\theta$, et est-ce une bonne valeur ? | biais, risque quadratique, convergence |
| 2 | [[Stats - Ch2 Intervalles de confiance\|Intervalles de confiance]] | Entre quelles bornes se trouve $\theta$, à 95 % ? | une statistique de loi connue (le « pivot ») |
| 3 | [[Stats - Ch3 Tests statistiques\|Tests]] | $H_0$ ou $H_1$ ? Avec quel risque de me tromper ? | région critique, $\alpha$, $\beta$, p-valeur |
| 4 | [[Stats - Ch4 Comparaison des échantillons\|Comparaison d'échantillons]] | Deux (ou $k$) échantillons viennent-ils de la même population ? | $\bar X - \bar Y$, Fisher, ANOVA |
| 5 | [[Stats - Ch5 Khi-deux\|Khi-deux]] | Les données suivent-elles cette loi ? Deux variables sont-elles liées ? | distance du $\chi^2$ |
| 6 | [[Stats - Ch6 Régression linéaire\|Régression linéaire]] | Peut-on expliquer $Y$ par $X_1, \dots, X_p$ ? | moindres carrés, $R^2$, tests $t$ et $F$ |

## 2. 🧵 Le fil rouge : la loi de l'estimateur

Si tu ne retiens qu'une idée du semestre, c'est celle-là :

> [!important] Tout repose sur une seule chose
> **Connaître la loi de l'estimateur.** Dès que tu sais quelle loi suit $\bar X$ (ou $F_n$, ou $S^{*2}$), tu peux tout faire : calculer un biais, construire un IDC, fixer le seuil d'un test, calculer une p-valeur.

La chaîne logique, que tu retrouveras dans chaque exercice :

1. **Modéliser** : la grandeur étudiée est une v.a. $X$, l'échantillon $X_1, \dots, X_n$ est i.i.d. de même loi que $X$.
2. **Estimer** : on choisit un estimateur $T$ du paramètre ($\bar X$ pour $\mu$, $F_n$ pour $p$, $S^{*2}$ pour $\sigma^2$). *(Ch1)*
3. **Trouver sa loi**, en se ramenant à une loi tabulée : c'est le **pivot**. *(Ch0)*
4. **Utiliser la table** de cette loi pour obtenir un $t$ :
   - IDC : $P(-t \le \text{pivot} \le t) = 1-\alpha$ *(Ch2)*
   - Test : $P_{H_0}(T \in W) = \alpha$ *(Ch3)*
5. **Conclure en français**, dans le contexte de l'énoncé.

Les chapitres 4, 5 et 6 appliquent cette même chaîne à des situations plus riches.

### Le tableau qu'il faut savoir par cœur : quel pivot ?

| Paramètre | Situation | Pivot | Loi |
|---|---|---|---|
| $\mu$ | $X$ gaussien, $\sigma$ **connu** (tout $n$) | $Z = \dfrac{\bar X - \mu}{\sigma}\sqrt n$ | $\mathcal N(0,1)$ |
| $\mu$ | $X$ gaussien, $\sigma$ **inconnu** (tout $n$) | $T = \dfrac{\bar X - \mu}{S^*}\sqrt n$ | Student $\mathcal T_{n-1}$ |
| $\mu$ | $X$ quelconque, $n \ge 30$ (TCL) | $Z = \dfrac{\bar X - \mu}{\sigma \text{ ou } s^*}\sqrt n$ | $\mathcal N(0,1)$ (approx.) |
| $\mu$ | $X$ quelconque, $n < 30$ | rien ne marche | ❌ |
| $p$ | $n \ge 30$ (TCL) | $Z = \dfrac{F_n - p}{\sqrt{p(1-p)}}\sqrt n$ | $\mathcal N(0,1)$ (approx.) |
| $\sigma^2$ | $X$ gaussien, $\mu$ inconnu | $(n-1)\dfrac{S^{*2}}{\sigma^2}$ | $\chi^2_{n-1}$ |
| $\sigma^2$ | $X$ gaussien, $\mu$ connu | $n\dfrac{V_1}{\sigma^2}$ | $\chi^2_{n}$ |

> [!tip] Le réflexe à l'examen
> Avant tout calcul, pose-toi 3 questions : *Le paramètre est-il une moyenne, une proportion ou une variance ? $X$ est-il gaussien ? $\sigma$ est-il connu ?* Les réponses te donnent la ligne du tableau, donc la table à ouvrir.

## 3. 🔭 Synthèse : ce qui tombe à l'examen

J'ai épluché les **6 sujets corrigés** disponibles (déc. 2022 → déc. 2025, sessions 1 et rattrapages). Le format est d'une régularité remarquable :

| Exercice type | Fréquence | Fiche |
|---|---|---|
| Questions de cours (3-4 questions courtes) | 5 sujets / 6 | toutes |
| Estimateur : biais, débiaiser, convergence en proba, risque quadratique | **6 / 6** | [[Stats - Ch1 Estimation ponctuelle\|Ch1]] |
| IDC d'une moyenne ou d'une proportion, taille d'échantillon | **6 / 6** | [[Stats - Ch2 Intervalles de confiance\|Ch2]] |
| Test sur une moyenne : $H_0/H_1$, risques, $W$, seuil, $\beta$, p-valeur | **6 / 6** | [[Stats - Ch3 Tests statistiques\|Ch3]] |
| Khi-deux (adéquation ou indépendance) | 4 / 6 | [[Stats - Ch5 Khi-deux\|Ch5]] |
| Comparaison de deux moyennes | 1 / 6 | [[Stats - Ch4 Comparaison des échantillons\|Ch4]] |
| Régression linéaire | 0 / 6 | [[Stats - Ch6 Régression linéaire\|Ch6]] |

> [!warning] À propos de la régression
> Elle n'apparaît dans **aucune** des 6 annales, mais elle fait partie des slides et des TD de cette année. Ne fais pas l'impasse : c'est surtout de la **lecture de sortie R**, donc rapide à apprendre.

**Conditions de l'examen 2025-26** : 2 h, 4 pages manuscrites autorisées, calculatrice non programmable, tables fournies. Tes 4 pages devraient contenir le tableau des pivots ci-dessus, la méthode en 7 étapes des tests ([[Stats - Ch3 Tests statistiques|Ch3]]) et les formules du khi-deux.

### Plan de révision conseillé
1. **Ch0 + Ch1** ensemble : l'exercice « estimateur » rapporte des points à coup sûr et la méthode est toujours la même.
2. **Ch2** : maîtriser le tableau des pivots.
3. **Ch3** : refaire au moins 2 tests complets sans regarder (c'est le plus gros exercice).
4. **Ch5** : très mécanique, rentable.
5. **Ch4 puis Ch6** : variantes de ce qui précède.
6. Pour finir, un sujet complet en 2 h chrono : [[CyTech/Ing2/S1/StatsAppliquees/Examens/25-26-Exam-Stats-GSI-Session1.pdf|Examen 2025-26]], puis le [[CyTech/Ing2/S1/StatsAppliquees/Corrigés/Corrige Exam Stats 25-26.pdf|corrigé]].

## 📚 Toutes les fiches
1. [[Stats - Ch0 Rappels proba et convergences]]
2. [[Stats - Ch1 Estimation ponctuelle]]
3. [[Stats - Ch2 Intervalles de confiance]]
4. [[Stats - Ch3 Tests statistiques]]
5. [[Stats - Ch4 Comparaison des échantillons]]
6. [[Stats - Ch5 Khi-deux]]
7. [[Stats - Ch6 Régression linéaire]]

📎 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Tables-statistiques.pdf|Tables statistiques]] · [[CyTech/Ing2/S1/StatsAppliquees/Cours/Recapitulatif-IDC-moyenne.pdf|Récapitulatif IDC moyenne]]
