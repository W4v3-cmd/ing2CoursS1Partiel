---
type: corrigé
cours: "[[Réseaux avancés]]"
chapitre: 3
tags:
  - td
  - réseau
  - ip
  - ospf
  - ing2
---
# TD3 corrigé · Couche IP avancée
⬆️ [[Réseaux avancés]] · 📄 [[RA - Ch3 IP avancé|Fiche Ch3 IP]]

✏️ [[CyTech/Ing2/S1/ReseauxAvances/TDs/TD3.pdf|Énoncé TD3 (PDF)]]

> [!info] Mode d'emploi
> Énoncés en `[!note]`, questions recopiées en entier en `[!question]`, corrections repliées. Tous les fragments et tous les Dijkstra ont été vérifiés à la machine. Les hypothèses de lecture sont écrites : recopie-les sur ta copie.

---

## Exercice 1 : Fragmentation et réassemblage (cours)

> [!question] Question a
> Expliquer le fonctionnement de la fragmentation et du réassemblage IP.

> [!success]- Correction
> Quand un datagramme est plus grand que le **MTU** du lien de sortie (et que DF = 0), il est découpé en **fragments**. Chaque fragment est un datagramme IP complet : l'en-tête est recopié (même **Identification**, source, destination, protocole), puis la **longueur totale**, le bit **MF**, l'**offset** et la somme de contrôle sont recalculés. Les données de chaque fragment (sauf le dernier) font un **multiple de 8 octets**.
> À l'arrivée, la **destination** regroupe les fragments d'un même datagramme, les remet en place grâce à l'offset et reconstitue le datagramme d'origine quand elle les a tous.

> [!question] Question b
> Où et pourquoi la fragmentation peut-elle se produire ?

> [!success]- Correction
> **Où** : à la **source** ou dans **n'importe quel routeur** du chemin (en IPv4).
> **Pourquoi** : les liens traversés ont des **MTU différents** (Ethernet 1500, PPPoE 1492, tunnels…). Un routeur qui reçoit un datagramme plus grand que le MTU de son lien de sortie doit le découper (ou le rejeter si DF = 1).

> [!question] Question c
> Chaque fragment contient-il un en-tête IP ?

> [!success]- Correction
> **Oui.** Chaque fragment est un datagramme IP à part entière, routé indépendamment : il lui faut son propre en-tête (20 octets sans options). C'est ce qui crée le surcoût de la fragmentation.

> [!question] Question d
> Quel(s) nœud(s) procède(nt) au réassemblage d'un paquet IP fragmenté : la destination finale, un nœud intermédiaire (c'est-à-dire un routeur), ou les deux ?

> [!success]- Correction
> **Uniquement la destination finale.** Les fragments peuvent emprunter des chemins différents (aucun routeur n'est sûr de tous les voir passer), et réassembler dans les routeurs les ralentirait (tampons, temporisateurs).

> [!question] Question e
> Comment un nœud parvient-il à réassembler un paquet ?

> [!success]- Correction
> Il met de côté les fragments reçus dans un tampon, les **identifie** (question f), les **range** à leur place (question g), et dès que tous les morceaux sont là (du fragment d'offset 0 jusqu'à celui qui a MF = 0, sans trou), il reconstitue le datagramme et le passe à la couche supérieure. Un **temporisateur de réassemblage** limite l'attente.

> [!question] Question f
> Comment sait-il quels fragments appartiennent au même paquet ? (quels champs de l'en-tête IP examine-t-il ?)

> [!success]- Correction
> Par le quadruplet **(adresse source, adresse destination, protocole, Identification)** : tous les fragments d'un même datagramme ont les mêmes valeurs.

> [!question] Question g
> Comment parvient-il à remettre les fragments dans le bon ordre ? (quels champs examine-t-il ?)

> [!success]- Correction
> Avec le champ **Fragment Offset** (position des données dans le datagramme d'origine, en unités de 8 octets) et la **longueur totale** (pour savoir où finit chaque fragment). Le bit **MF = 0** signale le dernier fragment, donc la taille totale.

> [!question] Question h
> Que se passe-t-il si l'un des fragments est manquant ?

> [!success]- Correction
> Le datagramme **ne peut pas être reconstitué**. À l'expiration du temporisateur de réassemblage (≈ 30 s sous Linux), la destination **jette tous les fragments reçus** et peut envoyer un **ICMP Time Exceeded (code 1)**. **Tout** le datagramme est perdu : c'est la couche transport (TCP) qui devra le retransmettre en entier.

---

## Exercice 2 : Fragmenter puis refragmenter

> [!note] Énoncé
> Soit un hôte qui doit envoyer un datagramme, sans options, contenant 6 000 octets de données, à travers un réseau dont le MTU est de 1800 octets.

> [!question] Question a
> Fragmenter le datagramme et indiquer les valeurs des champs de l'en-tête IP pour chacun des fragments obtenus.

> [!success]- Correction
> 📐 **Formule :** données max $= \left\lfloor \dfrac{MTU - 20}{8} \right\rfloor \times 8$ ; nb de fragments $= \left\lceil \dfrac{\text{données}}{\text{données max}} \right\rceil$
> offset (champ) $= \dfrac{\text{position du 1er octet}}{8}$ ; longueur totale $= \text{données} + 20$ ; MF $= 1$ sauf le dernier
> 🔢 **Calcul :**
> Données max par fragment : $1800 - 20 = 1780$, arrondi au multiple de 8 inférieur : **1776** (= 8 × 222).
> $\lceil 6000 / 1776 \rceil = 4$ fragments : $3 \times 1776 + 672$.
>
> | Fragment | Longueur totale | Données (octets) | Offset (champ) | MF | DF |
> |---|---|---|---|---|---|
> | F1 | 1796 | 0 – 1775 (1776) | 0 | 1 | 0 |
> | F2 | 1796 | 1776 – 3551 (1776) | 222 | 1 | 0 |
> | F3 | 1796 | 3552 – 5327 (1776) | 444 | 1 | 0 |
> | F4 | 692 | 5328 – 5999 (672) | 666 | 0 | 0 |
>
> Tous ont la **même Identification** que le datagramme d'origine. Contrôle : $3 \times 1776 + 672 = 6000$ ✔︎.

> [!question] Question b
> Si le premier et le troisième fragments arrivent à un routeur qui doit les réexpédier via un réseau dont le MTU est de 1000 octets, indiquer les valeurs des champs de l'en-tête IP pour les fragments générés par ce routeur.

> [!success]- Correction
> 📐 **Formule :** données max $= \left\lfloor \dfrac{MTU - 20}{8} \right\rfloor \times 8$ ; nb de fragments $= \left\lceil \dfrac{\text{données}}{\text{données max}} \right\rceil$
> offset (champ) $= \dfrac{\text{position du 1er octet}}{8}$ ; longueur totale $= \text{données} + 20$ ; MF $= 1$ sauf le dernier
> refragmentation : offset $= \text{offset du fragment parent} + \dfrac{\text{position dans ce fragment}}{8}$
> 🔢 **Calcul :**
> Données max : $1000 - 20 = 980$ → **976** (= 8 × 122). Chaque fragment de 1776 octets donne $976 + 800$. Les offsets restent **relatifs au datagramme d'origine**.
>
> | Fragment | Longueur totale | Données | Offset (champ) | MF |
> |---|---|---|---|---|
> | F1a | 996 | 976 | 0 | 1 |
> | F1b | 820 | 800 | 0 + 122 = **122** | 1 |
> | F3a | 996 | 976 | **444** | 1 |
> | F3b | 820 | 800 | 444 + 122 = **566** | 1 |
>
> ⚠️ **F1b et F3b gardent MF = 1** : F1 et F3 n'étaient pas les derniers fragments du datagramme d'origine (c'est F4 qui a MF = 0).

---

## Exercice 3 : Fragmentation sur deux chemins

> [!note] Énoncé
> Considérons l'organisation du réseau suivante (voir Figure 1) entre les machines A et B, qui doivent communiquer. La machine A doit envoyer à la machine B, via le protocole IP, un datagramme contenant 1520 octets de données. Chaque liaison entre les machines est caractérisée par son débit et son MTU (Maximum Transmission Unit). Le MTU correspond à la taille maximale, en octets, d'un paquet pouvant être transporté dans une trame sur un réseau physique donné.
>
> ![[TD3 - Ex3 topologie fragmentation.png]]
>
> MTU lus sur la figure : A–R1 **1100**, R1–R2 **620**, R2–R3 **1500**, R3–B **1000**, R1–R4 **500**, R4–R5 **185**, R5–B **1000**.

> [!question] Question a
> Décrivez les fragmentations réalisées pour la transmission d'un datagramme IP émis par A à destination de B, en supposant que le routeur R1 transmet alternativement les trames qu'il reçoit vers R2 et R4 (dans cet ordre).

> [!success]- Correction
> 📐 **Formule :** données max $= \left\lfloor \dfrac{MTU - 20}{8} \right\rfloor \times 8$ ; nb de fragments $= \left\lceil \dfrac{\text{données}}{\text{données max}} \right\rceil$
> offset (champ) $= \dfrac{\text{position du 1er octet}}{8}$ ; longueur totale $= \text{données} + 20$ ; MF $= 1$ sauf le dernier
> refragmentation : offset $= \text{offset du fragment parent} + \dfrac{\text{position dans ce fragment}}{8}$
> 🔢 **Calcul :**
> **Chez A (MTU 1100)** : données max $1100 - 20 = 1080$ (= 8 × 135, déjà multiple de 8). $1520 = 1080 + 440$.
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | P1 | 1100 | 1080 | 0 | 1 |
> | P2 | 460 | 440 | 135 | 0 |
>
> **R1** envoie P1 vers R2, puis P2 vers R4.
>
> **Branche haute, P1 sur R1–R2 (MTU 620)** : données max $600$ (= 8 × 75). $1080 = 600 + 480$.
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | P1a | 620 | 600 | 0 | 1 |
> | P1b | 500 | 480 | 75 | 1 |
>
> Puis R2–R3 (1500) et R3–B (1000) : ils passent tels quels.
>
> **Branche basse, P2** : R1–R4 (MTU 500) : 460 ≤ 500, il passe. **R4–R5 (MTU 185)** : données max $185 - 20 = 165$ → **160** (= 8 × 20). $440 = 160 + 160 + 120$.
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | P2a | 180 | 160 | 135 | 1 |
> | P2b | 180 | 160 | 135 + 20 = 155 | 1 |
> | P2c | 140 | 120 | 155 + 20 = 175 | **0** |
>
> Puis R5–B (1000) : ils passent tels quels.
>
> **B reçoit 5 fragments** (P1a, P1b, P2a, P2b, P2c), tous avec la même Identification, et reconstitue les 1520 octets : $600 + 480 + 160 + 160 + 120 = 1520$ ✔︎.

> [!question] Question b
> Justifiez le fait que la régénération des datagrammes fragmentés n'a lieu que sur la machine destinataire.

> [!success]- Correction
> Ici, les fragments ont pris **deux chemins différents** (via R2 et via R4) : aucun routeur intermédiaire ne les voit tous passer, seul B peut les rassembler. De plus, réassembler en route obligerait les routeurs à **stocker** des fragments et gérer des **temporisateurs** (lent, coûteux en mémoire), et un lien suivant à petit MTU obligerait à refragmenter juste après.

> [!question] Question c
> Pourquoi le principe de fragmentation est-il considéré comme inefficace ?

> [!success]- Correction
> - **Surcoût** : un en-tête de 20 octets par fragment (ici 5 en-têtes au lieu d'un) et du travail en plus pour les routeurs.
> - **Perte amplifiée** : un seul fragment perdu = **datagramme entier perdu**, et TCP doit tout renvoyer.
> - **Réassemblage** coûteux pour la destination (tampons, temporisateurs).
> - **Pare-feu / NAT** : seul le premier fragment contient les ports TCP/UDP.
> - **Sécurité** : attaques par fragments (Teardrop, fragments minuscules, inondation).

> [!question] Question d
> Afin d'éviter la fragmentation, la notion de Path MTU ou (PMTU) a été introduite. Elle correspond à la valeur minimale des MTU des réseaux traversés par un paquet entre sa source et sa destination. Expliquez comment cette valeur peut être déterminée.

> [!success]- Correction
> Par le **Path MTU Discovery** (RFC 1191) :
> 1. La source envoie ses paquets avec **DF = 1**, en supposant PMTU = MTU de son lien.
> 2. Un routeur dont le MTU de sortie est trop petit **rejette** le paquet et renvoie un **ICMP type 3, code 4** (« Fragmentation needed and DF set ») contenant le MTU du lien suivant.
> 3. La source baisse son PMTU à cette valeur et renvoie des paquets plus petits (TCP ajuste son MSS = PMTU − 40).
> 4. On recommence jusqu'à ce que les paquets arrivent ; le PMTU est réévalué régulièrement (~10 min).
>
> Ici, par la branche basse, la source finirait avec PMTU = **185** ; par la branche haute, **620**.

---

## Exercice 4 : Questions de synthèse

> [!note] Énoncé
> La couche transport d'une station A prépare un message de 2500 octets (en-tête transport inclus) à destination d'une station B. Les machines sont séparées par deux routeurs R1 et R2. Les MTU des réseaux sont les suivantes :
> - Entre A et R1 : MTU = 4096 octets
> - Entre R1 et R2 : MTU = 512 octets
> - Entre R2 et B : MTU = 2048 octets

> [!question] Question a
> Pourquoi un routeur IP fragmente-t-il un datagramme ?

> [!success]- Correction
> Parce que le datagramme est **plus grand que le MTU** du réseau sur lequel il doit le réémettre (ici, 2520 octets sur un réseau de MTU 512) et que **DF = 0**. Le réseau physique ne peut pas transporter une trame plus grande.

> [!question] Question b
> Quels sont les avantages et les désavantages d'un contrôle d'erreur sur l'en-tête ?

> [!success]- Correction
> La somme de contrôle IPv4 ne couvre **que l'en-tête**.
> - ➕ **Rapide** : peu d'octets à vérifier, ce qui compte car elle est **recalculée à chaque routeur** (le TTL change, et la longueur, MF et l'offset changent en cas de fragmentation).
> - ➕ Protège l'essentiel pour le routage : adresses, longueur, fragmentation.
> - ➖ Les **données ne sont pas protégées** au niveau IP : c'est la couche transport (checksum TCP/UDP) qui doit détecter leurs erreurs.
> - ➖ Recalcul à **chaque saut** : charge pour les routeurs.

> [!question] Question c
> Quels sont les avantages de la reconstruction d'un datagramme chez le destinataire ?

> [!success]- Correction
> - Les **routeurs restent simples et rapides** : pas de tampons de réassemblage ni de temporisateurs.
> - Les fragments peuvent prendre **des chemins différents**.
> - Pas de réassemblage pour rien : un réseau suivant à petit MTU obligerait à refragmenter (ici R2 n'a pas à reconstruire avant le réseau de MTU 2048).

> [!question] Question d
> Comment est acheminé le datagramme entre A et B ? Faire un schéma détaillant les en-têtes des différents fragments.

> [!success]- Correction
> 📐 **Formule :** données max $= \left\lfloor \dfrac{MTU - 20}{8} \right\rfloor \times 8$ ; nb de fragments $= \left\lceil \dfrac{\text{données}}{\text{données max}} \right\rceil$
> offset (champ) $= \dfrac{\text{position du 1er octet}}{8}$ ; longueur totale $= \text{données} + 20$ ; MF $= 1$ sauf le dernier
> 🔢 **Calcul :**
> Datagramme : 2500 octets de données (le message transport, en-tête compris) + 20 = **2520 octets**.
> - **A → R1 (MTU 4096)** : 2520 ≤ 4096, **pas de fragmentation**.
> - **R1 → R2 (MTU 512)** : données max $512 - 20 = 492$ → **488** (= 8 × 61). $2500 = 5 \times 488 + 60$ → **6 fragments**.
>
> | Fragment | Longueur totale | Données | Offset | MF |
> |---|---|---|---|---|
> | F1 | 508 | 488 | 0 | 1 |
> | F2 | 508 | 488 | 61 | 1 |
> | F3 | 508 | 488 | 122 | 1 |
> | F4 | 508 | 488 | 183 | 1 |
> | F5 | 508 | 488 | 244 | 1 |
> | F6 | 80 | 60 | 305 | 0 |
>
> - **R2 → B (MTU 2048)** : les fragments passent **tels quels** ; R2 ne les réassemble pas, même si le MTU le permettrait.
> - **B** réassemble les 6 fragments.
>
> ```
> A ──[ H | 2500 ]──▶ R1 ──[H|488][H|488][H|488][H|488][H|488][H|60]──▶ R2 ──(idem)──▶ B
>     (MTU 4096)          (MTU 512 : 6 fragments, même Identification)      (MTU 2048)   réassemblage
> ```

> [!question] Question e
> La fragmentation et le réassemblage de datagrammes sont réalisés par IP et sont donc transparents à TCP. Cela signifie-t-il que TCP n'a pas à se préoccuper de l'ordre d'arrivée des données ?

> [!success]- Correction
> **Non.** IP remet en ordre les fragments **d'un même datagramme**, mais pas les **datagrammes entre eux** : deux segments TCP successifs (donc deux datagrammes différents) peuvent arriver dans le désordre, en double ou pas du tout. C'est TCP qui les remet en ordre grâce aux **numéros de séquence**, et qui gère les pertes (ACK, retransmissions).

> [!question] Question f
> Les chemins suivis par des fragments successifs d'un même datagramme IP sont-ils différents ? Cela pose-t-il problème ? Lesquels ?

> [!success]- Correction
> Ils **peuvent** l'être : chaque fragment est routé **indépendamment** (comme à l'ex. 3). Problèmes :
> - arrivée **dans le désordre** (résolu par l'offset, mais il faut des tampons) ;
> - un chemin peut avoir un **MTU plus petit** → refragmentation, plus de fragments ;
> - un **retard ou une perte** sur un des chemins bloque ou fait perdre **tout** le datagramme ;
> - pare-feu et répartiteurs de charge ne voient les ports que dans le premier fragment.

> [!question] Question g
> Refaire la question 4 avec les MTU suivantes : 2048 octets entre A et R1, 4096 octets entre R1 et R2, et 512 octets entre R2 et B.

> [!success]- Correction
> 📐 **Formule :** données max $= \left\lfloor \dfrac{MTU - 20}{8} \right\rfloor \times 8$ ; nb de fragments $= \left\lceil \dfrac{\text{données}}{\text{données max}} \right\rceil$
> offset (champ) $= \dfrac{\text{position du 1er octet}}{8}$ ; longueur totale $= \text{données} + 20$ ; MF $= 1$ sauf le dernier
> refragmentation : offset $= \text{offset du fragment parent} + \dfrac{\text{position dans ce fragment}}{8}$
> 🔢 **Calcul :**
> **A → R1 (MTU 2048)** : données max $2028$ → **2024** (= 8 × 253). $2500 = 2024 + 476$.
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | F1 | 2044 | 2024 | 0 | 1 |
> | F2 | 496 | 476 | 253 | 0 |
>
> **R1 → R2 (MTU 4096)** : passent tels quels (R1 ne réassemble pas).
> **R2 → B (MTU 512)** : données max 488.
> - F1 (2024 octets, offset 0, MF = 1) : $2024 = 4 \times 488 + 72$ → 5 morceaux.
> - F2 : 496 ≤ 512, il passe **tel quel**.
>
> | | Longueur | Données | Offset | MF |
> |---|---|---|---|---|
> | F1a | 508 | 488 | 0 | 1 |
> | F1b | 508 | 488 | 61 | 1 |
> | F1c | 508 | 488 | 122 | 1 |
> | F1d | 508 | 488 | 183 | 1 |
> | F1e | 92 | 72 | 244 | **1** |
> | F2 | 496 | 476 | 253 | 0 |
>
> B reçoit **6 fragments**. F1e garde **MF = 1** (F1 n'était pas le dernier). Contrôle : $4 \times 488 + 72 + 476 = 2500$ ✔︎.

---

## Exercice 5 : OSPF et Dijkstra

> [!note] Énoncé
> Chaque routeur détermine l'état de ses connections (liens) avec les routeurs voisins, puis il diffuse cette information sous forme d'un LSA (Link-State Advertisement). L'ensemble des LSA reçus forme la LSDB. À partir de cette base de données, chaque routeur va calculer sa table de routage grâce à l'algorithme SPF (Shortest Path First) qui n'est rien d'autre que l'algorithme de Dijkstra. On utilise la métrique CISCO : le coût d'un lien est égal à $\dfrac{100\ \text{Mb/s}}{d}$ où d est le débit du lien en Mb/s. Soit le réseau avec la topologie suivante (c'est la métrique CISCO qui est écrite, pas d) :
>
> ![[TD3 - Ex5 graphe OSPF.png]]
>
> **Lecture du graphe** (hypothèse à écrire) : une flèche simple à double pointe = même coût dans les deux sens ; deux arcs = un coût par sens, le label au-dessus pour l'arc qui va vers la droite, en dessous pour celui qui va vers la gauche.
> - A ↔ B : 100 · A ↔ D : 10 · E ↔ F : 10
> - A → C : 15, C → A : 10 · B → D : 10, D → B : 20 · D → E : 10, E → D : 15
> - C → D : 100, D → C : 50 · C → F : 50, F → C : 20

> [!question] Question a
> Écrire le LSA diffusé (par inondation) par chaque routeur.

> [!success]- Correction
> Chaque routeur annonce **ses voisins et le coût de ses liens sortants** :
>
> | Routeur | LSA (voisin, coût) |
> |---|---|
> | A | (B, 100) (C, 15) (D, 10) |
> | B | (A, 100) (D, 10) |
> | C | (A, 10) (D, 100) (F, 50) |
> | D | (A, 10) (B, 20) (C, 50) (E, 10) |
> | E | (D, 15) (F, 10) |
> | F | (C, 20) (E, 10) |

> [!question] Question b
> Construire la base de données commune à chaque routeur.

> [!success]- Correction
> Après inondation, **chaque routeur a la même LSDB** : l'ensemble des 6 LSA ci-dessus (le tableau de la question a). On peut l'écrire en matrice des coûts (ligne = départ, colonne = arrivée) :
>
> | de \ vers | A | B | C | D | E | F |
> |---|---|---|---|---|---|---|
> | **A** | – | 100 | 15 | 10 | | |
> | **B** | 100 | – | | 10 | | |
> | **C** | 10 | | – | 100 | | 50 |
> | **D** | 10 | 20 | 50 | – | 10 | |
> | **E** | | | | 15 | – | 10 |
> | **F** | | | 20 | | 10 | – |

> [!question] Question c
> Donner les arbres de plus courts chemins calculés par les routeurs A, B et C à partir de la LSDB.

> [!success]- Correction
> 📐 **Formule :** Dijkstra : on fixe le nœud de plus petite distance $u$, puis pour chaque voisin $v$ : $d(v) = \min\big(d(v),\ d(u) + c(u,v)\big)$
> 🔢 **Calcul :**
> **Dijkstra depuis A** (en gras : nœud fixé à l'étape)
>
> | Étape | Fixé | B | C | D | E | F |
> |---|---|---|---|---|---|---|
> | 0 | A (0) | 100 | 15 | 10 | ∞ | ∞ |
> | 1 | **D (10)** | 30 (D) | 15 | **10** | 20 (D) | ∞ |
> | 2 | **C (15)** | 30 | **15** | | 20 | 65 (C) |
> | 3 | **E (20)** | 30 | | | **20** | 30 (E) |
> | 4 | **B (30)** | **30** | | | | 30 |
> | 5 | **F (30)** | | | | | **30** |
>
> Arbre de A : A → D (10) ; A → C (15) ; D → E (20) ; D → B (30) ; E → F (30).
>
> **Dijkstra depuis B**
>
> | Étape | Fixé | A | C | D | E | F |
> |---|---|---|---|---|---|---|
> | 0 | B (0) | 100 | ∞ | 10 | ∞ | ∞ |
> | 1 | **D (10)** | 20 (D) | 60 (D) | **10** | 20 (D) | ∞ |
> | 2 | **A (20)** | **20** | 35 (A) | | 20 | ∞ |
> | 3 | **E (20)** | | 35 | | **20** | 30 (E) |
> | 4 | **F (30)** | | 35 | | | **30** |
> | 5 | **C (35)** | | **35** | | | |
>
> Arbre de B : B → D (10) ; D → A (20) ; D → E (20) ; E → F (30) ; A → C (35).
>
> **Dijkstra depuis C**
>
> | Étape | Fixé | A | B | D | E | F |
> |---|---|---|---|---|---|---|
> | 0 | C (0) | 10 | ∞ | 100 | ∞ | 50 |
> | 1 | **A (10)** | **10** | 110 (A) | 20 (A) | ∞ | 50 |
> | 2 | **D (20)** | | 40 (D) | **20** | 30 (D) | 50 |
> | 3 | **E (30)** | | 40 | | **30** | 40 (E) |
> | 4 | **B (40)** | | **40** | | | 40 |
> | 5 | **F (40)** | | | | | **40** |
>
> Arbre de C : C → A (10) ; A → D (20) ; D → E (30) ; D → B (40) ; E → F (40).
> (À égalité, B ou E peuvent être fixés dans un ordre ou l'autre : le résultat est le même.)

> [!question] Question d
> En déduire la table de routage de ces trois routeurs.

> [!success]- Correction
> Le **prochain saut** est le premier routeur du chemin dans l'arbre.
>
> | Destination | Table de A | Table de B | Table de C |
> |---|---|---|---|
> | A | – | D (20) | A (10) |
> | B | D (30) | – | A (40) |
> | C | C (15) | D (35) | – |
> | D | D (10) | D (10) | A (20) |
> | E | D (20) | D (20) | A (30) |
> | F | D (30) | D (30) | A (40) |
>
> Remarque : B envoie **tout** vers D, et C envoie **tout** vers A, même F que C touche directement (C → F coûte 50, le détour C → A → D → E → F coûte 40).

> [!question] Question e
> La liaison EF tombe en panne. Montrer que se crée alors une boucle de routage temporaire.

> [!success]- Correction
> Avant la panne : **D va vers F via E** (D → E → F, coût 20) et **E va vers F en direct**.
> E détecte la panne en premier (plus de Hello). Il refait SPF sans le lien EF : son nouveau chemin vers F est E → D → A → C → F (coût 15 + 10 + 15 + 50 = 90), donc **E envoie maintenant vers D**.
> Mais tant que D n'a **pas encore reçu** le nouveau LSA de E (ou de F), sa LSDB contient toujours EF : D renvoie les paquets pour F **vers E**.
> Un paquet pour F fait donc **E → D → E → D…** : c'est une **boucle de routage temporaire**, qui dure jusqu'à ce que l'inondation atteigne D et qu'il recalcule (D passera alors par A → C → F, coût 75). Pendant ce temps, le TTL décrémente et les paquets finissent jetés.

> [!question] Question f
> Qu'est-ce qui change dans la base de données, l'arbre calculé par C et la table de routage de C après inondation par E et F ?

> [!success]- Correction
> **LSDB** : E et F émettent de nouveaux LSA (numéro de séquence augmenté) **sans le lien EF** :
> - E : (D, 15)
> - F : (C, 20)
>
> **Arbre de C** : seul F change. Avant : C → A → D → E → F (40). Après : **C → F en direct (50)**. Le reste de l'arbre (A 10, D 20, E 30, B 40) est inchangé.
>
> **Table de C** : seule la ligne F change : **F via F, coût 50** (au lieu de via A, coût 40).

> [!question] Question g
> Dans OSPF, un LSA qui n'est pas réémis ni remplacé par un nouvel LSA par son émetteur expire au bout d'une heure. Que se passe-t-il pendant l'heure qui suit la mort d'un routeur ?

> [!success]- Correction
> Le routeur mort ne réémet plus son LSA, mais celui-ci **reste dans toutes les LSDB** jusqu'à atteindre son âge maximal (**MaxAge = 1 h**).
> - Ses **voisins** détectent la panne au bout du **dead interval (40 s)** et inondent de nouveaux LSA **sans le lien** vers lui.
> - Les autres routeurs gardent donc **un LSA périmé** qui annonce encore des liens depuis le routeur mort. Dans le modèle « naïf » du TD, ils peuvent continuer à croire à ces liens et **envoyer du trafic vers lui** : ces paquets sont perdus (**trou noir**) pendant au plus une heure.
> - En pratique, OSPF n'utilise un lien que s'il est annoncé **dans les deux sens** : comme les voisins ne l'annoncent plus, le routeur mort devient injoignable rapidement, et son LSA périmé ne fait qu'occuper la LSDB jusqu'à être purgé au bout d'une heure.

---

## Exercice 6 : Taille des tables

> [!note] Énoncé
> On considère à nouveau le réseau de l'exercice 5.

> [!question] Question a
> Une entrée de la LSDB (base de données dont chaque routeur a une copie) correspond à un LSA, c'est-à-dire à une entête et la liste des couples (voisin, distance(R, voisin)) d'un routeur R. On suppose que l'entête prend 16 octets et que chaque couple prend également 16 octets. Calculez la taille de la LSDB dans ce réseau en état de lien naïf.

> [!success]- Correction
> 📐 **Formule :** $\text{LSDB} = N_{routeurs} \times 16 + N_{couples} \times 16$
> 🔢 **Calcul :**
> 6 LSA, donc 6 entêtes : $6 \times 16 = 96$ octets.
> Couples (voisin, distance) : A 3 + B 2 + C 3 + D 4 + E 2 + F 2 = **16 couples** : $16 \times 16 = 256$ octets.
> $$\text{LSDB} = 96 + 256 = \mathbf{352\ octets}$$
> (Chaque routeur en a une copie, soit 6 × 352 = 2112 octets dans tout le réseau.)

> [!question] Question b
> On suppose qu'une entrée de table de routage à vecteur de distances prend 24 octets de mémoire. Calculez la taille :
> a) de la table de routage non redondante du routeur D ;
> b) de la table de routage 3-redondante (on garde les trois meilleures routes) du routeur D.

> [!success]- Correction
> 📐 **Formule :** $\text{taille} = N_{dest} \times N_{routes\ par\ dest} \times 24$
> 🔢 **Calcul :**
> D a **5 destinations** (A, B, C, E, F).
> a) Une route par destination : $5 \times 24 = \mathbf{120\ octets}$.
> b) Trois routes par destination : $5 \times 3 \times 24 = \mathbf{360\ octets}$ (D a 4 voisins, il peut bien garder 3 routes par destination).
>
> À comparer aux 352 octets de la LSDB : en état de liens, chaque routeur stocke **toute la topologie**, alors qu'en vecteur de distances il ne stocke que ses routes.
