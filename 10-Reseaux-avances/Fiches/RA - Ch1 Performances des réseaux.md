---
type: fiche
cours: "[[Réseaux avancés]]"
chapitre: 1
maîtrise: "à revoir"
tags:
  - fiche
  - réseau
  - ing2
---
# Ch1 · Performances des réseaux
⬆️ [[Réseaux avancés]] · ✏️ [[RA - TD1 corrigé|TD1 corrigé]]

📘 [[CyTech/Ing2/S1/ReseauxAvances/Cours/Cours_Réseaux_avancés.pdf|Cours (slides 1 à 52)]] · ✏️ [[CyTech/Ing2/S1/ReseauxAvances/TDs/TD1_Performanes_des_Reseaux.pdf|TD1]]

> [!tip] Rentabilité : très élevée
> Le prof a annoncé que les **exercices** de l'examen portent sur les TD1 à TD3. Le TD1, c'est ce chapitre : des **formules à appliquer**. Les questions de cours peuvent tomber sur les définitions (codages, modulation, latence, gigue, bufferbloat…).

## 1. 🧮 Les 10 formules à connaître par cœur

| # | Quoi | Formule | Unités |
|---|---|---|---|
| 1 | Gain / atténuation | $A_{dB} = 10\log_{10}\dfrac{P_1}{P_2}$ (atténuation, $P_1$ émise, $P_2$ reçue) | dB |
| 2 | Puissance absolue | $P_{dBm} = 10\log_{10}\dfrac{P}{1\ \text{mW}}$ et $P_{mW} = 10^{P_{dBm}/10}$ | dBm ↔ mW |
| 3 | Bilan de liaison | $P_{reçue}(dBm) = P_{émise}(dBm) + \sum \text{gains} - \sum \text{pertes}$ | on **additionne** les dB |
| 4 | Rapidité de modulation | $R = \dfrac{1}{\Delta} = \dfrac{k}{T}$ ($\Delta$ = durée d'un symbole) | baud (Bd) |
| 5 | Débit binaire | $D = R \log_2 V$ ($V$ = valence = nombre d'états) | bit/s |
| 6 | Nyquist (canal sans bruit) | $D_{max} = 2W\log_2 V$ (donc $R_{max} = 2W$) | bit/s |
| 7 | Shannon (canal bruité) | $C = W\log_2\left(1 + \dfrac{S}{N}\right)$ | bit/s |
| 8 | S/N en dB | $(S/N)_{dB} = 10\log_{10}(S/N)$, donc $S/N = 10^{(S/N)_{dB}/10}$ | — |
| 9 | Délais | $T_{trans} = \dfrac{L\ \text{(bits)}}{D}$ ; $T_{prop} = \dfrac{d}{v}$ ; $T_{transfert} = T_{trans} + T_{prop}$ | s |
| 10 | Rendement | $\eta = \dfrac{\text{débit utile}}{\text{débit binaire}} = \dfrac{\text{bits de données}}{\text{bits envoyés}}$ | % |

> [!important] Pièges classiques
> - **Le S/N de Shannon n'est jamais en dB** : convertir d'abord. 20 dB → 100, 30 dB → 1000, 3 dB → ≈ 2, 10 dB → 10.
> - **Octets ↔ bits** : 1250 B = 10 000 bits. 1 Mo = 8 Mbit (convention du TD).
> - **dB + dB** : on additionne des dB et des dBm, jamais des mW.
> - **$\log_2$ à la calculatrice** : $\log_2 x = \dfrac{\ln x}{\ln 2} = \dfrac{\log_{10} x}{0{,}301}$.
> - **W** = largeur de bande = $f_{max} - f_{min}$, pas la fréquence max.

Valeurs de dB à connaître : 3 dB ≈ ×2, 10 dB = ×10, 20 dB = ×100, 30 dB = ×1000, −3 dB ≈ ÷2.

## 2. 📡 Transmettre de l'information

- **Parallèle** : un fil par bit, simultané (bus internes, imprimantes, SCSI, IDE). **Série** : un seul fil, bits l'un après l'autre (c'est ce qu'utilisent les réseaux).
- **Synchrone** : émetteur et récepteur partagent la **même horloge** ; un bit par top. Inconvénient : les horloges dérivent, donc il faut des bits assez longs ou du matériel coûteux.
- **Asynchrone** : pas d'horloge commune. Chaque caractère est encadré par un **bit de START** et un **bit de STOP** (ex. RS-232). Coût : bits en plus, donc rendement < 100 %.

### Défauts du support
| Défaut | Définition |
|---|---|
| **Atténuation** | baisse de la puissance du signal |
| **Déphasage** | décalage temporel / de phase entre signal émis et reçu |
| **Bruit** | perturbations parasites qui s'ajoutent au signal |
| **Écho** | une partie du signal réfléchie revient vers la source |

Conséquences : débit plus faible, délai plus grand, portée réduite. Solution : adapter la technique de transmission au support.

### Signal, filtres, bande passante
- Sinusoïde : $s(t) = A\sin(\omega t + \varphi)$, avec $\omega = 2\pi f = \dfrac{2\pi}{T}$. Tout signal se décompose en somme de sinusoïdes (Fourier).
- **Passe-bas** (garde les basses fréquences), **passe-haut**, **passe-bande** (garde $[f_{min}, f_{max}]$).
- Un support se comporte comme un **filtre passe-bande**. **Bande passante** : largeur de la bande où la puissance reçue dépasse la moitié de la puissance max (−3 dB).
- **Capacité** : nombre max de bits par seconde sur la voie ; elle dépend de la bande passante **et du bruit** (Shannon). Le cours note aussi : théorique $C = 2W$ (Nyquist binaire), pratique $C \approx 1{,}5W$.

## 3. 〰️ Bande de base : les codages en ligne

On envoie directement un signal « carré » sans porteuse.

| Code | Règle | À retenir |
|---|---|---|
| **NRZ** | 1 → +V, 0 → −V | simple ; longues suites de 0 ou 1 = pas de transition (perte de synchro) |
| **Manchester** (biphase) | transition **au milieu** de chaque bit. Cours : 1 = haut→bas, 0 = bas→haut. **IEEE 802.3 (TD)** : 0 = haut→bas, 1 = bas→haut | toujours une transition → le récepteur se synchronise ; spectre large |
| **Manchester différentiel** | 0 → transition **dans le même sens** que la précédente ; 1 → **sens inverse** | insensible à l'inversion des fils |
| **AMI** (bipolaire simple) | 0 → 0 V ; 1 → alternativement +V et −V | pas de composante continue |
| **BHD n** (HDB3 pour n = 3) | comme AMI, mais un groupe de 4 zéros devient **B00V** (le premier groupe : **000V**) | V = viol (même signe que le 1 précédent), B = bit de balance |

> [!warning] Convention Manchester
> Le cours et le TD n'utilisent **pas** la même convention. À l'examen, utilise celle de l'énoncé et **écris-la** en tête de ta réponse.

Limites de la bande de base : le signal carré se dégrade vite (affaiblissement, distorsion). D'où la **modulation**.

## 4. 📶 Large bande : la modulation

On fait varier une **porteuse** $A\cos(2\pi f t - \varphi)$. Le **modem** module à l'émission et démodule à la réception.

| Modulation | On fait varier | Remarque |
|---|---|---|
| **ASK** (amplitude) | $A$ | ex. 0 → A, 1 → 2A ; sensible au bruit |
| **FSK** (fréquence) | $f$ | plus robuste que l'ASK (atténuation, bruit) |
| **PSK** (phase) | $\varphi$ | ex. 0 → 0°, 1 → 180° |
| **Combinée** (QAM) | amplitude **et** phase | 4 phases × 4 amplitudes = 16 états = 4 bits/symbole |

Exemple du cours : 2400 Bd. 1 bit/symbole → 2,4 kbit/s. 16 états → $2400 \times 4 = 9{,}6$ kbit/s, **même bande passante**.

### Valence, rapidité, débit
- **Valence $V$** : nombre d'états possibles d'un symbole. Bits par symbole : $n = \log_2 V$ (donc $V = 2^n$).
- **Rapidité de modulation $R$** (baud) : symboles par seconde.
- **Débit $D$** (bit/s) : $D = R\log_2 V$. Avec $V = 2$, $D = R$.

## 5. 🎙️ Numérisation d'un signal analogique

1. **Échantillonnage** : mesurer à intervalles réguliers (temps continu → discret). **Nyquist-Shannon** : $f_e > 2 f_{max}$. Voix : 8000 éch./s.
2. **Quantification** : arrondir chaque échantillon à un niveau (valeurs continues → discrètes) ; on perd un peu de précision.
3. **Codage** : chaque niveau devient un mot de $n$ bits. Débit $= f_e \times n$ (voix : 8000 × 8 = 64 kbit/s).

## 6. ⏱️ Délais, latence, gigue

- **Temps de transmission** : $L/D$, temps pour « pousser » tous les bits sur le lien.
- **Temps de propagation** : $d/v$, temps pour qu'un bit traverse le support ($v \approx 2\times10^8$ m/s en fibre/cuivre, $3\times10^8$ dans le vide).
- **Temps de transfert** = transmission + propagation (+ traitement et attente dans les routeurs).
- **Latence / RTT** : temps aller-retour d'un petit paquet. Au-delà de 100 ms, c'est perçu comme lent.
- **Gigue (jitter)** : **variation** du délai d'un paquet à l'autre (20 ms puis 80 ms → gigue de 60 ms). Elle hache la voix et la vidéo.

> [!tip] Plusieurs routeurs (store-and-forward)
> Un routeur attend d'avoir reçu **tout** le paquet avant de le réémettre. Pour un paquet sur $k$ liens :
> $$T = \sum_i \frac{L}{D_i} + \sum_i \frac{d_i}{v_i} + \sum \text{traitements}$$
> Pour **N paquets** à la suite : $T_N = T_1 + (N-1)\dfrac{L}{D_{min}}$ (le lien le plus lent impose le rythme, c'est un **pipeline**).

## 7. 🧵 Supports physiques

| Support | Atouts | Limites |
|---|---|---|
| **Paire torsadée** | simple, pas chère, point à point | forte atténuation avec la longueur ; kb/s au-delà du km, jusqu'à 100 Mb/s sur courte distance |
| **Coaxial** | point à point ou multipoint | plus cher, plus dur à installer |
| **Fibre optique** | très grande bande passante, faible atténuation, **insensible aux perturbations électromagnétiques** | la plus chère, la plus dure à installer ; point à point |

Fibre : émetteur = codeur + DEL ou diode laser ; récepteur = décodeur + photodétecteur.

## 8. 🚦 Congestion, files d'attente, bufferbloat

- **Congestion** : on envoie plus que ce que le réseau peut traiter (arrivées simultanées, débit de sortie < débit d'entrée). Conséquences : délais, gigue, buffers pleins, **pertes** (drop). TCP voit la perte comme un signal de congestion et ralentit.
- **Ordonnancement** : **FIFO** (premier arrivé, premier servi, sans priorité) ; **FQ** Fair Queueing (une file par flux, partage équitable) ; **PQ** Priority Queueing (priorité à la VoIP, par ex.).
- **Politique de rejet** : **Tail Drop** (on jette quand la file est pleine ; méthode par défaut, provoque une **synchronisation globale** des connexions TCP) ; **AQM** (on jette ou marque **avant** que la file soit pleine).
- **Bufferbloat** : buffers géants → plus de pertes, donc TCP accélère toujours → les paquets attendent des centaines de ms. Débit max, mais latence catastrophique.
- **CoDel** : AQM qui mesure le **temps de séjour** dans la file ; au-delà de ~5 ms pendant assez longtemps, il jette ou marque (**ECN**). **FQ-CoDel** = FQ + CoDel, standard actuel pour une faible latence.

## 9. ✅ Auto-test express

1. Un signal reçu est 1000 fois plus faible qu'émis : atténuation ? → **30 dB**
2. 0 dBm = ? → **1 mW**
3. Modulation à 8 états, 1200 Bd : débit ? → **3600 bit/s**
4. Shannon : W = 4 kHz, S/N = 30 dB → **≈ 40 kbit/s** ($4000 \times \log_2 1001 \approx 4000 \times 9{,}97$)
5. Différence latence / gigue ? → latence = délai ; gigue = **variation** du délai
6. Pourquoi le bufferbloat ? → buffers trop grands, TCP ne voit pas de perte, la file grossit
7. Quel codage garantit une transition à chaque bit ? → **Manchester**
