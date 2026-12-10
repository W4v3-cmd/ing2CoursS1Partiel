---
type: annale
cours: "[[Réseaux avancés]]"
année: ING2
semestre: S1
tags:
  - réseau
  - annale
  - sujet-blanc
---
# Sujet blanc : Réseaux avancés (Performances · TCP · IP)
⬆️ [[Réseaux avancés]] · 📄 [[RA - Ch1 Performances des réseaux|Fiche Ch1]] · ✏️ [[RA - TD1 corrigé|TD1 corrigé]]

> [!info] Conditions
> **Durée 2h00.** Aucun document. Calculatrice autorisée.
> Barème indicatif : Ex1 4 pts · Ex2 5 pts · Ex3 6 pts · Ex4 5 pts.
> Sujet d'entraînement rédigé sur le modèle des TD1, TD2 et TD3 (le prof a annoncé que les exercices porteraient sur ces trois TD). Il couvre un maximum de notions des chapitres Performances, TCP avancé et IP avancé. **Aucune annale officielle n'existe** pour ce module : le format réel peut différer.
>
> 👉 Fais tout le sujet au brouillon **avant** de déplier les corrections (`[!success]-`).

---

## Exercice 1 : Questions de cours (4 pts)

Répondre en quelques lignes.

> [!question] Q1.1 (0,5 pt)
> Quelle est la différence entre un **dB** et un **dBm** ? Peut-on additionner deux valeurs en dBm ?

> [!success]- Correction
> Le **dB** exprime un **rapport** de deux puissances (sans unité) : $10\log_{10}(P_1/P_2)$. Le **dBm** exprime une **puissance absolue** par rapport à 1 mW : $10\log_{10}(P/1\,\text{mW})$.
> On peut faire dBm ± dB = dBm (une puissance multipliée par un facteur). Additionner deux dBm n'a **pas de sens** : cela reviendrait à multiplier deux puissances.

> [!question] Q1.2 (0,5 pt)
> Définir la **latence (RTT)** et la **gigue**. Pour quel type d'application la gigue est-elle la plus gênante ?

> [!success]- Correction
> **Latence / RTT** : temps aller-retour d'un petit paquet entre deux machines (au-delà de 100 ms, c'est perçu comme lent).
> **Gigue (jitter)** : **variation** du délai d'un paquet à l'autre (ex. 20 ms puis 80 ms → 60 ms de gigue).
> La gigue gêne surtout les applications **temps réel** : voix sur IP, visioconférence (voix hachée, coupures).

> [!question] Q1.3 (0,5 pt)
> Expliquer le phénomène de **bufferbloat** et citer une solution.

> [!success]- Correction
> Les routeurs ont des **buffers trop grands**. TCP augmente son débit tant qu'il ne voit pas de perte ; avec de gros buffers, les paquets s'accumulent sans être perdus, la file grossit et la **latence explose** (centaines de ms), alors que le débit mesuré est maximal.
> Solutions : **AQM**, en particulier **CoDel** (on mesure le temps de séjour dans la file ; au-delà de ~5 ms, on jette ou marque avec ECN) ou **FQ-CoDel** (Fair Queueing + CoDel).

> [!question] Q1.4 (0,5 pt)
> Quelle est la différence entre **contrôle de flux** et **contrôle de congestion** en TCP ? Quelle fenêtre utilise l'émetteur ?

> [!success]- Correction
> **Contrôle de flux** : protège le **récepteur** (ses tampons). Il passe par la **fenêtre annoncée** (champ Window).
> **Contrôle de congestion** : protège le **réseau** (routeurs, liens lents). Il passe par la **cwnd**, calculée par l'émetteur.
> L'émetteur envoie au plus **min(cwnd, fenêtre annoncée)**.

> [!question] Q1.5 (0,5 pt)
> Décrire la **fermeture** d'une connexion TCP. À quoi sert l'état **TIME_WAIT** ?

> [!success]- Correction
> Fermeture en **quatre temps** : FIN → ACK → FIN → ACK. TCP est full-duplex, donc chaque sens est fermé séparément ; entre les deux, la connexion est « semi-fermée » (l'autre côté peut encore envoyer).
> **TIME_WAIT** : le côté qui ferme en premier attend **2 × MSL** après son dernier ACK, pour s'assurer que cet ACK est bien arrivé (sinon le FIN serait réémis) et que les segments retardataires de l'ancienne connexion ont disparu.
> **RST** sert à une fermeture abrupte.

> [!question] Q1.6 (0,5 pt)
> Qui fragmente et qui réassemble un datagramme en **IPv4** ? Et en **IPv6** ?

> [!success]- Correction
> **IPv4** : la **source ou n'importe quel routeur** fragmente (si DF = 0) ; **seule la destination** réassemble.
> **IPv6** : **seule la source** fragmente (en-tête d'extension Fragment) ; les routeurs ne fragmentent jamais. Le PMTUD est donc **indispensable** (ICMPv6 Packet Too Big). MTU minimal : 1280 octets (contre 68 en IPv4).

> [!question] Q1.7 (0,5 pt)
> Qu'est-ce qu'un **trou noir PMTUD** ? Donner un symptôme et une contre-mesure.

> [!success]- Correction
> Un pare-feu filtre les messages **ICMP type 3 code 4** (« Fragmentation needed and DF set »). La source n'apprend jamais que ses paquets sont trop gros : ils sont **perdus en silence**.
> Symptôme : la connexion TCP s'établit (petits paquets), puis le **transfert se bloque** (SSH après la connexion, HTTPS avec un gros certificat).
> Contre-mesures : ne pas filtrer ICMP 3/4 ; **MSS clamping** sur la passerelle ; PLPMTUD (sondage par la couche transport) ; abaisser le MTU des tunnels.

> [!question] Q1.8 (0,5 pt)
> Pourquoi découper un domaine OSPF en **plusieurs aires** ? Quel est le rôle d'un **ABR** et quel type de LSA génère-t-il ?

> [!success]- Correction
> Une aire unique donne une **LSDB énorme**, des **calculs SPF fréquents** et une inondation sur tout le réseau ; une instabilité locale perturbe tout le domaine. Avec plusieurs aires : LSDB plus petites, pannes confinées, résumés de routes, tables plus compactes.
> L'**ABR** (Area Border Router) relie une aire à l'**aire 0** (backbone), garde une LSDB par aire et annonce les autres aires par des **LSA de type 3** (Summary-LSA), sans révéler leur topologie interne. Tout trafic inter-aires passe par l'aire 0.

---

## Exercice 2 : Performances d'une liaison (5 pts)

### Partie A : Bilan de liaison

> [!question] Énoncé
> Une liaison est composée des éléments suivants :
>
> | Élément | Valeur |
> |---|---|
> | Puissance émise | 20 dBm |
> | Câble section 1 | 12 dB d'atténuation |
> | Amplificateur | gain 15 dB |
> | Câble section 2 | 9 dB d'atténuation |
> | 3 connecteurs | 0,5 dB chacun |

> [!question] Q2.1 (0,5 pt)
> Convertir la puissance émise en mW.

> [!success]- Correction
> $P = 10^{20/10} = 10^2 = \mathbf{100\ mW}$

> [!question] Q2.2 (1 pt)
> Calculer la puissance reçue en dBm puis en mW. Le récepteur a besoin d'au moins 10 mW pour décoder le signal : la liaison fonctionne-t-elle ?

> [!success]- Correction
> $P_r = 20 - 12 + 15 - 9 - 3\times0{,}5 = \mathbf{12{,}5\ dBm}$
> $P_r = 10^{1{,}25} \approx \mathbf{17{,}8\ mW}$
> $17{,}8 \geq 10$ mW (soit 10 dBm) : **la liaison fonctionne**, avec 2,5 dB de marge.

> [!question] Q2.3 (0,5 pt)
> Quelle est l'atténuation globale de la liaison, en dB ?

> [!success]- Correction
> $A = 20 - 12{,}5 = \mathbf{7{,}5\ dB}$ (on vérifie : $10\log_{10}(100/17{,}8) \approx 7{,}5$ dB).

### Partie B : Modem et capacité

> [!question] Énoncé
> Une ligne téléphonique laisse passer les fréquences de 300 Hz à 3400 Hz. Son rapport signal sur bruit est de 30 dB. Un modem utilise une modulation combinant **4 phases et 4 amplitudes**, à **2400 bauds**.

> [!question] Q2.4 (1 pt)
> Quelle est la valence de la modulation ? Combien de bits par symbole ? Quel est le débit binaire du modem ?

> [!success]- Correction
> Valence $V = 4 \times 4 = \mathbf{16}$ états, soit $\log_2 16 = \mathbf{4\ bits}$ par symbole.
> $D = R\log_2 V = 2400 \times 4 = \mathbf{9600\ bit/s}$

> [!question] Q2.5 (1 pt)
> Calculer la capacité de Shannon de la ligne. Quelle est la rapidité de modulation maximale d'après Nyquist ? Peut-on passer à une modulation à 64 états, toujours à 2400 bauds ?

> [!success]- Correction
> Bande passante $W = 3400 - 300 = 3100$ Hz (piège : ce n'est pas 3400). 30 dB → $S/N = 1000$.
> $$C = 3100\log_2 1001 \approx \mathbf{30{,}9\ kbit/s}$$
> Nyquist : $R_{max} = 2W = \mathbf{6200\ Bd}$.
> 64 états à 2400 Bd : $D = 2400 \times \log_2 64 = 2400 \times 6 = 14\,400$ bit/s $< C$ : **c'est possible** (et 2400 Bd < 6200 Bd).

### Partie C : Délais

> [!question] Énoncé
> Une machine A envoie des paquets de 1500 octets à une machine B à travers un routeur R.
>
> | Lien | Débit | Longueur |
> |---|---|---|
> | A → R | 1 Gbit/s | 20 km (fibre) |
> | R → B | 20 Mbit/s | 1000 km (fibre) |
>
> Vitesse de propagation : 2 × 10⁸ m/s. Traitement dans R : 20 µs. Le routeur fonctionne en store-and-forward.

> [!question] Q2.6 (1 pt)
> Calculer le délai de bout en bout d'un paquet seul. Puis le temps de réception complète de **100 paquets** envoyés à la suite, et le débit utile perçu par B.

> [!success]- Correction
> 1500 o = **12 000 bits**.
> - Transmission : $12\,000/10^9 = 12$ µs et $12\,000/(20\times10^6) = 600$ µs
> - Propagation : $20\,000/(2\times10^8) = 100$ µs et $10^6/(2\times10^8) = 5$ ms
>
> $$T_1 = 12 + 600 + 100 + 5000 + 20 = 5732\ \text{µs} \approx \mathbf{5{,}73\ ms}$$
> 100 paquets en pipeline, le goulot (600 µs par paquet) impose le rythme :
> $$T_{100} = T_1 + 99 \times 0{,}6 = 5{,}732 + 59{,}4 \approx \mathbf{65{,}1\ ms}$$
> Débit utile : $\dfrac{100 \times 12\,000}{0{,}0651} \approx \mathbf{18{,}4\ Mbit/s}$, proche du goulot (20 Mbit/s).

---

## Exercice 3 : TCP (6 pts)

### Partie A : Lecture d'une capture

> [!question] Énoncé
> On a capturé le début d'une connexion TCP (numéros de séquence relatifs, valeurs Win brutes) :
> ```
> No. Time      Source         Dest           Info
> 1   0.000000  192.168.1.10   203.0.113.5    51000 > 80 [SYN] Seq=0 Win=29200 Len=0 MSS=1460 SACK_PERM WS=256
> 2   0.040120  203.0.113.5    192.168.1.10   80 > 51000 [SYN,ACK] Seq=0 Ack=1 Win=28960 Len=0 MSS=1400 SACK_PERM WS=64
> 3   0.040210  192.168.1.10   203.0.113.5    51000 > 80 [ACK] Seq=1 Ack=1 Win=115 Len=0
> 4   0.040450  192.168.1.10   203.0.113.5    51000 > 80 [PSH,ACK] Seq=1 Ack=1 Win=115 Len=420
> 5   0.080530  203.0.113.5    192.168.1.10   80 > 51000 [ACK] Seq=1 Ack=421 Win=453 Len=0
> 6   0.081200  203.0.113.5    192.168.1.10   80 > 51000 [ACK] Seq=1 Ack=421 Win=453 Len=1400
> ```

> [!question] Q3.1 (1 pt)
> Identifier le handshake. Quel service est contacté ? Estimer le RTT en justifiant le choix des trames. Que contient probablement la trame 4 ?

> [!success]- Correction
> Handshake : trames **1 (SYN)**, **2 (SYN+ACK)**, **3 (ACK)**. Port 80 : service **HTTP**.
> RTT ≈ **40 ms** : écart entre 1 et 2 (0,040 s), confirmé par 4 → 5 (0,0805 − 0,0405 = 0,040 s). On prend des paires « envoi du client → réponse du serveur ». L'écart 2 → 3 (90 µs) ne mesure que le temps de traitement local du client.
> Trame 4 : la **requête HTTP** (420 octets, ex. GET). **PSH** demande de livrer immédiatement les données à l'application.

> [!question] Q3.2 (1 pt)
> Quel MSS sera utilisé ? Quelle fenêtre de réception le client annonce-t-il réellement en trame 3, et le serveur en trame 5 ? Pourquoi ces facteurs sont-ils nécessaires ?

> [!success]- Correction
> MSS : chaque côté annonce la taille de segment qu'il accepte de **recevoir**. Le client peut donc envoyer au plus **1400 octets** par segment (MSS du serveur). Le serveur pourrait envoyer jusqu'à 1460 (MSS du client), mais en pratique on se cale souvent sur le **minimum des deux, 1400** : la trame 6 le montre (Len=1400).
> Window Scale négocié au handshake, appliqué ensuite :
> - client (WS=256) : $115 \times 256 = \mathbf{29\,440}$ octets
> - serveur (WS=64) : $453 \times 64 = \mathbf{28\,992}$ octets
>
> Le champ Window fait 16 bits (max 65 535 octets) : insuffisant quand le BDP est grand. Le facteur est fixé au handshake et ne change plus. (Les valeurs Win des segments SYN ne sont jamais multipliées.)

> [!question] Q3.3 (0,5 pt)
> Pourquoi Ack=421 en trame 5 ? Quel sera le numéro de séquence du prochain segment de données envoyé par le serveur après la trame 6 ?

> [!success]- Correction
> Ack = **prochain octet attendu**. Le client a envoyé les octets 1 à 420, donc Ack = 421 (acquittement cumulatif).
> Trame 6 : octets 1 à 1400 du serveur, donc le segment suivant aura **Seq = 1401**.

### Partie B : Fenêtre et BDP

> [!question] Énoncé
> Le chemin a un débit de 50 Mbit/s au goulot et un RTT de 40 ms. MSS = 1400 octets. Le débit d'un émetteur est au plus W / RTT.

> [!question] Q3.4 (1 pt)
> Calculer le BDP en octets et en segments. Sans Window Scale (fenêtre max 65 535 octets), quel débit maximal obtient-on ? Quel facteur d'échelle minimal (puissance de 2) faudrait-il pour saturer le lien ?

> [!success]- Correction
> $BDP = 50\times10^6 \times 0{,}04 = 2\times10^6$ bits $= \mathbf{250\,000\ octets}$, soit $250\,000/1400 \approx \mathbf{179\ segments}$.
> Sans WS : $\dfrac{65\,535 \times 8}{0{,}04} \approx \mathbf{13{,}1\ Mbit/s}$, seulement 26 % du lien.
> Il faut une fenêtre ≥ 250 000 o, soit un facteur ≥ $250\,000/65\,535 \approx 3{,}8$ : facteur **4** (WS = 2, décalage de 2 bits).

### Partie C : Contrôle de congestion

> [!question] Énoncé
> Une connexion démarre avec **cwnd = 1 MSS** et **ssthresh = 8 MSS**. Fenêtre annoncée très grande. Convention : en Slow Start, cwnd double à chaque RTT **sans dépasser ssthresh** ; une fois ssthresh atteint, cwnd augmente de 1 MSS par RTT.
> - Au **RTT 8**, une perte est détectée par **3 ACK dupliqués** (Fast Retransmit + Fast Recovery).
> - Au **RTT 13**, une perte est détectée par **timeout**.

> [!question] Q3.5 (1 pt)
> Donner cwnd (en MSS) et la phase pour chaque RTT de 1 à 20. Combien de segments ont été émis au total ?

> [!success]- Correction
> | RTT | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
> |---|---|---|---|---|---|---|---|---|---|---|
> | cwnd | 1 | 2 | 4 | 8 | 9 | 10 | 11 | **12** ⚠️ | 6 | 7 |
> | phase | SS | SS | SS | SS→CA | CA | CA | CA | CA (3 dup ACK) | CA | CA |
>
> | RTT | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
> |---|---|---|---|---|---|---|---|---|---|---|
> | cwnd | 8 | 9 | **10** ⏱️ | 1 | 2 | 4 | 5 | 6 | 7 | 8 |
> | phase | CA | CA | CA (timeout) | SS | SS | SS | SS→CA | CA | CA | CA |
>
> - RTT 8 (cwnd = 12), 3 ACK dupliqués : ssthresh = 12/2 = **6**, on repart de cwnd = 6 en **Congestion Avoidance** (pas de retour à 1).
> - RTT 13 (cwnd = 10), timeout : ssthresh = 10/2 = **5**, cwnd = **1**, retour en **Slow Start**. 1, 2, 4, puis plafonné à 5.
>
> Total : $1+2+4+8+9+10+11+12+6+7+8+9+10+1+2+4+5+6+7+8 = \mathbf{130\ segments}$, soit $130 \times 1400 = $ **182 000 octets**.

> [!question] Q3.6 (0,5 pt)
> Au RTT 8, détailler Fast Recovery selon le cours : valeurs de ssthresh et cwnd au 3ᵉ ACK dupliqué, après 2 ACK dupliqués supplémentaires, puis à l'ACK qui acquitte de nouvelles données. Pourquoi attendre 3 ACK dupliqués et pas un seul ?

> [!success]- Correction
> - 3ᵉ ACK dupliqué : ssthresh = 12/2 = **6** ; retransmission du segment manquant ; cwnd = ssthresh + 3 = **9**
> - +2 ACK dupliqués : cwnd = 9 + 2 = **11**
> - ACK de nouvelles données : cwnd = ssthresh = **6**, retour en Congestion Avoidance
>
> Un seul ACK dupliqué peut venir d'un simple **réordonnancement** des segments. Trois ACK dupliqués donnent une forte présomption de **perte**, sans attendre le timeout.

### Partie D : SACK

> [!question] Q3.7 (1 pt)
> Un récepteur (MSS = 1400 octets) a reçu les octets 1 à 2800, puis 4201 à 7000, puis 8401 à 9800. Quel acquittement cumulatif envoie-t-il ? Quels segments manquent ? Écrire les blocs SACK (premier octet reçu, octet qui suit le dernier octet reçu). Quelle option doit avoir été négociée ?

> [!success]- Correction
> Ack = **2801** (premier octet manquant).
> Manquent **2 segments** : octets **2801 à 4200** et **7001 à 8400**.
> Blocs SACK : **[4201 ; 7001]** et **[8401 ; 9801]**.
> Option **SACK_PERM** (SACK-Permitted) négociée dans les SYN. Avec SACK, l'émetteur ne retransmet que les 2 segments manquants. Sans SACK, il ne connaît que l'ACK 2801 et doit choisir : retransmettre seulement 2801 (lent si plusieurs pertes) ou toute la fenêtre (gaspillage).

---

## Exercice 4 : IP avancé (5 pts)

### Partie A : Fragmentation

> [!question] Énoncé
> Un hôte envoie un datagramme IPv4 de **4400 octets au total** (en-tête de 20 octets sans options, Identification = 777, DF = 0). Il traverse d'abord un réseau de **MTU 1500**, puis certains fragments traversent un réseau de **MTU 620**.

> [!question] Q4.1 (1 pt)
> Fragmenter le datagramme pour le MTU 1500 : pour chaque fragment, donner la longueur totale, les données, l'offset (champ) et MF.

> [!success]- Correction
> Données : 4400 − 20 = **4380 octets**. Par fragment : 1500 − 20 = 1480 (= 8 × 185, déjà multiple de 8). $\lceil 4380/1480 \rceil = 3$ fragments.
>
> | Fragment | Longueur totale | Données | Offset (champ) | MF |
> |---|---|---|---|---|
> | F1 | 1500 | 1480 | 0 | 1 |
> | F2 | 1500 | 1480 | 185 | 1 |
> | F3 | 1440 | 1420 | 370 | 0 |
>
> Contrôle : 1480 + 1480 + 1420 = 4380 ✔︎. Tous portent Identification = 777.

> [!question] Q4.2 (1,5 pt)
> Les fragments F2 et F3 doivent ensuite traverser le réseau de MTU 620. Donner les fragments obtenus (longueur, offset, MF).

> [!success]- Correction
> Données max : 620 − 20 = 600 (= 8 × 75, multiple de 8 ✔︎). Les offsets restent **relatifs au datagramme d'origine**.
>
> **F2** (offset 185, 1480 octets, MF = 1) → 600 + 600 + 280 :
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | F2a | 620 | 600 | 185 | 1 |
> | F2b | 620 | 600 | 260 | 1 |
> | F2c | 300 | 280 | 335 | **1** |
>
> ⚠️ Piège : F2c est le dernier morceau de F2, mais **pas** du datagramme d'origine. F2 avait MF = 1, donc F2c garde **MF = 1**.
>
> **F3** (offset 370, 1420 octets, MF = 0) → 600 + 600 + 220 :
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | F3a | 620 | 600 | 370 | 1 |
> | F3b | 620 | 600 | 445 | 1 |
> | F3c | 240 | 220 | 520 | **0** |

> [!question] Q4.3 (0,5 pt)
> Qui réassemble ? Grâce à quels champs ? Que se passe-t-il si un fragment est perdu ?

> [!success]- Correction
> **Uniquement la destination** (les fragments peuvent prendre des chemins différents).
> Elle regroupe les fragments par **(source, destination, protocole, Identification)**, les place avec l'**offset** et détecte la fin avec **MF = 0**.
> Si un fragment manque, le **datagramme entier est perdu** à l'expiration du temporisateur de réassemblage (ICMP Time Exceeded, code 1). C'est TCP qui devra tout retransmettre.

> [!question] Q4.4 (0,5 pt)
> On envoie maintenant avec **DF = 1**. Que se passe-t-il au routeur d'entrée du réseau MTU 620 ? Quel MSS TCP la source finira-t-elle par utiliser ?

> [!success]- Correction
> Le routeur **rejette** le paquet et renvoie un **ICMP type 3, code 4** (Fragmentation needed and DF set) contenant le MTU du lien suivant, 620. C'est le **PMTUD**.
> La source retient PMTU = 620 et TCP utilise **MSS = 620 − 20 − 20 = 580 octets**.

### Partie B : OSPF

> [!question] Énoncé
> Cinq routeurs dans une seule aire OSPF. Coût d'un lien (métrique Cisco) $= \dfrac{100\ \text{Mb/s}}{d}$.
>
> | Lien | Débit d |
> |---|---|
> | R1 – R2 | 100 Mb/s |
> | R1 – R3 | 10 Mb/s |
> | R2 – R3 | 50 Mb/s |
> | R2 – R4 | 10 Mb/s |
> | R3 – R4 | 20 Mb/s |
> | R4 – R5 | 100 Mb/s |
> | R3 – R5 | 4 Mb/s |

> [!question] Q4.5 (1 pt)
> Calculer le coût de chaque lien. Appliquer Dijkstra depuis R1 (tableau des étapes) et donner la table de routage de R1 (destination, coût, prochain saut).

> [!success]- Correction
> Coûts : R1–R2 = **1**, R1–R3 = **10**, R2–R3 = **2**, R2–R4 = **10**, R3–R4 = **5**, R4–R5 = **1**, R3–R5 = **25**.
>
> | Étape | Nœud fixé | R2 | R3 | R4 | R5 |
> |---|---|---|---|---|---|
> | 0 | R1 (0) | 1 | 10 | ∞ | ∞ |
> | 1 | R2 (1) | **1** | 3 (via R2) | 11 | ∞ |
> | 2 | R3 (3) | | **3** | 8 (via R3) | 28 |
> | 3 | R4 (8) | | | **8** | 9 (via R4) |
> | 4 | R5 (9) | | | | **9** |
>
> | Destination | Coût | Prochain saut |
> |---|---|---|
> | R2 | 1 | R2 |
> | R3 | 3 | R2 |
> | R4 | 8 | R2 |
> | R5 | 9 | R2 |
>
> Le lien direct R1–R3 (10 Mb/s, coût 10) n'est jamais utilisé : passer par R2 coûte 1 + 2 = 3.

> [!question] Q4.6 (0,5 pt)
> Le lien R2–R3 tombe en panne. Que se passe-t-il dans OSPF ? Donner la nouvelle table de R1.

> [!success]- Correction
> R2 et R3 détectent la panne (plus de Hello pendant le dead interval de 40 s, ou perte de lien), émettent un nouveau **LSA** (numéro de séquence augmenté) **inondé** dans l'aire ; chaque routeur met sa LSDB à jour et relance **SPF**.
>
> | Destination | Coût | Prochain saut |
> |---|---|---|
> | R2 | 1 | R2 |
> | R3 | 10 | R3 (lien direct) |
> | R4 | 11 | R2 (1 + 10) |
> | R5 | 12 | R2 (1 + 10 + 1) |
>
> (R3 → R4 via R3 coûterait 10 + 5 = 15 > 11.)

---

> [!tip] Après le sujet
> Note-toi sur 20 avec le barème, puis repère les notions ratées : Ch1 → [[RA - Ch1 Performances des réseaux|fiche Ch1]] et [[RA - TD1 corrigé|TD1 corrigé]].
