# 🚀 Configuration GitHub (coordinateur)

Le dépôt Git local est **déjà prêt** : branche `main` (socle + 6 lots vides + documents) et branches `lot1` à `lot6`. Il reste à le mettre sur GitHub et à inviter les 5 autres membres.

## Étape 1 : créer le dépôt sur GitHub

1. Va sur https://github.com, puis **« + » → New repository**.
2. **Repository name** : `Projet-Traitement-d-images-Groupe6`
3. **Description** : `Projet de traitement d'images en C — 5GI-SI, groupe de 6`
4. **Visibilité** : **Private** (recommandé pour un projet noté)
5. ⚠️ **Ne coche RIEN** (pas de README, pas de .gitignore, pas de licence) : le dépôt local les contient déjà.
6. **Create repository**, puis copie l'URL (`https://github.com/DarelleHapket/Projet-Traitement-d-images-Groupe6.git`).

## Étape 2 : pousser le dépôt local

```bash
cd "/home/darelle/Documents/5GI-SI/Traitement d'images/tp-traitement-image-6"
git remote add origin https://github.com/DarelleHapket/Projet-Traitement-d-images-Groupe6.git
git push -u origin main
git push origin lot1 lot2 lot3 lot4 lot5 lot6
```

GitHub demande un identifiant : ton nom d'utilisateur et, comme mot de passe, un **token** (Settings → Developer settings → Personal access tokens → Tokens (classic) → Generate, avec la case `repo` cochée).

Vérifie sur GitHub : 7 branches (`main` + `lot1`…`lot6`).

## Étape 3 : inviter les 5 membres

1. Dans le dépôt : **Settings → Collaborators → Add people**
2. Entre le **nom d'utilisateur GitHub** (ou l'e-mail) de chaque membre.
3. Chaque membre reçoit une invitation par e-mail et doit l'**accepter**.

> Dépôt privé sur un compte gratuit : le nombre de collaborateurs n'est pas limité.

## Étape 4 : protéger la branche `main`

**Settings → Branches → Add branch protection rule** (ou **Rules → Rulesets**) :
- **Branch name pattern** : `main`
- ✅ **Require a pull request before merging**
- ✅ **Require status checks to pass** → choisir `compilation-et-tests` (le contrôle apparaît après la 1re Pull Request)
- ✅ **Do not allow bypassing the above settings** (facultatif : t'oblige aussi à passer par une Pull Request)

Plus personne ne peut alors pousser directement sur `main`.

> Sur un dépôt **privé** d'un compte gratuit, GitHub peut réserver la protection des branches aux comptes payants. Solutions : rendre le dépôt public, utiliser GitHub Education (gratuit pour les étudiants), ou simplement faire respecter la règle « jamais de push sur main ».

## Étape 5 : la vérification automatique

Le fichier `.github/workflows/verification.yml` compile le projet et lance les tests à chaque push sur une branche `lot*` et à chaque Pull Request. Le résultat (✅ ou ❌) s'affiche sur la Pull Request, dans l'onglet **Actions**. Il échoue si la compilation produit un avertissement ou si un algorithme écrit renvoie une erreur.

## Étape 6 : fusionner une Pull Request

1. Ouvre la Pull Request `lotN → main`, onglet **Files changed** : seul `src/lotN_*.c` doit être modifié.
2. Vérifie que le contrôle automatique est ✅.
3. Teste en local si tu veux :
   ```bash
   git fetch origin && git checkout lotN && git pull
   make && ./tests/tester_tout.sh N
   git checkout main
   ```
4. **Merge pull request** (choisir « Create a merge commit » : l'historique de chaque membre reste visible).
5. Mets à jour le tableau « État d'avancement » du README, puis préviens les autres de faire `git merge origin/main` sur leur branche (facultatif : les lots sont indépendants).

## Étape 7 : message à envoyer aux membres

---

**Objet** : Projet traitement d'images — dépôt Git et choix des lots

Salut à tous,

Le dépôt du projet est prêt : `https://github.com/DarelleHapket/Projet-Traitement-d-images-Groupe6`

1. **Accepte l'invitation** GitHub (regarde tes e-mails).
2. **Lis le README** : il présente les 6 lots. **Choisis ton lot** et annonce-le sur le groupe (premier arrivé, premier servi).
3. **Lis en entier** `CAHIER_DES_CHARGES_6_MEMBRES.md` : ta fiche (section 7) décrit exactement ce que chaque algorithme doit faire.
4. **Clone et place-toi sur ta branche** :
   ```bash
   git clone https://github.com/DarelleHapket/Projet-Traitement-d-images-Groupe6.git
   cd Projet-Traitement-d-images-Groupe6
   git checkout lotN        # N = ton numéro de lot
   make
   ```
5. **Écris tes algorithmes** dans `src/lotN_*.c`, puis commit + push sur `lotN` après chaque algorithme (voir `CONTRIBUTING.md`).
6. Quand ton lot est fini : **Pull Request `lotN → main`**.

⚠️ On ne modifie **que son fichier de lot**, et on ne pousse **jamais** sur `main`.
📅 Premier jalon (S1) : **1 algorithme poussé** sur ta branche avant le __/__.

Bon courage !

---

## 🆘 Problèmes courants

| Problème | Solution |
|---|---|
| `remote origin already exists` | `git remote set-url origin <URL>` |
| `Authentication failed` | utilise un token comme mot de passe (étape 2) |
| `Permission denied (publickey)` | utilise l'URL HTTPS, ou configure une clé SSH |
| Un membre ne peut pas pousser | il n'a pas accepté l'invitation, ou il pousse sur `main` au lieu de `lotN` |
| La Pull Request modifie d'autres fichiers | demande au membre de les annuler : `git checkout origin/main -- <fichier>`, commit, push |
