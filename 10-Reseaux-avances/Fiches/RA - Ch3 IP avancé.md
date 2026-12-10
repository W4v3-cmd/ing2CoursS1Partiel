---
type: fiche
cours: "[[Réseaux avancés]]"
chapitre: 3
maîtrise: "à revoir"
tags:
  - fiche
  - réseau
  - ip
  - ospf
  - ing2
---
# Ch3 · IP avancé
⬆️ [[Réseaux avancés]] · ⬅️ [[RA - Ch2 TCP avancé|Ch2 TCP]] · ✏️ [[RA - TD3 corrigé|TD3 corrigé]]

📘 [[CyTech/Ing2/S1/ReseauxAvances/Cours/Le_protocole_IP.pdf|Cours IP avancé]] · ✏️ [[CyTech/Ing2/S1/ReseauxAvances/TDs/TD3.pdf|TD3]]

> [!tip] Rentabilité : très élevée
> Le TD3 fait partie des exercices de l'examen. Deux savoir-faire tombent à coup sûr : **fragmenter un datagramme** (tableau longueur / offset / MF) et **dérouler Dijkstra** pour OSPF (arbre + table de routage). Le reste (PMTUD, multi-aires, LSA, SDN) sert aux questions de cours.

## 1. 🧮 Fragmentation : la méthode en 5 étapes

Champs utiles de l'en-tête IPv4 : **Identification** (même valeur pour tous les fragments), **Flags** (bit réservé, **DF** = Don't Fragment, **MF** = More Fragments), **Fragment Offset** (en **unités de 8 octets**), **Longueur totale** (en-tête compris).

> [!important] Méthode (en-tête de 20 octets)
> 1. **Données à transporter** : $L_{données} = L_{totale} - 20$
> 2. **Données max par fragment** : $MTU - 20$, arrondi au **multiple de 8 inférieur** : $8 \times \left\lfloor \dfrac{MTU - 20}{8} \right\rfloor$
> 3. **Nombre de fragments** : $n = \left\lceil \dfrac{L_{données}}{\text{données max}} \right\rceil$ ; le dernier prend le reste
> 4. **Offset** (champ) $= \dfrac{\text{position du 1er octet de données}}{8}$
> 5. **MF = 1** partout sauf sur le dernier fragment du datagramme **d'origine**
>
> Contrôle final : la somme des données = $L_{données}$.

Exemple du cours (4000 o, MTU 1500) : 1480 données par fragment (= 8 × 185).

| | Longueur totale | Données | Offset | MF |
|---|---|---|---|---|
| F1 | 1500 | 1480 | 0 | 1 |
| F2 | 1500 | 1480 | 185 | 1 |
| F3 | 1040 | 1020 | 370 | 0 |

> [!warning] Les 4 pièges
> - **Multiple de 8** : MTU 1000 → 980 n'est pas multiple de 8 → **976** données.
> - **Refragmentation** : les offsets restent **relatifs au datagramme d'origine** (on ajoute l'offset du fragment de départ).
> - **MF lors d'une refragmentation** : le dernier morceau garde le MF **du fragment qu'on découpe**. Découper un fragment qui avait MF = 1 donne des morceaux qui ont **tous** MF = 1.
> - **Message de la couche transport** : « 2500 octets, en-tête transport inclus » = 2500 octets de **données IP** (le datagramme fait 2520).

### Règles à connaître (cours)
- Fragmentation : par la **source ou n'importe quel routeur** (si DF = 0). **Réassemblage : uniquement par la destination**.
- Chaque fragment est un **datagramme IP complet** avec son en-tête (Identification, source, destination, protocole recopiés ; longueur, MF, offset, checksum recalculés).
- Réassemblage : fragments regroupés par **(source, destination, protocole, Identification)**, placés grâce à l'**offset**, fin repérée par **MF = 0**.
- **Un fragment perdu = datagramme entier perdu** (temporisateur de réassemblage, ~30 s sous Linux, puis ICMP Time Exceeded code 1). TCP doit tout retransmettre.
- Tout hôte doit accepter au moins **576 octets**.

### Pourquoi éviter la fragmentation (RFC 8900)
Traitement coûteux · **perte amplifiée** (un fragment perdu = tout perdu) · **pare-feu / NAT** : seul le 1er fragment contient les ports TCP/UDP · répartition de charge perturbée · **attaques** : fragments qui se chevauchent (Teardrop), fragments minuscules qui contournent les filtres, inondation de fragments (DoS), évasion d'IDS.

## 2. 🔍 Path MTU Discovery (PMTUD)

**PMTU** = plus petit MTU du chemin. But : envoyer directement des paquets à la bonne taille.
1. La source envoie avec **DF = 1** (TCP le fait par défaut), en supposant PMTU = MTU local.
2. Un routeur dont le MTU de sortie est trop petit **rejette** le paquet…
3. …et renvoie **ICMP type 3, code 4** (« Fragmentation needed and DF set ») avec le MTU du lien suivant.
4. La source baisse son PMTU et renvoie ; TCP ajuste son **MSS = PMTU − 40**.
5. Réévaluation périodique (~10 min).

**Trou noir PMTUD** : un pare-feu filtre ICMP 3/4 → la source ne sait jamais → gros paquets perdus en silence. Symptôme : la connexion s'établit puis **le transfert bloque** (SSH, HTTPS avec gros certificat). Parades : ne pas filtrer ICMP 3/4, **MSS clamping**, **PLPMTUD** (sondage par la couche transport), baisser le MTU des tunnels.

### IPv4 vs IPv6
| | IPv4 | IPv6 |
|---|---|---|
| Fragmentation par les routeurs | oui (si DF = 0) | **non** |
| Qui fragmente | source ou routeur | **source uniquement** |
| Infos de fragmentation | en-tête de base | en-tête d'extension Fragment |
| Erreur PMTUD | ICMP 3/4 | ICMPv6 type 2, Packet Too Big |
| MTU minimal | 68 | **1280** |
| PMTUD | recommandé | **indispensable** |

MTU courants : Ethernet **1500**, PPPoE 1492, tunnel GRE 1476, jumbo ≈ 9000.

## 3. 🗺️ OSPF (état de liens)

**IGP à état de liens**, directement sur IP (**protocole 89**, TTL = 1). Chaque routeur décrit ses liens dans un **LSA**, l'**inonde** dans l'aire ; tous construisent la même **LSDB** puis lancent **Dijkstra (SPF)** avec eux-mêmes comme racine.

- **Métrique** : coût $= \dfrac{\text{bande passante de référence}}{\text{débit de l'interface}}$, référence Cisco 100 Mb/s (donc FastEthernet et Gigabit coûtent tous deux 1 → `auto-cost reference-bandwidth`).
- **Hello** toutes les **10 s** ; **dead interval 40 s** (4 × Hello) → voisin déclaré mort.
- Multicast **224.0.0.5** (tous les routeurs OSPF), **224.0.0.6** (DR/BDR).
- 5 paquets : **Hello**, **DBD** (résumé de la LSDB), **LS Request**, **LS Update** (transporte les LSA), **LS Ack**.
- États de voisinage : **Down → Init → 2-Way → ExStart → Exchange → Loading → Full**.
- **DR / BDR** sur les réseaux à diffusion : plus haute priorité, puis plus haut Router ID ; non préemptif. Adjacences : $\frac{n(n-1)}{2}$ sans DR, $2n - 3$ avec (n = 10 : 45 contre 17).
- **Vie d'un LSA** : réémis toutes les **30 min** ; âge +1/s ; **MaxAge = 1 h** → retiré. Le plus récent = plus grand **numéro de séquence**.

### Dijkstra : la méthode
> [!important] À dérouler en tableau
> 1. Racine à 0, voisins directs à leur coût, les autres à ∞.
> 2. **Fixer** le nœud non fixé de plus petit coût.
> 3. **Relâcher** ses voisins : si coût(fixé) + lien < coût actuel, on remplace (et on note le prédécesseur).
> 4. Recommencer jusqu'à tout fixer.
> 5. **Table de routage** : pour chaque destination, le **prochain saut** = premier routeur du chemin.
>
> ⚠️ Si les coûts sont différents dans chaque sens (graphe orienté), on utilise le coût **dans le sens du départ** (ce que le routeur annonce dans son LSA).

### Multi-aires
- **Pourquoi** : une seule aire = LSDB énorme, SPF fréquents, inondation partout, une instabilité locale perturbe tout. Plusieurs aires = LSDB plus petites, pannes **confinées**, **résumés de routes**, tables compactes.
- **Aire 0 = backbone**, contiguë ; toute aire s'y raccorde ; **tout trafic inter-aires passe par l'aire 0**.
- Rôles : routeur **interne**, routeur de **backbone**, **ABR** (entre une aire et l'aire 0, génère les LSA 3), **ASBR** (injecte des routes externes, LSA 5 ou 7).
- **Liaison virtuelle** : tunnel logique entre deux ABR à travers une aire de transit (dépannage).

| LSA | Nom | Émis par | Diffusé dans |
|---|---|---|---|
| 1 | Router-LSA | chaque routeur | son aire |
| 2 | Network-LSA | le DR | son aire |
| 3 | Summary (réseau) | ABR | aires voisines |
| 4 | Summary (ASBR) | ABR | aires voisines |
| 5 | AS-External | ASBR | tout le domaine (sauf stub) |
| 7 | NSSA-External | ASBR d'une NSSA | la NSSA (converti en 5 par l'ABR) |

| Type d'aire | LSA acceptés | Route par défaut |
|---|---|---|
| Normale | 1, 2, 3, 4, 5 | non |
| Stub | 1, 2, 3 | oui (ABR) |
| Totally stubby (Cisco) | 1, 2 + un LSA 3 par défaut | oui |
| NSSA | 1, 2, 3, 7 | optionnelle |

## 4. 📱 Routage mobile

Une adresse IP = **identité + localisation**. Changer de réseau casse les connexions TCP.
- **Mobile IPv4** : **agent mère (HA)** sur le réseau d'origine, **adresse temporaire CoA** (agent étranger FA ou DHCP). Le mobile s'**enregistre** auprès du HA (UDP 434). Le HA **intercepte** les paquets pour l'adresse mère et les **tunnelise** (IP-in-IP) vers la CoA. Le mobile répond directement : **routage triangulaire** (problème : filtrage d'entrée → tunnel inverse).
- **Mobile IPv6** : pas de FA, CoA par **SLAAC**, **optimisation de route native** (Binding Update au correspondant).
- **MANET** (ad hoc, sans infrastructure) : **proactif** (OLSR, DSDV), **réactif** (AODV, DSR : RREQ inondée, RREP en unicast par la route inverse), hybride (ZRP).

## 5. 🧠 SDN (réseaux programmables)

- Routage traditionnel : chaque routeur calcule sa table (plan de contrôle **distribué**, matériel propriétaire). Seul levier : les **poids** des liens → ingénierie de trafic difficile (pas de partage sur chemins de coûts différents, pas de traitement par type de trafic).
- **SDN** : **séparation plan de contrôle / plan de données**. Un **contrôleur** logiquement centralisé (mais réparti physiquement) calcule les tables et les installe dans des commutateurs simples.
- **Transfert généralisé** : table de flux **correspondance + action** (transférer, abandonner, modifier un champ, envoyer au contrôleur) ; un même commutateur peut faire routeur, pare-feu, NAT, répartiteur de charge.
- **API northbound** (applications ↔ contrôleur) et **southbound** (contrôleur ↔ commutateurs, ex. **OpenFlow** sur TCP).
- Messages OpenFlow : contrôleur → commutateur (**features, configure, modify-state, packet-out**) ; commutateur → contrôleur (**packet-in, flow-removed, port-status**) ; symétriques (hello, echo).
- Contrôleurs : ONOS, Ryu, OpenDaylight. Risque : le contrôleur est une cible (le répliquer, TLS).

## 6. ✅ Auto-test express

1. Données max par fragment pour MTU 1000 ? → **976** (980 arrondi à 8)
2. Offset du 2ᵉ fragment si le 1er porte 1480 octets ? → **185**
3. Qui réassemble ? → **la destination uniquement**
4. Quel message ICMP en PMTUD ? → **type 3, code 4** (ICMPv6 : Packet Too Big)
5. MSS pour un PMTU de 1400 ? → **1360**
6. Coût OSPF d'un lien à 10 Mb/s (référence 100) ? → **10**
7. Quel LSA génère un ABR ? → **type 3**
8. Dead interval par défaut ? → **40 s**
9. Que fait un paquet sans règle correspondante dans un commutateur OpenFlow ? → **packet-in** vers le contrôleur
