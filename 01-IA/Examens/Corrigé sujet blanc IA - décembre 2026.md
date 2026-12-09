# Corrigé : sujet blanc IA (décembre 2026)
*(à ne montrer qu'après les réponses de Charly)*

## Exercice 1 (5 pts)
1. $h$ admissible si $h(n) \le h^*(n)$ pour tout $n$ (ne surestime jamais). Garantit que A\* trouve le chemin **optimal**.
2. $h^*$ (Dijkstra depuis G) : S 10, A 10, B 5, C 7, D 3, E 6, G 0.
   - $h_1$ = (7, 6, 4, 6, 3, 5, 0) ≤ $h^*$ partout : **admissible**.
   - $h_2$ : B = 9 > 5 et D = 5 > 3 : **non admissible**.
3. A\* avec $h_1$ :
   - dev S (g 0, f 7) → file [A f 8 (g 2), B f 9 (g 5)]
   - dev A (g 2, f 8) → file [B 9, C 12 (g 6), D 12 (g 9)]
   - dev B (g 5, f 9) → D amélioré : g 7, f 10 → file [D 10, C 12]
   - dev D (g 7, f 10) → G g 10, f 10 → file [G 10, C 12]
   - dev G : **S-B-D-G, coût 10** (optimal).
4. A\* avec $h_2$ :
   - dev S (f 8) → [A 10, B 14]
   - dev A (g 2) → [C 13 (g 6), B 14, D 14 (g 9)]
   - dev C (g 6) → [E 13 (g 7), B 14, D 14, G 14 (g 14)]
   - dev E (g 7) → G g 13 → [G 13, B 14, D 14]
   - dev G : **S-A-C-E-G, coût 13**, pas optimal (10). B est surestimé (f = 14 > 13) : le bon chemin n'est jamais exploré avant que G soit développé.
5. $h = 0$ : $f = g$, A\* devient **Dijkstra** (et un parcours en largeur si tous les coûts sont égaux).

## Exercice 2 (4 pts)
1. État = nombre de jetons restants (0 à 5), plus le joueur au trait : 6 états (12 avec le trait).
2. Graphe : n → n−1 et n → n−2 (si n ≥ 2). Arbre depuis 5 : 5 → {4, 3}, 4 → {3, 2}, 3 → {2, 1}, 2 → {1, 0}, 1 → {0}.
3. Feuille 0 : le joueur qui vient de jouer a pris le dernier jeton → +1 si c'est MAX, −1 sinon. Positions perdantes pour celui qui joue : 0 et **3** (multiples de 3). Depuis 5, MAX retire **2 jetons** (5 → 3), puis complète toujours à 3 (si MIN prend 1, MAX prend 2 ; si MIN prend 2, MAX prend 1). Racine = **+1** : le joueur 1 gagne.
4. Alpha-Beta : MAX(4, 7) = 7 → MIN gauche β = 7. MAX(2, 9) reçoit (α = −∞, β = 7) : voit 2 (α = 2), puis 9 (α = 9 ≥ β, mais c'était le dernier fils) → vaut 9. MIN gauche = min(7, 9) = 7 → racine α = 7. MIN droit reçoit (α = 7, β = +∞) : MAX(6, 1) = 6 → β = 6 ≤ α = 7 → **coupe du MAX(3, 8)** : 3 et 8 non évalués. Racine **7** (jouer à gauche).
5. Les coupures dépendent des bornes déjà trouvées : explorer d'abord les **meilleurs coups** (max pour MAX, min pour MIN) donne tout de suite des bornes serrées. Ordre idéal : coups triés du meilleur au pire (dans le meilleur cas, ≈ $b^{d/2}$ nœuds au lieu de $b^d$).

## Exercice 3 (6 pts)
1. 6 oui, 6 non : Gini = 1 − 0,25 − 0,25 = **0,5**.
2. Délai court {1, 5, 6, 9, 11, 12} : 2 oui / 6 → Gini 0,444. Long {2, 3, 4, 7, 8, 10} : 4 oui / 6 → 0,444. Gain = 0,5 − 0,444 = **0,056**.
3. Agence {2, 6, 10, 11} : 0 oui → Gini 0. Pas agence (8) : 6 oui, 2 non → 0,375. Gain = 0,5 − 8/12 × 0,375 = **0,25**. C'est le plus grand gain parmi tous les tests binaires (site 0,22, Délai 0,056, Saison et Enfants 0,014, téléphone 0) : CART le choisit.
4. Règles : si agence → non ; sinon si délai long → oui ; sinon (court) si saison haute → oui, si basse → non. Feuilles pures : erreur d'apprentissage **0 %**.
5. (a) T1 (pas agence, long) → **oui** ; T2 (agence) → **non** ; T3 (court, haute) → **oui** ; T4 (court, basse) → **non** ; T5 (long) → **oui**.
   (b) vrai oui : T3, T4, T5 → prédits oui, non, oui ; vrai non : T1, T2 → prédits oui, non.

   | vrai \ prédit | oui | non |
   |---|---|---|
   | oui | 2 | 1 |
   | non | 1 | 1 |

   Accuracy 3/5 = **60 %** ; précision oui = 2/3 = **67 %** ; rappel oui = 2/3 = **67 %**.
6. Profondeur 1 : agence → **non** (4/4, 100 %) ; pas agence → **oui** (6/8, 75 %). Apprentissage : 2 erreurs / 12 = **16,7 %** (au lieu de 0 %). Test : T1 oui (faux), T2 non, T3 oui, T4 oui, T5 oui → 1 erreur / 5 = **20 %** (au lieu de 40 %). L'arbre complet **sur-apprenait** (la coupure sur Saison collait à 4 individus) : l'élagué généralise mieux.
7. Comparer P(oui | X) et P(non | X) ; Bayes : P(y | X) = P(y) P(X | y) / P(X), dénominateur commun ; indépendance : P(X | y) = P(basse | y) P(long | y) P(agence | y) P(Enfants = non | y).
8. oui (6) : basse 2/6, long 4/6, agence **0/6**, enfants non 4/6 → score **0**. non (6) : basse 3/6, long 2/6, agence 4/6, enfants non 3/6 → ½ × ½ × ⅓ × ⅔ × ½ = **0,028**.
   Problème : une fréquence nulle annule le produit. Solution : lissage de Laplace $(n_{ijk} + 1)/(n_k + m_i)$ ($m$ = 2, 2, 3, 2) : oui = ½ × 3/8 × 5/8 × 1/9 × 5/8 = 0,0081 ; non = ½ × 4/8 × 3/8 × 5/9 × 4/8 = 0,0260. **Non annulée** (≈ 76 %).

## Exercice 4 (5 pts)
1. **4 neurones** (un par classe), activation **softmax** : 4 probabilités positives de somme 1 ; classe prédite = argmax.
2. (6 + 1) × 5 + (5 + 1) × 4 = 35 + 24 = **59 paramètres**.
3. **Hyperparamètre**, choisi sur la base de validation (on teste plusieurs valeurs, grille).
4. Époque 1 :
   - (0,0) : z = 0,1 ≥ 0 → ŷ = 1, erreur −1 : w inchangés (x = 0), b = 0,1 − 0,5 = **−0,4**.
   - (0,1) : z = −0,4 − 0,4 = −0,8 → 0, correct.
   - (1,0) : z = 0,2 − 0,4 = −0,2 → 0, correct.
   - (1,1) : z = 0,2 − 0,4 − 0,4 = −0,6 → 0, erreur +1 : w₁ = **0,7**, w₂ = **0,1**, b = **0,1**.
5. Non : avec (0,7 ; 0,1 ; 0,1), (0,0) donne z = 0,1 → 1 (faux). Exemple qui marche : w = (1, 1), b = −1,5 : z = −1,5, −0,5, −0,5, 0,5. La droite x₁ + x₂ = 1,5 sépare (1,1) des trois autres.
6. Non : un neurone donne une frontière **linéaire** (une droite), et les points (0,1), (1,0) d'un côté et (0,0), (1,1) de l'autre ne sont pas séparables par une droite. Il faut une couche cachée.
7. Conv : (28 − 3)/1 + 1 = **26** → 26×26×8, paramètres (3×3×1 + 1) × 8 = **80**. MaxPool : **13×13×8**, **0** paramètre.
