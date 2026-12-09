---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 0
maîtrise: "à revoir"
tags:
  - fiche
  - ia
---
# Ch0 · Introduction à l'IA : recherche dans un espace d'états
⬆️ [[IA - 00 Fil rouge|Fil rouge]] · ➡️ [[IA - Ch1 Préparation des données et évaluation|Ch1 Données & évaluation]]

📘 [[CyTech/Ing2/S1/IA/Introduction à l'intelligence artificielle.pdf|Slides Introduction à l'IA]] (Le Nir, Forest)

> [!tip] Rentabilité : maximale (2 exercices sur 4 dans chaque annale)
> Les deux annales ([[CyTech/Ing2/S1/IA/Examens/2024-2025 - Examen IA Théorie et algorithmes.pdf|déc. 2024]] et [[CyTech/Ing2/S1/IA/Examens/IA-Rattrapage-25-26.pdf|rattrapage juin 2026]]) ont **un exercice A\*** et **un exercice MiniMax / Alpha-Beta**. Il faut savoir : modéliser les états, compter les coups, **prouver qu'une heuristique est admissible**, dérouler A\*, construire un arbre de jeu et le remonter avec MiniMax. L'historique (Turing 1950, Dartmouth 1956, Deep Blue 1997, AlphaGo 2016…) n'est jamais tombé.

## 1. 🗺️ Panorama

Un **espace d'états** est un graphe : les nœuds sont les configurations du problème, les arêtes sont les coups permis. Résoudre le problème revient à **chercher un chemin** de l'état initial à un état solution.

| Problème | Structure de données | Voisinage |
|---|---|---|
| Blocs (robotique) | liste de piles | déplacer le sommet d'une pile |
| Taquin 3×3 | positions de (vide, 1, …, 8) | échanger le vide avec une case voisine (distance de Manhattan 1) |

Deux familles dans le cours :
- **Jeux à un joueur** (taquin, Hanoï, Rubik's cube) : parcours en profondeur, en largeur, profondeur itérative, Dijkstra, **A\***.
- **Jeux à deux joueurs** (morpion, puissance 4, échecs) : graphes alternés, **MiniMax** et **Alpha-Beta**.

## 2. 🧵 Fil rouge : de la largeur à A\*

> [!important] Chaque algorithme généralise le précédent
> - **Largeur d'abord** : toutes les arêtes coûtent pareil.
> - **Dijkstra** : arêtes de poids différents ; on développe le nœud de plus petit $g(E)$ = coût déjà parcouru.
> - **A\*** : on ajoute une estimation $h(E)$ de ce qui reste ; on développe le nœud de plus petit $f(E) = g(E) + h(E)$.

### Parcours aveugles
- **Profondeur d'abord** : on descend une branche jusqu'au bout (détecter les cycles, ou borner la profondeur).
- **Largeur d'abord** : on développe niveau par niveau ; trouve le chemin le plus court en nombre de coups.
- **Profondeur itérative** : profondeur bornée à 1, puis 2, puis 3… (mémoire de la profondeur, optimalité de la largeur).

### A\* (best-first, séparation et évaluation)
On garde une **file à voir** triée par $f$ croissant et une **liste des vus**. À chaque tour :
1. on retire le premier état $E$ de la file (plus petit $f$), on le met dans les vus ;
2. pour chaque successeur $F$ : si $F$ est nouveau, ou si on a trouvé un chemin moins cher ($g(F) > g(E) + k(E,F)$), on pose $g(F) = g(E) + k(E,F)$, $f(F) = g(F) + h(F)$, $\text{père}(F) = E$ et on insère $F$ dans la file ;
3. on s'arrête quand $E$ est une solution, puis on remonte les pères pour obtenir le chemin.

> [!warning] Coquille dans le pseudo-code des slides
> La slide 21 écrit `f(F) := g(E)+h(F)`. Il faut lire $f(F) = g(F) + h(F)$, avec le $g(F)$ qu'on vient de calculer.

**Heuristique admissible** : $h$ ne surestime jamais la distance restante ($h \le h^*$). Avec une heuristique admissible, A\* trouve **toujours le chemin optimal**, et aucun algorithme utilisant la même $h$ ne le fait en moins d'étapes.

Heuristiques du taquin (toutes deux admissibles) :
- **Hamming** : nombre de tuiles mal placées (on ne compte pas le vide).
- **Manhattan** : somme, pour chaque tuile, de $|\Delta \text{ligne}| + |\Delta \text{colonne}|$ jusqu'à sa place. Manhattan $\ge$ Hamming, donc elle est plus informée et A\* développe moins de nœuds.

## 3. ♟️ Jeux à deux joueurs

### MiniMax
1. On fixe une profondeur maximale et on construit l'arbre alterné jusqu'à cette profondeur.
2. On évalue les feuilles avec l'heuristique $h$ (du point de vue du joueur A, celui qui commence).
3. On remonte : un nœud **MAX** (tour de A) prend le **max** de ses fils, un nœud **MIN** prend le **min**.

### Alpha-Beta
Même résultat que MiniMax, mais on évite d'explorer des branches inutiles.
- $\alpha$ = meilleure valeur **garantie à MAX** jusqu'ici (borne basse).
- $\beta$ = meilleure valeur **garantie à MIN** jusqu'ici (borne haute).
- Dès que $\alpha \ge \beta$, on **coupe** les fils restants du nœud.

> [!example] La règle à appliquer à la main
> - Sous un nœud **MIN** : dès qu'un fils renvoie une valeur $\le \alpha$ (ce que MAX a déjà ailleurs), on coupe les autres fils. C'est une **coupe α**.
> - Sous un nœud **MAX** : dès qu'un fils renvoie une valeur $\ge \beta$, on coupe. C'est une **coupe β**.
> - On transmet $\alpha$ et $\beta$ **vers le bas** ; on remonte des valeurs **vers le haut**.

L'ordre des fils compte : si les meilleurs coups sont explorés en premier, on coupe beaucoup plus.

## 4. ✏️ Exercices des slides (corrigés)

### Exercice 1 : compter les nœuds (slide 19)
Arbre d'arité $b$, solution à la profondeur $d$.

> [!info] Hypothèses implicites de la slide (à poser sur ta copie)
> - L'arbre est **complet** : chaque nœud a exactement $b$ fils, jusqu'à la profondeur $d$, et on ne descend pas plus bas que $d$.
> - La racine est à la profondeur 0 et **compte** comme un nœud généré.
> - Il y a **une seule** solution, c'est une feuille à la profondeur $d$, et on s'arrête dès qu'on l'atteint.
> - « Générés » = nœuds atteints par le parcours. Pire cas : la solution est le dernier nœud atteint. Meilleur cas : c'est le premier nœud de profondeur $d$ atteint.

1. Pour $b = 2$, $d = 3$ : nombre de nœuds générés dans le pire des cas en largeur et en profondeur ?
2. Expression récursive de $N(b,d)$ (profondeur d'abord) en fonction de $N(b,d-1)$.
3. Comparer largeur et profondeur dans le meilleur et le pire des cas.

> [!tip] Méthode : compter les nœuds d'un arbre complet
> **Niveau par niveau.** La racine est seule au niveau 0. Chaque nœud a $b$ fils, donc on multiplie par $b$ à chaque niveau : le niveau $k$ contient $b^k$ nœuds.
>
> **Total des niveaux 0 à $d$** : $1 + b + b^2 + \dots + b^d$, une somme géométrique. Pour la calculer, on pose $S = 1 + b + \dots + b^d$. Alors $bS = b + b^2 + \dots + b^{d+1}$. Dans $bS - S$, tous les termes s'annulent sauf $b^{d+1}$ et $1$ :
> $$bS - S = b^{d+1} - 1 \quad\Rightarrow\quad S = \frac{b^{d+1}-1}{b-1}$$
> Vérification rapide : $b = 2$, $d = 3$ : $1 + 2 + 4 + 8 = 15 = \frac{2^4 - 1}{1}$ ✅

> [!success]- Correction
> **1.** Pire cas : la solution est le **dernier** nœud atteint, donc le parcours a généré **tout l'arbre**, quel que soit l'ordre (largeur ou profondeur). On compte par niveau : $1 + 2 + 4 + 8 = \mathbf{15}$ nœuds dans les deux cas.
>
> **2.** On décrit ce que fait le parcours en profondeur sur un arbre de profondeur $d$ :
> - il génère la **racine** : 1 nœud ;
> - puis il explore **entièrement** le sous-arbre du 1ᵉʳ fils, puis celui du 2ᵉ, …, puis celui du $b$-ième ;
> - chaque sous-arbre est lui-même un arbre complet d'arité $b$, mais de profondeur $d - 1$ (on a descendu d'un niveau) : il contient donc $N(b, d-1)$ nœuds.
>
> D'où
> $$\boxed{N(b,d) = 1 + b\,N(b,d-1)}$$
> **Cas de base** : un arbre de profondeur 0, c'est la racine seule, donc $N(b,0) = 1$.
>
> *Pour retrouver la formule fermée*, on déroule la récurrence :
> $$N(b,d) = 1 + b\big(1 + b\,N(b,d-2)\big) = 1 + b + b^2 N(b,d-2) = \dots = 1 + b + b^2 + \dots + b^d = \frac{b^{d+1}-1}{b-1}$$
> On retombe sur le comptage niveau par niveau (méthode ci-dessus).
>
> **3.**
>
> | | Meilleur cas | Pire cas |
> |---|---|---|
> | Profondeur | la 1ʳᵉ branche descend droit sur la solution : 1 nœud par niveau, $\mathbf{d+1}$ | tout l'arbre : $\frac{b^{d+1}-1}{b-1}$ |
> | Largeur | il faut finir les niveaux $0$ à $d-1$ avant d'atteindre le niveau $d$, puis 1 nœud : $\mathbf{\frac{b^{d}-1}{b-1} + 1}$ | tout l'arbre : $\frac{b^{d+1}-1}{b-1}$ |
>
> Pour $b = 2$, $d = 3$ : meilleur cas 4 (profondeur) contre $7 + 1 = 8$ (largeur) ; pire cas 15 pour les deux.
>
> **Sur un dessin** ($b = 2$, $d = 3$) : racine R ; niveau 1 : A, B ; niveau 2 : A1, A2, B1, B2 ; niveau 3 : 8 feuilles $f_1, \dots, f_8$ de gauche à droite.
> - Ordre de la **profondeur** : R, A, A1, $f_1$, $f_2$, A2, $f_3$, $f_4$, B, B1, … Si la solution est $f_1$ (meilleur cas) : R, A, A1, $f_1$ = **4 nœuds**. Si c'est $f_8$ (pire cas) : tout, **15**.
> - Ordre de la **largeur** : R, A, B, A1, A2, B1, B2, puis $f_1, \dots, f_8$. Même si la solution est $f_1$, il faut d'abord passer les 7 nœuds des niveaux 0 à 2 : $7 + 1 =$ **8 nœuds**. Si c'est $f_8$ : **15**.
> - Le $\frac{b^d - 1}{b - 1}$ est la même somme géométrique que plus haut, mais arrêtée au niveau $d - 1$ : $1 + 2 + 4 = 7 = \frac{2^3 - 1}{2 - 1}$.
>
> **Conclusion** : au pire, les deux se valent ; au meilleur, la profondeur est bien plus rapide. Mais la largeur garantit le chemin le plus court, et la profondeur peut se perdre dans une branche infinie.

### Exercice 2 : A\* sur le taquin (slide 23)
Départ et arrivée :

| Départ | | | | Arrivée | | |
|---|---|---|---|---|---|---|
| 1 | 3 | 4 | | 1 | 2 | 3 |
| 8 | · | 2 | | 8 | · | 4 |
| 7 | 6 | 5 | | 7 | 6 | 5 |

Dérouler A\* avec Hamming puis avec Manhattan (coût d'un coup = 1).

> [!tip] Méthode : dérouler A\* à la main
> 1. **Calculer $h$ du départ.** Mets $g = 0$, $f = h$. La file à voir contient le départ.
> 2. **Développer** l'état de **plus petit $f$** de la file : le retirer de la file, le mettre dans les « vus ».
> 3. **Générer ses successeurs** (ici : déplacer le vide en haut, bas, gauche, droite). Pour chacun : $g = g_{\text{père}} + 1$, recalculer $h$ **sur le nouvel état**, $f = g + h$. Ignorer ceux déjà vus.
> 4. **Écrire la file triée par $f$** après chaque développement (c'est ce que le correcteur veut voir).
> 5. Recommencer en 2 jusqu'à **développer** le but (pas seulement le générer).
>
> **Calculer Manhattan** : pour chaque tuile (pas le vide), (nombre de lignes d'écart) + (nombre de colonnes d'écart) avec sa place finale, puis sommer. **Hamming** : compter les tuiles qui ne sont pas à leur place finale.

> [!success]- Correction (Manhattan)
> **Départ** 134 / 8·2 / 765. Tuiles mal placées : 3 (une colonne trop à gauche : 1), 4 (une ligne trop haut : 1), 2 (une ligne trop bas et une colonne trop à droite : 2). $h = 1 + 1 + 2 = 4$, Hamming $= 3$.
>
> **Développement 1** : départ ($g = 0$, $f = 4$). Successeurs :
>
> | Coup du vide | État | $g + h$ | $f$ |
> |---|---|---|---|
> | haut | 1·4 / 832 / 765 | $1 + 5$ | 6 |
> | bas | 134 / 862 / 7·5 | $1 + 5$ | 6 |
> | gauche | 134 / ·82 / 765 | $1 + 5$ | 6 |
> | **droite** | 134 / 82· / 765 | $1 + 3$ | **4** |
>
> File : [82· (4), les trois autres (6)].
>
> **Développement 2** : 134 / 82· / 765 ($f = 4$). Successeurs : haut → 13· / 824 / 765, $f = 2 + 2 = 4$ ; bas → 134 / 825 / 76·, $f = 2 + 4 = 6$.
> File : [13·/824 (4), quatre états à 6].
>
> **Développement 3** : 13· / 824 / 765. Successeur : gauche → 1·3 / 824 / 765, $f = 3 + 1 = 4$.
>
> **Développement 4** : 1·3 / 824 / 765. Successeurs : bas → **123 / 8·4 / 765**, $f = 4 + 0 = 4$ ; gauche → ·13 / 824 / 765, $f = 4 + 2 = 6$.
>
> **Développement 5** : le but ($f = 4$) est en tête de file : **fin**. On remonte les pères : droite, haut, gauche, bas, soit **4 coups**.
>
> Avec Manhattan, A\* ne s'est jamais trompé de chemin : 5 développements.

> [!success]- Correction (Hamming)
> Même méthode avec $h$ = nombre de tuiles mal placées. Départ : $h = 3$, $f = 3$.
> - Développement 1 : haut → $1 + 3 = 4$ ; bas → $1 + 4 = 5$ ; gauche → $1 + 4 = 5$ ; droite → $1 + 3 = 4$. **Deux états à égalité à 4.**
> - Développement 2 : il prend 1·4 / 832 / 765 (haut), un mauvais choix : ses successeurs valent 5 et 6.
> - Développement 3 : il revient à 134 / 82· / 765 ($f = 4$), puis suit le même chemin que Manhattan.
>
> Même chemin de 4 coups, mais **6 développements** au lieu de 5 : Hamming est moins informée, elle laisse des égalités que Manhattan départage.
>
> *(Deuxième départ de la slide, 283 / 164 / 7·5 : solution en 5 coups, $h_{Manhattan} = 5$ au départ. Bon entraînement à faire seul.)*

### Exercice 3 : MiniMax et Alpha-Beta (slide 37)
Arbre binaire, racine MAX, 4 niveaux (MAX, MIN, MAX, MIN), feuilles de gauche à droite :
$$8,\ 23,\ -47,\ 28,\ -30,\ -37,\ 3,\ -41,\ -19,\ 4,\ -49,\ 4,\ 43,\ 45,\ -26,\ -14$$

```mermaid
graph TD
  R["MAX : ?"] --> A["MIN"]
  R --> B["MIN"]
  A --> A1["MAX"]
  A --> A2["MAX"]
  B --> B1["MAX"]
  B --> B2["MAX"]
  A1 --> a["MIN (8, 23)"]
  A1 --> b["MIN (-47, 28)"]
  A2 --> c["MIN (-30, -37)"]
  A2 --> d["MIN (3, -41)"]
  B1 --> e["MIN (-19, 4)"]
  B1 --> f["MIN (-49, 4)"]
  B2 --> g["MIN (43, 45)"]
  B2 --> h["MIN (-26, -14)"]
```

> [!tip] Méthode : MiniMax
> On remplit l'arbre **de bas en haut**, un niveau à la fois : chaque nœud MIN prend le **plus petit** de ses fils, chaque nœud MAX le **plus grand**. La valeur de la racine est le gain garanti pour MAX si les deux joueurs jouent au mieux ; le coup à jouer est le fils qui porte cette valeur.

> [!tip] Méthode : Alpha-Beta
> On parcourt l'arbre **en profondeur, de gauche à droite**, en portant deux bornes :
> - $\alpha$ = ce que MAX est **déjà sûr d'obtenir** ailleurs (départ $-\infty$) ;
> - $\beta$ = ce que MIN est **déjà sûr de limiter** ailleurs (départ $+\infty$).
>
> Les bornes **descendent** vers les fils ; les valeurs **remontent**. Après chaque fils :
> - dans un nœud **MAX**, si la valeur dépasse $\alpha$, on remplace $\alpha$ ;
> - dans un nœud **MIN**, si la valeur est sous $\beta$, on remplace $\beta$ ;
> - dès que $\alpha \ge \beta$, on **arrête** ce nœud : ses autres fils sont coupés.
>
> **L'idée en français** : dans un nœud MIN, si un fils vaut déjà moins que ce que MAX a ailleurs ($\le \alpha$), MAX n'ira jamais dans ce nœud, inutile de regarder le reste. Symétriquement pour MAX avec $\beta$.

> [!success]- Correction
> **MiniMax** (on remonte min puis max) :
> - Nœuds MIN du bas : $\min(8,23) = 8$, $\min(-47,28) = -47$, $-37$, $-41$, $-19$, $-49$, $43$, $-26$.
> - Nœuds MAX : $\max(8,-47) = 8$, $\max(-37,-41) = -37$, $\max(-19,-49) = -19$, $\max(43,-26) = 43$.
> - Nœuds MIN : $\min(8,-37) = -37$ et $\min(-19, 43) = -19$.
> - **Racine : $\max(-37, -19) = -19$.** MAX doit jouer à droite.
>
> **Alpha-Beta**, avec les bornes à chaque étape :
>
> | Étape | Nœud | $\alpha$ | $\beta$ | Ce qui se passe |
> |---|---|---|---|---|
> | 1 | MIN(8, 23) | $-\infty$ | $+\infty$ | voit 8 puis 23 → vaut **8** |
> | 2 | 1ᵉʳ MAX | 8 | $+\infty$ | $\alpha$ passe à 8 |
> | 3 | MIN(−47, 28) | 8 | $+\infty$ | voit −47 : $\beta = -47 \le \alpha = 8$ → **coupe 28** ; vaut −47 |
> | 4 | 1ᵉʳ MAX | | | vaut $\max(8, -47) = 8$ |
> | 5 | MIN de gauche | $-\infty$ | 8 | $\beta$ passe à 8 |
> | 6 | 2ᵉ MAX → MIN(−30, −37) | $-\infty$ | 8 | vaut −37 ; dans le MAX, $\alpha = -37$ |
> | 7 | MIN(3, −41) | −37 | 8 | voit 3 ($\beta = 3$, pas de coupe), puis −41 → vaut −41 |
> | 8 | MIN de gauche | | | vaut $\min(8, -37) = -37$ ; la racine prend $\alpha = -37$ |
> | 9 | MIN(−19, 4) | −37 | $+\infty$ | vaut −19 ; dans son MAX, $\alpha = -19$ |
> | 10 | MIN(−49, 4) | −19 | $+\infty$ | voit −49 $\le \alpha$ → **coupe le 4** |
> | 11 | MIN de droite | −37 | −19 | son 1ᵉʳ MAX vaut −19, donc $\beta = -19$ |
> | 12 | dernier MAX → MIN(43, 45) | −37 | −19 | vaut 43 ; le MAX prend $\alpha = 43 \ge \beta = -19$ → **coupe (−26, −14)** |
>
> Résultat **−19**, comme MiniMax, avec 12 feuilles évaluées sur 16 (coupées : 28, 4, −26, −14).

> [!question]- Exercice 1 des slides (slide 36) à faire seul
> Racine MAX avec 3 fils MIN, chacun 2 fils MAX, chacun 2 fils MIN. Feuilles par groupes : (3, 9) (1, 8) · (6, 12, 20) (0, 13) | (2, 4) (1, 5) · (2, 8) (21, 14) | (2, 4, 7) (7, 5) · (8, 13) (11, 4).
>
> > [!success]- Réponse
> > MiniMax : les trois MIN valent 3, 2 et 5, la racine vaut **5** (jouer à droite).
> > Alpha-Beta : 13 feuilles évaluées sur 26. Coupées : 8 ; (0, 13) ; 4 ; 5 ; toute la branche (2, 8, 21, 14) ; 4 et 7 de (2, 4, 7) ; (11, 4).

## 5. 🎯 Exercices d'annales (corrigés)

> [!tip] Méthode : prouver qu'une heuristique est admissible (question systématique)
> Il faut montrer $h(S) \le h^*(S)$, le vrai coût minimal restant, pour **tout** état $S$. Le schéma de preuve est toujours le même :
> 1. Dire ce que $h$ compte (des blocs mal placés, une montée restante, une distance…).
> 2. Montrer que **tout chemin** vers le but doit payer **au moins** cette quantité : « chaque bloc mal placé doit bouger au moins une fois », « il faut monter au moins de tant », « chaque pas avance d'au plus 1 case »…
> 3. Conclure : le chemin optimal aussi, donc $h \le h^*$.
>
> Pour montrer qu'une heuristique **n'est pas** admissible : exhiber **un** état où $h > h^*$ (un contre-exemple suffit).

### Exercice 4 (examen déc. 2024, Ex3) : le monde des blocs
Une table à $n$ emplacements, des blocs A, B, C… On déplace un seul bloc à la fois, s'il n'a rien au-dessus, vers un emplacement vide ou sur un autre bloc.
1. Représentation des états ? 2. Nombre de déplacements par état ? 3. Montrer que $h^+$ = nombre de blocs mal placés est admissible. 4. Configuration où $h^+$ sous-estime d'un facteur 2. 5-6. Distance de Manhattan, et pourquoi elle n'est pas admissible ici. 7. Heuristique admissible plus informée. 8. A\* sur : départ = [A, B] · [C] · [D] (B sur A) ; but = [A, C] · [ ] · [D, B].

> [!success]- Correction
> **1. Représentation.** État = **liste de $n$ piles**, une par emplacement, chaque pile écrite du bas vers le haut. Le départ s'écrit `[[A,B],[C],[D]]`.
> *Justification* (c'est ce qui est noté) : la position dans la liste dit **quel emplacement** ; l'ordre dans une pile dit **qui est sur qui** ; et le seul bloc déplaçable d'un emplacement est le **dernier** de sa pile, ce qui rend les coups faciles à générer. Un « bloc mal placé » se lit directement : son support (table à tel emplacement, ou tel bloc) diffère de celui du but.
>
> **2. Nombre de déplacements.** On raisonne « qui peut bouger, et vers où » :
> - seuls les **sommets** bougent : une pile non vide fournit exactement 1 bloc mobile ;
> - ce bloc peut aller sur **chacun des $n - 1$ autres emplacements** (s'il est vide, il y est posé ; sinon, il va sur le sommet de la pile) ;
> - avec $k$ piles non vides : **$k(n-1)$ déplacements**, au plus $n(n-1)$ quand aucun emplacement n'est vide.
>
> Exemple au départ ($n = 3$, 3 piles non vides) : $3 \times 2 = 6$ coups.
>
> **3. $h^+$ admissible.** (Méthode ci-dessus.) Un bloc mal placé n'est pas sur son bon support : il doit être déplacé **au moins une fois**. Un coup ne déplace **qu'un** bloc. Donc tout chemin vers le but fait au moins $h^+$ coups, le chemin optimal aussi : $h^+ \le h^*$.
>
> **4. Facteur 2.** Idée : chercher une situation où les blocs mal placés **se gênent** et doivent bouger deux fois chacun. L'échange de deux blocs empilés :
> - départ `[[B,A],[],[]]` (A sur B, B sur l'emplacement 1) ; but `[[A,B],[],[]]` (B sur A, A sur l'emplacement 1) ;
> - $h^+ = 2$ : A est sur B au lieu de la table, B est sur la table au lieu d'être sur A ;
> - il faut **4 coups** : A → emplacement 2, B → emplacement 3, A → emplacement 1, B sur A.
>
> *Pourquoi pas moins ?* A doit finir sur l'emplacement 1, occupé par B : A doit d'abord quitter B (1 coup), puis revenir sur l'emplacement 1 une fois B parti (2ᵉ coup). B doit quitter l'emplacement 1 (1 coup), puis se poser sur A, qui n'y est pas encore (2ᵉ coup). Donc au moins 2 coups chacun : $h^* = 4 = 2h^+$.
>
> **5. Manhattan** : $d(P,Q) = |x_P - x_Q| + |y_P - y_Q|$, somme des écarts en ligne et en colonne.
>
> **6. Pas admissible.** Contre-exemple : un bloc sur l'emplacement 1 doit aller sur l'emplacement 4, la voie est libre. Manhattan compte 3, mais **un seul** coup suffit (un déplacement peut aller à n'importe quel emplacement). $h = 3 > h^* = 1$ : elle surestime.
>
> **7. Une heuristique plus informée.** On repère ce que $h^+$ oublie : un bloc **bien placé** posé **au-dessus** d'un bloc mal placé devra quand même partir (pour libérer celui du dessous), puis revenir. On ajoute 2 par bloc de ce type :
> $$h_2 = h^+ + 2 \times \#\{\text{blocs bien placés au-dessus d'un bloc mal placé}\}$$
> Admissible : chaque bloc compté coûte vraiment au moins ce qu'on lui attribue (1 pour un mal placé, 2 pour un bien placé à libérer), et un coup ne bouge qu'un bloc. Et $h_2 \ge h^+$ partout : elle est plus informée.
>
> **8. A\* avec $h_2$.**
> - Départ `[[A,B],[C],[D]]` : B est sur A au lieu de D, C est sur la table au lieu d'être sur A. A et D sont bien placés. $h_2 = 2$, $g = 0$, $f = 2$.
> - Successeurs du départ (6 coups) : B → emplacement 2 (sur C) ou 3 (sur D) ; C → sur B ou sur D ; D → sur B ou sur C. Le seul qui fait baisser $h$ est **B sur D** : `[[A],[C],[D,B]]`, B devient bien placé, $h_2 = 1$, $f = 1 + 1 = 2$. Les autres ont $f \ge 3$.
> - On développe `[[A],[C],[D,B]]`. Successeur **C sur A** : `[[A,C],[],[D,B]]`, $h_2 = 0$, $f = 2 + 0 = 2$.
> - On développe le but : **2 coups**, chemin optimal.

### Exercice 5 (rattrapage juin 2026, Ex1) : drone en montagne
Grille 3×3, altitude $A(x,y)$. Coût d'un pas vers une case voisine : $C(S \to S') = 1 + \max(0, A(S') - A(S))$ (monter coûte, descendre non). Départ (0,0), but (2,0).

| | x = 0 | x = 1 | x = 2 |
|---|---|---|---|
| **y = 2** | 10 | 12 | 15 |
| **y = 1** | 8 | 10 | 11 |
| **y = 0** | **départ 5** | 7 | **but 12** |

1. La distance euclidienne est-elle admissible ? 2. Proposer $h_{alt}$ basée sur la montée restante, prouver son admissibilité. 3. A\* avec $h_{alt}$.

> [!success]- Correction
> **1. Euclidienne : oui.** Un pas va d'une case à sa voisine : il avance d'une distance 1. Pour couvrir une distance euclidienne $D$, il faut donc au moins $D$ pas. Chaque pas coûte au moins 1 (le $1 +$ de la formule). Donc coût réel $\ge$ nombre de pas $\ge D$ : admissible.
>
> **2. $h_{alt}(S) = \max(0,\ A(\text{but}) - A(S))$.**
> *Preuve* : sur tout chemin de $S$ au but, les montées et les descentes se compensent, donc la **somme des montées** est au moins $A(\text{but}) - A(S)$. Or chaque pas paie sa montée (le terme $\max(0, \Delta A)$). Le coût de n'importe quel chemin est donc $\ge A(\text{but}) - A(S)$, et il est $\ge 0$ : $h_{alt} \le h^*$.
> *(Bonus : $h = $ Manhattan $+ h_{alt}$ est aussi admissible et meilleure, car on paie aussi 1 par pas.)*
>
> **3. A\*.**
> - On calcule d'abord $h_{alt} = 12 - A$ partout : 7 en (0,0), 5 en (1,0), 4 en (0,1), 2 en (1,1) et (0,2), 1 en (2,1), 0 au but (et 0 en (1,2), (2,2) qui sont au-dessus de 12).
> - On calcule chaque coût de pas avec la formule. Par exemple (0,0) → (1,0) : on monte de 5 à 7, coût $1 + 2 = 3$ ; (1,0) → (2,0) : de 7 à 12, coût $1 + 5 = 6$.
>
> | Développé | $g$ | $h$ | $f$ | Successeurs ajoutés ($g$ = $g_{père}$ + coût du pas) |
> |---|---|---|---|---|
> | (0,0) | 0 | 7 | 7 | (1,0) : $0 + 3 = 3$, $f = 8$ ; (0,1) : $0 + 4 = 4$, $f = 8$ |
> | (1,0) | 3 | 5 | 8 | (2,0) : $3 + 6 = 9$, $f = 9$ ; (1,1) : $3 + 4 = 7$, $f = 9$ |
> | (0,1) | 4 | 4 | 8 | (0,2) : $4 + 3 = 7$, $f = 9$ ; (1,1) : $4 + 3 = 7$ (pas mieux) |
> | (0,2) puis (1,1) | 7 | 2 | 9 | ex. (2,1) : $7 + 2 = 9$, $f = 10$ |
> | **(2,0)** | **9** | 0 | 9 | but développé : fin |
>
> Chemin **(0,0) → (1,0) → (2,0)**, coût $3 + 6 = 9$. Le meilleur autre chemin, par (1,1) et (2,1), coûte 11.
>
> À égalité de $f$ (ici 8, puis 9), l'ordre de développement ne change pas l'optimalité : dis sur ta copie lequel tu prends.

### Exercice 6 (examen déc. 2024, Ex4) : fan-tan
Deux tas d'allumettes (3 et 1). À son tour, un joueur prend autant d'allumettes qu'il veut dans **un** tas. Celui qui prend la dernière gagne.

> [!tip] Méthode : un exercice de jeu à deux joueurs
> 1. **État** = ce qui suffit à décrire la partie (ici les tailles des tas ; on peut ajouter le joueur au trait). Compter les combinaisons possibles.
> 2. **Graphe** : un nœud par état, un arc par coup. Les états se répètent par des chemins différents.
> 3. **Arbre** : on « déplie » le graphe depuis le départ ; un même état apparaît plusieurs fois. Les niveaux alternent MAX (joueur 1) et MIN (joueur 2).
> 4. **Valeurs des feuilles** : fin de partie → +1 si MAX a gagné, −1 s'il a perdu. **Justifier** par la règle (« celui qui prend la dernière allumette gagne »).
> 5. **Remonter** avec MiniMax. Racine = +1 : MAX a une stratégie gagnante ; −1 : c'est MIN.

> [!success]- Correction
> **1. États** : (allumettes du tas 1, allumettes du tas 2), avec $a \in \{0,1,2,3\}$ et $b \in \{0,1\}$ : $4 \times 2 = $ **8 états**, de (3,1) à (0,0). En ajoutant le joueur au trait : 16.
>
> **2. Graphe** : depuis $(a,b)$, on peut aller vers $(a',b)$ pour tout $a' < a$, ou vers $(a,0)$ si $b = 1$. Par exemple (3,1) → (2,1), (1,1), (0,1), (3,0) ; (1,1) → (0,1), (1,0).
>
> **3-4. Arbre et MiniMax.** On évalue d'abord les petits états, du point de vue du **joueur qui doit jouer** :
> - (0,0) : la partie est finie, celui qui devait jouer a **perdu** (l'autre a pris la dernière).
> - (1,0), (2,0), (3,0), (0,1) : un seul tas, on prend tout et on **gagne**.
> - (1,1) : deux coups possibles, (0,1) ou (1,0) ; dans les deux cas l'adversaire prend la dernière. **Perdu** pour celui qui joue.
> - (2,1) : on peut jouer vers (1,1), perdant pour l'adversaire → **gagné**.
> - (3,1) : on peut jouer vers (1,1) → **gagné**.
>
> Dans l'arbre : MAX joue en (3,1). Ses 4 coups mènent à (2,1), (1,1), (0,1), (3,0), où MIN joue. MIN gagne en (2,1), (0,1), (3,0) (valeur −1 pour MAX), et perd en (1,1) (valeur +1). MAX prend le max : **+1**, en jouant **(3,1) → (1,1)** (prendre 2 allumettes au tas de 3).
>
> **5. Racine = +1** : le joueur qui commence a une **stratégie gagnante**, quoi que fasse l'adversaire.
>
> *Vérification rapide* : c'est le jeu de Nim. La position est perdante pour celui qui joue quand $a \oplus b = 0$ (ici : quand les deux tas sont égaux).

### Exercice 7 (rattrapage juin 2026, Ex2) : Chomp
Tablette de 2 colonnes × 3 carreaux, carreau empoisonné en haut à gauche. On mange un carreau et tous ceux en bas et/ou à droite. État = nombre de carreaux par colonne, départ (3,3). Celui qui mange le poison perd.

> [!info] Lecture de l'énoncé
> L'énoncé dit « 3 × 2 » et note l'état par colonne, (2,1) = 2 carreaux en colonne 1, 1 en colonne 2 : on lit donc **2 colonnes de 3 carreaux**. Écris cette hypothèse sur ta copie.

> [!success]- Correction
> **1. Coups depuis (3,3).** Manger le carreau (colonne $c$, ligne $r$) supprime, dans les colonnes $\ge c$, toutes les lignes $\ge r$. On les énumère :
> - (1,2) → (1,1) ; (1,3) → (2,2) ;
> - (2,1) → (3,0) ; (2,2) → (3,1) ; (2,3) → (3,2) ;
> - (1,1) = le poison : perdu tout de suite.
>
> **2-3. MiniMax, en partant des fins de partie.** On classe chaque état en « gagnant » ou « perdant » **pour celui qui doit jouer** :
> - **(1,0)** : il ne reste que le poison, il doit le manger → **perdant**.
> - Un état est **gagnant** s'il existe **un** coup vers un état perdant ; il est **perdant** si **tous** ses coups mènent à des états gagnants.
> - (2,0), (3,0) → on mange vers (1,0) : gagnants. (1,1) → on va en (1,0) : gagnant.
> - **(2,1)** : deux coups possibles (hors poison), (1,2) → (1,1) et (2,1) → (2,0). Les deux sont gagnants pour l'adversaire → **perdant**.
> - (2,2), (3,1) → on peut aller en (2,1) : gagnants.
> - **(3,2)** : quatre coups, (1,2) → (1,1), (1,3) → (2,2), (2,1) → (3,0), (2,2) → (3,1). Tous gagnants pour l'adversaire → **perdant**.
> - **(3,3)** : le coup (2,3) mène en (3,2), perdant pour l'adversaire → **gagnant**.
>
> En valeurs : +1 pour le joueur 1 à la racine. **Le joueur 1 a une stratégie gagnante** : jouer (2,3) → (3,2), puis toujours ramener l'adversaire sur (2,1), puis (1,0).
>
> **4. Principe d'Alpha-Beta** : on garde $\alpha$ (garanti à MAX) et $\beta$ (garanti à MIN) et on abandonne une branche dès qu'elle ne peut plus changer le résultat. Explorer les **meilleurs coups d'abord** donne tout de suite de bonnes bornes, donc beaucoup de coupes (dans le meilleur cas, on passe de $b^d$ à environ $b^{d/2}$ nœuds).
>
> **5. Coupure au premier niveau** : si le premier coup exploré par le joueur 1 s'avère gagnant (+1, la valeur maximale possible), la racine a $\alpha = +1$. Aucun autre coup ne peut faire mieux que +1 : **tous les autres coups de la racine sont coupés** sans être explorés.

## 6. 🔭 Synthèse

> [!question]- Questions de cours
> - Qu'est-ce qu'une heuristique admissible ? Que garantit-elle pour A\* ? *(ne surestime jamais ; chemin optimal)*
> - Différence entre Dijkstra et A\* ? *(A\* ajoute $h$, l'estimation de la distance restante)*
> - Pourquoi Manhattan est-elle meilleure que Hamming pour le taquin ? *(plus grande tout en restant admissible, donc plus informée)*
> - Alpha-Beta donne-t-il le même résultat que MiniMax ? *(oui, il évite seulement des calculs inutiles)*
> - Pourquoi borner la profondeur dans MiniMax ? *(arbre trop grand ou infini : on évalue les feuilles avec une heuristique)*

> [!warning] Pièges classiques
> - Compter le vide dans la distance de Hamming ou de Manhattan.
> - Dans A\*, développer le nœud de plus petit $h$ au lieu du plus petit $g + h$ (c'est alors un glouton, pas A\*).
> - En Alpha-Beta, transmettre α et β vers le **haut** : ils descendent, seules les valeurs remontent.
> - Oublier d'indiquer quelles feuilles sont coupées : c'est souvent ce qui est noté.
