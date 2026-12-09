---
type: support
cours: "[[Programmation systèmes & réseaux]]"
tags: 
  - support
---
# Mission : Programmation Système et Réseau (ING2, CY Tech)

## Why
Réussir l'examen terminal de Prog Sys Res (2 h, sur papier, sans documents). Il faut comprendre de quoi parle chaque cours et savoir écrire à la main les programmes C demandés.

## Success looks like
- Répondre en 2 ou 3 phrases justes aux questions de cours (IPC, zombie, SIGKILL, kill(0,9), exec, threads vs processus, rôle de socket(), htons…).
- Écrire sans aide les cinq programmes-types qui tombent : signaux (handler SIGINT/SIGQUIT), pipe père/fils aller-retour, sémaphores + threads (trains, dentiste, producteur/consommateur), file de messages client/serveur multi-clients, client/serveur TCP multi-clients avec fork.
- Compléter les trous d'un client TCP fourni (socket, sin_family, connect, write, read).
- Avoir compris environ 80 % de chaque cours, en commençant par les 20 % qui rapportent le plus de points.

## Constraints
- L'annexe de l'examen donne les prototypes des fonctions : il faut retenir les enchaînements, pas les signatures.
- Date de l'examen : non précisée.
- Compilation sous Linux (gcc … -pthread). Sur macOS, sem_init ne fonctionne pas.

## Out of scope
- Le détail des attributs de threads (pthread_attr_setstack…), les sémaphores System V (<sys/sem.h>), SOCK_RAW, les files POSIX mq_* au-delà de leur existence.
