# QCM DevOps — niveau médium — 9 décembre 2026

135 questions, une seule bonne réponse par question. Corrigé expliqué à la fin.

Sources : cours « DevOps — Développement et Opération » (A.U. 2026-2027) et TP1 à TP7. Les questions sont différentes de celles du QCM de révision du prof (40 questions, dans `DevOps-cours/Revision-QCM-DevOps.pdf`).

## Chapitre 1 — DevOps, CI/CD et culture

**1. Selon le cours, que se passe-t-il si on adopte les outils DevOps sans changer la culture ?**

- A. Les livraisons deviennent automatiquement plus fiables
- B. Les équipes Ops deviennent inutiles
- C. Le déploiement continu est garanti
- D. Les outils ne font qu'automatiser le désordre

**2. Que signifie l'acronyme CALMS ?**

- A. Code, Agilité, Livraison, Monitoring, Sécurité
- B. Conteneurs, Automatisation, Logs, Métriques, Supervision
- C. Collaboration, API, Load-balancing, Microservices, Scalabilité
- D. Culture, Automatisation, Lean, Mesure, Partage (Sharing)

**3. Le principe « You build it, you run it » relève de quel pilier CALMS ?**

- A. La mesure : décider avec des données
- B. Le partage (Sharing) : une cible et une responsabilité communes
- C. Le Lean : éliminer les gaspillages
- D. L'automatisation : infrastructure en code

**4. Dans un pipeline, où s'arrête l'intégration continue (CI) ?**

- A. À la validation manuelle avant la production
- B. Au build et aux tests automatiques déclenchés par chaque modification
- C. À la mise en production automatique
- D. À la supervision de la production

**5. Une équipe a une chaîne entièrement automatisée, mais un responsable clique sur « Déployer » pour chaque mise en production. Il s'agit de :**

- A. Livraison continue
- B. Déploiement continu
- C. Intégration continue seule
- D. Modèle en cascade

**6. Qu'exige en priorité le déploiement continu ?**

- A. Des tests fiables, une supervision et un retour arrière rapide
- B. Une validation manuelle de chaque version
- C. Des sprints de durée fixe
- D. Un serveur central unique pour le code

**7. Dans la livraison continue, quel type de test est réalisé manuellement par des experts ?**

- A. Les tests de validation fonctionnelle (acceptance)
- B. Les tests de performance
- C. Les tests exploratoires
- D. Les tests unitaires

**8. Quel est l'ordre des étapes de la chaîne d'outils DevOps présentée dans le cours ?**

- A. Planifier, coder, construire/tester, intégrer/livrer, packager, déployer, superviser
- B. Planifier, déployer, coder, packager, tester, superviser
- C. Coder, déployer, tester, planifier, packager, superviser
- D. Packager, planifier, coder, superviser, déployer, tester

**9. Quelle association outil/étape est correcte ?**

- A. Prometheus et Grafana : superviser
- B. Helm : versionner le code
- C. Terraform : planifier le travail de l'équipe
- D. Jira : empaqueter l'application

**10. Pull Request (GitHub) et Merge Request (GitLab) désignent :**

- A. Le même concept : une demande de fusion relue par l'équipe
- B. Deux mécanismes incompatibles
- C. Une PR pousse le code, une MR le récupère
- D. Une PR concerne les tags, une MR les branches

## Chapitre 2 — Git : bases et dépôts distants

**11. Quel est l'inconvénient d'un SCCS distribué cité dans le cours ?**

- A. La création de branches est lente
- B. Il n'y a pas nécessairement « une » version « la plus récente »
- C. On ne peut pas faire de commit hors ligne
- D. Tout l'historique est sur un seul serveur

**12. Où Git stocke-t-il tout l'historique d'un dépôt local ?**

- A. Dans le fichier .gitignore
- B. Dans la zone de transit (index)
- C. Uniquement sur le dépôt distant origin
- D. Dans le dossier caché .git

**13. Quelle commande montre les différences entre la zone de transit (index) et le dernier commit ?**

- A. git diff
- B. git diff --staged
- C. git status
- D. git show HEAD

**14. Quelle commande indique l'auteur et le commit de chaque ligne d'un fichier ?**

- A. git blame fichier
- B. git show fichier
- C. git log fichier
- D. git reflog fichier

**15. Vous ajoutez config.env au .gitignore, mais il était déjà suivi. Que faut-il faire pour que Git l'ignore ?**

- A. git stash -u
- B. git restore config.env
- C. git rm --cached config.env, puis commit
- D. Rien, le .gitignore suffit

**16. Un mot de passe a été poussé sur GitHub puis supprimé dans un commit suivant. Que dit le cours ?**

- A. Il suffit de l'ajouter au .gitignore
- B. Il reste dans l'historique : il faut le révoquer
- C. GitHub le masque automatiquement
- D. Le commit suivant l'efface de l'historique

**17. Quelle est la différence entre --global et --local dans git config ?**

- A. --global s'applique au dépôt distant, --local au dépôt local
- B. --global vaut pour tous vos dépôts, --local pour le dépôt courant seulement
- C. --local est réservé aux branches
- D. Il n'y a aucune différence

**18. Quelle est la différence entre git fetch et git pull ?**

- A. fetch supprime les branches distantes
- B. fetch envoie vos commits, pull les récupère
- C. pull ne touche pas votre branche, fetch fusionne
- D. fetch récupère sans modifier votre branche ; pull = fetch + intégration

**19. git push est refusé avec un message indiquant que le distant a avancé. Que faire ?**

- A. Faire git commit --amend
- B. Supprimer le dépôt local et recloner
- C. Faire d'abord un git pull, puis pousser
- D. Utiliser git push --force systématiquement

**20. Que désigne origin/main ?**

- A. Le premier commit du dépôt
- B. La branche main du dépôt local
- C. La copie locale de la branche main du dépôt distant origin
- D. Un tag de version

## Chapitre 3 — Git : objets, branches, merge et rebase

**21. Quel objet Git stocke le contenu d'un fichier ?**

- A. Le commit
- B. Le blob
- C. Le tag
- D. Le tree

**22. Vous renommez un fichier sans modifier son contenu. Que se passe-t-il pour le blob ?**

- A. Aucun nouveau blob n'est créé : le blob ne dépend pas du nom
- B. L'ancien blob est supprimé
- C. Un nouveau blob est créé avec le nouveau nom
- D. Le blob est converti en tree

**23. Que représente un tree dans Git ?**

- A. Un fichier compressé
- B. L'historique complet des commits
- C. Une branche de développement
- D. Un répertoire : il pointe vers des blobs et d'autres trees

**24. Que contient un commit ?**

- A. Un pointeur vers un tree racine, le ou les commits parents, l'auteur et un message
- B. La liste des branches du dépôt
- C. Une copie du dossier .git
- D. Uniquement les différences (diff) avec le commit précédent

**25. Dans Git, qu'est-ce qu'une branche ?**

- A. Un dossier dans .git/objects
- B. Un dépôt distant
- C. Une copie complète des fichiers du projet
- D. Un pointeur sur un commit

**26. Combien de parents a un commit de fusion ?**

- A. Exactement un
- B. Zéro
- C. Aucun, il remplace les commits fusionnés
- D. Deux ou plus

**27. Quelle commande crée une branche et s'y place en une seule fois (vue en TP2) ?**

- A. git branch -m nom
- B. git branch -d nom
- C. git merge nom
- D. git checkout -B nom

**28. Que fait git merge --ff-only ?**

- A. Il annule une fusion en cours
- B. Il fusionne sans résoudre les conflits
- C. Il n'autorise la fusion que si un fast-forward est possible, sinon il la refuse
- D. Il force un commit de fusion

**29. Quel est l'inconvénient d'un fast-forward ?**

- A. Il crée toujours un conflit
- B. Il réécrit les commits de la branche cible
- C. Il supprime la branche source
- D. On ne voit plus dans l'historique qu'une branche a existé

**30. Pendant un merge, vous voyez des marqueurs <<<<<<< ======= >>>>>>>. Comment terminer après avoir édité le fichier ?**

- A. git merge --abort, puis git push
- B. git add fichier, puis git commit (ou git merge --continue)
- C. git reset --hard HEAD
- D. git stash, puis git pull

**31. Que fait git config --global merge.conflictstyle diff3 ?**

- A. Il affiche aussi la version de l'ancêtre commun dans les marqueurs de conflit
- B. Il résout automatiquement les conflits
- C. Il compare trois branches à la fois
- D. Il ouvre kdiff3 à chaque conflit

**32. Quelle est la règle d'or du rebase ?**

- A. Rebaser uniquement la branche main
- B. Ne jamais rebaser une branche locale
- C. Toujours rebaser avant un fast-forward
- D. Ne jamais rebaser des commits déjà partagés

**33. Dans un rebase interactif, quelle action fusionne un commit dans le précédent en jetant son message ?**

- A. fixup
- B. reword
- C. drop
- D. squash

**34. Quelle commande annule un rebase en cours et revient à l'état d'avant ?**

- A. git merge --abort
- B. git rebase --abort
- C. git rebase --continue
- D. git reset --soft HEAD~1

## Chapitre 4 — Git : stash, cherry-pick, annuler, tags et collaboration

**35. Par défaut, que ne met PAS de côté git stash ?**

- A. Les fichiers suivis déjà indexés
- B. Les fichiers suivis modifiés mais non indexés
- C. Les modifications de fichiers existants
- D. Les nouveaux fichiers non suivis

**36. Quelle est la différence entre git stash pop et git stash apply ?**

- A. apply crée une branche
- B. pop conserve le stash ; apply le supprime
- C. pop réapplique puis supprime le stash ; apply le conserve dans la pile
- D. Il n'y a aucune différence

**37. Un stash est-il envoyé au dépôt distant par git push ?**

- A. Oui, si on utilise -m
- B. Seulement avec git stash branch
- C. Oui, toujours
- D. Non, un stash reste local

**38. À quoi sert l'option -x de git cherry-pick ?**

- A. Ajouter « (cherry picked from commit …) » au message pour la traçabilité
- B. Annuler le cherry-pick
- C. Appliquer les modifications sans créer de commit
- D. Appliquer une plage de commits

**39. Après un git cherry-pick, le commit copié a :**

- A. Deux parents, comme un merge
- B. Aucun message
- C. Un nouvel identifiant mais le même message
- D. Le même identifiant que l'original

**40. Vous voulez retirer un fichier de l'index tout en gardant vos modifications. Quelle commande ?**

- A. git restore --staged fichier
- B. git reset --hard
- C. git rm fichier
- D. git restore fichier

**41. Quel reset supprime le dernier commit en gardant les modifications indexées ?**

- A. git reset --hard HEAD~1
- B. git reset --soft HEAD~1
- C. git revert HEAD
- D. git reset HEAD~1

**42. Après un git reset --hard malheureux, comment retrouver le commit « perdu » ?**

- A. Avec git stash list
- B. C'est impossible
- C. Avec git blame
- D. Avec git reflog, le journal des déplacements de HEAD

**43. Pourquoi éviter git commit --amend sur un commit déjà poussé et partagé ?**

- A. Parce qu'il ne modifie que le message
- B. Parce qu'il crée un tag
- C. Parce qu'il réécrit l'historique
- D. Parce qu'il supprime le dépôt distant

**44. En versionnement sémantique, passer de 2.3.1 à 3.0.0 signifie :**

- A. Une correction de bug
- B. Un ajout de fonctionnalité compatible
- C. Une simple modification de documentation
- D. Une rupture de compatibilité

**45. Quelle commande crée un tag annoté ?**

- A. git push --tags v1.0.0
- B. git branch v1.0.0
- C. git tag -a v1.0.0 -m "Première version"
- D. git tag v1.0.0

**46. Quelle stratégie de branches utilise main, develop, feature/*, release/* et hotfix/* ?**

- A. Forking workflow
- B. Trunk-based
- C. GitHub Flow
- D. GitFlow

**47. Une équipe avec une CI solide intègre plusieurs fois par jour dans main avec des branches très courtes. C'est :**

- A. Le trunk-based development
- B. Le modèle en cascade
- C. Le rebase interactif
- D. GitFlow

**48. Quel message suit la convention Conventional Commits ?**

- A. fix(panier): corrige le calcul du total
- B. Modifie la fonction f pour tester la variable a
- C. update
- D. FIX !!! panier

## Chapitre 5 — Planification agile : Scrum, Kanban et Jira

**49. Selon le Manifeste agile, on valorise davantage :**

- A. Les logiciels opérationnels plus qu'une documentation exhaustive
- B. Le suivi d'un plan plus que l'adaptation au changement
- C. La négociation contractuelle plus que la collaboration
- D. Les processus et outils plus que les individus

**50. Qui priorise le Product Backlog ?**

- A. Le Scrum Master
- B. Le Product Owner
- C. Le client final directement
- D. L'équipe de développement

**51. Quelle cérémonie Scrum sert à améliorer la façon de travailler de l'équipe ?**

- A. Le Daily Scrum
- B. La rétrospective
- C. La Sprint Review
- D. Le Sprint Planning

**52. Quelle mesure est propre à Scrum plutôt qu'à Kanban ?**

- A. Le cycle time
- B. Le lead time
- C. La vélocité
- D. Le diagramme de flux cumulé

**53. Que signifie « limiter le WIP » en Kanban ?**

- A. Limiter le nombre de tickets en cours en même temps, pour finir avant de commencer
- B. Limiter le nombre de commits par jour
- C. Limiter le nombre de membres de l'équipe
- D. Limiter la durée d'un sprint

**54. Dans la hiérarchie Jira, qu'est-ce qu'une Epic ?**

- A. Un grand objectif découpé en stories
- B. Une étape d'un ticket
- C. Un défaut à corriger
- D. Une période de travail de 2 semaines

**55. Quelle formulation est une user story correcte ?**

- A. Corriger le bug de connexion
- B. Le site doit être rapide
- C. En tant qu'étudiant, je veux me connecter avec mon email afin d'accéder à mes cours
- D. Créer la table users en base de données

**56. Dans INVEST, que signifie le « S » ?**

- A. Small : la story doit être petite
- B. Spécifiée en détail
- C. Scrum-compatible
- D. Sécurisée

**57. Quelle suite sert d'échelle d'estimation en story points ?**

- A. 1, 2, 4, 8, 16…
- B. 1, 2, 3, 5, 8, 13…
- C. 10, 20, 30, 40…
- D. 1, 3, 9, 27…

**58. Comment relier automatiquement un commit à un ticket Jira ?**

- A. Assigner le ticket au dépôt GitHub
- B. Créer un tag Git portant le nom du sprint
- C. Copier le hash du commit dans la description du ticket
- D. Mettre la clé du ticket (ex. PROJ-123) dans la branche, le commit et la Pull Request

**59. Que fait cette requête JQL : project = PROJ AND type = Bug AND priority = High ORDER BY created DESC ?**

- A. Elle liste les bugs les plus anciens d'abord
- B. Elle liste les bugs prioritaires du projet PROJ, du plus récent au plus ancien
- C. Elle ferme tous les bugs du projet
- D. Elle crée un bug prioritaire dans PROJ

## Chapitre 6 — Virtualisation et conteneurs

**60. Comment s'appelle le logiciel qui permet de créer des machines virtuelles sur une machine physique ?**

- A. L'Union File System
- B. L'hyperviseur
- C. Le daemon Docker
- D. Le kubelet

**61. Quelle différence entre virtualisation et cloud computing ?**

- A. La virtualisation est réservée aux conteneurs
- B. Le cloud ne repose jamais sur la virtualisation
- C. La virtualisation crée des environnements simulés ; le cloud regroupe et automatise ces ressources pour les fournir à la demande
- D. Ce sont deux noms pour la même chose

**62. Pourquoi la maintenance de l'OS est-elle plus simple avec des conteneurs qu'avec des VM ?**

- A. Chaque conteneur met à jour son propre noyau
- B. Les conteneurs n'ont jamais besoin de mises à jour
- C. Seul l'OS de l'hôte doit être mis à jour
- D. L'hyperviseur met à jour les conteneurs

**63. Quel mécanisme du noyau Linux limite la CPU et la mémoire consommées par un conteneur ?**

- A. L'overlay2
- B. Le kube-proxy
- C. Les namespaces
- D. Les cgroups

**64. Quel est le système de fichiers union utilisé par défaut par Docker ?**

- A. NTFS
- B. etcd
- C. ext4
- D. overlay2

**65. Comment Docker tourne-t-il sur Mac et Windows ?**

- A. Il faut obligatoirement Kubernetes
- B. Docker émule chaque conteneur instruction par instruction
- C. Docker Desktop fait tourner une petite VM Linux
- D. Les conteneurs utilisent directement le noyau Windows ou macOS

## Chapitre 7 — Docker : images, Dockerfile et commandes

**66. Quelle analogie le cours utilise-t-il pour la relation image/conteneur ?**

- A. Une image est à un conteneur ce qu'un commit est à une branche
- B. Une image est un conteneur arrêté
- C. Une image est à un conteneur ce qu'une classe est à un objet
- D. Un conteneur est le modèle, l'image est l'instance

**67. Plusieurs conteneurs sont lancés depuis la même image. Que partagent-ils ?**

- A. Uniquement le Dockerfile
- B. Les couches en lecture seule de l'image ; chacun a sa propre couche en écriture
- C. Rien : chaque conteneur copie toute l'image
- D. Une unique couche en écriture commune

**68. Comment est identifiée une couche Docker ?**

- A. Par l'adresse IP du conteneur
- B. Par un numéro incrémental
- C. Par un digest, hash de son contenu
- D. Par le nom du Dockerfile

**69. Que montre docker diff <conteneur> ?**

- A. Les logs du conteneur
- B. Les différences entre deux Dockerfile
- C. Les fichiers ajoutés (A) ou modifiés (C) dans le conteneur par rapport à l'image
- D. Les différences entre deux tags

**70. Quelle commande crée une nouvelle image à partir d'un conteneur existant ?**

- A. docker build
- B. docker create
- C. docker commit
- D. docker save

**71. Dans docker build -t monapp:1.0 . , que représente le point final ?**

- A. Le contexte de build (dossier envoyé au daemon, où se trouve le Dockerfile)
- B. Le tag latest
- C. Le répertoire de travail du conteneur
- D. Le registre par défaut

**72. Quelle est la différence entre ENV et ARG ?**

- A. ARG reste dans l'image ; ENV n'existe qu'au build
- B. ENV reste dans l'image ; ARG n'existe que pendant le build
- C. Aucune, ce sont des synonymes
- D. ENV publie un port

**73. Quelle instruction remplace MAINTAINER pour ajouter des métadonnées ?**

- A. USER
- B. EXPOSE
- C. ENV
- D. LABEL

**74. Le Dockerfile contient ENTRYPOINT ["/usr/sbin/apache2"] et CMD ["-D", "FOREGROUND"]. Que lance le conteneur ?**

- A. /usr/sbin/apache2 -D FOREGROUND
- B. Rien : CMD et ENTRYPOINT s'annulent
- C. Seulement -D FOREGROUND
- D. /bin/sh -c apache2

**75. Que fait l'instruction EXPOSE 80 ?**

- A. Elle ouvre le pare-feu de l'hôte
- B. Elle redirige le port 80 vers 8080
- C. Elle documente le port d'écoute, sans le publier
- D. Elle publie le port 80 sur l'hôte

**76. Pourquoi la forme exec CMD ["node", "server.js"] est-elle recommandée ?**

- A. Elle lance directement le programme ; la forme shell passe par /bin/sh -c
- B. Elle crée moins de couches
- C. Elle est obligatoire depuis BuildKit
- D. Elle permet d'utiliser des secrets

**77. Pourquoi regrouper apt-get update && apt-get install dans un seul RUN ?**

- A. Pour créer moins de couches (et éviter un cache d'index obsolète)
- B. Pour que la commande s'exécute au démarrage
- C. Pour publier l'image plus vite sur Docker Hub
- D. Parce que Docker n'accepte qu'un seul RUN

**78. Quel est l'intérêt principal d'un build multi-étapes ?**

- A. Construire plusieurs images en parallèle sur plusieurs machines
- B. Une image finale plus petite et plus sûre, sans compilateur ni code source
- C. Lancer plusieurs processus dans le conteneur
- D. Éviter d'écrire un Dockerfile

**79. Que doit contenir un fichier .dockerignore ?**

- A. Les ports à ne pas publier
- B. La liste des images à ne pas télécharger
- C. Ce qu'on exclut du contexte de build : .git, node_modules, .env…
- D. Les conteneurs à ne pas redémarrer

**80. Pourquoi éviter le tag latest en production ?**

- A. latest empêche le push
- B. latest est juste le tag par défaut, pas une garantie de dernière version
- C. latest supprime les anciennes couches
- D. latest est réservé aux images officielles

**81. Quel est le nom complet d'une image dans un registre ?**

- A. registre/utilisateur/image:tag
- B. utilisateur.image.tag
- C. tag/image/registre
- D. image@utilisateur:registre

**82. Que se passe-t-il avec docker run -d --name demon ubuntu /bin/bash (TP4) ?**

- A. Docker refuse la commande
- B. Il tourne indéfiniment en arrière-plan
- C. Le conteneur s'arrête aussitôt, car son processus principal se termine
- D. Il ouvre un shell interactif

**83. Quelle option de docker run supprime le conteneur dès qu'il s'arrête ?**

- A. --rm
- B. -it
- C. -d
- D. --name

**84. À quoi équivaut docker run ?**

- A. docker start + docker logs
- B. docker build + docker push
- C. docker pull + docker commit
- D. docker create + docker start

**85. Un conteneur arrêté apparaît-il encore quelque part ?**

- A. Oui, dans docker ps -a, jusqu'au docker rm
- B. Oui, dans docker images
- C. Non, arrêté veut dire supprimé
- D. Oui, mais seulement dans Docker Hub

**86. Quel type de montage est un dossier de l'hôte monté dans le conteneur (ex. -v ~/site:/var/www/html, TP4) ?**

- A. Un tmpfs
- B. Un volume nommé
- C. Un bind mount
- D. Une couche d'image

**87. Quelle commande ouvre un shell dans un conteneur déjà en cours d'exécution ?**

- A. docker attach --build nom
- B. docker exec -it nom sh
- C. docker run -it nom sh
- D. docker start -d nom sh

## Chapitre 8 — Docker Compose

**88. Dans quel format décrit-on une application Docker Compose ?**

- A. Un Dockerfile
- B. Un fichier YAML (docker-compose.yml / compose.yaml)
- C. Un Jenkinsfile
- D. Un fichier JSON obligatoire

**89. Quelle est la syntaxe actuelle de Compose ?**

- A. compose-docker
- B. docker-compose uniquement
- C. docker compose (plugin de Docker)
- D. kubectl compose

**90. Dans le TP5 (Gitea + MySQL), quel nom d'hôte donne-t-on à Gitea pour joindre la base ?**

- A. gitea_db, le nom du service
- B. localhost
- C. 127.0.0.1
- D. mysql:8

**91. Que fait docker compose down -v ?**

- A. Il met à jour les images
- B. Il arrête et supprime conteneurs et réseau, ainsi que les volumes : les données sont perdues
- C. Il affiche les volumes
- D. Il arrête les conteneurs sans rien supprimer

**92. Dans le TP5, après docker-compose stop puis rm -f, puis up -d, les données Gitea sont toujours là. Pourquoi ?**

- A. Elles sont dans des volumes nommés, qui survivent à la suppression des conteneurs
- B. MySQL les recharge depuis Docker Hub
- C. Elles sont stockées dans l'image gitea
- D. Compose sauvegarde automatiquement la couche en écriture

**93. Comment lancer 3 conteneurs du service web avec la syntaxe actuelle ?**

- A. docker compose up -d --scale web=3
- B. docker compose scale web=3
- C. docker run --replicas=3 web
- D. kubectl scale --replicas=3 web

**94. Que fait la clé depends_on dans un service Compose ?**

- A. Elle copie les volumes d'un autre service
- B. Elle construit l'image de l'autre service
- C. Elle définit l'ordre de démarrage : le service démarre après ceux dont il dépend
- D. Elle publie les ports d'un autre service

**95. Où mettre les mots de passe utilisés par Compose ?**

- A. Dans le nom de l'image
- B. Dans un fichier .env (non versionné), pas en clair dans le YAML
- C. Dans le README
- D. Directement dans docker-compose.yml

## Chapitre 9 — Kubernetes

**96. Quel composant du control plane stocke l'état du cluster ?**

- A. kube-proxy
- B. kube-scheduler
- C. kubelet
- D. etcd

**97. Quel composant choisit le nœud où placer chaque nouveau pod ?**

- A. etcd
- B. kube-scheduler
- C. cAdvisor
- D. kube-apiserver

**98. Par où passent toutes les communications du cluster, y compris kubectl ?**

- A. Le kubelet de chaque nœud
- B. etcd directement
- C. Le Service ClusterIP
- D. Le kube-apiserver

**99. Quel est le rôle du kubelet ?**

- A. Construire les images Docker
- B. Stocker l'état du cluster
- C. Agent du nœud : vérifie que les conteneurs des pods assignés tournent et sont sains
- D. Acheminer le trafic des services vers les pods

**100. Depuis Kubernetes 1.24, que s'est-il passé pour Docker Engine ?**

- A. Docker Engine est devenu obligatoire
- B. Kubernetes ne gère plus de conteneurs
- C. Les images Docker ne fonctionnent plus
- D. Le support direct (dockershim) a été retiré ; on utilise containerd ou CRI-O, et les images Docker fonctionnent toujours

**101. Un nœud tombe en panne. Que deviennent ses pods ?**

- A. Ils sont déplacés à chaud vers un autre nœud
- B. Ils ne migrent pas : les contrôleurs créent de nouveaux pods sur des nœuds sains
- C. Ils sont convertis en Deployment
- D. Ils restent en pause jusqu'au retour du nœud

**102. Que partagent les conteneurs d'un même pod ?**

- A. La même IP et les mêmes volumes
- B. Le même nœud de control plane
- C. Rien, ils sont totalement isolés
- D. Uniquement l'image

**103. TP7 : vous supprimez un pod créé par un Deployment avec kubectl delete pod. Que se passe-t-il ?**

- A. Un nouveau pod est recréé automatiquement par le ReplicaSet
- B. Le pod est supprimé définitivement
- C. Le Deployment est supprimé aussi
- D. Le cluster refuse la suppression

**104. Quel objet gère directement le nombre de pods identiques, sous le Deployment ?**

- A. Le Namespace
- B. Le ReplicaSet
- C. Le Service
- D. L'Ingress

**105. Quel type de Service ouvre un port élevé (30000-32767) sur chaque nœud ?**

- A. NodePort
- B. ClusterIP
- C. LoadBalancer
- D. Ingress

**106. Quel objet route le HTTP(S) vers plusieurs services selon l'hôte ou le chemin ?**

- A. ConfigMap
- B. NodePort
- C. ReplicaSet
- D. Ingress

**107. Les données d'un Secret Kubernetes sont, par défaut :**

- A. Stockées en clair dans le pod
- B. Encodées en base64, mais pas chiffrées
- C. Hachées en SHA-1
- D. Chiffrées en AES-256

**108. Quel objet garde les données au-delà de la vie d'un pod ?**

- A. ReplicaSet
- B. Namespace
- C. PersistentVolume et PersistentVolumeClaim
- D. ConfigMap

**109. Que se passe-t-il si la readinessProbe d'un pod échoue ?**

- A. Le nœud est arrêté
- B. Le conteneur est redémarré
- C. Le pod est retiré du Service (il ne reçoit plus de trafic)
- D. Le Deployment est annulé

**110. À quoi servent les requests de ressources (ex. cpu: 100m) ?**

- A. Plafond au-delà duquel le conteneur est arrêté
- B. Quota du Namespace
- C. Ressources réservées, utilisées par le scheduler pour placer le pod
- D. Nombre de requêtes HTTP autorisées

**111. Quelle commande permet d'accéder à un service depuis sa machine ?**

- A. kubectl exec svc/app 8080
- B. kubectl port-forward svc/app 8080:80
- C. kubectl expose svc/app 8080:80
- D. docker run -p 8080:80 svc/app

**112. Quelle commande met à jour l'image d'un Deployment ?**

- A. kubectl rollout undo deployment/app
- B. kubectl set image deployment/app app=monuser/app:2.0
- C. kubectl scale deployment/app --image=2.0
- D. docker push deployment/app

**113. Dans un manifeste YAML Kubernetes, que faut-il éviter pour l'indentation ?**

- A. Les tirets de liste
- B. Les tabulations : uniquement des espaces
- C. Plus de deux niveaux d'indentation
- D. Les espaces : uniquement des tabulations

**114. Quel outil fait tourner un cluster Kubernetes local (TP7) ?**

- A. Docker Compose
- B. Helm
- C. Terraform
- D. Minikube

## Chapitre 10 — CI/CD et GitHub Actions

**115. Que signifie « pipeline as code » ?**

- A. Le code est compilé dans le pipeline
- B. Le pipeline est écrit en Java
- C. Le pipeline se configure uniquement en interface graphique
- D. Le pipeline est décrit dans un fichier versionné avec le code

**116. Où se trouvent les workflows GitHub Actions ?**

- A. .circleci/config.yml
- B. .github/workflows/*.yml
- C. Jenkinsfile
- D. .gitlab-ci.yml

**117. Dans un workflow, quelle est la différence entre run et uses ?**

- A. Il n'y a aucune différence
- B. run appelle une action, uses une commande
- C. run choisit le runner, uses le déclencheur
- D. run exécute une commande shell ; uses appelle une action réutilisable (ex. actions/checkout)

**118. Que désigne runs-on: ubuntu-latest ?**

- A. L'environnement de production
- B. La branche déclencheuse
- C. L'image Docker publiée
- D. Le runner, la machine qui exécute le job

**119. Comment lire un secret dans un workflow GitHub Actions ?**

- A. {{ env.password }} versionné dans le dépôt
- B. ${{ secrets.NOM }}
- C. secrets.get("NOM")
- D. $SECRET_NOM écrit dans le YAML

**120. Qu'est-ce qu'un artefact dans un pipeline ?**

- A. Un fichier produit par un job et transmis à un autre
- B. Un secret masqué
- C. Un runner hors service
- D. Une erreur de compilation

**121. Dans un workflow, à quoi sert needs: docker sur le job deploy ?**

- A. Il installe Docker sur le runner
- B. Le job deploy ne démarre qu'après la réussite du job docker
- C. Il lance les deux jobs en parallèle
- D. Il publie l'image sur Docker Hub

**122. Pourquoi « construire une fois, promouvoir l'artefact » ?**

- A. Pour économiser des tags Git
- B. Pour éviter d'écrire des tests
- C. Parce que GitHub limite le nombre de builds
- D. Pour que ce qui part en production soit exactement ce qui a été testé

**123. Quelle stratégie de déploiement envoie d'abord une petite part du trafic vers la nouvelle version ?**

- A. Recreate
- B. Rolling update
- C. Blue/green
- D. Canary

**124. Quel est l'inconvénient de la stratégie Recreate ?**

- A. Elle est impossible sur Kubernetes
- B. Elle double les ressources
- C. Elle n'autorise pas le retour arrière
- D. Une coupure de service entre l'arrêt de l'ancienne version et le démarrage de la nouvelle

**125. Que permettent les feature flags ?**

- A. Activer une fonctionnalité sans redéployer
- B. Déclencher un workflow
- C. Signer les commits
- D. Choisir le runner

**126. Que désigne GitOps (Argo CD, Flux) ?**

- A. Le pipeline tourne dans Git lui-même
- B. Git est installé dans chaque pod
- C. Le cluster est synchronisé avec un dépôt Git, source de vérité du déploiement
- D. Les commits sont déployés sans tests

**127. Laquelle n'est PAS une métrique DORA ?**

- A. Le temps de rétablissement
- B. La fréquence de déploiement
- C. Le taux d'échec des changements
- D. Le nombre de lignes de code écrites par développeur

**128. Quel principe de bonne pratique de pipeline correspond à « exécuter d'abord les contrôles peu coûteux » ?**

- A. Protéger main
- B. Reproductibilité
- C. Échouer vite
- D. Construire une fois

## Chapitre 11 — IaC, observabilité et DevSecOps

**129. Que signifie l'idempotence pour un outil d'IaC ?**

- A. L'outil fonctionne sans fichier de configuration
- B. L'outil ne peut être lancé qu'une fois
- C. Relancer l'outil donne le même résultat
- D. Chaque exécution crée une nouvelle machine

**130. Terraform et Ansible sont :**

- A. Concurrents de Docker Compose pour lancer des conteneurs locaux
- B. Deux noms du même outil
- C. Respectivement un outil de CI et de supervision
- D. Complémentaires : Terraform crée l'infrastructure, Ansible configure ce qui tourne dessus

**131. Lequel de ces fichiers est déjà de l'IaC déclaratif ?**

- A. Un message de commit
- B. Un docker-compose.yml
- C. Un script bash qui installe nginx étape par étape
- D. Un ticket Jira

**132. Quels sont les 4 signaux à surveiller selon le cours ?**

- A. Build, test, package, deploy
- B. CPU, RAM, disque, réseau
- C. Latence, trafic, erreurs, saturation
- D. Commits, branches, tags, merges

**133. Quel outil sert à suivre une requête à travers plusieurs services (traces) ?**

- A. Grafana
- B. Terraform
- C. OpenTelemetry / Jaeger
- D. Loki

**134. Que signifie « shift left » en DevSecOps ?**

- A. Faire les tests de sécurité après la mise en production
- B. Déplacer la sécurité dans l'équipe Ops
- C. Intégrer la sécurité dès le début, dans le pipeline, et pas à la fin
- D. Décaler les déploiements à gauche du calendrier

**135. Quel outil scanne une image Docker à la recherche de vulnérabilités ?**

- A. Trivy
- B. CodeQL
- C. Jaeger
- D. Dependabot

# Corrigé

## Chapitre 1 — DevOps, CI/CD et culture

- **1. D** (Les outils ne font qu'automatiser le désordre). Slide « DevOps : définition » : « Sans changement de culture, les outils ne font qu'automatiser le désordre. »
- **2. D** (Culture, Automatisation, Lean, Mesure, Partage (Sharing)). DevOps = Culture + Automatisation + Lean + Mesure + Partage.
- **3. B** (Le partage (Sharing) : une cible et une responsabilité communes). Partage : connaissances et outils, cible commune, « you build it, you run it ».
- **4. B** (Au build et aux tests automatiques déclenchés par chaque modification). Schéma du cours : CI = jusqu'aux tests ; livraison = livrable prêt + validation manuelle ; déploiement = production automatique.
- **5. A** (Livraison continue). Livraison continue : chaque version validée est prête, mais la mise en production est déclenchée manuellement.
- **6. A** (Des tests fiables, une supervision et un retour arrière rapide). Tout changement qui passe les tests part en production sans validation : il faut des tests fiables, de la supervision et un rollback rapide.
- **7. C** (Les tests exploratoires). Étapes : commit, tests unitaires, acceptance (black-box, automatisables), performance, tests exploratoires (non automatisés, par des experts), production.
- **8. A** (Planifier, coder, construire/tester, intégrer/livrer, packager, déployer, superviser). La boucle : planifier (Jira) → coder (Git) → build/test → CI/CD → packager (Docker) → déployer (Kubernetes) → superviser (Prometheus…), et retour à la planification.
- **9. A** (Prometheus et Grafana : superviser). Jira = planifier ; Git = coder ; Docker = packager ; Kubernetes/Helm/Argo CD = déployer ; Terraform/Ansible = infrastructure ; Prometheus/Grafana = superviser.
- **10. A** (Le même concept : une demande de fusion relue par l'équipe). Slide « Les forges logicielles » : même concept, seul le nom change.

## Chapitre 2 — Git : bases et dépôts distants

- **11. B** (Il n'y a pas nécessairement « une » version « la plus récente »). Avantages : sandbox, commits hors ligne, opérations locales rapides. Limites : un dépôt central reste préférable, et il n'y a pas forcément une seule version la plus récente.
- **12. D** (Dans le dossier caché .git). Dépôt local = dossier caché .git qui contient commits et branches.
- **13. B** (git diff --staged). git diff = répertoire de travail vs index ; git diff --staged = index vs dernier commit.
- **14. A** (git blame fichier). git blame <fichier> : auteur et commit de chaque ligne.
- **15. C** (git rm --cached config.env, puis commit). Le .gitignore n'agit pas sur un fichier déjà suivi : il faut le retirer de l'index avec git rm --cached.
- **16. B** (Il reste dans l'historique : il faut le révoquer). Un secret déjà poussé reste dans l'historique Git : il faut le révoquer.
- **17. B** (--global vaut pour tous vos dépôts, --local pour le dépôt courant seulement). --global : identité valable pour tous vos dépôts ; --local : dépôt courant seulement.
- **18. D** (fetch récupère sans modifier votre branche ; pull = fetch + intégration). fetch est sans risque ; pull = fetch + merge (ou --rebase pour rejouer vos commits).
- **19. C** (Faire d'abord un git pull, puis pousser). Push refusé : le distant a avancé, faites d'abord un pull.
- **20. C** (La copie locale de la branche main du dépôt distant origin). origin = nom habituel du distant ; origin/main = copie locale de la branche distante.

## Chapitre 3 — Git : objets, branches, merge et rebase

- **21. B** (Le blob). Blob = contenu compressé (zlib) d'un fichier, identifié par un SHA-1 calculé sur son contenu.
- **22. A** (Aucun nouveau blob n'est créé : le blob ne dépend pas du nom). Le blob ne dépend ni du nom ni de l'emplacement : renommer ou déplacer ne crée pas de nouveau blob.
- **23. D** (Un répertoire : il pointe vers des blobs et d'autres trees). Tree = répertoire, avec pour chaque entrée nom, mode et SHA-1 du blob ou sous-arbre.
- **24. A** (Un pointeur vers un tree racine, le ou les commits parents, l'auteur et un message). Un commit est un snapshot complet (via son tree) ; les diffs sont calculés à la demande.
- **25. D** (Un pointeur sur un commit). Une branche est un pointeur sur un commit ; HEAD pointe sur la branche courante.
- **26. D** (Deux ou plus). L'historique est un graphe orienté sans cycle ; un commit de merge a deux parents ou plus.
- **27. D** (git checkout -B nom). git checkout -B <branch> [<start-point>] = git branch + git checkout. Aussi : git switch -c.
- **28. C** (Il n'autorise la fusion que si un fast-forward est possible, sinon il la refuse). --ff-only : seul le fast-forward est accepté. --no-ff : force un commit de fusion.
- **29. D** (On ne voit plus dans l'historique qu'une branche a existé). Le fast-forward donne un historique linéaire, mais on perd la trace de la branche. --no-ff la garde visible.
- **30. B** (git add fichier, puis git commit (ou git merge --continue)). Repérer les marqueurs, choisir/combiner, supprimer tous les marqueurs, tester, puis git add + git commit.
- **31. A** (Il affiche aussi la version de l'ancêtre commun dans les marqueurs de conflit). Le style diff3 ajoute la section ||||||| merged common ancestors : on voit ce que chaque branche a changé.
- **32. D** (Ne jamais rebaser des commits déjà partagés). Le rebase réécrit l'historique (nouveaux identifiants) : cela casse le travail de ceux qui ont déjà ces commits.
- **33. A** (fixup). squash fusionne en combinant les messages ; fixup fusionne en jetant le message ; drop supprime le commit.
- **34. B** (git rebase --abort). git rebase --abort annule toute l'opération (« très utile en cas de panique », TP2-bis).

## Chapitre 4 — Git : stash, cherry-pick, annuler, tags et collaboration

- **35. D** (Les nouveaux fichiers non suivis). git stash range les fichiers suivis modifiés ; -u ajoute les non suivis, -a ajoute aussi les ignorés.
- **36. C** (pop réapplique puis supprime le stash ; apply le conserve dans la pile). pop = applique + supprime ; apply stash@{n} = applique et garde.
- **37. D** (Non, un stash reste local). Bonne pratique du cours : un stash est local et temporaire ; pour un travail long, créer une branche.
- **38. A** (Ajouter « (cherry picked from commit …) » au message pour la traçabilité). -x = traçabilité ; -n = sans commit ; --abort = annuler ; A..B = plage.
- **39. C** (Un nouvel identifiant mais le même message). Le commit est dupliqué (deux identifiants) : à utiliser avec modération.
- **40. A** (git restore --staged fichier). git restore --staged (ancien : git reset fichier). git restore fichier, lui, annule les modifications non indexées.
- **41. B** (git reset --soft HEAD~1). --soft : gardées et indexées ; --mixed (défaut) : gardées, non indexées ; --hard : perdues.
- **42. D** (Avec git reflog, le journal des déplacements de HEAD). git reflog permet de retrouver un commit après un reset --hard ou un rebase.
- **43. C** (Parce qu'il réécrit l'historique). --amend remplace le dernier commit par un nouveau : c'est une réécriture d'historique.
- **44. D** (Une rupture de compatibilité). MAJOR.MINOR.PATCH : MAJOR = rupture ; MINOR = ajout compatible ; PATCH = correction.
- **45. C** (git tag -a v1.0.0 -m "Première version"). git tag v1.0.0 crée un tag léger ; -a + -m crée un tag annoté. git push origin v1.0.0 (ou --tags) l'envoie.
- **46. D** (GitFlow). GitFlow convient aux versions planifiées et à plusieurs versions maintenues.
- **47. A** (Le trunk-based development). Trunk-based : tout le monde intègre souvent dans main ; adapté au déploiement continu.
- **48. A** (fix(panier): corrige le calcul du total). Format type(portée): description, avec feat, fix, docs, refactor, test, chore, ci.

## Chapitre 5 — Planification agile : Scrum, Kanban et Jira

- **49. A** (Les logiciels opérationnels plus qu'une documentation exhaustive). Les 4 valeurs : individus, logiciels opérationnels, collaboration client, adaptation au changement (à gauche).
- **50. B** (Le Product Owner). Product Owner : porte la valeur et priorise. Scrum Master : facilite et lève les obstacles.
- **51. B** (La rétrospective). Review = démonstration de l'incrément aux parties prenantes ; rétrospective = amélioration de l'équipe.
- **52. C** (La vélocité). Scrum : vélocité, burndown. Kanban : lead time, cycle time, flux cumulé.
- **53. A** (Limiter le nombre de tickets en cours en même temps, pour finir avant de commencer). WIP = Work In Progress : peu de tickets en même temps, flux continu.
- **54. A** (Un grand objectif découpé en stories). Epic → Story / Task / Bug → Sub-task. Une story doit tenir dans un sprint.
- **55. C** (En tant qu'étudiant, je veux me connecter avec mon email afin d'accéder à mes cours). Format : En tant que <rôle>, je veux <action> afin de <bénéfice>.
- **56. A** (Small : la story doit être petite). INVEST : Indépendante, Négociable, Valeur, Estimable, Small, Testable.
- **57. B** (1, 2, 3, 5, 8, 13…). On estime en équipe avec la suite de Fibonacci.
- **58. D** (Mettre la clé du ticket (ex. PROJ-123) dans la branche, le commit et la Pull Request). Avec la clé dans la branche, le commit et la PR, le ticket affiche branches, commits, PR, builds et déploiements.
- **59. B** (Elle liste les bugs prioritaires du projet PROJ, du plus récent au plus ancien). JQL : champs, opérateurs, AND/OR, ORDER BY. DESC = ordre décroissant (plus récents d'abord).

## Chapitre 6 — Virtualisation et conteneurs

- **60. B** (L'hyperviseur). L'hyperviseur fragmente un système physique en plusieurs VM, chacune avec son OS invité.
- **61. C** (La virtualisation crée des environnements simulés ; le cloud regroupe et automatise ces ressources pour les fournir à la demande). Le cloud s'appuie sur la virtualisation mais fournit des ressources à la demande via Internet.
- **62. C** (Seul l'OS de l'hôte doit être mis à jour). Avec des VM, chaque OS invité doit être corrigé séparément ; les conteneurs partagent le noyau de l'hôte.
- **63. D** (Les cgroups). Namespaces = isolent ce que le processus voit ; cgroups = limitent ce qu'il consomme.
- **64. D** (overlay2). Les couches de l'image sont combinées par un Union File System, overlay2 par défaut.
- **65. C** (Docker Desktop fait tourner une petite VM Linux). Un conteneur partage le noyau Linux : sur Mac/Windows, Docker Desktop fournit une petite VM Linux.

## Chapitre 7 — Docker : images, Dockerfile et commandes

- **66. C** (Une image est à un conteneur ce qu'une classe est à un objet). Image = modèle en lecture seule ; conteneur = instance (comme une recette et un plat).
- **67. B** (Les couches en lecture seule de l'image ; chacun a sa propre couche en écriture). Les couches R/O sont partagées (gain de place, démarrage rapide) ; chaque conteneur a sa couche R/W.
- **68. C** (Par un digest, hash de son contenu). Chaque couche a un digest ; l'identifiant d'image est un hash de la liste ordonnée des couches.
- **69. C** (Les fichiers ajoutés (A) ou modifiés (C) dans le conteneur par rapport à l'image). Vu pour la création interactive d'image (cowsay) : docker diff, puis docker commit et docker tag.
- **70. C** (docker commit). TP3 : docker commit -m "message" ID nouvelle_image. docker build part d'un Dockerfile.
- **71. A** (Le contexte de build (dossier envoyé au daemon, où se trouve le Dockerfile)). Le « . » est nécessaire : c'est le contexte ; le Dockerfile est cherché à sa racine.
- **72. B** (ENV reste dans l'image ; ARG n'existe que pendant le build). ENV = variable d'environnement de l'image ; ARG = variable de build seulement.
- **73. D** (LABEL). LABEL : métadonnées (auteur, version…), remplace MAINTAINER.
- **74. A** (/usr/sbin/apache2 -D FOREGROUND). ENTRYPOINT = le programme fixe ; CMD = ses arguments par défaut (remplaçables avec docker run image autre-arg).
- **75. C** (Elle documente le port d'écoute, sans le publier). Pour publier, il faut -p au docker run. -p 80 seul laisse Docker choisir le port hôte (docker port).
- **76. A** (Elle lance directement le programme ; la forme shell passe par /bin/sh -c). Forme exec ["a","b"] recommandée ; la forme shell « a b » lance un /bin/sh -c.
- **77. A** (Pour créer moins de couches (et éviter un cache d'index obsolète)). Bonnes pratiques : moins de couches en regroupant update et install.
- **78. B** (Une image finale plus petite et plus sûre, sans compilateur ni code source). Plusieurs FROM ; COPY --from=build récupère seulement le résultat de l'étape précédente.
- **79. C** (Ce qu'on exclut du contexte de build : .git, node_modules, .env…). Exclure du contexte ce qui est inutile ou sensible.
- **80. B** (latest est juste le tag par défaut, pas une garantie de dernière version). En production, utiliser des tags précis (1.0.3) ou le hash du commit.
- **81. A** (registre/utilisateur/image:tag). Ex. docker tag monapp:1.0 monuser/monapp:1.0 puis docker push monuser/monapp:1.0.
- **82. C** (Le conteneur s'arrête aussitôt, car son processus principal se termine). Un conteneur vit tant que son processus principal tourne : un bash sans terminal se termine tout de suite.
- **83. A** (--rm). --rm : suppression automatique à l'arrêt ; -d : détaché ; -it : interactif avec terminal.
- **84. D** (docker create + docker start). docker create crée le conteneur ; run crée et démarre (et pull l'image si absente).
- **85. A** (Oui, dans docker ps -a, jusqu'au docker rm). Arrêté ne veut pas dire supprimé.
- **86. C** (Un bind mount). Volume nommé (-v data:/var/lib/mysql) géré par Docker ; bind mount = dossier de l'hôte ; tmpfs = en mémoire.
- **87. B** (docker exec -it nom sh). docker exec agit dans un conteneur existant ; docker run en crée un nouveau.

## Chapitre 8 — Docker Compose

- **88. B** (Un fichier YAML (docker-compose.yml / compose.yaml)). Compose décrit les services, volumes et réseaux dans un fichier YAML.
- **89. C** (docker compose (plugin de Docker)). docker compose remplace docker-compose ; la clé version: est obsolète.
- **90. A** (gitea_db, le nom du service). Sur le réseau créé par Compose, les services se joignent par leur nom (découverte de service).
- **91. B** (Il arrête et supprime conteneurs et réseau, ainsi que les volumes : les données sont perdues). down = supprime conteneurs et réseau ; -v supprime aussi les volumes.
- **92. A** (Elles sont dans des volumes nommés, qui survivent à la suppression des conteneurs). Les volumes gitea_server_data et gitea_db_data restent (docker volume ls).
- **93. A** (docker compose up -d --scale web=3). scale est remplacé par up --scale.
- **94. C** (Elle définit l'ordre de démarrage : le service démarre après ceux dont il dépend). Ex. wordpress depends_on db.
- **95. B** (Dans un fichier .env (non versionné), pas en clair dans le YAML). Slide « Commandes utiles » : variables dans un .env, pas de mot de passe en clair.

## Chapitre 9 — Kubernetes

- **96. D** (etcd). etcd : base clé-valeur distribuée et persistante.
- **97. B** (kube-scheduler). Le scheduler décide selon les ressources et contraintes.
- **98. D** (Le kube-apiserver). Pas d'ordres entre nœuds : tout passe par l'API server du control plane.
- **99. C** (Agent du nœud : vérifie que les conteneurs des pods assignés tournent et sont sains). kubelet = agent du nœud ; kube-proxy = règles réseau des services.
- **100. D** (Le support direct (dockershim) a été retiré ; on utilise containerd ou CRI-O, et les images Docker fonctionnent toujours). Moteur via l'interface CRI ; images au standard OCI.
- **101. B** (Ils ne migrent pas : les contrôleurs créent de nouveaux pods sur des nœuds sains). Un pod est éphémère : il est remplacé (autre nom, autre IP), pas réparé.
- **102. A** (La même IP et les mêmes volumes). Pod = plus petite unité déployable, un ou plusieurs conteneurs (parfois des sidecars).
- **103. A** (Un nouveau pod est recréé automatiquement par le ReplicaSet). Le ReplicaSet maintient le nombre de réplicas (auto-réparation). Un pod créé seul (kind: Pod) serait, lui, supprimé définitivement.
- **104. B** (Le ReplicaSet). Deployment → ReplicaSet → Pods.
- **105. A** (NodePort). ClusterIP (défaut) : interne ; NodePort : port sur chaque nœud (TP7) ; LoadBalancer : fourni par le cloud.
- **106. D** (Ingress). Ingress est un objet distinct des Services.
- **107. B** (Encodées en base64, mais pas chiffrées). Il faut restreindre l'accès (RBAC) et activer le chiffrement.
- **108. C** (PersistentVolume et PersistentVolumeClaim). Les volumes persistants survivent aux pods.
- **109. C** (Le pod est retiré du Service (il ne reçoit plus de trafic)). liveness en échec → redémarrage du conteneur ; readiness en échec → retiré du service.
- **110. C** (Ressources réservées, utilisées par le scheduler pour placer le pod). requests = réservé (scheduler) ; limits = plafond (dépassement mémoire → conteneur arrêté).
- **111. B** (kubectl port-forward svc/app 8080:80). port-forward relie un port local à un service ou un pod.
- **112. B** (kubectl set image deployment/app app=monuser/app:2.0). Puis kubectl rollout status pour suivre, et rollout undo pour revenir en arrière.
- **113. B** (Les tabulations : uniquement des espaces). Slide « Anatomie d'un Deployment » : espaces uniquement, jamais de tabulations.
- **114. D** (Minikube). minikube start --driver=docker crée le nœud local avec Docker.

## Chapitre 10 — CI/CD et GitHub Actions

- **115. D** (Le pipeline est décrit dans un fichier versionné avec le code). Chaque modification suit le même chemin, de façon reproductible.
- **116. B** (.github/workflows/*.yml). GitLab : .gitlab-ci.yml ; Jenkins : Jenkinsfile ; CircleCI : .circleci/config.yml.
- **117. D** (run exécute une commande shell ; uses appelle une action réutilisable (ex. actions/checkout)). Step = une commande (run) ou une action réutilisable (uses).
- **118. D** (Le runner, la machine qui exécute le job). Runner / agent : machine (VM ou conteneur) qui exécute le job.
- **119. B** (${{ secrets.NOM }}). Les secrets sont stockés dans Settings > Secrets and variables et masqués dans les journaux.
- **120. A** (Un fichier produit par un job et transmis à un autre). Cache = réutiliser les dépendances ; artefact = sortie d'un job.
- **121. B** (Le job deploy ne démarre qu'après la réussite du job docker). Ex. du cours : deploy needs: docker, après le job qui publie l'image.
- **122. D** (Pour que ce qui part en production soit exactement ce qui a été testé). Le même artefact passe de dev à staging puis production.
- **123. D** (Canary). Canary : risque limité, progression graduelle. Blue/green : deux environnements, bascule instantanée.
- **124. D** (Une coupure de service entre l'arrêt de l'ancienne version et le démarrage de la nouvelle). Blue/green double les ressources ; Recreate coupe le service ; Rolling update est le défaut de Kubernetes.
- **125. A** (Activer une fonctionnalité sans redéployer). Slide « Stratégies de déploiement ».
- **126. C** (Le cluster est synchronisé avec un dépôt Git, source de vérité du déploiement). Slide « Déployer sur Kubernetes depuis le pipeline ».
- **127. D** (Le nombre de lignes de code écrites par développeur). DORA : fréquence de déploiement, délai de mise en production, taux d'échec, temps de rétablissement. On mesure le système, pas les personnes.
- **128. C** (Échouer vite). Rapide (cache, parallélisme), échouer vite, reproductible, construire une fois, réparer tout de suite un build cassé.

## Chapitre 11 — IaC, observabilité et DevSecOps

- **129. C** (Relancer l'outil donne le même résultat). IaC : reproductible, relu en PR, testable, idempotent.
- **130. D** (Complémentaires : Terraform crée l'infrastructure, Ansible configure ce qui tourne dessus). Terraform/OpenTofu provisionnent ; Ansible configure.
- **131. B** (Un docker-compose.yml). Compose et les manifestes Kubernetes décrivent l'état voulu : c'est de l'IaC déclaratif.
- **132. C** (Latence, trafic, erreurs, saturation). Observabilité : métriques (Prometheus, Grafana), logs (ELK, Loki), traces (OpenTelemetry, Jaeger).
- **133. C** (OpenTelemetry / Jaeger). Traces = suivre une requête de service en service.
- **134. C** (Intégrer la sécurité dès le début, dans le pipeline, et pas à la fin). Étapes : détection de secrets, analyse statique (CodeQL), dépendances (Dependabot), scan d'images (Trivy).
- **135. A** (Trivy). Trivy = scan d'images ; Dependabot = dépendances vulnérables ; CodeQL = analyse statique.
