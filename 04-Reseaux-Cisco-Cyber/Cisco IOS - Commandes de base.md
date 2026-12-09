---
type: note
cours: "[[Réseaux (Cisco)]]"
tags:
  - cours
  - ing2
  - réseau
  - cisco
date: 2026-09-22
---
# Cisco IOS — Commandes de base (leçon 02)
⬆️ [[Réseaux (Cisco)]]

Mise en pratique de la topologie du PDF [[Static Routing.pdf|Static Routing]].

## Les 3 modes de l'IOS
| Mode | Invite | Usage |
|---|---|---|
| Utilisateur | `hostname>` | très restreint, quelques `show` |
| Privilégié | `hostname#` | tous les `show`, redémarrage, sauvegarde de la config, suppression de `vlan.dat` |
| Configuration globale | `hostname(config)#` | toutes les configurations |

```
hostname> enable
hostname# configure terminal
hostname(config)# end
hostname# exit
```

## Adressage des interfaces
### R1
```
Router> enable
Router# config terminal
Router(config)# hostname R1
R1(config)# interface g 0/1
R1(config-if)# ip address 192.168.1.254 255.255.255.0
R1(config-if)# no shutdown
R1(config-if)# exit
R1(config)# interface g 0/2
R1(config-if)# ip address 192.168.2.254 255.255.255.0
R1(config-if)# no shutdown
R1(config-if)# exit
R1(config)# interface g 0/0
R1(config-if)# ip address 203.0.113.1 255.255.255.252
R1(config-if)# no shutdown
R1(config-if)# exit
```
> [!warning] Correction
> Le fichier d'origine indique `192.168.1.254` pour **g0/2** de R1 (copie de g0/1). D'après le tableau du PDF *Static Routing*, g0/2 est sur le réseau `192.168.2.0/24` → `192.168.2.254`.

### R2
```
Router> enable
Router# config terminal
Router(config)# hostname R2
R2(config)# interface g 0/1
R2(config-if)# ip address 10.0.1.254 255.255.255.0
R2(config-if)# no shutdown
R2(config-if)# exit
R2(config)# interface g 0/2
R2(config-if)# ip address 10.0.2.254 255.255.255.0
R2(config-if)# no shutdown
R2(config-if)# exit
R2(config)# interface g 0/0
R2(config-if)# ip address 203.0.113.2 255.255.255.252
R2(config-if)# no shutdown
R2(config-if)# exit
```

Vérification : `Router# show ip interface brief`

## Routage statique
```
R1(config)# ip route 10.0.1.0 255.255.255.0 203.0.113.2
R1(config)# ip route 10.0.2.0 255.255.255.0 203.0.113.2

R2(config)# ip route 192.168.1.0 255.255.255.0 203.0.113.1
R2(config)# ip route 192.168.2.0 255.255.255.0 203.0.113.1
```
Vérification : `Router# show ip route`

## Voir toute la configuration
`Switch/Router# show running-config`

## 🔗 Voir aussi
- [[01 Standard Access Control List.pdf|ACL standard]] · [[02 Extended ACL.pdf|ACL étendues]]
- [[Archi Reseaux]] (bases ING1)
