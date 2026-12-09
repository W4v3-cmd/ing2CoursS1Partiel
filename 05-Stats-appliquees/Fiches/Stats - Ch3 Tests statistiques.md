---
type: fiche
cours: "[[Statistiques appliquées & modélisation]]"
chapitre: 3
maîtrise: "à revoir"
tags:
  - fiche
  - stats
---
# Ch3 · Tests d'hypothèses : principe général
⬅️ [[Stats - Ch2 Intervalles de confiance|Ch2]] · ⬆️ [[Stats - 00 Fil rouge|Fil rouge]] · ➡️ [[Stats - Ch4 Comparaison des échantillons|Ch4 Comparaison]]

📘 [[CyTech/Ing2/S1/StatsAppliquees/Cours/Tests1-slides-sans-transitions26-27.pdf|Slides Tests 1]] · ✏️ [[CyTech/Ing2/S1/StatsAppliquees/TD/TD3-SI-26-27.pdf|TD3]]

> [!tip] Rentabilité : maximale
> Le test sur une moyenne est **le plus gros exercice** de chaque examen (6 annales sur 6), souvent découpé en 6-7 questions qui suivent exactement la méthode ci-dessous.

## 1. 🗺️ Panorama

Un test sert à **prendre une décision** à partir d'un échantillon, en choisissant entre deux hypothèses incompatibles :
- **$H_0$, l'hypothèse nulle** : « rien ne change », le statu quo, la situation connue. C'est la moins risquée.
- **$H_1$, l'hypothèse alternative** : la nouveauté, ce qu'on cherche à **démontrer**.

Le test cherche des arguments suffisants pour valider $H_1$. Sans preuve suffisante, on garde $H_0$.

> [!example] L'analogie du tribunal (question de cours, déc. 2022)
> $H_0$ = innocent, $H_1$ = coupable.
> - $\alpha$ = probabilité de **condamner un innocent** (valider $H_1$ à tort).
> - $\beta$ = probabilité d'**acquitter un coupable** (valider $H_0$ à tort).
> On fixe $\alpha$ petit, car condamner un innocent est l'erreur la plus grave.

## 2. 🧵 Fil rouge : la méthode en 7 étapes

> [!important] La méthode (à recopier dans tes 4 pages)
> 1. **Hypothèses** : écrire $H_0$ et $H_1$, et traduire $\alpha$ et $\beta$ **en français dans le contexte**.
> 2. **Variable de décision** : en général l'estimateur du paramètre ($\bar X$, $F_n$). Donner **sa loi sous $H_0$** (c'est le pivot du Ch2).
> 3. **Forme de la région critique $W$** : elle se place **du côté de $H_1$**.
> 4. **Fixer $\alpha$** (donné par l'énoncé).
> 5. **Calculer le seuil $C$** avec $P_{H_0}(\text{variable} \in W) = \alpha$.
> 6. **Calculer $\beta$ et la puissance $1-\beta$**, si $H_1$ est simple ($\mu = \mu_1$).
> 7. **Règle de décision et conclusion** sur l'échantillon (ou avec la p-valeur), en français.

### Le lien direct avec le Ch2
Le calcul du seuil est **le même calcul qu'un IDC**, mais centré sur $\mu_0$ au lieu de $\bar x$. Exemple pour $W = \{\bar X > C\}$, $\sigma$ connu :
$$\alpha = P_{H_0}(\bar X > C) = P\left(Z > \frac{C - \mu_0}{\sigma}\sqrt n\right) \Rightarrow \frac{C - \mu_0}{\sigma}\sqrt n = z_{1-\alpha} \Rightarrow C = \mu_0 + z_{1-\alpha}\frac{\sigma}{\sqrt n}$$

## 3. 📘 Notions de cours à connaître

### Les risques
| | $H_0$ vraie | $H_1$ vraie |
|---|---|---|
| **On valide $H_0$** | ✅ bonne décision | ❌ **$\beta$** (2ᵉ espèce) |
| **On valide $H_1$** | ❌ **$\alpha$** (1ʳᵉ espèce) | ✅ **puissance $= 1 - \beta$** |

- $\alpha = P_{H_0}(\text{valider } H_1)$ : on le **choisit**.
- $\beta = P_{H_1}(\text{valider } H_0)$ : on le **subit**, et on ne peut le calculer que si $H_1$ est **simple** ($\mu = \mu_1$ précis).
- **Puissance** $= 1 - \beta$ = probabilité de valider $H_1$ **à raison**.
- Diminuer $\alpha$ augmente $\beta$ (à $n$ fixé). Seule une augmentation de $n$ fait baisser les deux.

### Forme de la région critique
| $H_1$ | Type | $W$ | Seuil(s) |
|---|---|---|---|
| $\mu > \mu_0$ (ou $\mu = \mu_1 > \mu_0$) | unilatéral à droite | $\{\bar X > C\}$ | quantile $1-\alpha$ |
| $\mu < \mu_0$ (ou $\mu = \mu_1 < \mu_0$) | unilatéral à gauche | $\{\bar X < C\}$ | quantile $\alpha$ |
| $\mu \ne \mu_0$ | bilatéral | $\{\bar X < C_1\} \cup \{\bar X > C_2\}$ | quantile $1-\frac\alpha2$ |

### Variable de décision et loi sous $H_0$
- Moyenne, $X$ gaussien, $\sigma$ connu : $Z = \frac{\bar X - \mu_0}{\sigma}\sqrt n \sim \mathcal N(0,1)$.
- Moyenne, $X$ gaussien, $\sigma$ inconnu : $T = \frac{\bar X - \mu_0}{S^*}\sqrt n \sim \mathcal T_{n-1}$.
- Proportion, $n \ge 30$ : $Z = \frac{F_n - p_0}{\sqrt{p_0(1-p_0)}}\sqrt n \approx \mathcal N(0,1)$. Ici on utilise **$p_0$** (la valeur sous $H_0$) dans la racine, pas $f_n$.

### La p-valeur
**Définition à savoir par cœur** : la probabilité, sous $H_0$, d'obtenir une valeur **encore plus extrême** que celle observée sur l'échantillon. C'est le plus petit $\alpha$ qui permettrait de rejeter $H_0$.
- Unilatéral à droite : $p = P_{H_0}(\bar X > \bar x)$.
- Unilatéral à gauche : $p = P_{H_0}(\bar X < \bar x)$.
- Bilatéral : $p = 2 \times P_{H_0}(\bar X > \bar x)$ si $\bar x > \mu_0$ (par symétrie).

**Règle** : $p < \alpha$ → on valide $H_1$ ; $p > \alpha$ → on garde $H_0$.

Avec Student, la table ne donne pas toutes les valeurs : on **encadre** la p-valeur entre deux colonnes de la table (examen 25-26 : « entre 0,25 et 0,30 »).

> [!info] Seuil ou p-valeur ? (question de l'examen 24-25)
> Le **seuil** dépend seulement de $\alpha$, on peut le réutiliser pour plusieurs échantillons. La **p-valeur** dépend de l'échantillon, il faut la recalculer à chaque fois. Pour contrôler beaucoup de lots, on calcule donc le seuil une fois.

## 4. ✏️ Exercices du TD (corrigés)

### Exercice 1 (TD3 Ex1) : billes défectueuses, $\alpha$, $\beta$ et puissance
Machine normale : 5 % de défectueuses. Déréglée : 10 %. On teste $n = 500$ billes ; $N$ = nombre de défectueuses.
1. Le fabricant ne livre pas si $N \ge 50$. (a) Hypothèses et risques. (b) Variable de décision et seuil. (c) $\alpha$. (d) Puissance : le client doit-il acheter ?
2. Le client proteste, on impose $\alpha = 1\%$. (a) Région critique. (b) $\beta$ et puissance. (c) Règles de décision. (d) Le client acceptera-t-il ?

> [!success]- Correction
> **1. (a)** $H_0 : p = 0{,}05$ (machine normale) contre $H_1 : p = 0{,}10$ (déréglée).
> $\alpha$ = probabilité de ne pas livrer alors que la machine fonctionne bien. $\beta$ = probabilité de livrer alors que la machine est déréglée.
>
> **(b)** Variable de décision $N \sim \mathcal B(500, p)$, seuil 50, $W = \{N \ge 50\}$. Avec $n$ grand, on approche par une loi normale :
> - sous $H_0$ : $N \approx \mathcal N(25 ;\ 23{,}75)$, écart-type $4{,}87$ ;
> - sous $H_1$ : $N \approx \mathcal N(50 ;\ 45)$, écart-type $6{,}71$.
>
> **(c)** $\alpha = P_{H_0}(N \ge 50) = P\left(Z \ge \frac{50 - 25}{4{,}87}\right) = P(Z \ge 5{,}13) \approx \mathbf 0$.
>
> **(d)** $\beta = P_{H_1}(N < 50) = P\left(Z < \frac{50 - 50}{6{,}71}\right) = P(Z < 0) = 0{,}5$. **Puissance = 0,5** (calcul binomial exact : 0,52).
> Une fois sur deux, un lot venant d'une machine déréglée est livré. Le client ne doit **pas** faire confiance à ce test : il protège le fabricant, pas le client.
>
> **2. (a)** $0{,}01 = P_{H_0}(N \ge C) \Rightarrow \frac{C - 25}{4{,}87} = 2{,}326 \Rightarrow C = 36{,}3$. Donc $W = \{N \ge 37\}$.
>
> **(b)** $\beta = P_{H_1}(N < 36{,}3) = F_Z\left(\frac{36{,}3 - 50}{6{,}71}\right) = F_Z(-2{,}04) \approx \mathbf{0{,}02}$. **Puissance ≈ 0,98.**
>
> **(c)** Si $N \ge 37$ : on ne livre pas (risque $\alpha = 1\%$ de bloquer un bon lot). Si $N \le 36$ : on livre (risque $\beta \approx 2\%$ de livrer un mauvais lot).
>
> **(d)** Oui : il n'a plus que 2 % de risque de recevoir un mauvais lot.
>
> **Méthode retenue** : baisser le seuil réduit $\beta$ (protège le client) au prix d'un $\alpha$ plus grand (passé de ≈ 0 à 1 %). Le choix du seuil est un compromis entre les deux risques.

### Exercice 2 (TD3 Ex2) : boîtes de petits pois, test de Student bilatéral
Étiquette : 560 g. Le fabricant veut éviter un poids trop faible (contrôle) **et** trop élevé (perte). $n = 25$, $\bar x = 556$, $s^* = 10$, $\alpha = 10\%$.

> [!success]- Correction
> 1. **Hypothèses** : $H_0 : \mu = 560$ contre $H_1 : \mu \ne 560$ (les deux écarts posent problème, donc **bilatéral**).
> $\alpha$ = probabilité de déclarer le poids non conforme alors qu'il est bon. $\beta$ = probabilité de le déclarer conforme alors qu'il ne l'est pas.
> 2. **Variable de décision** : $\bar X$. On suppose le poids gaussien ; $\sigma$ est inconnu, donc sous $H_0$ : $T = \frac{\bar X - 560}{S^*}\sqrt{25} \sim \mathcal T_{24}$.
> 3. **Forme** : $W = \{\bar X < C_1\} \cup \{\bar X > C_2\}$, symétrique autour de 560.
> 4. **Seuils** : $P(-t < T < t) = 0{,}90$, table de Student à 24 ddl : $t = 1{,}711$.
> $$C_{1,2} = 560 \mp 1{,}711 \times \frac{10}{5} = 560 \mp 3{,}42 \Rightarrow C_1 = 556{,}58 \quad C_2 = 563{,}42$$
> 5. **Puissance** : impossible à calculer, $H_1$ ne donne pas de valeur précise de $\mu$.
> 6. **Décision** : $\bar x = 556 < C_1$, donc $\bar x \in W$ : on valide $H_1$. **Le poids moyen est trop faible**, il faut régler la machine.
>
> Vérification par la p-valeur : $t_{obs} = \frac{556 - 560}{2} = -2$, $p = 2P(T_{24} > 2) \approx 0{,}057 < 0{,}10$. Même conclusion.

### Exercice 3 (TD3 Ex4) : construire un test à partir de $\alpha$ **et** $\beta$
Durée de vie des piles $\sim \mathcal N(\mu ;\ 6{,}44^2)$, normalement $\mu = 80$ h. Si $\mu$ tombe à 75 h, il faut baisser le prix. On veut $\alpha = 2{,}5\%$ et $\beta = 5\%$.

> [!success]- Correction
> **Hypothèses** : $H_0 : \mu = 80$ contre $H_1 : \mu = 75$. $\alpha$ = déclasser de bonnes piles ; $\beta$ = vendre au prix fort des piles non conformes.
>
> **Variable** : $\bar X \sim \mathcal N(\mu ;\ 6{,}44^2/n)$ ($X$ gaussien, $\sigma$ connu). $H_1$ est à gauche de $H_0$ : $W = \{\bar X < C\}$.
>
> **Deux conditions, deux inconnues ($C$ et $n$)** :
> - $\alpha = P_{H_0}(\bar X < C) = 0{,}025 \Rightarrow C = 80 - 1{,}96\,\frac{6{,}44}{\sqrt n}$
> - $\beta = P_{H_1}(\bar X > C) = 0{,}05 \Rightarrow C = 75 + 1{,}645\,\frac{6{,}44}{\sqrt n}$
>
> On égalise : $5 = (1{,}96 + 1{,}645)\frac{6{,}44}{\sqrt n} \Rightarrow \sqrt n = 4{,}64 \Rightarrow n \ge 21{,}6$, soit **$n = 22$**.
>
> Puis $C = 80 - 1{,}96 \times \frac{6{,}44}{\sqrt{22}} \approx \mathbf{77{,}3}$ h.
>
> **Règle** : sur 22 piles, si $\bar x < 77{,}3$ h, on baisse le prix ; sinon on garde le prix.
>
> **Méthode retenue** : imposer à la fois $\alpha$ et $\beta$ détermine la taille de l'échantillon.

## 5. 🔭 Synthèse

> [!question]- Questions de cours (tombées aux examens)
> - Définir la p-valeur.
> - Donner la puissance en fonction de $\beta$ et la traduire en termes de décision. *($1-\beta$ = proba de valider $H_1$ à raison)*
> - Peut-on toujours calculer le seuil ? Et $\beta$ ? *(le seuil oui ; $\beta$ seulement si la loi sous $H_1$ est connue)*
> - Traduire $\alpha$ et $\beta$ dans le cas d'un procès.
> - Pour tester 50 lots, vaut-il mieux calculer le seuil ou la p-valeur ? *(le seuil)*

> [!warning] Pièges classiques
> - Placer $W$ du mauvais côté : **$W$ est toujours du côté de $H_1$**.
> - Utiliser $1-\alpha$ au lieu de $1-\frac\alpha2$ en bilatéral (ou l'inverse en unilatéral).
> - Calculer $\beta$ avec la loi sous $H_0$ : **$\beta$ se calcule sous $H_1$**.
> - Écrire « on accepte $H_0$, donc $H_0$ est vraie ». En réalité, on n'a simplement pas assez de preuves pour la rejeter.
> - Oublier de conclure **en français** dans le contexte de l'énoncé.
