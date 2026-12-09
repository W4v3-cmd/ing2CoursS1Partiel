---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 0
maîtrise: "à revoir"
tags:
  - fiche
  - ia
---
# 🧵 Intelligence Artificielle : le fil rouge
⬆️ [[Intelligence Artificielle]] · ➡️ [[IA - Ch0 Recherche dans un espace d'états|Ch0 Recherche]]

> [!abstract] Le cours en une phrase
> L'IA du semestre, c'est deux façons de faire décider une machine : **chercher** la meilleure suite de coups dans un graphe (A\*, MiniMax), ou **apprendre** une règle de décision à partir d'exemples étiquetés (Naive Bayes, arbres, forêts, réseaux de neurones).

## 1. 🗺️ Panorama : l'histoire du cours

| # | Chapitre | La question qu'on se pose | L'outil clé |
|---|---|---|---|
| 0 | [[IA - Ch0 Recherche dans un espace d'états\|Recherche]] | Quel chemin mène à la solution ? Quel coup jouer ? | $f = g + h$ (A\*), max / min (MiniMax), coupes α-β |
| 1 | [[IA - Ch1 Préparation des données et évaluation\|Données & évaluation]] | Comment préparer les données et juger un modèle ? | centrer-réduire, one-hot, matrice de confusion |
| 2 | [[IA - Ch2 Naive Bayes\|Naive Bayes]] | Quelle classe est la plus probable ? | Bayes + indépendance |
| 3 | [[IA - Ch3 Arbres de décision\|Arbres]] | Quel test sépare le mieux les classes ? | Gini, entropie, gain |
| 4 | [[IA - Ch4 Modèles ensemblistes\|Ensemblistes]] | Comment rendre un arbre stable et précis ? | bagging, boosting |
| 5 | [[IA - Ch5 Réseaux de neurones\|Réseaux de neurones]] | Comment apprendre une frontière non linéaire ? | neurone, softmax, rétropropagation |
| 6 | [[IA - Ch6 CNN\|CNN]] | Comment traiter des images sans exploser ? | convolution, pooling |

## 2. 🧵 Le fil rouge

> [!important] Partie « recherche » (Ch0) : tout repose sur une fonction d'évaluation
> A\* trie les états par $f = g + h$ ; MiniMax évalue les feuilles avec $h$. Tout l'art est dans **$h$** : elle doit être **admissible** (ne jamais surestimer) pour que A\* soit optimal, et la plus **informée** possible pour qu'il soit rapide.

> [!important] Partie « apprentissage » (Ch1 à Ch6) : la même chaîne pour tous les modèles
> 1. **Préparer** : nettoyer, centrer-réduire (sauf arbres et Naive Bayes), encoder les catégorielles. *(Ch1)*
> 2. **Découper** : apprentissage (paramètres), validation (hyperparamètres), test (performance). *(Ch1)*
> 3. **Apprendre** une règle :
>    - estimer $P(Y \mid X)$ → Naive Bayes *(Ch2)* ;
>    - découper l'espace variable par variable → arbres, forêts, boosting *(Ch3, Ch4)* ;
>    - seuiller une fonction des variables → réseaux de neurones, CNN *(Ch5, Ch6)*.
> 4. **Évaluer** sur le test : matrice de confusion, accuracy, précision, rappel. *(Ch1)*
> 5. **Surveiller le sur-apprentissage** : élagage (arbre), arrêt précoce (boosting), weight decay et dropout (réseaux).

## 3. 🔭 Synthèse : ce qui tombe à l'examen

J'ai résolu les **2 annales** disponibles : [[CyTech/Ing2/S1/IA/Examens/2024-2025 - Examen IA Théorie et algorithmes.pdf|examen du 11/12/2024]] et [[CyTech/Ing2/S1/IA/Examens/IA-Rattrapage-25-26.pdf|rattrapage du 02/06/2026]]. Format : **2 h, 4 exercices, aucun document, calculatrice standard** (aucune machine au rattrapage).

| Exercice type | Fréquence | Fiche |
|---|---|---|
| **A\*** : états, nombre de coups, heuristique admissible (preuve), déroulé | **2 / 2** | [[IA - Ch0 Recherche dans un espace d'états\|Ch0]] |
| **MiniMax / Alpha-Beta** sur un jeu (allumettes, Chomp) : états, arbre, valeur de la racine | **2 / 2** | [[IA - Ch0 Recherche dans un espace d'états\|Ch0]] |
| **Arbre de décision** : Gini racine, gain, lecture d'un arbre sklearn, prédiction, élagage | **2 / 2** | [[IA - Ch3 Arbres de décision\|Ch3]] |
| **Réseau de neurones** : architecture (activations, sorties, nombre de poids) ou mise à jour d'un neurone | **2 / 2** | [[IA - Ch5 Réseaux de neurones\|Ch5]] |
| **Naive Bayes** discret, en 4 questions | 1 / 2 | [[IA - Ch2 Naive Bayes\|Ch2]] |
| Matrice de confusion, précision, taux d'erreur | 1 / 2 (dans l'exercice d'arbre) | [[IA - Ch1 Préparation des données et évaluation\|Ch1]] |
| Forêts, boosting, CNN | 0 / 2 | [[IA - Ch4 Modèles ensemblistes\|Ch4]], [[IA - Ch6 CNN\|Ch6]] |

> [!warning] Ce que les annales ne disent pas
> Les slides CNN sont **nouvelles cette année** (2026-2027) et les ensemblistes viennent d'un autre cours (Ing2 MD). Ils sont au programme : ne fais pas l'impasse, mais révise-les **en dernier**, en visant les calculs courts (taille de sortie, paramètres, AdaBoost) et les questions de cours.

### Plan de révision conseillé (examen la semaine prochaine)
1. **Ch0** : A\* et MiniMax rapportent la moitié des points. Refais sans regarder le monde des blocs, le drone, le fan-tan et l'arbre Alpha-Beta.
2. **Ch3** : Gini et gain jusqu'à les faire en 2 minutes ; refais l'exercice premium du rattrapage.
3. **Ch5** : apprends le tableau sortie / activation et la formule du nombre de poids ; refais le neurone Heaviside.
4. **Ch2** : la méthode en 4 étapes, et le lissage.
5. **Ch1** : matrice de confusion, précision / rappel.
6. **Ch6 puis Ch4** : formules et questions de cours.
7. Pour finir, l'[[CyTech/Ing2/S1/IA/Examens/2024-2025 - Examen IA Théorie et algorithmes.pdf|examen 2024]] en 2 h chrono, puis le [[CyTech/Ing2/S1/IA/Examens/IA-Rattrapage-25-26.pdf|rattrapage]]. Les corrigés sont dans les fiches (callouts repliés « Exercices d'annales »).

## 📚 Toutes les fiches
1. [[IA - Ch0 Recherche dans un espace d'états]]
2. [[IA - Ch1 Préparation des données et évaluation]]
3. [[IA - Ch2 Naive Bayes]]
4. [[IA - Ch3 Arbres de décision]]
5. [[IA - Ch4 Modèles ensemblistes]]
6. [[IA - Ch5 Réseaux de neurones]]
7. [[IA - Ch6 CNN]]
