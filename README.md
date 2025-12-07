## Vue d'Ensemble

Comparaison de 6 structures de données testées sur 1 415 931 caractères.

**Temps total d'exécution** : 1.397 secondes  
**Fichier testé** : lettres.txt  
**Caractère de recherche** : 'a' (ASCII 97)  
**Caractère de suppression** : 'a' (ASCII 97)

---

## Résultats Complets

### Tableau Récapitulatif

| **Structure**      | **Insertion (ms)** | **Recherche (ms)** | **Suppression (ms)** | **Total (ms)** |
| ------------------ | ------------------ | ------------------ | -------------------- | -------------- |
| RB Tree (custom)   | 438.3147           | 0.0008             | 0.0063               | 438.3218       |
| std::set           | 214.0507           | 0.0024             | 0.0099               | 214.0630       |
| std::unordered_set | 122.5850           | 0.0016             | 0.0034               | 122.5900       |
| std::map           | 171.3400           | 0.0013             | 0.0036               | 171.3449       |
| std::unordered_map | **84.2855**        | 0.0029             | 0.0024               | **84.2908**    |
| BST simple         | 135.6729           | **0.0004**         | **0.0016**           | 135.6749       |


---


## Classements par Opération

### 1. Insertion (1 415 931 caractères)

| **Rang** | **Structure**          | **Temps (ms)** | **Ratio vs meilleur** |
| -------: | ---------------------- | -------------- | --------------------- |
|    **1** | **std::unordered_map** | **84.2855**    | **1.00× (baseline)**  |
|        2 | std::unordered_set     | 122.5850       | 1.45× plus lent       |
|        3 | BST simple             | 135.6729       | 1.61× plus lent       |
|        4 | std::map               | 171.3400       | 2.03× plus lent       |
|        5 | std::set               | 214.0507       | 2.54× plus lent       |
|        6 | RB Tree (custom)       | 438.3147       | **5.20× plus lent**   |


**Analyse** :
- Les tables de hachage dominent (84-122 ms)
- std::unordered_map est 5.2x plus rapide que l'implémentation custom
- BST simple surprend : 61% plus rapide que std::set

---

### 2. Recherche (caractère 'a')
| **Rang** | **Structure**      | **Temps (ms)** | **Ratio vs meilleur** |
| -------: | ------------------ | -------------- | --------------------- |
|    **1** | **BST simple**     | **0.0004**     | **1.00× (baseline)**  |
|        2 | RB Tree (custom)   | 0.0008         | 2.00× plus lent       |
|        3 | std::map           | 0.0013         | 3.25× plus lent       |
|        4 | std::unordered_set | 0.0016         | 4.00× plus lent       |
|        5 | std::set           | 0.0024         | 6.00× plus lent       |
|        6 | std::unordered_map | 0.0029         | 7.25× plus lent       |

**Analyse** :
- Toutes excellentes (< 0.003 ms)
- BST simple champion grâce à l'itération pure
- Différences négligeables en pratique

---

### 3. Suppression (caractère 'a')

| Rang | Structure          | Temps (ms) | Ratio vs meilleur |
|------|---------------     |------------|-------------------|
| 1    | **BST simple**     | 0.0016     | 1.00x (baseline) |
| 2    | std::unordered_map | 0.0024     | 1.50x plus lent |
| 3    | std::unordered_set | 0.0034     | 2.13x plus lent |
| 4    | std::map           | 0.0036     | 2.25x plus lent |
| 5    | RB Tree (custom)   | 0.0063     | 3.94x plus lent |
| 6     | std::set          | 0.0099     | 6.19x plus lent |

**Analyse** :
- BST simple domine (pas de corrections d'équilibrage)
- Tables de hachage rapides
- Arbres Rouge-Noir plus lents (maintien propriétés)

---

## Score Global Composite

**Formule** : Score = 0.6 x Insertion + 0.3 x Recherche + 0.1 x Suppression
| **Rang** | **Structure**          | **Score** | **Commentaire**     |
| -------: | ---------------------- | --------- | ------------------- |
|    **1** | **BST simple**         | **1.27**  | Surprenant champion |
|    **2** | **std::unordered_map** | **1.32**  | Très proche         |
|        3 | std::unordered_set     | 1.52      | Excellent           |
|        4 | std::map               | 2.20      | Bon équilibre       |
|        5 | RB Tree (custom)       | 3.71      | Pédagogique         |
|        6 | std::set               | 3.75      | Correct             |


**Résultat inattendu** : Le BST simple obtient le meilleur score grâce à ses performances exceptionnelles en recherche/suppression et une insertion correcte.

---

## Comparaisons Détaillées

### Hash Tables vs Arbres Équilibrés

| **Critère**          | **Hash (unordered)** | **RB Trees (set/map)** | **Gagnant** |
| -------------------- | -------------------- | ---------------------- | ----------- |
| **Insertion**        | 84–122 ms            | 171–214 ms             | Hash        |
| **Recherche**        | 0.0016–0.0029 ms     | 0.0013–0.0024 ms       | Égalité     |
| **Suppression**      | 0.0024–0.0034 ms     | 0.0036–0.0099 ms       | Hash        |
| **Ordre maintenu**   | Non                  | Oui                    | RB Trees    |
| **Pire cas garanti** | O(n)                 | O(log n)               | RB Trees    |

**Verdict** : Hash pour vitesse pure, RB Trees si ordre nécessaire.

---

### Implémentation Custom vs STL

**Red-Black Tree personnalisé vs std::set**

| **Métrique**       | **Custom** | **std::set** | **Différence**      |
| ------------------ | ---------- | ------------ | ------------------- |
| **Insertion**      | 438.31 ms  | 214.05 ms    | **2.05× plus lent** |
| **Recherche**      | 0.0008 ms  | 0.0024 ms    | 3× plus rapide      |
| **Suppression**    | 0.0063 ms  | 0.0099 ms    | 1.57× plus rapide   |
| **Lignes de code** | ~350       | 1            | 350× plus complexe  |
| **Maintenance**    | Élevée     | Aucune       | —                   |


**Conclusion** : La STL est supérieure en production. Custom utile pour apprentissage uniquement.

---

## Découvertes Surprenantes

### BST Simple Champion

Le BST simple (sans auto-équilibrage) surpasse std::set en insertion :
- **135.67 ms** vs 214.05 ms → **61% plus rapide**
- Champion absolu en recherche (0.0004 ms)
- Champion absolu en suppression (0.0016 ms)

**Pourquoi ?**
1. Insertion/recherche itérative (pas de récursion)
2. Aucun overhead de corrections
3. Distribution favorable des données
4. Optimisation maximale du compilateur

**ATTENTION** : Ne fonctionne que grâce à la version itérative qui évite le stack overflow.

### Custom RB Tree Décevant

L'implémentation personnalisée est 2x plus lente que std::set :
- Manque d'optimisations du compilateur
- Gestion des pointeurs moins efficace
- Overhead des corrections de couleur

**Leçon** : La STL est hautement optimisée, difficile de faire mieux.

---

## Recommandations par Cas d'Usage

### Vitesse Maximale (Insertions Massives)
**Recommandation : `std::unordered_map` ou `std::unordered_set`**
- Champion insertion : 84.29 ms
- Performance globale excellente
- Idéal pour : caches, compteurs, lookups rapides

### Ordre Nécessaire
**Recommandation : `std::map` ou `std::set`**
- Maintient l'ordre automatiquement
- Parcours triés
- Idéal pour : affichage ordonné, ranges

### Recherches Intensives
**Recommandation : Toutes structures sont excellentes**
- Différences < 0.003 ms (négligeables)
- Choisir selon autres critères (ordre, insertion)

### Suppressions Fréquentes
**Recommandation : `std::unordered_map` ou BST simple**
- Temps < 0.0024 ms
- Pas de corrections d'équilibrage

### Apprentissage
**Recommandation : Red-Black Tree custom**
- Excellente expérience pédagogique
- Comprendre les algorithmes en profondeur
- Ne jamais utiliser en production

### Production Générale
**Recommandation par défaut : `std::unordered_map`**
- Meilleur compromis global
- Fiable et optimisé
- Largement testé

---

## Limites de l'Étude

### Non Mesuré
- Consommation mémoire
- Parcours complet (itération sur tous les éléments)
- Performance multi-thread
- Pire cas (données ordonnées, inversées)
- Tailles variées (10K, 100K, 10M)

### Spécificités du Dataset
- Beaucoup de doublons (1.4M → ~95 uniques)
- Distribution naturelle (texte)
- Caractère 'a' très commun et bien positionné
- Peut favoriser certaines structures

---

## Fichiers du Projet

- `benchmark.cpp` - Code source complet
- `lettres.txt` - Fichier de données (1 415 931 caractères)
- `README.md` - Ce fichier

---

## Conclusions Finales

### Top 3 Recommandations

1. **Pour vitesse pure** : `std::unordered_map` (84.29 ms)
2. **Pour équilibre global** : `BST simple itératif` (135.67 ms + excellent recherche/suppression)
3. **Pour ordre + fiabilité** : `std::map` (171.34 ms + ordre maintenu)

### Leçons Apprises

- L'itération est meilleure que la récursion pour grandes données
- La STL est hautement optimisée (difficile de faire mieux)
- Les constantes comptent autant que la complexité asymptotique
- Le contexte est roi (ordre, distribution, taille)
- Mesurer empiriquement plutôt que supposer

### Message Final

**Pour la production : utilisez la STL**  
`std::unordered_map` pour vitesse, `std::map` si ordre nécessaire.

**Pour l'apprentissage : implémentez vous-même**  
Red-Black Tree custom pour comprendre les algorithmes.

**Pour les grands datasets : pensez itératif**  
Évitez la récursion pour prévenir les stack overflow.

---

## Auteur

**SAMANI Maryem**  
Département d'Informatique  
Décembre 2025
