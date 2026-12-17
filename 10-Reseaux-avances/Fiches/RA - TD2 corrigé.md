---
type: corrigé
cours: "[[Réseaux avancés]]"
chapitre: 2
tags:
  - td
  - réseau
  - tcp
  - ing2
---
# TD2 corrigé · Couche TCP avancée
⬆️ [[Réseaux avancés]] · 📄 [[RA - Ch2 TCP avancé|Fiche Ch2 TCP]]

✏️ [[CyTech/Ing2/S1/ReseauxAvances/TDs/TD2_Couche_TCP_Avancée.pdf|Énoncé TD2 (PDF)]]

> [!info] Mode d'emploi
> Chaque question est recopiée **en entier**, suivie de sa correction repliée. Tous les calculs ont été vérifiés à la machine. Quand l'énoncé laisse un choix (convention, unité), l'hypothèse est écrite : recopie-la sur ta copie.

---

## Exercice 1 : Lecture d'un handshake

> [!note] Énoncé
> On a capturé le début d'une connexion TCP. Les numéros de séquence et d'acquittement sont affichés en valeur relative (le premier numéro de séquence de chaque sens est ramené à 0). Les valeurs Win sont les valeurs brutes du champ Window de l'en-tête.
> ```
> No. Time       Source     Dest       Info
> 1   0.000000   10.0.0.5   93.0.0.9   53214 > 443 [SYN] Seq=0 Win=64240 Len=0 MSS=1460 SACK_PERM WS=128
> 2   0.024118   93.0.0.9   10.0.0.5   443 > 53214 [SYN,ACK] Seq=0 Ack=1 Win=65160 Len=0 MSS=1460 SACK_PERM WS=128
> 3   0.024207   10.0.0.5   93.0.0.9   53214 > 443 [ACK] Seq=1 Ack=1 Win=502 Len=0
> 4   0.024455   10.0.0.5   93.0.0.9   53214 > 443 [PSH,ACK] Seq=1 Ack=1 Len=517
> 5   0.048901   93.0.0.9   10.0.0.5   443 > 53214 [ACK] Seq=1 Ack=518 Win=506 Len=0
> ```

> [!question] Question a
> Identifier les trois segments de l'ouverture de connexion et le rôle de chacun.

> [!success]- Correction
> - **Trame 1 [SYN]** (client 10.0.0.5 → serveur) : demande d'ouverture. Le client choisit son numéro de séquence initial (ISN, affiché 0) et annonce ses options.
> - **Trame 2 [SYN, ACK]** (serveur → client) : le serveur accepte, choisit son propre ISN et acquitte le SYN du client (Ack = 0 + 1 = 1, car le SYN consomme un numéro).
> - **Trame 3 [ACK]** (client → serveur) : le client acquitte le SYN du serveur (Ack = 1). La connexion est établie dans les deux sens (ESTABLISHED).

> [!question] Question b
> Estimer le RTT du chemin. Justifier le choix des trames utilisées.

> [!success]- Correction
> 📐 **Formule :** $RTT = t_{\text{réponse reçue}} - t_{\text{demande envoyée}}$ (colonne Time, même côté)
> 🔢 **Calcul :**
> **RTT ≈ 24 ms.**
> - Trames 1 → 2 : 0,024118 s ≈ **24,1 ms** (le client envoie, le serveur répond).
> - Trames 4 → 5 : 0,048901 − 0,024455 ≈ **24,4 ms** (confirmation).
>
> On prend un envoi **du client** et la réponse **du serveur** : c'est un vrai aller-retour sur le réseau. L'écart 2 → 3 (89 µs) ne mesure que le temps de réaction local du client (la capture est faite chez lui).

> [!question] Question c
> Quel service est contacté ? À quoi correspond la trame 4 ? Quel est le rôle du drapeau PSH ?

> [!success]- Correction
> Port **443** : **HTTPS** (HTTP sur TLS).
> Trame 4 : les **premières données** du client, 517 octets ; en HTTPS c'est le **ClientHello TLS** (début de la négociation de chiffrement).
> **PSH** (push) : demande au récepteur de **livrer immédiatement** les données à l'application, sans attendre de remplir son tampon.

> [!question] Question d
> Quelles options sont négociées au handshake ? Pour chacune, rappeler son rôle.

> [!success]- Correction
> - **MSS = 1460** : taille maximale de segment que chacun accepte de recevoir (1500 − 20 IP − 20 TCP).
> - **SACK_PERM** : autorise les **acquittements sélectifs** (SACK) pendant la connexion.
> - **WS = 128** (Window Scale) : le champ Window sera multiplié par 128 dans tous les segments suivants, pour annoncer des fenêtres de plus de 65 535 octets.
>
> Les deux côtés les proposent dans leur SYN, donc elles sont toutes actives.

> [!question] Question e
> L'option Window Scale WS=128 indique que le champ Window doit être multiplié par 128 (soit un décalage de 7 bits). Quelle est la fenêtre de réception réellement annoncée par le serveur dans la trame 5 ? Pourquoi cette option est-elle nécessaire ?

> [!success]- Correction
> 📐 **Formule :** $W = Win \times 2^{WS}$ (ici le facteur $2^{WS}$ vaut 128)
> 🔢 **Calcul :**
> $W = 506 \times 128 = \mathbf{64\,768\ octets}$
> (Les Win des SYN, 64 240 et 65 160, ne sont **pas** multipliées : le facteur ne s'applique qu'après le handshake.)
>
> Nécessaire car le champ Window ne fait que **16 bits** : 65 535 octets au maximum. Le débit étant limité à W/RTT, une petite fenêtre bride les liens rapides ou lointains (fort BDP). Window Scale étend la fenêtre jusqu'à environ 1 Go.

> [!question] Question f
> Que vaut le champ Ack de la trame 5, et pourquoi 518 ?

> [!success]- Correction
> 📐 **Formule :** $Ack = Seq + Len$ (numéro du prochain octet attendu)
> 🔢 **Calcul :**
> **Ack = 518** = numéro du **prochain octet attendu** par le serveur.
> La trame 4 contenait les octets **1 à 517** du client (Seq = 1, Len = 517). Le serveur les a tous reçus, il attend donc l'octet $1 + 517 = 518$.

---

## Exercice 2 : Fenêtre glissante et efficacité

> [!note] Énoncé
> Un client télécharge un fichier de 10 MB depuis un serveur. Lien : 100 Mbit/s, RTT 80 ms, MSS 1460 B, pas de perte. On rappelle qu'un émetteur ne peut pas avoir plus d'une fenêtre de données en attente d'acquittement : son débit est donc au plus W/RTT. On appelle BDP (produit bande passante × délai) la quantité D × RTT.

> [!question] Question a
> Avec le principe « envoyer et attendre » (un segment, puis attente de l'ACK), quel débit obtiendrait-on ?

> [!success]- Correction
> 📐 **Formule :** $D = \dfrac{MSS}{RTT}$ (MSS en bits, RTT en s)
> 🔢 **Calcul :**
> Un segment de 1460 octets par RTT :
> $$D = \frac{1460 \times 8}{0{,}08} = \mathbf{146\ kbit/s}$$
> Soit **0,15 %** du lien à 100 Mbit/s. (En ajoutant le temps de transmission du segment, 117 µs, on trouve 145,8 kbit/s : négligeable.)

> [!question] Question b
> Calculer le BDP en octets et en segments.

> [!success]- Correction
> 📐 **Formule :** $BDP = D_{lien} \times RTT$ ; en segments : $\dfrac{BDP}{MSS}$
> 🔢 **Calcul :**
> $$BDP = 100\times10^6 \times 0{,}08 = 8 \times 10^6\ \text{bits} = \mathbf{1\,000\,000\ octets}$$
> En segments : $1\,000\,000 / 1460 \approx 684{,}9$, soit **685 segments**.

> [!question] Question c
> Quelle fenêtre annoncée minimale permet de saturer le lien ?

> [!success]- Correction
> 📐 **Formule :** $D = \dfrac{W}{RTT} \geq D_{lien} \Rightarrow W \geq D_{lien} \times RTT = BDP$
> 🔢 **Calcul :**
> Il faut $W / RTT \geq 100$ Mbit/s, donc $W \geq BDP$ : **W ≥ 1 000 000 octets** (≈ 1 Mo, 685 segments).

> [!question] Question d
> Le serveur annonce Win=65535 sans Window Scale. Quel débit obtient-on ?

> [!success]- Correction
> 📐 **Formule :** $D = \dfrac{W}{RTT}$ (W en bits, RTT en s)
> 🔢 **Calcul :**
> 65 535 est la **plus grande fenêtre possible sans Window Scale** : le champ Win fait 16 bits, et $2^{16} - 1 = 65\,535$.
> $$D = \frac{65\,535 \times 8}{0{,}08} \approx \mathbf{6{,}55\ Mbit/s}$$
> Seulement **6,5 %** du lien : c'est la fenêtre qui limite, pas le lien.

> [!question] Question e
> Le SYN annonce WS=7 (facteur 2⁷). Quel est le facteur d'échelle ? Quelle fenêtre maximale devient possible ?

> [!success]- Correction
> 📐 **Formule :** facteur $= 2^{WS}$ ; $W_{max} = 65\,535 \times 2^{WS}$
> 🔢 **Calcul :**
> Facteur $2^7 = \mathbf{128}$.
> **D'où vient 65 535 ?** Le champ Win de l'en-tête TCP fait **16 bits**. La plus grande valeur qu'on peut y écrire est $2^{16} - 1 = 65\,536 - 1 = 65\,535$ (on compte de 0 à 65 535).
> Avec Window Scale, on écrit toujours au plus 65 535 dans Win, mais le récepteur le multiplie par 128. La plus grande fenêtre possible est donc :
> Fenêtre max : $65\,535 \times 128 = \mathbf{8\,388\,480\ octets}$ (≈ 8 Mo), bien au-dessus du BDP de 1 Mo : le lien peut être **saturé** (100 Mbit/s).

> [!question] Question f
> En négligeant le démarrage lent, combien de temps dure le transfert dans le cas d) et dans le cas e) ?

> [!success]- Correction
> 📐 **Formule :** $T = \dfrac{\text{taille (bits)}}{D}$
> 🔢 **Calcul :**
> Hypothèse : 10 MB = $10 \times 10^6$ octets = **80 Mbit** (écris-la sur ta copie).
> - Cas d) : $80 / 6{,}55 \approx \mathbf{12{,}2\ s}$
> - Cas e) : $80 / 100 = \mathbf{0{,}8\ s}$
>
> Quinze fois plus rapide, juste en changeant une option.

---

## Exercice 3 : Slow Start et évitement de congestion

> [!note] Énoncé
> Une connexion TCP démarre avec cwnd = 1 MSS et ssthresh = 16 MSS. La fenêtre annoncée par le récepteur est très grande. Les événements sont : tout se passe bien jusqu'au RTT 7 ; au RTT 8 une perte est détectée par trois ACK dupliqués ; au RTT 14 une perte est détectée par timeout.

> [!question] Questions a et b
> a) Donner cwnd à chaque RTT de 1 à 20 (tableau).
> b) Indiquer la phase à chaque instant.

> [!success]- Correction
> 📐 **Formules : les 4 règles à appliquer à chaque RTT**
>
> | Situation | Nouvelle cwnd | ssthresh |
> |---|---|---|
> | **Slow Start** (tant que $cwnd < ssthresh$) | $cwnd \times 2$ | inchangé |
> | **Congestion Avoidance** (dès que $cwnd \geq ssthresh$) | $cwnd + 1$ | inchangé |
> | **3 ACK dupliqués** | $cwnd = ssthresh$ | $ssthresh = \lfloor cwnd / 2 \rfloor$ |
> | **Timeout** | $cwnd = 1$ | $ssthresh = \lfloor cwnd / 2 \rfloor$ |
>
> En cas de perte, on calcule **d'abord** le nouveau ssthresh avec l'ancienne cwnd, **puis** la nouvelle cwnd.
>
> 🔢 **Calcul :**
> Conventions (à écrire sur ta copie) :
> - la valeur du tableau est la cwnd **utilisée pendant** le RTT ;
> - en Slow Start, cwnd double mais **ne dépasse pas** ssthresh ;
> - après une perte, la nouvelle valeur s'applique **au RTT suivant** ;
> - ssthresh est arrondi à l'entier inférieur.
>
>
> | RTT | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
> |---|---|---|---|---|---|---|---|---|---|---|
> | cwnd | 1 | 2 | 4 | 8 | 16 | 17 | 18 | **19** ⚠️ | 9 | 10 |
> | phase | SS | SS | SS | SS | SS → CA | CA | CA | CA, 3 dup ACK | CA | CA |
>
> | RTT | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
> |---|---|---|---|---|---|---|---|---|---|---|
> | cwnd | 11 | 12 | 13 | **14** ⏱️ | 1 | 2 | 4 | 7 | 8 | 9 |
> | phase | CA | CA | CA | CA, timeout | SS | SS | SS | SS → CA | CA | CA |
>
> - **RTT 1 à 5, Slow Start** : 1, 2, 4, 8, 16 (doublement). À 16 on atteint ssthresh.
> - **RTT 6 à 8, Congestion Avoidance** : +1 par RTT : 17, 18, 19.
> - **RTT 8, 3 ACK dupliqués** (cwnd = 19) : ssthresh = ⌊19/2⌋ = **9**, cwnd = ssthresh = **9** (Fast Recovery), puis Congestion Avoidance : 9, 10, …, 14.
> - **RTT 14, timeout** (cwnd = 14) : ssthresh = 14/2 = **7**, cwnd = **1**, retour en Slow Start : 1, 2, 4, puis **7** (plafonné à ssthresh au lieu de 8), puis +1 : 8, 9.

> [!question] Question c
> Tracer l'allure de la courbe.

> [!success]- Correction
> ```
> cwnd
> 20 │
>    │                             ██
> 18 │                         ██  ██
>    │                     ██  ██  ██
> 16 │                 ██  ██  ██  ██
>    │                 ██  ██  ██  ██
> 14 │                 ██  ██  ██  ██                      ██
>    │                 ██  ██  ██  ██                  ██  ██
> 12 │                 ██  ██  ██  ██              ██  ██  ██
>    │                 ██  ██  ██  ██          ██  ██  ██  ██
> 10 │                 ██  ██  ██  ██      ██  ██  ██  ██  ██
>    │                 ██  ██  ██  ██  ██  ██  ██  ██  ██  ██                      ██
>  8 │             ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██                  ██  ██
>    │             ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██              ██  ██  ██
>  6 │             ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██              ██  ██  ██
>    │             ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██              ██  ██  ██
>  4 │         ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██          ██  ██  ██  ██
>    │         ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██          ██  ██  ██  ██
>  2 │     ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██      ██  ██  ██  ██  ██
>    │ ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██  ██
>    └──────────────────────────────────────────────────────────────────────────────── RTT
>      1   2   3   4   5   6   7   8   9   10  11  12  13  14  15  16  17  18  19  20
> ```
> Sur ta copie : une **exponentielle** (Slow Start), une **droite** (Congestion Avoidance), une **chute de moitié** au RTT 8 (3 ACK dupliqués), une **chute à 1** au RTT 14 (timeout), puis le cycle recommence avec ssthresh = 7.

> [!question] Question d
> Quelle quantité totale de données a été émise entre le RTT 1 et le RTT 20, avec un MSS de 1460 B ?

> [!success]- Correction
> 📐 **Formule :**
> $$Q = \left(\sum_{\text{RTT}} cwnd\right) \times MSS$$
> (on additionne les cwnd de chaque RTT, puis on multiplie par la taille d'un segment)
>
> 🔢 **Calcul :**
> Somme des cwnd :
> $$1+2+4+8+16+17+18+19+9+10+11+12+13+14+1+2+4+7+8+9 = \mathbf{185\ segments}$$
> $$185 \times 1460 = \mathbf{270\,100\ octets} \approx 270\ \text{ko}$$

> [!question] Question e
> Quelle est la fenêtre effectivement utilisée par l'émetteur si le récepteur n'annonce plus que 10 MSS ? Quel mécanisme limite alors le débit ?

> [!success]- Correction
> 📐 **Formule :**
> $$W_{eff} = \min(cwnd,\ rwnd)$$
> (cwnd = fenêtre de congestion, rwnd = fenêtre annoncée par le récepteur)
>
> 🔢 **Calcul :**
> Fenêtre effective = **min(cwnd, 10 MSS)**. Dès que cwnd dépasse 10 (RTT 5 à 8 et 11 à 14), l'émetteur n'envoie que **10 MSS** par RTT.
> C'est le **contrôle de flux** (fenêtre annoncée par le récepteur, qui protège ses tampons) qui limite, et non plus le contrôle de congestion (cwnd).

---

## Exercice 4 : Réaction à la perte ; les deux cas

> [!note] Énoncé
> Au moment d'une perte, cwnd = 40 MSS et 40 segments sont en vol.

> [!question] Question a
> La perte est détectée par 3 ACK dupliqués. Donner ssthresh et cwnd juste après, puis après deux ACK dupliqués supplémentaires, puis après l'ACK qui acquitte de nouvelles données.

> [!success]- Correction
> 📐 **Formules : Fast Retransmit + Fast Recovery**
>
> | Moment | ssthresh | cwnd |
> |---|---|---|
> | 3ᵉ ACK dupliqué | $cwnd / 2$ | $ssthresh + 3$ |
> | chaque ACK dupliqué en plus | inchangé | $cwnd + 1$ |
> | ACK de nouvelles données | inchangé | $ssthresh$ |
>
> 🔢 **Calcul :**
> Fast Retransmit + Fast Recovery (algorithme du cours) :
> - Au 3ᵉ ACK dupliqué : ssthresh = 40/2 = **20** ; on retransmet le segment perdu ; cwnd = ssthresh + 3 = **23**
> - Après 2 ACK dupliqués de plus : cwnd = 23 + 2 = **25**
> - À l'ACK de nouvelles données : cwnd = ssthresh = **20** → Congestion Avoidance

> [!question] Question b
> Même question si la perte est détectée par timeout.

> [!success]- Correction
> 📐 **Formules : timeout**
> $$ssthresh = \frac{cwnd}{2} \qquad cwnd = 1$$
>
> 🔢 **Calcul :**
> ssthresh = 40/2 = **20**, cwnd = **1 MSS** → retour en **Slow Start**. On retransmet à partir du segment perdu. (Il n'y a pas d'ACK dupliqués à compter dans ce cas.)

> [!question] Question c
> Combien de RTT faut-il, dans chaque cas, pour revenir à cwnd = 40 ? On supposera ssthresh atteint puis croissance linéaire.

> [!success]- Correction
> 📐 **Formules**
> - Slow Start : $cwnd \times 2$ par RTT, jusqu'à atteindre ssthresh
> - Congestion Avoidance : $cwnd + 1$ par RTT, donc
> $$\text{nb de RTT} = cwnd_{cible} - ssthresh$$
>
> 🔢 **Calcul :**
> - **3 ACK dupliqués** : on repart de 20, +1 par RTT → **20 RTT**.
> - **Timeout** : Slow Start 1 → 2 → 4 → 8 → 16 → 20 (plafonné à ssthresh) = **5 RTT**, puis 20 → 40 en linéaire = **20 RTT**, soit **25 RTT**.

> [!question] Question d
> Pourquoi attend-on trois ACK dupliqués, et pas un seul, avant de retransmettre ?

> [!success]- Correction
> IP peut livrer les segments **dans le désordre** (chemins différents). Un ou deux ACK dupliqués peuvent venir d'un simple **réordonnancement** : le segment « manquant » arrive juste après. Trois ACK dupliqués rendent la **perte très probable**, ce qui évite des retransmissions inutiles.

> [!question] Question e
> Conclure sur l'importance de Fast Retransmit. Pourquoi un RTO trop court serait-il nuisible ?

> [!success]- Correction
> **Fast Retransmit** répare la perte **sans attendre le timeout** (souvent bien plus long qu'un RTT) et, avec Fast Recovery, **sans repartir de cwnd = 1** : 20 RTT pour récupérer au lieu de 25, et pas de « trou » d'émission pendant le RTO.
> **RTO trop court** : l'émetteur croit à des pertes qui n'en sont pas (le segment était juste en retard) → **retransmissions inutiles**, qui chargent le réseau et **aggravent la congestion**, et cwnd retombe à 1 pour rien.

---

## Exercice 5 : Acquittements cumulatifs et SACK

> [!note] Énoncé
> Un récepteur a reçu les octets 1 à 4000, puis 5461 à 8380, puis 9841 à 11 300. Le MSS vaut 1460 B. Un bloc SACK est décrit par deux numéros : le premier octet reçu du bloc et le numéro de l'octet qui suit le dernier octet reçu du bloc.

> [!question] Question a
> Quel numéro d'acquittement cumulatif envoie-t-il ?

> [!success]- Correction
> 📐 **Formule :** $Ack = \text{dernier octet reçu sans trou} + 1$
> 🔢 **Calcul :**
> **Ack = 4001** : il a tout reçu en séquence jusqu'à l'octet 4000, il attend le 4001.

> [!question] Question b
> Combien de segments manquent ? Lesquels ?

> [!success]- Correction
> 📐 **Formule :** taille d'un trou $= \text{fin} - \text{début} + 1$ ; nb de segments $= \dfrac{\text{taille}}{MSS}$
> 🔢 **Calcul :**
> **2 segments** de 1460 octets :
> - octets **4001 à 5460** ($5460 - 4001 + 1 = 1460$)
> - octets **8381 à 9840** ($9840 - 8381 + 1 = 1460$)

> [!question] Question c
> Sans SACK, que sait l'émetteur après un timeout ? Quelles sont ses deux stratégies possibles, et leurs inconvénients ?

> [!success]- Correction
> Il sait seulement que tout est arrivé **jusqu'à 4000** (Ack = 4001). Il ignore que 5461–8380 et 9841–11 300 sont arrivés.
> 1. **Ne retransmettre que le segment 4001** : il ne découvre le 2ᵉ trou qu'au RTT suivant (nouvel Ack = 8381) → **lent** quand il y a plusieurs pertes.
> 2. **Retransmettre tout depuis 4001** : il renvoie des données **déjà reçues** → **gaspillage** de bande passante.

> [!question] Question d
> Écrire les blocs SACK correspondants. Quelle option doit avoir été échangée au handshake pour pouvoir les utiliser ?

> [!success]- Correction
> 📐 **Formule :** bloc $= [\text{premier octet reçu} ;\ \text{dernier octet reçu} + 1]$
> 🔢 **Calcul :**
> Ack = 4001, et blocs SACK :
> - **[5461 ; 8381]**
> - **[9841 ; 11 301]**
>
> (Le 2ᵉ nombre est l'octet **qui suit** le dernier reçu.) L'option **SACK-Permitted** (SACK_PERM) doit avoir été annoncée dans les SYN.

> [!question] Question e
> Avec SACK, que peut faire l'émetteur ?

> [!success]- Correction
> Il sait **exactement** ce qui manque : il retransmet **seulement** les octets 4001–5460 et 8381–9840, **en une seule fois**, sans renvoyer de données déjà reçues et sans attendre un RTT par trou.

---

## Exercice 6 : Synthèse : chronologie complète

> [!note] Énoncé
> Un client ouvre une connexion vers un serveur (RTT 50 ms, MSS 1460 B, cwnd initiale = 1 MSS, ssthresh initial très grand, lien de 10 Mbit/s au goulot) et télécharge 2 MB. On adopte le modèle simplifié suivant : 1 RTT pour l'établissement de la connexion (la requête part avec l'ACK du handshake) ; pendant le démarrage lent, le serveur émet cwnd segments par RTT ; dès que cwnd atteint le BDP, il émet au débit du lien.

> [!question] Question a
> Combien de segments compte le transfert ?

> [!success]- Correction
> 📐 **Formule :** $N = \left\lceil \dfrac{\text{taille}}{MSS} \right\rceil$
> 🔢 **Calcul :**
> Hypothèse : 2 MB = $2 \times 10^6$ octets.
> $2\,000\,000 / 1460 \approx 1369{,}9$, soit **1370 segments**.

> [!question] Question b
> Combien de RTT dure le démarrage lent avant que cwnd n'atteigne le BDP du chemin ? Combien de segments ont été émis pendant cette phase ?

> [!success]- Correction
> 📐 **Formule :** $BDP = D_{lien} \times RTT$ (en segments : $BDP/MSS$) ; Slow Start : $cwnd = 1, 2, 4, \dots$ jusqu'à $\geq BDP$
> 🔢 **Calcul :**
> $BDP = 10\times10^6 \times 0{,}05 = 500\,000$ bits $= 62\,500$ octets $\approx 42{,}8$, soit **43 segments**.
> Slow Start : 1, 2, 4, 8, 16, 32 segments → **6 RTT**, et au 7ᵉ RTT cwnd = 64 ≥ 43 : on émet alors au débit du lien.
> Segments émis pendant le Slow Start : $1+2+4+8+16+32 = \mathbf{63}$.

> [!question] Question c
> Estimer la durée totale du transfert.

> [!success]- Correction
> 📐 **Formule :** $T = RTT_{\text{handshake}} + n_{SS} \times RTT + \dfrac{N_{\text{reste}} \times MSS \times 8}{D_{lien}}$
> 🔢 **Calcul :**
> - Établissement : 1 RTT = 50 ms
> - Slow Start : 6 RTT = 300 ms (63 segments)
> - Reste : $1370 - 63 = 1307$ segments au débit du lien : $\dfrac{1307 \times 1460 \times 8}{10^7} \approx 1{,}527$ s
>
> $$T \approx 0{,}05 + 0{,}30 + 1{,}527 \approx \mathbf{1{,}88\ s}$$

> [!question] Question d
> Comparer à la durée « idéale » (débit plein dès le premier octet). Quel est le surcoût, en pourcentage ?

> [!success]- Correction
> 📐 **Formule :** $T_{\text{idéal}} = \dfrac{\text{taille (bits)}}{D_{lien}}$ ; surcoût $= \dfrac{T - T_{\text{idéal}}}{T_{\text{idéal}}}$
> 🔢 **Calcul :**
> Idéal : $\dfrac{2\times10^6 \times 8}{10^7} = \mathbf{1{,}6\ s}$.
> Surcoût : $\dfrac{1{,}877 - 1{,}6}{1{,}6} \approx \mathbf{17\ \%}$ (le handshake et le Slow Start coûtent ≈ 0,28 s).

> [!question] Question e
> Refaire le calcul avec une fenêtre initiale de 10 MSS. Proposer une autre façon de réduire le surcoût lorsque le client télécharge plusieurs fichiers successifs.

> [!success]- Correction
> 📐 **Formule :** même formule : $T = RTT_{\text{handshake}} + n_{SS} \times RTT + \dfrac{N_{\text{reste}} \times MSS \times 8}{D_{lien}}$
> 🔢 **Calcul :**
> Slow Start : 10, 20, 40 → **3 RTT**, 70 segments ; au 4ᵉ RTT cwnd = 80 ≥ 43.
> Reste : $1370 - 70 = 1300$ segments : $\dfrac{1300 \times 1460 \times 8}{10^7} \approx 1{,}518$ s.
> $$T \approx 0{,}05 + 0{,}15 + 1{,}518 \approx \mathbf{1{,}72\ s}$$
> Surcoût ≈ **7 %** au lieu de 17 %.
>
> Pour plusieurs fichiers : **réutiliser la même connexion TCP** (connexions persistantes, HTTP keep-alive, ou multiplexage HTTP/2). On ne paie le handshake et le Slow Start qu'**une seule fois** : les fichiers suivants profitent d'une cwnd déjà grande.
