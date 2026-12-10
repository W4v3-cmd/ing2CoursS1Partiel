---
type: fiche
cours: "[[Réseaux avancés]]"
chapitre: 2
maîtrise: "à revoir"
tags:
  - fiche
  - réseau
  - tcp
  - ing2
---
# Ch2 · TCP avancé
⬆️ [[Réseaux avancés]] · ⬅️ [[RA - Ch1 Performances des réseaux|Ch1]] · ✏️ [[RA - TD2 corrigé|TD2 corrigé]]

📘 [[CyTech/Ing2/S1/ReseauxAvances/Cours/Chapitre2_TCP_avancé.pdf|Cours TCP avancé]] · ✏️ [[CyTech/Ing2/S1/ReseauxAvances/TDs/TD2_Couche_TCP_Avancée.pdf|TD2]] · 🦈 [[CyTech/Ing2/S1/ReseauxAvances/TDs/TP_Wiresharkk_TCP.pdf|TP Wireshark]]

> [!tip] Rentabilité : très élevée
> Le TD2 fait partie des exercices de l'examen. Il tourne autour de 4 savoir-faire : **lire une capture** (handshake, Seq/Ack, options), **calculer avec la fenêtre** (W/RTT, BDP, Window Scale), **dérouler cwnd** (Slow Start, Congestion Avoidance, pertes) et **SACK**.

## 1. 🧮 Les formules et règles à connaître

| Quoi | Formule / règle |
|---|---|
| Débit max avec une fenêtre W | $D \leq \dfrac{W}{RTT}$ |
| Envoyer et attendre | $D = \dfrac{\text{MSS}}{RTT}$ (un segment par aller-retour) |
| **BDP** (produit bande passante × délai) | $BDP = D_{lien} \times RTT$ : la quantité de données « en vol » pour saturer le lien |
| Saturer le lien | il faut une fenêtre $W \geq BDP$ |
| Fenêtre réelle avec Window Scale | $W = \text{Win} \times 2^{WS}$ (sauf dans les SYN) |
| Fenêtre d'envoi effective | $\min(\text{cwnd}, \text{fenêtre annoncée})$ |
| MSS | $MSS = MTU - 20\ (IP) - 20\ (TCP)$ → 1460 pour 1500 |
| Ack | **numéro du prochain octet attendu** = Seq + Len |

> [!important] Pièges classiques
> - **Octets ↔ bits** : la fenêtre est en **octets**, le débit en **bits/s**. $65\,535$ o $\times 8 / RTT$.
> - **Window Scale** : WS=7 veut dire facteur $2^7 = 128$. Dans les captures, Wireshark affiche parfois directement « WS=128 » (le facteur).
> - Le SYN et le FIN **consomment 1 numéro de séquence** : après le handshake, Seq = 1 (en relatif).
> - Un **Ack** acquitte tout ce qui précède (acquittement **cumulatif**).

## 2. 🤝 Connexion

### Ouverture : poignée de main en 3 temps
1. **SYN** (seq = n) : le client propose son numéro de séquence initial et ses options.
2. **SYN + ACK** (seq = m, ack = n + 1) : le serveur accepte, propose le sien.
3. **ACK** (ack = m + 1) : connexion établie dans les deux sens.

États : client CLOSED → **SYN_SENT** → ESTABLISHED ; serveur CLOSED → **LISTEN** → **SYN_RCVD** → ESTABLISHED.

### Fermeture en 4 temps
**FIN → ACK → FIN → ACK**. TCP est **full-duplex** : un FIN ne ferme qu'un sens (connexion « semi-fermée » entre les deux).
- Côté qui ferme en premier : FIN_WAIT_1 → FIN_WAIT_2 → **TIME_WAIT** (attend **2 × MSL**, pour être sûr que le dernier ACK est arrivé et que les vieux segments ont disparu) → CLOSED.
- Autre côté : CLOSE_WAIT → LAST_ACK → CLOSED.
- **RST** = fermeture brutale (erreur, refus).

## 3. 📦 Le segment TCP

En-tête de **20 octets minimum** + options.

| Champ | Rôle |
|---|---|
| Ports source / destination | identifient les processus (16 bits chacun) → **multiplexage** |
| Numéro de séquence | n° du **premier octet** de données du segment |
| Numéro d'acquittement | **prochain octet attendu** (valide si ACK = 1) |
| Data Offset | longueur de l'en-tête en mots de 32 bits |
| Window | nombre d'octets que **l'émetteur de ce segment** peut encore recevoir |
| Checksum | sur un pseudo-en-tête IP + en-tête TCP + données |

**Drapeaux** : URG (urgence) · **ACK** (champ Ack valide) · **PSH** (livrer immédiatement à l'application) · **RST** (réinitialiser) · **SYN** (établissement) · **FIN** (fin d'envoi).

**Options négociées dans le SYN** : **MSS** (taille max de segment acceptée), **Window Scale** (fenêtre sur plus de 16 bits, facteur fixé au handshake), **SACK-Permitted** (autorise les SACK), **Timestamps** (mesure du RTT).

> [!note] Pourquoi Window Scale ?
> Le champ Window fait **16 bits** → **65 535 octets** max. Sur un lien rapide et lointain (gros BDP), c'est trop petit : $65\,535 \times 8 / 0{,}08 \approx 6{,}5$ Mbit/s max avec un RTT de 80 ms, même sur un lien à 1 Gbit/s.

## 4. 🪟 Fiabilité et fenêtre glissante

- **Envoyer et attendre** : fiable mais lent (1 segment par RTT).
- **Fenêtre glissante** : on envoie toute la fenêtre sans attendre ; chaque ACK fait glisser la fenêtre. En TCP, la fenêtre se compte **en octets**, fixée par le **récepteur** et mise à jour dans chaque ACK (**contrôle de flux**).
- Les 4 zones : A déjà acquitté · B envoyé, en attente d'ACK · C envoyable tout de suite · D pas encore envoyable.
- **Perte** : le récepteur ré-acquitte le dernier octet reçu en séquence (ACK dupliqués) ; l'émetteur retransmet sur **timeout** (ou Fast Retransmit).
- **ACK perdu** : pas grave, l'ACK suivant (cumulatif) couvre tout.
- **RTO** (délai de retransmission) calculé à partir d'une **moyenne glissante des RTT**. Trop court → retransmissions inutiles (aggrave la congestion) ; trop long → réaction lente aux vraies pertes.

### Le problème de l'ACK cumulatif → SACK
Après un timeout, l'émetteur ne sait pas ce qui est arrivé **après** le trou. Deux stratégies : retransmettre seulement le segment perdu (lent s'il y a plusieurs trous) ou toute la fenêtre (gaspillage).
**SACK** (RFC 2018, option négociée par **SACK-Permitted**) : le récepteur signale des **blocs reçus** hors séquence, écrits [premier octet reçu ; octet qui suit le dernier reçu]. L'émetteur ne retransmet que les trous.

## 5. 🚦 Contrôle de congestion

> [!important] Flux ≠ congestion
> **Contrôle de flux** = protéger le **récepteur** (fenêtre annoncée). **Contrôle de congestion** = protéger le **réseau** (**cwnd**, calculée par l'émetteur). On envoie **min(cwnd, fenêtre annoncée)**.

Variables : **cwnd** (initialisée à 1 MSS) et **ssthresh** (seuil, 65 535 o au départ).

| Phase | Quand | Évolution de cwnd |
|---|---|---|
| **Slow Start** | cwnd ≤ ssthresh | +1 MSS par ACK → **×2 par RTT** (exponentiel) |
| **Congestion Avoidance** | cwnd > ssthresh | +MSS²/cwnd par ACK → **+1 MSS par RTT** (linéaire) |
| **Perte par timeout** | RTO expiré | ssthresh = cwnd/2 ; **cwnd = 1 MSS** → retour Slow Start |
| **Perte par 3 ACK dupliqués** | Fast Retransmit + Fast Recovery | ssthresh = cwnd/2 ; cwnd = ssthresh (+3 provisoirement) → Congestion Avoidance |

### Fast Retransmit
Un segment hors séquence déclenche un **ACK dupliqué immédiat**. Un seul ACK dupliqué peut venir d'un simple **réordonnancement** ; **3 ACK dupliqués** = forte présomption de perte → on retransmet **tout de suite**, sans attendre le timeout.

### Fast Recovery (algorithme du cours)
1. Au **3ᵉ ACK dupliqué** : ssthresh = cwnd/2 (min. 2 MSS) ; retransmettre le segment manquant ; **cwnd = ssthresh + 3 MSS** (les 3 segments qui ont provoqué les ACK sont sortis du réseau).
2. Pour chaque ACK dupliqué **supplémentaire** : **cwnd += 1 MSS**.
3. À l'**ACK de nouvelles données** : **cwnd = ssthresh** → Congestion Avoidance.

Pourquoi ne pas repartir à 1 ? Les ACK dupliqués prouvent que des segments **arrivent encore** : le réseau n'est pas bloqué.

```
cwnd
  │            perte (3 dup ACK)
  │          ╱│        ╱│ timeout
  │        ╱  │      ╱  │
  │ ssthresh ─┼─ ─ ╱    │
  │     │     └──╱      │     ╱
  │    ╱  SS → CA       │   ╱  (SS puis CA)
  │  ╱                  └─╱
  └──────────────────────────── RTT
```

### Au-delà
SACK (RFC 2018), Window Scale et Timestamps (RFC 1323), variantes **Reno**, **CUBIC** (Linux), **BBR** (Google, fondé sur débit et latence au lieu des pertes), **ECN** (les routeurs signalent la congestion avant de jeter).

## 6. ✅ Auto-test express

1. Que vaut Ack après réception de Seq=1, Len=517 ? → **518**
2. Win=506 avec WS=128 : fenêtre réelle ? → **64 768 octets**
3. Fenêtre de 65 535 o, RTT de 100 ms : débit max ? → **≈ 5,2 Mbit/s**
4. BDP d'un lien à 1 Gbit/s, RTT 20 ms ? → **2,5 Mo**
5. cwnd = 24, 3 ACK dupliqués : ssthresh et cwnd ? → **12 et 15** (puis 12 à l'ACK de nouvelles données)
6. cwnd = 24, timeout : ssthresh et cwnd ? → **12 et 1**
7. Pourquoi 3 ACK dupliqués et pas 1 ? → un seul peut être un **réordonnancement**
8. Qui protège le récepteur, qui protège le réseau ? → **fenêtre annoncée** / **cwnd**
