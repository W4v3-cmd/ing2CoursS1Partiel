---
type: support
cours: "[[Programmation systèmes & réseaux]]"
tags: 
  - support
---
# Notes de travail

- L'utilisateur veut l'approche 80/20 : comprendre ~80 % de chaque cours en apprenant d'abord les 20 % les plus utiles à l'examen.
- Il a lancé /humanizer avec /teach : écrire en français simple et direct, tutoiement, pas de tournures « IA » (pas de tirets longs, pas de listes à étiquettes en gras, pas de formules creuses).
- Examen : 2 h, papier, sans documents en 2025-26 (en 2024-25 : une feuille A4 manuscrite autorisée). Annexe avec tous les prototypes fournie.
- Structure observée des deux examens : questions de cours (5-6 pts) puis 3-4 exercices de code de 4-5 pts : signaux, pipe, sémaphores+threads ou FDM, sockets TCP (client à trous + serveur multi-clients).
- Les codes de correction ont été compilés et testés sur macOS (sauf sem_init, testé via sem_open).
- Pas encore de learning record : aucune preuve d'apprentissage pour l'instant. En écrire un dès que l'utilisateur répond à des quiz ou pose des questions.

## Session du 2026-11-25
- Créé : leçons 0001 à 0009 (une par cours, threads avant sémaphores), reference/fiche-examen.html, reference/questions-de-cours.html, reference/glossaire.html, assets/style.css et assets/quiz.js.
- Prochaine étape : demander à l'utilisateur ses scores aux quiz et ce qui a bloqué, écrire les premiers learning records, puis faire une séance de rappel espacé mêlant les cours (interleaving) sur les exercices d'examen.
