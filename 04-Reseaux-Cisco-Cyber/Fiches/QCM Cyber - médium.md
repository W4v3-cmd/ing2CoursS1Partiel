# QCM Cybersécurité opérationnelle — niveau médium — 7 décembre 2026

72 questions, une seule bonne réponse par question. Corrigé expliqué à la fin.

## Chapitre 1 — Masques génériques et ACL standard

**1. Quel est le masque générique (wildcard) équivalent au masque 255.255.224.0 ?**

- A. 0.0.0.31
- B. 255.255.31.0
- C. 0.0.32.255
- D. 0.0.31.255

**2. Le masque générique 0.0.0.127 correspond à quel préfixe ?**

- A. /25
- B. /28
- C. /26
- D. /24

**3. Dans un masque générique, que signifie un bit à 1 ?**

- A. Le bit n'a pas besoin de correspondre
- B. Le bit doit correspondre exactement
- C. Le paquet est refusé
- D. Le bit désigne la partie réseau de l'adresse

**4. Quelle paire « adresse + wildcard » couvre exactement le sous-réseau de l'hôte 10.1.1.70/26 ?**

- A. 10.1.1.70 0.0.0.31
- B. 10.1.1.64 255.255.255.192
- C. 10.1.1.64 0.0.0.63
- D. 10.1.1.0 0.0.0.63

**5. L'ACL 1 contient : 1) permit 192.168.1.0/24, 2) deny 192.168.0.0/24, et rien d'autre. Un paquet venant de 172.16.5.5 arrive. Que se passe-t-il ?**

- A. Il est refusé seulement si l'ACL est appliquée en sortie
- B. Il est transmis à l'ACL suivante de l'interface
- C. Il est permis car aucune entrée ne le refuse
- D. Il est refusé par le deny implicite

**6. Un paquet correspond à l'ACE n°2 (permit) et aussi à l'ACE n°4 (deny) de la même ACL. Quel est le résultat ?**

- A. Le routeur évalue toutes les ACE et applique la dernière
- B. Il est refusé : un deny est toujours prioritaire
- C. Il est permis : le routeur s'arrête à la première correspondance
- D. Il est permis seulement si l'ACL est appliquée en entrée

**7. Quelles plages de numéros identifient une ACL standard numérotée ?**

- A. 1-199 uniquement
- B. 100-199 et 2000-2699
- C. 1-99 et 1300-1999
- D. 1-99 et 2000-2699

**8. Sur quel critère une ACL standard filtre-t-elle le trafic ?**

- A. L'adresse IP source uniquement
- B. Le port de couche 4 source
- C. L'adresse IP destination uniquement
- D. Les adresses IP source et destination

**9. Combien d'ACL peut-on appliquer au maximum sur une même interface ?**

- A. Une seule, toutes directions confondues
- B. Une en entrée et une en sortie
- C. Deux par direction
- D. Autant qu'on veut, elles s'enchaînent

**10. Vous avez créé l'ACL 5 en mode de configuration globale mais ne l'avez appliquée nulle part. Quel est son effet ?**

- A. Elle s'applique au trafic sortant uniquement
- B. Elle filtre tout le trafic traversant le routeur
- C. Aucun, tant qu'elle n'est pas appliquée à une interface
- D. Elle s'applique en entrée sur toutes les interfaces

**11. Quelle commande applique l'ACL 1 au trafic sortant d'une interface ?**

- A. R1(config)# ip access-group 1 out interface
- B. R1(config-if)# ip access-group 1 out
- C. R1(config)# access-list 1 out
- D. R1(config-if)# ip access-list 1 out

## Chapitre 2 — ACL étendues et ACL nommées

**12. Quelles plages de numéros identifient une ACL étendue numérotée ?**

- A. 1-99 et 2000-2699
- B. 1-99 et 1300-1999
- C. 100-199 et 2000-2699
- D. 100-199 et 1300-1999

**13. En mode de configuration globale, vous tapez « no access-list 10 deny any ». Que se passe-t-il ?**

- A. Toute l'ACL 10 est supprimée
- B. Les entrées restantes sont renumérotées
- C. Seule l'entrée deny any est supprimée
- D. L'ACL 10 est désactivée mais conservée

**14. Comment insérer une nouvelle entrée entre les entrées 10 et 20 de l'ACL standard 10 ?**

- A. C'est impossible, il faut supprimer et recréer l'ACL
- B. ip access-group 10 15 deny any
- C. access-list 10 15 deny any
- D. ip access-list standard 10, puis « 15 deny any »

**15. Dans une ACL étendue, quand utilise-t-on le mot-clé de protocole « ip » ?**

- A. Pour filtrer l'adresse source seulement, comme une ACL standard
- B. Pour filtrer TCP et UDP mais pas ICMP
- C. Uniquement pour filtrer le ping (ICMP)
- D. Quand le protocole importe peu : tous les paquets IP sont concernés

**16. Quelle entrée empêche le réseau 10.0.0.0/16 d'envoyer du trafic UDP vers 192.168.1.1 ?**

- A. deny udp 10.0.0.0 0.0.255.255 host 192.168.1.1
- B. deny udp 10.0.0.0 0.0.0.255 host 192.168.1.1
- C. deny udp host 192.168.1.1 10.0.0.0 0.0.255.255
- D. deny ip 10.0.0.0 255.255.0.0 host 192.168.1.1

**17. Quelle entrée empêche l'hôte 172.16.1.1 de pinguer les hôtes de 192.168.0.0/24 ?**

- A. deny icmp host 172.16.1.1 192.168.0.0 0.0.0.255
- B. deny tcp host 172.16.1.1 192.168.0.0 0.0.0.255 eq 23
- C. deny icmp 192.168.0.0 0.0.0.255 host 172.16.1.1
- D. deny udp host 172.16.1.1 192.168.0.0 0.0.0.255

**18. Quelle entrée autorise 172.16.0.0/16 à joindre le serveur 10.0.1.1 en HTTPS ?**

- A. permit udp 172.16.0.0 0.0.255.255 host 10.0.1.1 eq 443
- B. permit tcp host 10.0.1.1 172.16.0.0 0.0.255.255 eq 443
- C. permit tcp 172.16.0.0 0.0.255.255 host 10.0.1.1 eq 80
- D. permit tcp 172.16.0.0 0.0.255.255 host 10.0.1.1 eq 443

**19. Quelle entrée bloque tous les hôtes utilisant un port source UDP entre 20000 et 30000 vers le serveur 5.5.5.5 ?**

- A. deny udp any gt 20000 host 5.5.5.5
- B. deny tcp any range 20000 30000 host 5.5.5.5
- C. deny udp any range 20000 30000 host 5.5.5.5
- D. deny udp any host 5.5.5.5 range 20000 30000

**20. Que fait l'entrée « permit tcp 192.168.10.0 0.0.0.255 gt 9999 host 9.9.9.9 neq 23 » ?**

- A. Autorise uniquement Telnet (port 23) vers 9.9.9.9 depuis un port source > 9999
- B. Autorise 192.168.10.0/24, avec un port source TCP > 9999, vers tous les ports TCP de 9.9.9.9 sauf 23
- C. Autorise 192.168.10.0/24 vers les ports destination > 9999 de 9.9.9.9, sauf depuis le port source 23
- D. Autorise 9.9.9.9 à joindre 192.168.10.0/24 sur tous les ports sauf 23

**21. Quelle ACL étendue refuse tout le sous-réseau de l'hôte 172.20.5.100/28 vers n'importe quelle destination ?**

- A. access-list 50 deny ip 172.20.5.96 0.0.0.15 any
- B. access-list 150 deny ip 172.20.5.96 0.0.0.31 any
- C. access-list 150 deny ip 172.20.5.96 0.0.0.15 any
- D. access-list 150 deny ip 172.20.5.100 255.255.255.240 any

## Chapitre 3 — Routage statique et configuration réseau

**22. Quelle est la distance administrative par défaut d'une route statique ?**

- A. 1
- B. 0
- C. 110
- D. 120

**23. Comment un routeur apprend-il un réseau distant (non directement connecté) ?**

- A. Par une route statique ou un protocole de routage dynamique
- B. Automatiquement dès que son interface est up/up
- C. Grâce à l'ACL appliquée sur l'interface
- D. Grâce aux messages CDP de ses voisins

**24. Router1 (203.0.113.1) doit joindre le LAN 10.0.1.0/24 situé derrière Router2 (203.0.113.2). Quelle commande utiliser sur Router1 ?**

- A. ip route 10.0.1.0 255.255.255.0 203.0.113.2
- B. ip route 10.0.1.0 0.0.0.255 203.0.113.2
- C. ip route 10.0.1.0 255.255.255.0 203.0.113.1
- D. ip route 203.0.113.2 255.255.255.0 10.0.1.0

**25. Sur Router1, comment configurer une route statique par défaut vers le next-hop 203.0.113.2 ?**

- A. ip route 255.255.255.255 0.0.0.0 203.0.113.2
- B. ip route 0.0.0.0 0.0.0.0 203.0.113.2
- C. ip route 0.0.0.0 255.255.255.255 203.0.113.2
- D. route outside 0.0.0.0 0.0.0.0 203.0.113.2

## Chapitre 4 — NAT (statique, dynamique, PAT)

**26. Laquelle de ces adresses est une adresse privée (RFC 1918) ?**

- A. 11.0.0.1
- B. 172.20.4.1
- C. 172.32.4.1
- D. 192.169.1.1

**27. Que désigne l'adresse « inside global » ?**

- A. L'adresse d'un hôte externe vue depuis le réseau interne
- B. L'adresse configurée sur l'hôte interne, généralement privée
- C. L'adresse de l'interface marquée ip nat inside
- D. L'adresse de l'hôte interne vue de l'extérieur, généralement publique

**28. Pourquoi le NAT statique n'aide-t-il pas à économiser les adresses IP publiques ?**

- A. Il utilise un pool d'adresses qui finit par s'épuiser
- B. Il impose un mapping un-pour-un permanent
- C. Il traduit aussi les numéros de port
- D. Il ne fonctionne qu'avec des adresses publiques

**29. En NAT dynamique, le paquet d'un hôte dont l'adresse source est refusée (deny) par l'ACL NAT arrive au routeur. Que se passe-t-il ?**

- A. Il est transmis sans être traduit
- B. Il est rejeté par le routeur
- C. Il est traduit en PAT avec l'IP de l'interface
- D. Il est traduit avec la première adresse libre du pool

**30. En NAT dynamique, toutes les adresses du pool sont utilisées et un nouvel hôte interne veut sortir. Que se passe-t-il ?**

- A. Le routeur rejette ses paquets jusqu'à ce qu'une adresse se libère
- B. Le routeur bascule automatiquement en PAT
- C. Le paquet part avec son adresse privée
- D. Le routeur supprime la plus ancienne traduction statique

**31. Quelle affirmation compare correctement le NAT statique et le NAT dynamique ?**

- A. Le statique est un-pour-un, le dynamique est plusieurs-pour-un
- B. Tous deux sont un-pour-un, mais les mappings statiques sont permanents et les dynamiques expirent
- C. Les mappings dynamiques sont permanents, les statiques expirent après un délai
- D. Le dynamique traduit les ports, le statique seulement les adresses

**32. Pourquoi le PAT permet-il à de nombreux hôtes de partager une seule IP publique ?**

- A. Chaque flux reçoit un numéro de port unique (ports sur 16 bits, plus de 65 000)
- B. Les adresses privées deviennent routables sur Internet
- C. Chaque hôte reçoit à tour de rôle une adresse du pool
- D. Le routeur crée un mapping statique par hôte

**33. Quelle commande configure le PAT en associant l'ACL 1 au pool MYPOOL ?**

- A. ip nat pool MYPOOL overload list 1
- B. ip nat inside source static list 1 pool MYPOOL
- C. ip nat inside source list 1 pool MYPOOL
- D. ip nat inside source list 1 pool MYPOOL overload

**34. G0/1 est l'interface interne (ip nat inside) et G0/0 l'interface externe. Quelle commande active le PAT avec l'adresse de l'interface externe ?**

- A. ip nat outside source list 1 interface g0/0 overload
- B. ip nat inside source list 1 interface g0/1 overload
- C. ip nat inside source list 1 interface g0/0 overload
- D. ip nat inside source interface g0/0 list 1

**35. Le serveur DNS interne (10.0.1.1) doit être joignable depuis Internet via l'IP publique 8.8.8.8. Quelle configuration choisir ?**

- A. ip nat inside source list 1 interface g0/0 overload
- B. ip nat inside source static 8.8.8.8 10.0.1.1
- C. ip nat inside source static 10.0.1.1 8.8.8.8
- D. ip nat pool DNS 8.8.8.8 8.8.8.8 prefix-length 32

**36. Lab NAT 4 : seuls les VLAN Blue et White sont autorisés dans l'ACL NAT, le VLAN Red (192.168.10.0/24) n'y est pas. Que constate-t-on depuis un PC Red ?**

- A. Son trafic est traduit avec la même IP publique que Blue et White
- B. Son trafic n'est pas traduit et garde son adresse privée, il ne peut donc pas joindre le cloud
- C. Son trafic est rejeté par le routeur dès l'ACL NAT
- D. Son trafic est traduit en NAT statique automatiquement

**37. Sur un routeur IOS, quelle commande affiche la table des traductions NAT ?**

- A. show ip nat translations
- B. show ip route
- C. show xlate
- D. show ip nat statistics

## Chapitre 5 — Pare-feu et DMZ

**38. Sur le pare-feu, à quoi correspondent les niveaux de sécurité 0 et 100 ?**

- A. 0 = interface désactivée, 100 = interface active
- B. 0 = source non fiable, 100 = source de confiance
- C. 0 = DMZ, 100 = outside
- D. 0 = source de confiance, 100 = source non fiable

**39. Sur le pare-feu, quelle commande donne son rôle à une interface ?**

- A. security-level inside
- B. ip nat inside
- C. switchport mode inside
- D. nameif inside

**40. Sur le pare-feu, comment publier le serveur web 172.16.1.1 de la DMZ sous l'IP publique 203.0.113.3 ?**

- A. object network WEB / host 172.16.1.1 / nat (outside,dmz) static 203.0.113.3
- B. ip nat inside source static 172.16.1.1 203.0.113.3
- C. object network WEB / host 172.16.1.1 / nat (dmz,outside) dynamic interface
- D. object network WEB / host 172.16.1.1 / nat (dmz,outside) static 203.0.113.3

**41. Sur le pare-feu, quelle commande d'objet réseau permet aux hôtes internes de sortir en partageant l'IP de l'interface externe (PAT) ?**

- A. ip nat inside source list 1 interface outside overload
- B. nat (outside,inside) dynamic interface
- C. nat (inside,outside) dynamic interface
- D. nat (inside,outside) static interface

**42. Sur le pare-feu, quelle entrée autorise les réponses au ping (echo-reply) venant de n'importe où vers 172.16.1.0/24 ?**

- A. access-list external-IN extended permit icmp any 172.16.1.0 255.255.255.0 echo-reply
- B. access-list external-IN extended permit icmp any 172.16.1.0 0.0.0.255 echo-reply
- C. access-list 100 permit icmp any 172.16.1.0 0.0.0.255 echo
- D. access-list external-IN extended permit icmp 172.16.1.0 255.255.255.0 any echo-reply

**43. Sur le pare-feu, quelle commande applique l'ACL external-IN au trafic entrant de l'interface outside ?**

- A. access-list external-IN in interface outside
- B. nameif outside access-group external-IN
- C. access-group external-IN in interface outside
- D. ip access-group external-IN in

**44. Sur le pare-feu, quelle commande configure la route par défaut vers le routeur Internet ?**

- A. ip route 0.0.0.0 0.0.0.0 outside
- B. route outside 0.0.0.0 0.0.0.0 <IP next-hop>
- C. route inside 0.0.0.0 0.0.0.0 <IP next-hop>
- D. default-information originate

**45. Dans la configuration RIPv2 du pare-feu, à quoi sert « default-information originate » ?**

- A. À empêcher l'envoi de mises à jour RIP sur une interface
- B. À propager la route par défaut aux voisins RIP
- C. À annoncer les réseaux classful
- D. À désactiver la summarisation automatique

**46. Quelle commande vérifie les traductions NAT actives sur le pare-feu ?**

- A. show vlan brief
- B. show ip nat translations
- C. show xlate
- D. show cdp traffic

## Chapitre 6 — Protocoles de couche 2 (CDP, LLDP, DTP, VTP)

**47. Quelle affirmation décrit correctement CDP par défaut ?**

- A. Propriétaire Cisco, désactivé, messages toutes les 60 s, holdtime 180 s
- B. Propriétaire Cisco, activé, messages toutes les 30 s, holdtime 120 s
- C. Propriétaire Cisco, activé, messages toutes les 60 s, holdtime 180 s
- D. Standard IEEE, désactivé, messages toutes les 30 s, holdtime 120 s

**48. Quelle affirmation décrit correctement LLDP sur un équipement Cisco par défaut ?**

- A. Propriétaire Cisco, désactivé, messages toutes les 30 s, holdtime 120 s
- B. Standard IEEE 802.1AB, désactivé, messages toutes les 30 s, holdtime 120 s
- C. Standard IEEE 802.1AB, activé, messages toutes les 60 s, holdtime 180 s
- D. Standard IEEE 802.1Q, activé, messages toutes les 30 s, holdtime 120 s

**49. Pourquoi CDP et LLDP sont-ils considérés comme un risque de sécurité ?**

- A. Ils propagent la base de données VLAN à tout le domaine
- B. Ils partagent avec les voisins le nom, l'IP, le type d'équipement et la version d'IOS
- C. Leurs messages traversent tout le réseau jusqu'à Internet
- D. Ils forment des trunks automatiquement

**50. Que fait un switch lorsqu'il reçoit un message CDP ?**

- A. Il le relaie uniquement sur ses ports trunk
- B. Il le relaie jusqu'au routeur par défaut
- C. Il le relaie à tous les switches du domaine
- D. Il le traite puis le jette, seuls les voisins directs se découvrent

**51. Quelle commande affiche le nombre de messages CDP envoyés et reçus ?**

- A. show cdp interface
- B. show cdp neighbors detail
- C. show cdp
- D. show cdp traffic

**52. Comment désactiver uniquement l'émission LLDP sur une interface ?**

- A. R1(config-if)# no cdp enable
- B. R1(config)# no lldp run
- C. R1(config-if)# no lldp receive
- D. R1(config-if)# no lldp transmit

**53. Deux switches reliés ont chacun leur port en « switchport mode dynamic auto ». Quel est l'état du lien ?**

- A. Access
- B. Trunk
- C. Le lien est désactivé (err-disabled)
- D. Trunk seulement si le VLAN natif est identique

**54. Un port est en « dynamic desirable » et le port d'en face en « dynamic auto ». Quel est l'état du lien ?**

- A. Access d'un côté, trunk de l'autre
- B. Trunk
- C. Access
- D. Aucun, DTP échoue

**55. Un port est en « switchport mode trunk » et le port d'en face en « switchport mode access ». Que se passe-t-il ?**

- A. Le lien devient trunk
- B. Configuration incohérente : le lien ne fonctionne pas correctement
- C. Le lien devient access
- D. Les deux ports passent en dynamic auto

**56. Quelle commande désactive la négociation DTP sur une interface ?**

- A. no cdp enable
- B. switchport nonegotiate
- C. switchport mode dynamic auto
- D. no dtp run

**57. Le port d'un switch relié à un routeur est en « dynamic desirable ». Que se passe-t-il ?**

- A. Le port reste en access : il faut le forcer en trunk pour le router-on-a-stick
- B. Un trunk se forme automatiquement avec le routeur
- C. Le routeur passe en mode trunk via DTP
- D. Le port passe en err-disabled

**58. Deux switches supportent ISL et 802.1Q, avec l'encapsulation par défaut (negotiate). Laquelle est choisie ?**

- A. 802.1Q
- B. ISL
- C. Aucune, il faut la configurer à la main
- D. Celle du switch ayant la plus petite adresse MAC

**59. Dans quel mode VTP un switch Cisco fonctionne-t-il par défaut ?**

- A. Off
- B. Client
- C. Transparent
- D. Serveur

**60. Quelle affirmation décrit un switch en mode VTP transparent ?**

- A. Il ne peut pas créer de VLAN et se synchronise sur la révision la plus haute
- B. Il crée des VLAN et les annonce à tous les clients
- C. Il bloque toutes les annonces VTP qu'il reçoit
- D. Il ne synchronise pas sa base VLAN, mais relaie les annonces VTP de son domaine

**61. Quelle affirmation décrit un switch en mode VTP client (VTP v1/v2) ?**

- A. Il peut créer des VLAN mais ne les annonce pas
- B. Il ne relaie jamais les annonces VTP
- C. Il stocke la base en NVRAM et incrémente le numéro de révision
- D. Il ne peut pas créer de VLAN et stocke la base VLAN en RAM

**62. Sur quoi repose une attaque VTP ?**

- A. Saturer la mémoire du switch avec de faux voisins
- B. Envoyer des annonces VTP avec un numéro de révision plus élevé pour écraser la base VLAN
- C. Forcer un port en mode trunk grâce à DTP
- D. Épuiser le pool NAT du routeur

**63. Laquelle de ces mesures protège contre une attaque VTP ?**

- A. Passer tous les switches en mode VTP serveur
- B. Configurer un mot de passe VTP (ou passer en VTP version 3)
- C. Mettre les ports inter-switches en dynamic desirable
- D. Augmenter le holdtime CDP

**64. Quel est l'objectif principal d'une attaque CDP ?**

- A. Traduire les adresses internes vers l'extérieur
- B. Un déni de service par épuisement de la mémoire de l'équipement
- C. Écraser la base VLAN avec une révision plus haute
- D. Forcer un port en trunk pour accéder aux VLAN

**65. Dans les logs d'un routeur victime d'une attaque CDP, que signifie %SCHED-2-MALLOCFAIL ?**

- A. Un changement de révision VTP
- B. Un « thrashing » de la file de paquets CDP
- C. Des échecs répétés d'allocation mémoire pour le processus CDP
- D. Des collisions excessives sur l'interface

**66. Lors d'une attaque DTP, que cherche à obtenir l'attaquant ?**

- A. Faire passer son port en trunk pour accéder à des VLAN interdits
- B. Récupérer l'IOS du switch via LLDP
- C. Saturer la table CDP du switch
- D. Supprimer la route par défaut du routeur

**67. Quelle est la contre-mesure la plus directe contre une attaque DTP ?**

- A. Désactiver CDP sur les interfaces inutilisées
- B. Passer les switches en VTP transparent
- C. Configurer explicitement les ports en access, et les trunks à la main
- D. Mettre les ports en dynamic auto

**68. Quel outil utilise le lab pour lancer les attaques CDP, DTP et VTP ?**

- A. Hydra
- B. Nmap
- C. Yersinia
- D. Wireshark

## Labs — VLAN et routage inter-VLAN

**69. Sur le routeur (router-on-a-stick), quelle commande associe la sous-interface G0/1.10 au VLAN 10 ?**

- A. encapsulation dot1q 10
- B. switchport trunk allowed vlan 10
- C. vlan 10
- D. switchport access vlan 10

**70. Sur le switch, quelles commandes placent les ports Fa0/1 à Fa0/10 dans le VLAN 10 ?**

- A. interface range fa0/1-10, switchport mode access, switchport access vlan 10
- B. interface range fa0/1-10, encapsulation dot1q 10
- C. interface range fa0/1-10, switchport mode trunk, switchport trunk allowed vlan 10
- D. vlan 10, interface range fa0/1-10, no shutdown

**71. Les sous-interfaces sont configurées, mais rien ne passe. Quelle étape manque probablement ?**

- A. Activer CDP sur la sous-interface
- B. Faire « write memory » sur le routeur
- C. Faire « no shutdown » sur l'interface physique G0/1
- D. Mettre le port du switch en dynamic auto

**72. Quelle commande vérifie sur le switch que le lien vers le routeur est bien un trunk ?**

- A. show ip interface brief
- B. show interfaces trunk
- C. show vlan brief
- D. show cdp traffic

---

# Corrigé

## Chapitre 1 — Masques génériques et ACL standard

- **1. D** (0.0.31.255). Raccourci du cours : on soustrait chaque octet de 255. 255-224 = 31, donc 0.0.31.255.
- **2. A** (/25). 0.0.0.127 = 7 bits à 1 à la fin, soit l'inverse de 255.255.255.128 (/25).
- **3. A** (Le bit n'a pas besoin de correspondre). 0 = doit correspondre ; 1 = n'a pas besoin de correspondre.
- **4. C** (10.1.1.64 0.0.0.63). Un /26 fait des blocs de 64 : 70 est dans 64–127. Le wildcard de /26 est 0.0.0.63 (255-192).
- **5. D** (Il est refusé par le deny implicite). Toute ACL se termine par un deny implicite : si aucune ACE ne correspond, le paquet est rejeté.
- **6. C** (Il est permis : le routeur s'arrête à la première correspondance). Les ACE sont lues de haut en bas ; à la première correspondance, l'action est appliquée et le reste est ignoré.
- **7. C** (1-99 et 1300-1999). Standard : 1-99 et 1300-1999. Étendue : 100-199 et 2000-2699.
- **8. A** (L'adresse IP source uniquement). Standard = IP source seulement. Les ACL étendues ajoutent destination, protocole et ports.
- **9. B** (Une en entrée et une en sortie). Maximum une ACL par interface et par direction. Une deuxième dans la même direction remplace la première.
- **10. C** (Aucun, tant qu'elle n'est pas appliquée à une interface). Configurer une ACL ne suffit pas : il faut l'appliquer à une interface, en entrée ou en sortie.
- **11. B** (R1(config-if)# ip access-group 1 out). On l'applique en mode interface avec ip access-group <numéro> {in | out}.

## Chapitre 2 — ACL étendues et ACL nommées

- **12. C** (100-199 et 2000-2699). Étendue : 100-199 et 2000-2699.
- **13. A** (Toute l'ACL 10 est supprimée). Depuis le mode global, on ne peut pas supprimer une entrée isolée : c'est toute l'ACL qui disparaît.
- **14. D** (ip access-list standard 10, puis « 15 deny any »). Le mode ACL nommée (config-std-nacl) accepte les numéros de séquence, même pour une ACL numérotée.
- **15. D** (Quand le protocole importe peu : tous les paquets IP sont concernés). « ip » englobe tous les paquets IP : on l'utilise quand on ne se soucie pas du protocole.
- **16. A** (deny udp 10.0.0.0 0.0.255.255 host 192.168.1.1). Ordre : protocole, source + wildcard (/16 → 0.0.255.255), puis destination. « host X » = X 0.0.0.0.
- **17. A** (deny icmp host 172.16.1.1 192.168.0.0 0.0.0.255). Le ping utilise ICMP ; la source (172.16.1.1) vient avant la destination.
- **18. D** (permit tcp 172.16.0.0 0.0.255.255 host 10.0.1.1 eq 443). HTTPS = TCP 443. Le « eq 443 » placé après la destination porte sur le port destination.
- **19. C** (deny udp any range 20000 30000 host 5.5.5.5). La condition de port placée juste après la source porte sur le port SOURCE. Après la destination, elle porte sur le port destination.
- **20. B** (Autorise 192.168.10.0/24, avec un port source TCP > 9999, vers tous les ports TCP de 9.9.9.9 sauf 23). gt 9999 suit la source (port source) ; neq 23 suit la destination (tous les ports destination sauf 23).
- **21. C** (access-list 150 deny ip 172.20.5.96 0.0.0.15 any). /28 = blocs de 16 : 100 est dans 96–111, wildcard 0.0.0.15. Le numéro 50 est réservé aux ACL standard.

## Chapitre 3 — Routage statique et configuration réseau

- **22. A** (1). Une route statique a une distance administrative de 1 par défaut.
- **23. A** (Par une route statique ou un protocole de routage dynamique). Les réseaux directement connectés sont appris seuls (interface up/up). Les réseaux distants : route statique ou routage dynamique.
- **24. A** (ip route 10.0.1.0 255.255.255.0 203.0.113.2). ip route <réseau distant> <masque de sous-réseau, pas wildcard> <next-hop = l'IP du routeur voisin>.
- **25. B** (ip route 0.0.0.0 0.0.0.0 203.0.113.2). Route par défaut = 0.0.0.0/0. « route outside … » est la syntaxe du pare-feu, pas du routeur IOS.

## Chapitre 4 — NAT (statique, dynamique, PAT)

- **26. B** (172.20.4.1). Plages privées : 10.0.0.0/8, 172.16.0.0/12 (172.16 à 172.31) et 192.168.0.0/16.
- **27. D** (L'adresse de l'hôte interne vue de l'extérieur, généralement publique). Inside local = adresse réellement configurée (privée). Inside global = adresse après NAT (publique).
- **28. B** (Il impose un mapping un-pour-un permanent). Une adresse privée = une adresse publique, de façon permanente : aucune économie.
- **29. A** (Il est transmis sans être traduit). L'ACL sert seulement à choisir ce qui est traduit. Refusé = pas traduit, mais le trafic n'est PAS rejeté.
- **30. A** (Le routeur rejette ses paquets jusqu'à ce qu'une adresse se libère). C'est l'épuisement du pool NAT (NAT pool exhaustion) : le paquet est rejeté.
- **31. B** (Tous deux sont un-pour-un, mais les mappings statiques sont permanents et les dynamiques expirent). Statique et dynamique sont tous deux un-pour-un ; seule la durée du mapping change. Plusieurs-pour-un, c'est le PAT.
- **32. A** (Chaque flux reçoit un numéro de port unique (ports sur 16 bits, plus de 65 000)). Le PAT (NAT overload) traduit l'adresse ET le port ; le routeur garde la correspondance par port.
- **33. D** (ip nat inside source list 1 pool MYPOOL overload). Le mot-clé overload à la fin transforme le NAT dynamique en PAT.
- **34. C** (ip nat inside source list 1 interface g0/0 overload). On utilise l'IP de l'interface externe (g0/0), avec le mot-clé overload.
- **35. C** (ip nat inside source static 10.0.1.1 8.8.8.8). Un serveur accessible depuis l'extérieur demande un NAT statique : inside local d'abord, puis inside global.
- **36. B** (Son trafic n'est pas traduit et garde son adresse privée, il ne peut donc pas joindre le cloud). Refusé par l'ACL = non traduit (mais pas rejeté). Une adresse privée ne peut pas être utilisée sur Internet.
- **37. A** (show ip nat translations). show ip nat translations = table ; show ip nat statistics = statistiques ; show xlate = sur le pare-feu.

## Chapitre 5 — Pare-feu et DMZ

- **38. B** (0 = source non fiable, 100 = source de confiance). Chaque interface (inside, dmz, outside) a un niveau de 0 à 100 : 0 = non fiable, 100 = fiable.
- **39. D** (nameif inside). On nomme l'interface avec nameif {inside | dmz | outside}. ip nat inside appartient au routeur IOS.
- **40. D** (object network WEB / host 172.16.1.1 / nat (dmz,outside) static 203.0.113.3). On crée un objet pour l'IP privée, puis nat (interface réelle, interface de sortie) static <IP publique>.
- **41. C** (nat (inside,outside) dynamic interface). Le PAT du pare-feu : object network + subnet, puis nat (inside,outside) dynamic interface.
- **42. A** (access-list external-IN extended permit icmp any 172.16.1.0 255.255.255.0 echo-reply). Sur le pare-feu, l'ACL utilise un masque de sous-réseau (255.255.255.0), pas un wildcard.
- **43. C** (access-group external-IN in interface outside). Syntaxe du pare-feu : access-group <ACL> in|out interface <nom>.
- **44. B** (route outside 0.0.0.0 0.0.0.0 <IP next-hop>). route <interface> 0.0.0.0 0.0.0.0 <next-hop>, via l'interface outside.
- **45. B** (À propager la route par défaut aux voisins RIP). default-information originate propage la route par défaut. no auto-summary désactive la summarisation, et passive-interface bloque les mises à jour.
- **46. C** (show xlate). Vérification du NAT sur le pare-feu : show nat, show xlate, show running-config.

## Chapitre 6 — Protocoles de couche 2 (CDP, LLDP, DTP, VTP)

- **47. C** (Propriétaire Cisco, activé, messages toutes les 60 s, holdtime 180 s). CDP : Cisco, activé globalement et par interface, timer 60 s, holdtime 180 s, CDPv2 par défaut.
- **48. B** (Standard IEEE 802.1AB, désactivé, messages toutes les 30 s, holdtime 120 s). LLDP : IEEE 802.1AB, désactivé par défaut sur Cisco, 30 s et 120 s. Il peut tourner en même temps que CDP.
- **49. B** (Ils partagent avec les voisins le nom, l'IP, le type d'équipement et la version d'IOS). Ces informations aident un attaquant à cartographier le réseau.
- **50. D** (Il le traite puis le jette, seuls les voisins directs se découvrent). Les messages CDP et LLDP ne sont pas relayés, donc seuls les équipements directement connectés deviennent voisins.
- **51. D** (show cdp traffic). show cdp = timers et version ; show cdp traffic = compteurs ; show cdp interface = interfaces actives.
- **52. D** (R1(config-if)# no lldp transmit). Avec LLDP, l'émission (transmit) et la réception (receive) se règlent séparément ; no lldp run désactive tout globalement.
- **53. A** (Access). Dynamic auto ne cherche pas activement à former un trunk : auto + auto = access.
- **54. B** (Trunk). Desirable cherche activement le trunk et auto l'accepte : le lien devient trunk.
- **55. B** (Configuration incohérente : le lien ne fonctionne pas correctement). Dans le tableau DTP, trunk + access = X (combinaison invalide).
- **56. B** (switchport nonegotiate). switchport nonegotiate (ou switchport mode access) désactive DTP. Pour la sécurité, le cours recommande de désactiver DTP partout.
- **57. A** (Le port reste en access : il faut le forcer en trunk pour le router-on-a-stick). DTP ne forme pas de trunk avec un routeur : il faut configurer switchport mode trunk à la main.
- **58. B** (ISL). ISL est préféré à 802.1Q quand les deux switches le supportent.
- **59. D** (Serveur). Les switches Cisco sont en mode VTP serveur par défaut.
- **60. D** (Il ne synchronise pas sa base VLAN, mais relaie les annonces VTP de son domaine). Transparent : VLAN locaux stockés en NVRAM et non annoncés ; il relaie les annonces VTP du même domaine.
- **61. D** (Il ne peut pas créer de VLAN et stocke la base VLAN en RAM). Le client reçoit les VLAN du serveur, se synchronise sur la plus haute révision, stocke en RAM (sauf en VTP3) et relaie les annonces.
- **62. B** (Envoyer des annonces VTP avec un numéro de révision plus élevé pour écraser la base VLAN). La révision la plus haute l'emporte, ce qui permet de supprimer ou modifier les VLAN.
- **63. B** (Configurer un mot de passe VTP (ou passer en VTP version 3)). Contre-mesures : mode transparent, mot de passe VTP, VTPv3, remise à zéro de la révision, peu de serveurs.
- **64. B** (Un déni de service par épuisement de la mémoire de l'équipement). De faux paquets CDP remplissent la table des voisins jusqu'à saturer la mémoire.
- **65. C** (Des échecs répétés d'allocation mémoire pour le processus CDP). MALLOCFAIL = échec d'allocation mémoire. THRASHING = file CDP en thrashing. LANCE-5-COLL = collisions.
- **66. A** (Faire passer son port en trunk pour accéder à des VLAN interdits). Un trunk non autorisé donne accès aux VLAN et ouvre la voie à d'autres attaques (homme du milieu).
- **67. C** (Configurer explicitement les ports en access, et les trunks à la main). Désactiver DTP (ports en access) et configurer les trunks explicitement ; en complément, port security et VACL.
- **68. C** (Yersinia). Le lab demande d'installer yersinia sur une machine Linux (sudo apt install yersinia).

## Labs — VLAN et routage inter-VLAN

- **69. A** (encapsulation dot1q 10). Sur une sous-interface, encapsulation dot1q <VLAN> puis ip address (passerelle du VLAN).
- **70. A** (interface range fa0/1-10, switchport mode access, switchport access vlan 10). Un port qui relie un PC = lien access dans son VLAN.
- **71. C** (Faire « no shutdown » sur l'interface physique G0/1). L'interface physique doit être activée (no shutdown) pour que ses sous-interfaces fonctionnent.
- **72. B** (show interfaces trunk). show vlan brief = VLAN et ports access ; show interfaces trunk = trunks ; show ip interface brief = interfaces du routeur.
