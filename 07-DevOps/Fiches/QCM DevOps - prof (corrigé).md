# QCM de révision DevOps (prof) — corrigé expliqué

Les 40 questions du QCM « Revision-QCM-DevOps.pdf », dans l'ordre d'origine, avec le corrigé.

## Partie 1 – DevOps, CI/CD et planification

**Q1. Quelle est la définition la plus complète de DevOps ?**

- A. Un langage pour automatiser les tests
- B. Une culture et un ensemble de pratiques/outils qui rapprochent le développement et la production
- C. Un outil qui remplace Docker
- D. Une méthode réservée aux équipes de réseau

> [!success]- Réponse B
> DevOps n'est pas un outil mais une culture + des pratiques/outils qui facilitent le passage du développement à la production. Le cours insiste : sans changement de culture, les outils ne font qu'automatiser le désordre.

**Q2. Quel est le principal objectif des équipes Dev ?**

- A. Garantir uniquement la stabilité du système
- B. Livrer rapidement des modifications au moindre coût
- C. Gérer exclusivement les serveurs
- D. Écrire uniquement la documentation

> [!success]- Réponse B
> Dev = livrer des modifications le plus vite possible, au moindre coût. C'est l'antagonisme avec Ops (stabilité) que DevOps cherche à résoudre.

**Q3. Quel est le principal objectif des équipes Ops ?**

- A. Garantir la stabilité, la qualité et la disponibilité du système
- B. Supprimer tous les tests
- C. Livrer sans validation
- D. Remplacer le contrôle de version

> [!success]- Réponse A
> Ops = stabilité du système, qualité, disponibilité. Dev veut changer vite, Ops veut que rien ne casse : DevOps les rapproche autour d'objectifs communs.

**Q4. Que signifie l'intégration continue ?**

- A. Construire et tester automatiquement le logiciel à chaque modification
- B. Déployer automatiquement sur tous les serveurs
- C. Fusionner manuellement toutes les branches chaque soir
- D. Sauvegarder les fichiers sur un dépôt distant

> [!success]- Réponse A
> CI : le code est intégré souvent dans la branche principale, avec build et tests automatiques à chaque modification, pour détecter erreurs et conflits très vite. Le déploiement automatique (B), c'est le déploiement continu.

**Q5. Quelle affirmation décrit la livraison continue ?**

- A. Chaque modification validée est prête pour la production, mais une décision humaine autorise le déploiement
- B. Tout changement est automatiquement déployé en production
- C. Aucun test n'est exécuté avant la production
- D. Les développeurs se déploient directement sur les machines

> [!success]- Réponse A
> Livraison continue : chaque version validée est prête à partir, mais la mise en production est déclenchée manuellement (décision humaine). B décrit le déploiement continu.

**Q6. Quelle affirmation décrit le déploiement continu ?**

- A. Tout changement validé traverse automatiquement la chaîne jusqu'à la production
- B. La production reste toujours une décision humaine
- C. Il remplace entièrement les tests
- D. Il fonctionne sans surveillance ni retour arrière

> [!success]- Réponse A
> Déploiement continu : tout changement qui passe les tests part en production automatiquement, sans validation manuelle. Il exige justement des tests fiables, de la supervision et un retour arrière rapide (d'où D faux).

**Q7. Quelle méthode agile est la plus adaptée à une équipe qui reçoit des demandes imprévisibles et urgentes toute la journée ?**

- A. Kanban, avec visualisation du flux et limitation du travail en cours
- B. Scrum, avec des sprints obligatoires pour toute modification
- C. Une cascade en cinq étapes sans retour arrière
- D. Un seul tableau où tous les tickets restent indéfiniment

> [!success]- Réponse A
> Kanban : flux continu, pas d'itérations fixes, changements possibles à tout moment, WIP limité. Il convient à la maintenance, au support et aux demandes imprévisibles. Scrum fige le contenu du sprint.

## Partie 2 – Git

**Q8. Quel avantage caractérise un système de contrôle de version distribué comme Git ?**

- A. Chaque utilisateur possède une copie locale de tout l'historique
- B. Chaque commit exige obligatoirement une connexion au serveur
- C. L'historique existe uniquement sur le serveur central
- D. Une seule personne peut modifier un fichier à la fois

> [!success]- Réponse A
> SCCS distribué : chaque utilisateur a une copie locale de tout l'historique, donc commits hors ligne et opérations rapides. C décrit un SCCS centralisé ; D décrit une gestion pessimiste.

**Q9. Quelles sont les trois zones principales de Git ?**

- A. Image, conteneur et registre
- B. Répertoire de travail, zone de transit (index) et référentiel
- C. Pod, nœud et cluster
- D. Build, test et déploiement

> [!success]- Réponse B
> Répertoire de travail (où on modifie), zone de transit / index (ce qu'on a préparé avec git add), référentiel (.git, où les commits sont stockés).

**Q10. À quoi sert git stash ?**

- A. Mettre temporairement de côté des modifications non commitées
- B. Supprimer définitivement l'historique
- C. Copier un dépôt distant
- D. Forcer l'intégration d'une branche

> [!success]- Réponse A
> git stash range les modifications non commitées des fichiers suivis dans une pile et remet le répertoire dans l'état de HEAD. On les récupère avec git stash pop (applique + supprime) ou apply (garde).

**Q11. Que se passe-t-il si deux branches modifient la même zone d'un fichier différemment lors d'un merge ?**

- A. Git choisit toujours automatiquement la dernière modification
- B. Git crée des marqueurs de conflit et demande une résolution humaine
- C. Git supprime les deux modifications
- D. Git convertit le fichier en branche

> [!success]- Réponse B
> Git fusionne ce qui est compatible et s'arrête sur le reste : CONFLICT, fichiers dans « Unmerged paths », marqueurs <<<<<<< ======= >>>>>>>. On édite, on retire les marqueurs, puis git add + git commit (ou git merge --abort pour annuler).

**Q12. Qu'est-ce qu'un fast-forward ?**

- A. Un merge qui crée obligatoirement un commit de fusion
- B. Un merge où la branche cible n'a pas avancé : Git déplace simplement son pointeur
- C. Une commande qui supprime une branche
- D. Un conflit résolu automatiquement

> [!success]- Réponse B
> Fast-forward : la branche cible n'a aucun commit en plus, l'historique n'a pas divergé, donc Git avance juste le pointeur. Pas de commit de fusion, historique linéaire, mais on ne voit plus que la branche a existé.

**Q13. Quelle option force la création d'un commit de fusion lorsque le fast-forward est possible ?**

- A. git merge --no-ff
- B. git merge --abort
- C. git rebase -i
- D. git cherry-pick

> [!success]- Réponse A
> --no-ff force un commit de fusion à deux parents, ce qui garde la branche visible dans l'historique. À l'inverse, --ff-only refuse le merge si un fast-forward n'est pas possible. --abort annule un merge en conflit.

**Q14. Quelle est la principale différence entre git merge et git rebase ?**

- A. Merge réécrit toujours l'historique ; rebase conserve un commit de fusion
- B. Merge peut conserver un commit de fusion à plusieurs parents ; rebase réapplique les commits sur une autre base et donne un historique linéaire
- C. Rebase ne fonctionne jamais sur une branche locale
- D. Merge supprime automatiquement les branches fusionnées

> [!success]- Réponse B
> merge combine les historiques (commit de fusion à 2 parents, historique de chaque branche préservé). rebase rejoue les commits sur une autre base : historique linéaire, mais nouveaux identifiants (réécriture). Règle d'or : ne jamais rebaser des commits déjà partagés.

**Q15. Quel avantage a git revert par rapport à git reset --hard sur un dépôt partagé ?**

- A. Il supprime tous les commits suivants
- B. Il crée un nouveau commit qui annule les changements, sans réécrire l'historique partagé
- C. Il fonctionne uniquement hors ligne
- D. Il transforme le commit en branche

> [!success]- Réponse B
> revert ajoute un commit inverse : l'historique partagé n'est pas réécrit, les collègues ne sont pas cassés. reset déplace la branche (travail local) ; --hard perd en plus les modifications.

**Q16. À quoi sert git cherry-pick HASH ?**

- A. Appliquer les changements d'un commit précis sur la branche courante
- B. Fusionner toutes les branches du dépôt
- C. Déplacer toute l'historique sur la nouvelle base
- D. Mettre les modifications de côté

> [!success]- Réponse A
> cherry-pick reprend les modifications d'un commit précis et crée un nouveau commit équivalent sur la branche courante (nouvel identifiant, même message). Utile pour reporter un correctif sur une autre branche.

**Q17. Pourquoi un commit bien écrit est-il important ?**

- A. Il remplace les tests
- B. Il permet aux collègues de comprendre l'objectif des changements lors d'une revue ou d'une maintenance
- C. Il empêche tous les conflits
- D. Il déploie automatiquement l'application

> [!success]- Réponse B
> Un bon message dit quoi et pourquoi (pas comment), avec une première ligne courte (~50 caractères) et un changement logique par commit. Ex. Conventional Commits : fix(auth): … ; avec Jira : PROJ-123: …

## Partie 3 – Docker et Docker Compose

**Q18. Quelle différence essentielle existe entre une VM et un conteneur ?**

- A. Une VM partage le noyau de l'hôte sans OS invité
- B. Un conteneur possède toujours son propre OS complet
- C. Une VM possède son OS invité au-dessus d'un hyperviseur ; un conteneur partage le noyau de l'hôte
- D. Un conteneur nécessite obligatoirement plusieurs hyperviseurs

> [!success]- Réponse C
> VM = OS invité complet au-dessus d'un hyperviseur. Conteneur = processus isolé qui partage le noyau de l'hôte (namespaces + cgroups), d'où sa légèreté et son démarrage rapide. A et B inversent les deux.

**Q19. Quels éléments composent Docker ?**

- A. Daemon Docker, API REST et client en ligne de commande
- B. kubelet, scheduler et etcd
- C. Master, worker et contrôleur
- D. Blob, tree et commit

> [!success]- Réponse A
> Docker = daemon (gère les conteneurs, via containerd/runC) + API REST pour lui parler + client CLI (commande docker). B ce sont des composants Kubernetes ; D des objets Git.

**Q20. Que fait FROM dans un Dockerfile ?**

- A. Copie tous les fichiers dans l'image
- B. Définit l'image de base
- C. Lance le conteneur
- D. Définit un secret

> [!success]- Réponse B
> FROM définit l'image de base (ex. FROM node:22-alpine). Copier = COPY ; lancer = docker run ; les secrets ne vont jamais dans le Dockerfile.

**Q21. Quelle est la différence entre RUN, CMD et ENTRYPOINT ?**

- A. RUN s'exécute pendant le build, CMD fournit la commande par défaut au démarrage, ENTRYPOINT définit le processus principal qui reçoit les arguments
- B. Les trois s'exécutent uniquement au démarrage
- C. RUN est réservé aux registres
- D. CMD supprime les couches

> [!success]- Réponse A
> RUN : pendant le build, crée une couche. CMD : commande par défaut au démarrage, remplaçable par docker run image autre-commande. ENTRYPOINT : programme fixe qui reçoit les arguments (ex. ENTRYPOINT apache2 + CMD -D FOREGROUND).

**Q22. Pourquoi place-t-on souvent COPY requirements.txt . puis RUN pip install... avant COPY . . ?**

- A. Pour supprimer les dépendances
- B. Pour conserver le cache lorsque seul le code applicatif change
- C. Pour empêcher Docker de créer des couches
- D. Pour publier automatiquement l'image

> [!success]- Réponse B
> Chaque instruction = une couche mise en cache. Si on copie d'abord seulement requirements.txt, la couche pip install est réutilisée tant que les dépendances ne changent pas, même si le code change. Règle : dépendances d'abord, code ensuite.

**Q23. Quelle structure décrit correctement une image Docker ?**

- A. Une seule couche accessible en écriture
- B. Un modèle en lecture seule composé de couches empilées
- C. Un processus Linux en cours d'exécution
- D. Un fichier YAML de déploiement

> [!success]- Réponse B
> Image = modèle en lecture seule fait de couches empilées (une par instruction), combinées par un Union File System (overlay2). A décrit la couche d'un conteneur ; C décrit un conteneur.

**Q24. Quelle couche des données disparaît avec un conteneur supprimé, à moins d'utiliser un volume ?**

- A. La couche en écriture propre au conteneur
- B. Toutes les images locales
- C. Le volume déclaré au niveau Compose
- D. Le Dockerfile

> [!success]- Réponse A
> Chaque conteneur a une couche en écriture au-dessus de l'image ; elle est supprimée avec le conteneur. Les images et les volumes, eux, restent.

**Q25. Comment conserver les données d'une base PostgreSQL lorsque son conteneur est supprimé puis recréé ?**

- A. En écrivant les données dans la couche de l'image, qui est en lecture seule
- B. En ajoutant l'option --rm à docker run
- C. En montant un volume, par exemple -v pgdata:/var/lib/postgresql/data
- D. En exposant davantage de ports avec -p

> [!success]- Réponse C
> Un volume nommé (-v pgdata:/var/lib/postgresql/data) est géré par Docker et survit au conteneur. L'image est en lecture seule (A) et --rm supprime le conteneur à l'arrêt (B) : l'inverse de ce qu'on veut.

**Q26. Que fait docker run -d -p 8080:5000 mon-app ?**

- A. Lance mon-app en arrière-plan et relie le port hôte 8080 au port conteneur 5000
- B. Stoppe tous les conteneurs
- C. Construit une nouvelle image
- D. Supprime le volume de l'application

> [!success]- Réponse A
> -d = détaché (arrière-plan) ; -p hôte:conteneur, donc 8080 sur l'hôte vers 5000 dans le conteneur. On accède à l'app sur http://localhost:8080.

**Q27. Qu'est-ce que Docker Compose ?**

- A. Un orchestrateur de clusters multi-nœuds
- B. Un outil qui définit et lance une application multi-conteneurs depuis un fichier YAML
- C. Un registre d'images
- D. Un système de contrôle de version

> [!success]- Réponse B
> Compose définit et lance une application multi-conteneurs (services, volumes, réseaux) depuis un fichier YAML, avec docker compose up -d. L'orchestrateur multi-nœuds (A), c'est Kubernetes.

**Q28. Dans Compose, comment deux services peuvent-ils normalement se joindre sur le réseau par défaut ?**

- A. Avec localhost uniquement
- B. Avec une adresse IP aléatoire sans nom
- C. Avec le nom du service utilisé comme nom DNS
- D. Avec une clé SSH obligatoire

> [!success]- Réponse C
> Compose crée un réseau dédié avec découverte de service : un service joint l'autre par son nom (ex. TP5 : Gitea joint MySQL via l'hôte gitea_db). localhost désignerait le conteneur lui-même.

## Partie 4 – Kubernetes, CI/CD et pratiques complètes

**Q29. Quelle est la plus petite unité déployable dans Kubernetes ?**

- A. Le cluster
- B. Le pod
- C. Le Deployment
- D. Le Service

> [!success]- Réponse B
> Le pod est la plus petite unité déployable : un ou plusieurs conteneurs qui partagent IP et volumes. Kubernetes gère des pods, pas directement des conteneurs.

**Q30. Quel objet Kubernetes maintient le nombre de Pods désiré et permet les mises à jour progressives ?**

- A. Secret
- B. Deployment
- C. ConfigMap
- D. Volume

> [!success]- Réponse B
> Le Deployment déclare l'état désiré (image, réplicas) et gère les ReplicaSets : auto-réparation, scale, rolling update et rollback. Secret/ConfigMap = configuration ; Volume = stockage.

**Q31. Dans un Deployment, selector.matchLabels vaut app: api mais les Pods du template portent le label app: web. Que se passe-t-il ?**

- A. Kubernetes corrige automatiquement le label du template
- B. Le Deployment est créé, mais avec zéro réplica
- C. Kubernetes supprime le sélecteur
- D. L'API Kubernetes refuse le manifeste, car le sélecteur doit correspondre aux labels du template

> [!success]- Réponse D
> selector.matchLabels doit correspondre aux labels de template.metadata.labels : c'est ce qui lie le Deployment à ses pods. Sinon le manifeste est invalide et l'API le refuse ; Kubernetes ne corrige rien tout seul.

**Q32. À quoi sert un Service Kubernetes ?**

- A. Fournir une adresse stable et répartir le trafic vers un ensemble de Pods
- B. Construire une image Docker
- C. Stocker uniquement des mots de passe
- D. Remplacer le cluster

> [!success]- Réponse A
> Un pod est éphémère (son IP change). Le Service donne une adresse et un nom stables devant les pods choisis par labels, et répartit la charge. Types : ClusterIP (défaut), NodePort, LoadBalancer.

**Q33. Quel objet stocke les données sensibles et évite de les mettre en clair dans un manifeste ?**

- A. Service
- B. Secret
- C. Deployment
- D. ReplicaSet

> [!success]- Réponse B
> Secret = données sensibles, injectées par ex. via secretKeyRef. Attention : encodées en base64, pas chiffrées par défaut, donc RBAC et chiffrement. Le ConfigMap sert à la configuration non sensible.

**Q34. Quelle commande affiche les événements et informations utiles sur un Pod défaillant ?**

- A. kubectl describe pod NOM
- B. docker build
- C. git status
- D. kubectl create secret generic

> [!success]- Réponse A
> kubectl describe pod NOM donne le détail de l'objet et surtout les événements (image introuvable, probe en échec…). À compléter avec kubectl logs NOM.

**Q35. Lors d'une mise à jour progressive (rolling update), la nouvelle version plante au démarrage. Pourquoi l'application reste-t-elle disponible ?**

- A. Kubernetes arrête d'abord tous les anciens Pods avant de lancer les nouveaux
- B. Docker redémarre automatiquement l'ancienne image
- C. Un ancien Pod n'est supprimé que lorsqu'un nouveau Pod est prêt (Ready) : les anciens continuent donc de servir
- D. Le Service redirige le trafic vers le nœud de contrôle

> [!success]- Réponse C
> Rolling update : les pods sont remplacés progressivement et un ancien n'est supprimé que quand un nouveau est Ready (readinessProbe). Si la nouvelle version plante, elle ne devient jamais prête, donc les anciens continuent de servir. A décrit la stratégie Recreate.

**Q36. Quelle commande annule une mise à jour d'un Deployment ?**

- A. kubectl apply -f
- B. kubectl rollout undo deployment/NOM
- C. kubectl get pods
- D. docker compose down

> [!success]- Réponse B
> kubectl rollout undo deployment/NOM revient à la version précédente. Suivre une mise à jour : kubectl rollout status ; lancer une mise à jour : kubectl set image ou apply -f.

**Q37. Dans GitHub Actions, à quoi sert on: push ?**

- A. Empêcher toute exécution
- B. Déclencher un workflow lorsqu'un push arrive sur le dépôt
- C. Créer automatiquement une branche
- D. Publier une image Docker

> [!success]- Réponse B
> on: définit l'événement déclencheur du workflow (push, pull_request, tags, planification). Ex. du cours : on: push: branches: [main].

**Q38. Quelle méthode est la plus sûre pour fournir un mot de passe à un workflow, à un conteneur ou à un cluster ?**

- A. L'écrire directement dans le fichier versionné
- B. L'envoyer dans un commentaire Jira
- C. Utiliser un mécanisme dédié : secrets GitHub, variable fournie à l'exécution, Secret Kubernetes
- D. Le mettre dans le nom de l'image

> [!success]- Réponse C
> Jamais de secret dans un fichier versionné : il resterait dans l'historique Git. On utilise un mécanisme dédié : ${{ secrets.NOM }} dans GitHub Actions (masqué dans les logs), une variable à l'exécution (-e, .env), un Secret Kubernetes. En cas de fuite, on le révoque.

**Q39. Que signifie Infrastructure as Code (IaC) ?**

- A. Décrire l'infrastructure dans des fichiers versionnés et reproductibles
- B. Installer chaque serveur à la main
- C. Remplacer les serveurs par du code sans sauvegarde
- D. Écrire uniquement les tests unitaires

> [!success]- Réponse A
> IaC : décrire l'infrastructure dans des fichiers versionnés, relus en PR, reproductibles et idempotents. Déclaratif (Terraform, Compose, Kubernetes) ou impératif. Terraform provisionne, Ansible configure.

**Q40. Qu'apporte l'observabilité en production ?**

- A. Elle repose uniquement sur la lecture des logs
- B. Elle combine métriques, logs et traces pour comprendre l'état d'un système et la cause d'un problème
- C. Elle remplace les tests avant déploiement
- D. Elle n'est utile que pendant le développement

> [!success]- Réponse B
> Observabilité = métriques (Prometheus, Grafana) + logs (ELK, Loki) + traces (OpenTelemetry, Jaeger), avec des alertes. 4 signaux : latence, trafic, erreurs, saturation. Ce qu'on observe alimente la planification.
