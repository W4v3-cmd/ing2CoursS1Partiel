---
type: corrigé
cours: "[[Réseaux avancés]]"
chapitre: 1
tags:
  - td
  - réseau
  - ing2
---
# TD1 corrigé · Performances des réseaux
⬆️ [[Réseaux avancés]] · 📄 [[RA - Ch1 Performances des réseaux|Fiche Ch1]]

✏️ [[CyTech/Ing2/S1/ReseauxAvances/TDs/TD1_Performanes_des_Reseaux.pdf|Énoncé TD1 (PDF)]]

> [!info] Mode d'emploi
> Chaque question est recopiée **en entier**, suivie de sa correction repliée (clique pour l'ouvrir dans Obsidian). Chaque correction donne la formule, l'application numérique et le résultat. Tous les calculs ont été vérifiés à la machine.

---

## Partie I : Transmission numérique de l'information

### Exercice 1.1 : dB et dBm

> [!question] Question 1
> Un signal est émis avec une puissance de 10 mW et reçu avec 0.5 mW. Calculer l'atténuation en décibels.

> [!success]- Correction
> 📐 **Formule :** $A_{dB} = 10\log_{10}\dfrac{P_e}{P_r}$ ($P_e$ émise, $P_r$ reçue, même unité)
> 🔢 **Calcul :**
> $$A = 10\log_{10}\frac{P_e}{P_r} = 10\log_{10}\frac{10}{0{,}5} = 10\log_{10}20 \approx \mathbf{13{,}0\ dB}$$

> [!question] Question 2
> Soit la liaison suivante. Calculer la puissance reçue en dBm puis en mW.
>
> | Élément | Valeur |
> |---|---|
> | Puissance émise | 10 dBm |
> | Câble section A | 8 dB d'atténuation |
> | Amplificateur | gain 20 dB |
> | Câble section B | 14 dB d'atténuation |
> | 2 connecteurs | 0.5 dB chacun |

> [!success]- Correction
> 📐 **Formule :** $P_r(\text{dBm}) = P_e(\text{dBm}) + \sum \text{gains (dB)} - \sum \text{pertes (dB)}$, puis $P(\text{mW}) = 10^{P(\text{dBm})/10}$
> 🔢 **Calcul :**
> En dB on **additionne** gains et pertes :
> $$P_r = 10 - 8 + 20 - 14 - 2\times0{,}5 = \mathbf{7\ dBm}$$
> $$P_r(\text{mW}) = 10^{7/10} \approx \mathbf{5{,}01\ mW}$$
> Contrôle : 10 dBm = 10 mW, on a perdu 3 dB au total, donc environ la moitié : 5 mW ✔︎

### Exercice 1.2 : Codages en ligne

> [!note] Énoncé
> On transmet la suite binaire suivante : 1 0 0 1 1 0 1, à 1 Mbits/s.
> 1. Tracer le chronogramme NRZ (1 → +V, 0 → −V).
> 2. Tracer le chronogramme Manchester (convention IEEE 802.3 : 0 = haut→bas, 1 = bas→haut, transition au milieu du bit).
> 3. Tracer le chronogramme Manchester Différentiel.

> [!success]- Correction
> À 1 Mbit/s, chaque bit dure 1 µs.
> ```
> 1. NRZ  (1 → +V, 0 → −V)
>         1       0       0       1       1       0       1
> +V │───────┐               ┌───────────────┐       ┌───────
> -V │       └───────────────┘               └───────┘
>
> 2. Manchester IEEE 802.3  (0 = haut→bas, 1 = bas→haut au milieu du bit)
>         1       0       0       1       1       0       1
> +V │   ┌───────┐   ┌───┐       ┌───┐   ┌───────┐       ┌───
> -V │───┘       └───┘   └───────┘   └───┘       └───────┘
>
> 3. Manchester différentiel  (0 = même sens que la précédente, 1 = sens inverse)
>         1       0       0       1       1       0       1
> +V │   ┌───┐   ┌───┐   ┌───────┐       ┌───┐   ┌───────┐
> -V │───┘   └───┘   └───┘       └───────┘   └───┘       └───
> ```
> **Manchester** : seule compte la transition **au milieu** du bit. Entre deux bits identiques (0 0 ou 1 1), il faut une transition en plus, en limite de bit, pour revenir au bon niveau.
>
> **Manchester différentiel** : il faut une hypothèse de départ. Ici le 1er bit est codé bas→haut (comme en IEEE). Ensuite, sens des transitions au milieu : ↑ ↑ ↑ ↓ ↑ ↑ ↓ (0 = même sens que la précédente, 1 = on inverse). **Écris toujours ton hypothèse de départ.**

### Exercice 1.3 : Lecture d'un signal modulé

> [!note] Énoncé
> On transmet la séquence binaire suivante 011010001101011 avec le signal analogique suivant :
>
> ![[TD1 - Ex1.3 signal modulé.png]]

> [!question] Question 1
> Quel est le procédé de modulation utilisé par ce modem ?

> [!success]- Correction
> Il y a 15 bits et le graphe montre **5 intervalles de 1 ms**, avec une période de sinusoïde par intervalle.
>
> C'est une modulation **combinée amplitude + phase**. D'un intervalle à l'autre, l'amplitude change (crêtes à A2, A3 ou A4) **et** la phase aussi : certains intervalles commencent en montant, d'autres en descendant (déphasage de 180°). Cela donne 4 amplitudes × 2 phases = **8 états**.

> [!question] Question 2
> Combien de bits sont transmis par moment élémentaire ?

> [!success]- Correction
> 📐 **Formule :** $n = \log_2 V$ ($n$ bits par symbole, $V$ valence = nombre d'états)
> 🔢 **Calcul :**
> $V = 8 \Rightarrow n = \log_2 8 = \mathbf{3\ bits}$.
> Contrôle : 15 bits / 5 symboles = 3 ✔︎. Les symboles sont 011 · 010 · 001 · 101 · 011 ; le 1er et le 5e sont identiques, et sur le graphe le 1er et le 5e intervalle ont bien la même forme.

> [!question] Question 3
> Quel est le débit binaire ?

> [!success]- Correction
> 📐 **Formule :** $D = R\log_2 V$ avec $R = \dfrac{1}{\Delta}$ ($\Delta$ durée d'un symbole)
> 🔢 **Calcul :**
> Un symbole par ms, donc $R = 1000$ Bd et
> $$D = R\log_2 V = 1000 \times 3 = \mathbf{3000\ bit/s}$$

### Exercice 1.4 : Valence, rapidité, débit

> [!question] Question 1
> Un émetteur envoie 500 symboles en 2 secondes. Quelle est sa rapidité de modulation ?

> [!success]- Correction
> 📐 **Formule :** $R = \dfrac{\text{nombre de symboles}}{\text{durée (s)}}$ (en bauds)
> 🔢 **Calcul :**
> $R = \dfrac{k}{T} = \dfrac{500}{2} = \mathbf{250\ Bd}$

> [!question] Question 2
> Une modulation utilise 16 états distincts.
> a) Quelle est sa valence ?
> b) Combien de bits représente chaque symbole ?

> [!success]- Correction
> 📐 **Formule :** valence $V$ = nombre d'états ; $n = \log_2 V$
> 🔢 **Calcul :**
> a) Valence = nombre d'états = **16**.
> b) $\log_2 16 = \mathbf{4\ bits}$ par symbole.

> [!question] Question 3
> On veut un débit de 9600 bit/s avec une valence de 4.
> - Quelle rapidité de modulation faut-il ?
> - Quelle est alors la durée d'un symbole (moment élémentaire) ?

> [!success]- Correction
> 📐 **Formule :** $D = R\log_2 V \Rightarrow R = \dfrac{D}{\log_2 V}$ ; $\Delta = \dfrac{1}{R}$
> 🔢 **Calcul :**
> $R = \dfrac{D}{\log_2 V} = \dfrac{9600}{2} = \mathbf{4800\ Bd}$
> $\Delta = \dfrac{1}{R} = \dfrac{1}{4800} \approx \mathbf{208\ µs}$

> [!question] Question 4
> Sur une fibre, on module à 100 MBd avec une valence de 4.
> - Quel est le débit binaire ?
> - Combien de temps faut-il pour transmettre un fichier de 50 Mo ? (1 octet = 8 bits, 1 Mo = 8 Mbit)

> [!success]- Correction
> 📐 **Formule :** $D = R\log_2 V$ ; $T = \dfrac{\text{taille (bits)}}{D}$
> 🔢 **Calcul :**
> $D = 100\times10^6 \times \log_2 4 = \mathbf{200\ Mbit/s}$
> 50 Mo = 400 Mbit, donc $T = \dfrac{400}{200} = \mathbf{2\ s}$.

---

## Partie II : Performances d'un réseau

### Exercice 2.1 : Un paquet, deux routeurs

> [!note] Énoncé
> Une machine A envoie un paquet de 1250 B à une machine B via deux routeurs. Les trois liens ont pour caractéristiques :
>
> | Lien | Débit | Longueur |
> |---|---|---|
> | A → R1 | 100 Mbit/s | 2 km (fibre) |
> | R1 → R2 | 10 Mbit/s | 500 km (fibre) |
> | R2 → B | 1 Gbit/s | 100 m (cuivre) |
>
> Vitesse de propagation 2 × 10⁸ m/s en fibre, 2.3 × 10⁸ m/s en cuivre. Le délai de traitement vaut 50 µs par routeur, le réseau est vide.

> [!question] Question a
> Calculer les trois délais de transmission et les trois délais de propagation.

> [!success]- Correction
> 📐 **Formule :** $T_{trans} = \dfrac{L}{D}$ ($L$ taille en bits, $D$ débit en bit/s) ; $T_{prop} = \dfrac{d}{v}$ ($d$ distance en m, $v$ vitesse en m/s)
> 🔢 **Calcul :**
> Paquet : 1250 B = **10 000 bits**.
>
> | Lien | $T_{trans} = L/D$ | $T_{prop} = d/v$ |
> |---|---|---|
> | A → R1 | $10^4 / 10^8$ = **100 µs** | $2000 / (2\times10^8)$ = **10 µs** |
> | R1 → R2 | $10^4 / 10^7$ = **1 ms** | $5\times10^5 / (2\times10^8)$ = **2,5 ms** |
> | R2 → B | $10^4 / 10^9$ = **10 µs** | $100 / (2{,}3\times10^8)$ ≈ **0,43 µs** |

> [!question] Question b
> En déduire le délai de bout en bout pour ce paquet unique.

> [!success]- Correction
> 📐 **Formule :** $T = \sum_{\text{liens}} (T_{trans} + T_{prop}) + \sum_{\text{routeurs}} T_{trait}$
> 🔢 **Calcul :**
> Store-and-forward : on additionne tout, plus 2 × 50 µs de traitement.
> $$T = (100 + 1000 + 10) + (10 + 2500 + 0{,}43) + 100 \approx \mathbf{3{,}72\ ms}$$

> [!question] Question c
> Quelle composante domine, pourquoi ?

> [!success]- Correction
> Ce qui domine : la **propagation sur R1 → R2** (2,5 ms, 67 % du total, à cause des 500 km), puis la **transmission sur R1 → R2** (1 ms, lien le plus lent). Les autres termes sont négligeables.

> [!question] Question d
> On remplace le lien central par un lien à 100 Mbit/s. Quel est le nouveau délai ? Le gain est-il proportionnel ?

> [!success]- Correction
> 📐 **Formule :** même formule : $T = \sum (T_{trans} + T_{prop}) + \sum T_{trait}$, avec $T_{trans} = L/D$ recalculé pour le nouveau débit
> 🔢 **Calcul :**
> La transmission du lien central passe de 1 ms à 100 µs.
> $$T = (100 + 100 + 10) + 2510{,}43 + 100 \approx \mathbf{2{,}82\ ms}$$
> On a multiplié le débit par 10, mais le délai ne baisse que de **24 %** (3,72 → 2,82 ms). Le gain **n'est pas proportionnel** : la propagation (2,5 ms) ne dépend pas du débit, seulement de la distance.

### Exercice 2.2 : 200 paquets à la suite

> [!note] Énoncé
> On reprend la topologie de l'exercice 2.1, mais A envoie maintenant **200 paquets** consécutifs de 1250 B.

> [!question] Question a
> Calculer le temps total jusqu'à la réception complète du 200ᵉ paquet.

> [!success]- Correction
> 📐 **Formule :** $T_N = T_1 + (N-1) \times T_{trans,\ goulot}$ ($T_1$ délai d'un paquet seul, goulot = lien le plus lent)
> 🔢 **Calcul :**
> Les paquets se suivent en **pipeline** : pendant que R1 envoie le paquet 1 vers R2, A envoie déjà le paquet 2. Le lien le plus lent (R1 → R2, 1 ms par paquet) impose le rythme. Le 1er paquet arrive après 3,72 ms, puis il en arrive un toutes les 1 ms :
> $$T_{200} = T_1 + 199 \times 1\ \text{ms} = 3{,}72 + 199 \approx \mathbf{202{,}7\ ms}$$

> [!question] Question b
> Quel est le débit utile moyen perçu par B ?

> [!success]- Correction
> 📐 **Formule :** $D_{utile} = \dfrac{\text{bits reçus}}{\text{temps total}}$
> 🔢 **Calcul :**
> $$\frac{200 \times 10\,000\ \text{bits}}{0{,}2027\ \text{s}} \approx \mathbf{9{,}87\ Mbit/s}$$
> C'est presque le débit du goulot (10 Mbit/s).

> [!question] Question c
> Comparer au débit qu'on obtiendrait en multipliant simplement 200× le résultat de l'exercice 2.1. Commenter.

> [!success]- Correction
> 200 × 3,72 ms = **744 ms**, soit un débit de 2,7 Mbit/s seulement (3,7 fois moins). Ce calcul est faux car il suppose qu'on attend l'arrivée de chaque paquet avant d'envoyer le suivant. En réalité, les liens travaillent en parallèle : la propagation et les autres liens ne se paient **qu'une fois**, seul le goulot se paie 200 fois.

### Exercice 2.3 : Liaison asynchrone RS-232

> [!note] Énoncé
> Une liaison série asynchrone (type RS-232) transmet à 9600 bit/s. Chaque caractère est encadré selon le format 1 bit de start, 8 bits de données, 1 bit de parité, 1 bit de stop.

> [!question] Question 1
> Calculer la durée d'un bit, puis la durée de transmission d'un caractère.

> [!success]- Correction
> 📐 **Formule :** $t_{bit} = \dfrac{1}{D}$ ; $t_{car} = (\text{nb de bits par caractère}) \times t_{bit}$
> 🔢 **Calcul :**
> Bit : $\dfrac{1}{9600} \approx \mathbf{104{,}2\ µs}$.
> Un caractère = 1 start + 8 données + 1 parité + 1 stop = **11 bits**, soit $11 \times 104{,}2 \approx \mathbf{1{,}146\ ms}$.

> [!question] Question 2
> En déduire le débit utile (données seules) et le rendement de la liaison.

> [!success]- Correction
> 📐 **Formule :** $\eta = \dfrac{\text{bits utiles}}{\text{bits envoyés}}$ ; $D_{utile} = \eta \times D$
> 🔢 **Calcul :**
> Rendement $\eta = \dfrac{8}{11} \approx \mathbf{72{,}7\ \%}$.
> Débit utile $= 9600 \times \dfrac{8}{11} \approx \mathbf{6982\ bit/s}$.

> [!question] Question 3
> Combien de temps faut-il pour transmettre un fichier de 1 kio (1024 octets) ? Comparer avec une liaison synchrone au même débit (surcoût de trame négligé).

> [!success]- Correction
> 📐 **Formule :** asynchrone : $T = N_{car} \times t_{car}$ ; synchrone : $T = \dfrac{N_{octets} \times 8}{D}$
> 🔢 **Calcul :**
> Asynchrone : 1024 caractères × 1,146 ms ≈ **1,173 s**.
> Synchrone (pas de start/parité/stop) : $\dfrac{1024 \times 8}{9600} \approx \mathbf{0{,}853\ s}$.
> L'asynchrone est 37,5 % plus lent (rapport 11/8).

### Exercice 2.4 : Satellite

> [!note] Énoncé
> Un satellite situé à 36000 km de la surface de la Terre fait le relais entre deux stations terrestres comme illustré dans la figure. La vitesse de propagation de l'information entre le satellite et une station terrestre est égale à celle de la lumière, à savoir 3 × 10⁸ m/s. On suppose qu'une des deux stations émet un message vers l'autre station de taille 800 bits et avec un débit binaire de 64 Kbits/s.
>
> ![[TD1 - Ex2.4 satellite.png]]

> [!question] Question 1
> Calculez le temps de transmission du message.

> [!success]- Correction
> 📐 **Formule :** $T_{trans} = \dfrac{L}{D}$ ($L$ en bits, $D$ en bit/s)
> 🔢 **Calcul :**
> $T_{trans} = \dfrac{800}{64\,000} = \mathbf{12{,}5\ ms}$

> [!question] Question 2
> Calculez le temps de transfert.

> [!success]- Correction
> 📐 **Formule :** $T_{transfert} = T_{trans} + T_{prop}$ avec $T_{prop} = \dfrac{d}{v}$
> 🔢 **Calcul :**
> Le signal monte puis redescend : $d = 2 \times 36\,000$ km.
> $$T_{prop} = \frac{7{,}2\times10^7}{3\times10^8} = 240\ \text{ms}$$
> $$T_{transfert} = 12{,}5 + 240 = \mathbf{252{,}5\ ms}$$
> On suppose que le satellite relaie le signal au fil de l'eau. S'il attendait tout le message avant de le réémettre, on compterait 2 × 12,5 ms, soit 265 ms.

### Exercice 2.5 : Shannon

> [!tip] Rappel
> $C = W\log_2(1 + S/N)$, avec S/N **converti en rapport** : $S/N = 10^{(S/N)_{dB}/10}$.

> [!question] Question 1
> Une ligne téléphonique a une bande passante de 3000 Hz et un rapport signal/bruit de 20 dB. Quelle est la capacité maximale théorique de la voie en bps ?

> [!success]- Correction
> 📐 **Formule :** Shannon : $C = W\log_2(1 + S/N)$ avec $S/N = 10^{(S/N)_{dB}/10}$
> 🔢 **Calcul :**
> 20 dB → 100. $C = 3000\log_2 101 \approx \mathbf{19{,}97\ kbit/s}$ (≈ 20 kbit/s).

> [!question] Question 2
> Quelle est la capacité d'une ligne pour téléimprimeur de largeur de bande de 300 Hz et un rapport signal/bruit de 3 dB ?

> [!success]- Correction
> 📐 **Formule :** Shannon : $C = W\log_2(1 + S/N)$ avec $S/N = 10^{(S/N)_{dB}/10}$
> 🔢 **Calcul :**
> 3 dB → ≈ 2. $C = 300\log_2 3 \approx \mathbf{475\ bit/s}$.

> [!question] Question 3
> Le rapport signal sur bruit d'une voie de transmission est de 30 dB, sa largeur de bande est de 2 MHz. Quelle est approximativement la capacité de cette voie ?

> [!success]- Correction
> 📐 **Formule :** Shannon : $C = W\log_2(1 + S/N)$ avec $S/N = 10^{(S/N)_{dB}/10}$
> 🔢 **Calcul :**
> 30 dB → 1000. $C = 2\times10^6\log_2 1001 \approx \mathbf{19{,}9\ Mbit/s}$ (≈ 20 Mbit/s).
> Astuce : $\log_2 1001 \approx \log_2 1024 = 10$, donc $C \approx 10W$.

> [!question] Question 4
> Quelle est la capacité d'une ligne dont la bande passante est de 175 kHz et un rapport signal/bruit de 17 dB ?

> [!success]- Correction
> 📐 **Formule :** Shannon : $C = W\log_2(1 + S/N)$ avec $S/N = 10^{(S/N)_{dB}/10}$
> 🔢 **Calcul :**
> 17 dB → $10^{1{,}7} \approx 50{,}1$. $C = 175\,000\log_2 51{,}1 \approx \mathbf{993\ kbit/s}$ (≈ 1 Mbit/s).

### Exercice 2.6 : Dimensionner un modem

> [!question] Question 1
> Combien de bits par signal devra avoir un modem afin de transmettre à 28800 bps sur une ligne téléphonique de bande passante de 3000 Hz ?

> [!success]- Correction
> 📐 **Formule :** Nyquist : $D = 2W\log_2 V \Rightarrow \log_2 V = \dfrac{D}{2W}$
> 🔢 **Calcul :**
> Nyquist : $D = 2W\log_2 V$, donc $\log_2 V = \dfrac{28\,800}{2 \times 3000} = 4{,}8$.
> Un nombre de bits est entier : il faut **5 bits par signal** ($V = 32$ états).

> [!question] Question 2
> Quel devra être le rapport signal sur bruit minimum pour que cette ligne puisse transmettre à 28800 bps ?

> [!success]- Correction
> 📐 **Formule :** Shannon : $C = W\log_2(1 + S/N) \Rightarrow S/N = 2^{C/W} - 1$, puis $(S/N)_{dB} = 10\log_{10}(S/N)$
> 🔢 **Calcul :**
> Shannon : $28\,800 = 3000\log_2(1 + S/N)$, donc $\log_2(1+S/N) = 9{,}6$.
> $S/N = 2^{9{,}6} - 1 \approx 775$, soit $10\log_{10}775 \approx \mathbf{28{,}9\ dB}$.

### Exercice 2.7 : Image TV

> [!note] Énoncé
> Une image TV numérisée doit être transmise à partir d'une source qui utilise une matrice d'affichage de 640x880 pixels, chacun des pixels pouvant prendre 256 valeurs d'intensité différentes de niveau de gris. On suppose que 30 images sont envoyées par seconde.

> [!question] Question 1
> Quel est le débit D de la source en Mb/s ?

> [!success]- Correction
> 📐 **Formule :** $D = \text{nb de pixels} \times \text{bits par pixel} \times \text{images/s}$, avec bits par pixel $= \log_2(\text{nb de niveaux})$
> 🔢 **Calcul :**
> 256 niveaux de gris = 8 bits par pixel.
> $$D = 640 \times 880 \times 8 \times 30 = 135\,168\,000\ \text{bit/s} \approx \mathbf{135{,}2\ Mbit/s}$$

> [!question] Question 2
> L'image TV est transmise sur une voie de largeur de bande 12 MHz et un rapport signal/bruit de 35 dB. Déterminer la capacité de la voie.

> [!success]- Correction
> 📐 **Formule :** Shannon : $C = W\log_2(1 + S/N)$ avec $S/N = 10^{(S/N)_{dB}/10}$
> 🔢 **Calcul :**
> 35 dB → $S/N = 10^{3{,}5} \approx 3162$.
> $$C = 12\times10^6 \times \log_2 3163 \approx 12\times10^6 \times 11{,}63 \approx \mathbf{139{,}5\ Mbit/s}$$
> $D < C$ : la transmission **est possible**, de justesse.

> [!question] Question 3
> Déterminer le débit pour une image couleur.

> [!success]- Correction
> 📐 **Formule :** $D = \text{nb de pixels} \times \text{bits par pixel} \times \text{images/s}$ (couleur : 3 × 8 bits par pixel)
> 🔢 **Calcul :**
> On suppose 3 composantes (RVB) de 8 bits, soit 24 bits par pixel : $D = 3 \times 135{,}2 \approx \mathbf{405{,}5\ Mbit/s}$.
> Comme $D > C$, la transmission en couleur est **impossible** sur cette voie sans compression. (Hypothèse à écrire sur ta copie : l'énoncé ne précise pas le codage couleur.)
