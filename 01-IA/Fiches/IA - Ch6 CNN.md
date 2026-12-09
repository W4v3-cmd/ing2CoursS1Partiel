---
type: fiche
cours: "[[Intelligence Artificielle]]"
chapitre: 6
maîtrise: "à revoir"
tags:
  - fiche
  - ia
  - deep-learning
---
# Ch6 · Réseaux de neurones convolutifs (CNN)
⬅️ [[IA - Ch5 Réseaux de neurones|Ch5]] · ⬆️ [[IA - 00 Fil rouge|Fil rouge]]

📘 [[CyTech/Ing2/S1/IA/slides_cnn.pdf|Slides CNN]] (2026-2027)

> [!tip] Rentabilité : moyenne, mais facile
> Les slides datent de cette année : **aucune annale** ne couvre les CNN. Si une question tombe, ce sera presque sûrement un **calcul** : une convolution à la main, une taille de sortie, un nombre de paramètres, un max-pooling. Ces 4 formules s'apprennent en 20 minutes.

## 1. 🗺️ Panorama : pourquoi pas un MLP sur des images ?

- **Flatten** : une image $H \times W \times C$ aplatie en vecteur perd la notion de **voisinage** (deux pixels voisins verticalement sont séparés de $W$ cases en mémoire).
- **Explosion des paramètres** : image $224 \times 224 \times 3$ vers 1 000 neurones denses = $(150\,528 + 1) \times 1\,000 \approx 1{,}5 \cdot 10^8$ paramètres (≈ 600 Mo en float32) pour **une** couche, et sur-apprentissage immédiat.
- **Pas d'équivariance** : un motif appris en haut à gauche n'est pas reconnu en bas à droite.

La convolution répond avec deux idées :
1. **Champ récepteur local** : chaque neurone ne voit qu'une fenêtre $F \times F$ (3×3, 5×5).
2. **Partage des poids** : le **même filtre** glisse sur toute l'image → équivariance par translation, $10^8 \to 10^3$ paramètres.

## 2. 🧵 Fil rouge : les 4 calculs à savoir faire

> [!important] 1. La convolution (en fait une corrélation croisée)
> $$(A \star M)_{i,j} = \sum_u \sum_v A_{i+u,\,j+v}\,M_{u,v}$$
> On pose le filtre sur la fenêtre, on multiplie **terme à terme**, on **somme**. Les frameworks ne retournent pas le filtre (la vraie convolution mathématique le retourne) : c'est inutile puisque le filtre est **appris**.

> [!important] 2. La taille de sortie
> $$O = \left\lfloor \frac{I - F + 2P}{S} \right\rfloor + 1$$
> $I$ = taille d'entrée, $F$ = filtre, $P$ = padding (couronnes de zéros), $S$ = stride (pas). Mode « same » ($S = 1$) : $P = \frac{F-1}{2}$ conserve la taille. Le stride divise la résolution par $S$ **sans paramètre**.

> [!important] 3. Le nombre de paramètres d'une couche
> $$N_{param} = (F \cdot F \cdot C_{in} + 1) \times K_{out}$$
> Un filtre a la profondeur $C_{in}$ de l'entrée (il somme les $C_{in}$ canaux en **une** carte) ; $K_{out}$ filtres donnent $K_{out}$ canaux. **Indépendant de la taille de l'image.** Coût de calcul : $\text{MACs} = H_{out} W_{out} \cdot F^2 C_{in} \cdot K_{out}$, $\text{FLOPs} \approx 2 \times \text{MACs}$.

> [!important] 4. Le pooling
> **MaxPooling** $k \times k$ (souvent 2×2, stride 2) : garde le max de chaque bloc. **Average pooling** : la moyenne. **0 paramètre**, canal par canal ($C_{out} = C_{in}$), invariance aux petites translations. En rétropropagation, le gradient ne passe que par la position du max.

### Ce que voient les couches
Premières couches : bords, orientations (comme Sobel). Couches profondes : textures, parties d'objets. Le **champ récepteur** grandit à chaque convolution et pooling.

### Filtres classiques (vision « à la main »)
Identité (1 au centre), flou (moyenne $\frac{1}{49}$ sur 7×7), netteté $\begin{pmatrix}0&-1&0\\-1&5&-1\\0&-1&0\end{pmatrix}$, Sobel horizontal $\begin{pmatrix}1&2&1\\0&0&0\\-1&-2&-1\end{pmatrix}$. Un CNN **apprend** ses filtres par descente de gradient.

### Côté système et code
- Tenseurs : **NHWC** (Keras/TensorFlow) contre **NCHW** (PyTorch). Conversion : `permute(0, 2, 3, 1)` en PyTorch.
- `im2col + GEMM` : on déplie chaque fenêtre en colonne, et toute la convolution devient **un seul produit matriciel** (rapide, cache-friendly).
- Bonnes pratiques : `GlobalAveragePooling` plutôt que `Flatten` ; **pas de biais** sur une convolution suivie d'une `BatchNorm` (la normalisation l'annule) ; `Dropout` et `EarlyStopping` contre le sur-apprentissage ; `model.train()` / `model.eval()` en PyTorch (active / désactive Dropout et BatchNorm) ; export **ONNX** pour déployer.
- Boucle PyTorch : `zero_grad()` → forward → `loss.backward()` → `optimizer.step()`.

## 3. ✏️ Exercices (corrigés)

### Exercice 1 (slides) : convolution à la main
$$A = \begin{pmatrix} 2&1&3&0\\ 1&1&0&5\\ 3&3&1&0\\ 2&0&0&2 \end{pmatrix} \qquad \tilde M = \begin{pmatrix} 3&0&1\\ 0&1&2\\ 2&0&1 \end{pmatrix}$$
1. Taille et valeur de la sortie sans padding, stride 1.
2. Taille avec $P = 1$, $S = 1$ ; puis avec $P = 1$, $S = 2$.

> [!success]- Correction
> 1. $O = \frac{4 - 3}{1} + 1 = 2$, donc 2×2.
>    - $O_{1,1} = 2\cdot3 + 1\cdot0 + 3\cdot1 + 1\cdot0 + 1\cdot1 + 0\cdot2 + 3\cdot2 + 3\cdot0 + 1\cdot1 = \mathbf{17}$
>    - $O_{1,2} = 3 + 0 + 0 + 0 + 0 + 10 + 6 + 0 + 0 = \mathbf{19}$
>    - $O_{2,1} = 3 + 0 + 0 + 0 + 3 + 2 + 4 + 0 + 0 = \mathbf{12}$
>    - $O_{2,2} = 3 + 0 + 5 + 0 + 1 + 0 + 0 + 0 + 2 = \mathbf{11}$
> 2. $P = 1$, $S = 1$ : $O = \frac{4 - 3 + 2}{1} + 1 = 4$ (taille conservée), et le bloc central vaut toujours $\begin{pmatrix}17&19\\12&11\end{pmatrix}$ :
> $$\begin{pmatrix} 5&9&10&0\\ 7&17&19&16\\ 10&12&11&0\\ 5&10&13&5 \end{pmatrix}$$
>    $P = 1$, $S = 2$ : $O = \lfloor 3/2 \rfloor + 1 = 2$, on garde une position sur deux : $\begin{pmatrix}5&10\\10&11\end{pmatrix}$.

### Exercice 2 : compter les paramètres du CNN Keras des slides
Entrée 32×32×3. Conv 32 filtres 3×3 « same » sans biais → BatchNorm → ReLU → MaxPool 2×2 → Conv 64 filtres 3×3 « same » sans biais → BatchNorm → ReLU → MaxPool 2×2 → GlobalAveragePooling → Dense 64 → Dropout → Dense 10 softmax.

> [!success]- Correction
> | Couche | Sortie | Paramètres |
> |---|---|---|
> | Conv 32, sans biais | 32×32×32 | $3 \cdot 3 \cdot 3 \cdot 32 = 864$ |
> | BatchNorm | 32×32×32 | $2 \times 32 = 64$ entraînables (+ 64 statistiques) |
> | MaxPool | 16×16×32 | 0 |
> | Conv 64, sans biais | 16×16×64 | $3 \cdot 3 \cdot 32 \cdot 64 = 18\,432$ |
> | BatchNorm | 16×16×64 | 128 (+ 128) |
> | MaxPool | 8×8×64 | 0 |
> | GlobalAvgPool | 64 | 0 |
> | Dense 64 | 64 | $64 \cdot 64 + 64 = 4\,160$ |
> | Dense 10 | 10 | $64 \cdot 10 + 10 = 650$ |
>
> **À retenir** : avec un `Flatten` à la place du GAP, la Dense 64 aurait $8 \cdot 8 \cdot 64 \cdot 64 + 64 = 262\,208$ paramètres, 63 fois plus.

### Exercice 3 : max-pooling
$$\begin{pmatrix} 1&3&2&4\\ 5&6&1&0\\ 7&2&9&3\\ 4&8&5&1 \end{pmatrix} \xrightarrow{\text{MaxPool } 2\times2,\ S=2} ?$$

> [!success]- Correction
> $\begin{pmatrix} 6&4\\ 8&9 \end{pmatrix}$ (max de chaque bloc 2×2). Avec l'average pooling : $\begin{pmatrix} 3{,}75&1{,}75\\ 5{,}25&4{,}5 \end{pmatrix}$.

## 4. 🔭 Synthèse

> [!question]- Questions de cours
> - Deux principes qui rendent la convolution plus économe qu'une couche dense ? *(connectivité locale, partage des poids)*
> - Le nombre de paramètres d'une convolution dépend-il de la taille de l'image ? *(non)*
> - Combien de paramètres a une couche de pooling ? *(0)*
> - Pourquoi ne pas retourner le filtre dans un CNN ? *(il est appris : le gradient trouve directement le bon sens)*
> - Pourquoi `bias=False` avant une BatchNorm ? *(la normalisation retire toute constante)*

> [!warning] Pièges classiques
> - Oublier le $+1$ (biais) par filtre, ou oublier $C_{in}$ dans la taille du filtre.
> - Oublier le $+1$ dans la formule de taille de sortie, ou l'arrondi inférieur.
> - Retourner le filtre alors que l'énoncé parle de la corrélation des frameworks (lis bien lequel est demandé).
> - En PyTorch, oublier `in_channels` (obligatoire), et confondre NCHW et NHWC.
