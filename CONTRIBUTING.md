# Guide de contribution

## 🎯 Principe fondamental

**Chaque étudiant écrit lui-même les algorithmes de SON lot, dans SON fichier `src/lotN_*.c`, sur SA branche `lotN`.**

Aucune modification en dehors de ce fichier n'est acceptée (sauf exception validée par le coordinateur).

| Lot | Fichier | Branche |
|---|---|---|
| 1 | `src/lot1_histogramme.c` | `lot1` |
| 2 | `src/lot2_arith_geometrie.c` | `lot2` |
| 3 | `src/lot3_filtres.c` | `lot3` |
| 4 | `src/lot4_fourier_seuillage.c` | `lot4` |
| 5 | `src/lot5_contours.c` | `lot5` |
| 6 | `src/lot6_regions_morpho.c` | `lot6` |

## 📋 Workflow

### 0. Une seule fois : configurer Git

```bash
git config --global user.name  "Prénom Nom"
git config --global user.email "ton-email@exemple.com"   # le même que sur GitHub
```

### 1. Récupérer le projet

Accepte d'abord l'invitation GitHub (reçue par e-mail), puis :

```bash
git clone https://github.com/DarelleHapket/Projet-Traitement-d-images-Groupe6.git
cd Projet-Traitement-d-images-Groupe6
```

### 2. Se placer sur sa branche

La branche `lotN` existe déjà sur GitHub :

```bash
git checkout lotN            # ex. : git checkout lot3
git branch                   # l'étoile doit être sur lotN
```

(Si Git répond qu'elle n'existe pas : `git checkout -b lotN`, puis `git push -u origin lotN`.)

### 3. Vérifier que tout compile

```bash
make
./tests/tester_tout.sh N     # au début : tous tes algorithmes sont « A FAIRE »
```

### 4. Développer, algorithme par algorithme

Ouvre `src/lotN_*.c` : la liste de tes algorithmes est en haut, l'exemple complet au milieu, et les lignes du registre en bas. Lis ta fiche dans [CAHIER_DES_CHARGES_6_MEMBRES.md](CAHIER_DES_CHARGES_6_MEMBRES.md) (section 7).

Pour chaque algorithme :

```bash
# 1. écrire la fonction  static int a_xxx(const Image *in, const Params *p, Sorties *s)
# 2. dans ALGOS[] en bas du fichier : enlever les "//" de ses 3 lignes
make                                              # aucun avertissement
./traitimg xxx images/scene.pgm                   # test manuel, regarde le résultat
./tests/tester_tout.sh N                          # test de tout ton lot
```

### 5. Commiter et pousser régulièrement

```bash
git add src/lotN_*.c
git commit -m "lotN: ajoute le filtre median"
git push origin lotN
```

**Convention des messages :**
- `lotN: ajoute <algo>` pour un nouvel algorithme
- `lotN: corrige <problème>` pour une correction
- `lotN: améliore <algo>` pour une optimisation ou un nettoyage
- `lotN: commente <algo>` pour la documentation

Pousse **au moins à chaque algorithme terminé**, et au moins une fois par séance de travail : ton travail est alors sauvegardé et visible par le coordinateur.

### 6. Pull Request

Quand tous tes algorithmes sont `OK` :

1. Récupère les dernières modifications de `main` (voir « Mettre sa branche à jour » plus bas) et relance les tests.
2. `git push origin lotN`
3. Sur GitHub : **Pull requests → New pull request**, avec **base : `main`** et **compare : `lotN`**.
4. **Titre** : `[LOT N] <thème du lot> — X/Y algorithmes`
5. Remplis la checklist proposée (modèle automatique).
6. Le coordinateur relit, demande éventuellement des corrections, puis **fusionne**.

Pour des corrections demandées : continue simplement à commiter et pousser sur `lotN`, et la Pull Request se met à jour toute seule.

## ✅ Checklist avant la Pull Request

- [ ] `git diff main --stat` ne montre **que** mon fichier `src/lotN_*.c`
- [ ] `make clean && make` compile **sans avertissement**
- [ ] `./tests/tester_tout.sh N` : tout est `OK` (aucun `ECHEC`, aucun `A FAIRE`)
- [ ] J'ai regardé chaque image produite dans `resultats/tests/`, et le résultat correspond au cours
- [ ] Les `id`, les paramètres et les sorties sont exactement ceux du cahier des charges
- [ ] Pas de `printf` de debug, pas de `rand()` ni de `time()`
- [ ] Chaque algorithme a un commentaire avec sa formule

## 🚫 Interdictions strictes

1. ❌ Ne modifie pas le fichier d'un autre lot
2. ❌ Ne modifie pas le socle (`image.*`, `algo.*`, `main.c`, `generer_images.c`, `Makefile`, `tests/`) : signale le besoin au coordinateur
3. ❌ Ne pousse jamais sur `main`, et ne fusionne pas toi-même ta Pull Request
4. ❌ Ne commite pas l'exécutable `traitimg`, ni `build/`, ni `resultats/`
5. ❌ Ne change pas les `id`, les noms ou les valeurs par défaut des paramètres
6. ❌ N'utilise aucune bibliothèque externe

## 🔄 Mettre sa branche à jour avec `main`

Si le coordinateur annonce une mise à jour du socle :

```bash
git checkout lotN
git fetch origin
git merge origin/main        # pas de conflit attendu : tu n'as modifié que ton fichier
make && ./tests/tester_tout.sh N
git push origin lotN
```

## 🆘 En cas de problème

### Git me refuse le push (`rejected`, `protected branch`)
Tu es sûrement sur `main`. Vérifie avec `git branch`, puis :
```bash
git checkout lotN            # tes modifications non commitées te suivent
```
Si tu as déjà commité sur `main` par erreur, demande de l'aide au coordinateur avant toute autre commande.

### `Permission denied` / `Authentication failed`
GitHub n'accepte plus le mot de passe : utilise un **token** (GitHub → Settings → Developer settings → Personal access tokens) comme mot de passe, ou configure une clé SSH.

### Conflit lors d'un `merge`
Il ne devrait pas y en avoir, puisque chacun a son fichier. Si `git status` en montre un dans un fichier qui n'est pas le tien :
```bash
git merge --abort            # annule la fusion
```
puis préviens le coordinateur.

### Je veux annuler mes modifications non commitées
```bash
git restore src/lotN_*.c
```

### Je veux annuler mon dernier commit (en gardant les modifications)
```bash
git reset HEAD~1
```

### Mon programme plante (`Segmentation fault`)
Le plus souvent, un accès hors de l'image : utilise `img_at()`, `plan_at()` ou `bord_indice()` pour les voisins. Pour localiser l'erreur :
```bash
make clean && make CFLAGS="-std=c11 -D_POSIX_C_SOURCE=200809L -g -O0 -Wall -fsanitize=address" LDLIBS="-lm -fsanitize=address"
./traitimg <algo> images/scene.pgm      # affiche la ligne fautive
make clean && make                      # recompile normalement ensuite
```

## 📅 Jalons (rappel)

| Jalon | Objectif |
|---|---|
| S1 | Clone, branche, `make` OK, **1 algorithme poussé** |
| S2 | ≥ 30 % du lot |
| S3 | ≥ 70 % du lot, 1re Pull Request pour revue |
| S4 | 100 % du lot, Pull Request prête |
| S5 | Fusion et démonstration |

## 🏆 Bonnes pratiques

- ✅ Commencer par les algorithmes les plus simples de son lot
- ✅ Tester après **chaque** algorithme, sur l'image de test adaptée
- ✅ Commiter souvent, avec des messages clairs
- ✅ Signaler tôt un retard ou un blocage
- ✅ S'entraider en expliquant… sans toucher au fichier des autres
