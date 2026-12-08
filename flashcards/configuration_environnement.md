# Flashcards : Configuration de l'environnement

Source : [`configuration_environnement.md`](../configuration_environnement.md).

À ouvrir avec [.md flashcards](https://iannickgagnon.github.io/dot-md-flashcards/).

## Quels sont les trois outils qui mènent du fichier `.c` à l'affichage de la mémoire ?

1. **Compilateur** (`gcc` ou `clang`) : transforme votre code en programme.
2. **Débogueur** (`gdb` ou `lldb`) : lance le programme et peut l'arrêter sur une ligne.
3. **Memory Inspector** : lit la mémoire du programme pendant qu'il est en pause.

## Quel compilateur et quel débogueur utilise-t-on sur chaque système ?

| | Windows | macOS | Linux |
|---|---|---|---|
| Compilateur | `gcc` (MSYS2) | `clang` (Xcode) | `gcc` |
| Débogueur | `gdb` (MSYS2) | `lldb` (Xcode) | `gdb` |

## Quelle est la différence entre GCC et Clang ?

Ce sont deux compilateurs **distincts** qui lisent du C ou du C++ et produisent un programme exécutable.

- **GCC** fait partie du projet **GNU**.
- **Clang** est le compilateur du projet **LLVM**.

Ils acceptent largement les mêmes langages et options, mais peuvent différer dans leurs extensions (ex. : fonctions imbriquées), leurs messages d'erreur et certains détails de compilation.

## Qu'est-ce que MSYS2 ?

Un environnement pour Windows qui fournit un **terminal de type Unix**, des outils de développement et un **gestionnaire de paquets** (`pacman`) qui permet d'installer un compilateur comme GCC.

## Parmi les versions de MSYS2 (MINGW64, CLANG64, CLANGARM64, UCRT64), laquelle utilise-t-on ?

**UCRT64**.

## Quelle commande installe `gcc` et `gdb` dans MSYS2 ?

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb
```

Appuyez sur <kbd>Entrée</kbd> pour accepter, puis sur <kbd>Y</kbd> pour confirmer.

## Qu'est-ce que le PATH ?

La **liste des dossiers** où le système cherche les programmes quand vous tapez une commande comme `gcc`.

## Quel dossier faut-il ajouter au PATH de Windows, et où le placer dans la liste ?

```text
C:\msys64\ucrt64\bin
```

Il faut le placer **tout en haut** de la liste (bouton **Monter**), puis **fermer et rouvrir** VS Code et les terminaux.

## Sous Windows, quel est le symptôme d'un conflit avec un autre compilateur déjà installé ?

La compilation échoue **sans message**, avec seulement `exit code 1`.

Cause : un autre compilateur (Strawberry Perl, Code::Blocks, un ancien MinGW…) passe avant MSYS2 dans le PATH.

Solution : placer `C:\msys64\ucrt64\bin` **au-dessus** des autres dans le PATH.

## Comment installe-t-on le compilateur et le débogueur sur macOS ?

Dans le **Terminal** :

```bash
xcode-select --install
```

Puis cliquez sur **Installer** dans la fenêtre qui s'ouvre. On obtient `clang` et `lldb`.

## Pourquoi n'utilise-t-on pas `gdb` sur macOS ?

Il ne fonctionne pas sur les Mac avec puce Apple de la série M. On utilise **`lldb`** à la place.

## Quelle commande installe le compilateur et le débogueur sur Ubuntu / Debian ?

```bash
sudo apt update
sudo apt install build-essential gdb
```

## Comment vérifier que le compilateur et le débogueur sont bien installés ?

Dans un **nouveau** terminal :

| Système | Commandes |
|---|---|
| Windows / Linux | `gcc --version` puis `gdb --version` |
| macOS | `clang --version` puis `lldb --version` |

Chaque commande doit afficher un numéro de version.

## Quelles sont les trois extensions VS Code à installer, et à quoi servent-elles ?

| Extension | Rôle | Systèmes |
|---|---|---|
| **C/C++** (Microsoft) | Coloration, autocomplétion, débogage | Tous |
| **Memory Inspector** (Eclipse CDT) | Afficher la mémoire du programme | Tous |
| **CDT GDB Debug Adapter** (Eclipse CDT) | Débogueur GDB qui marche bien avec Memory Inspector | Windows, Linux |

## Pourquoi installer l'extension **CDT GDB Debug Adapter** ?

Avec elle, on peut taper directement `&number` dans Memory Inspector.

Avec le débogueur de l'extension C/C++ seul, il faut copier l'adresse à la main (ex. `0x5ffeac`), comme sur macOS.

## Que faut-il faire après avoir installé des extensions VS Code ?

Recharger VS Code : palette de commandes (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>) → **Developer: Reload Window**.

## Quel est le rôle de `tasks.json` ?

Il dit à VS Code **comment compiler** (quel compilateur, quelles options, quel fichier produire).

## Quel est le rôle de `launch.json` ?

Il dit à VS Code **comment lancer le débogueur**.

## Où se trouvent `tasks.json` et `launch.json` ?

Dans un sous-dossier nommé **`.vscode`** à la racine du projet.

Le point au début du nom sert à cacher le dossier dans certains environnements et est utilisé par convention.

## Que fait l'option `-std=c17` ?

Elle indique d'utiliser la version **C17** du langage C.

## Que font les options `-Wall` et `-Wextra` ?

Elles affichent **plus d'avertissements** pour aider à trouver les erreurs.

Les options qui commencent par `W` activent ou désactivent des avertissements. Le `W` signifie *warning*.

## Que fait l'option `-g` ?

Elle ajoute les **informations pour le débogueur**. Elle est **obligatoire** pour déboguer.

## Que fait l'option `-O0` ?

Elle désactive les optimisations : les variables restent visibles dans le débogueur. Le `O` signifie *optimize*.

## Que fait l'option `-o` ?

Elle donne le **nom du programme créé**. Le `o` signifie *output*.

## Dans `tasks.json` sous Windows, à quoi sert le bloc `options.env` ?

Il met MSYS2 **en premier dans le PATH** pendant la compilation. Cela évite les conflits avec d'autres compilateurs installés.

## Dans `launch.json` sous Windows, à quoi sert `"gdbAsync": false` ?

Il rend GDB **plus stable** sous Windows.

## Comment place-t-on un point d'arrêt dans VS Code ?

On clique dans la **marge à gauche** du numéro de ligne. Un **point rouge** apparaît.

## Comment lance-t-on correctement le débogage d'un programme ?

1. Ouvrir le panneau **Exécuter et déboguer** (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd>).
2. Choisir la configuration **Déboguer C (…)** de votre système.
3. Cliquer dans l'onglet du fichier `.c`, puis appuyer sur <kbd>F5</kbd>.

## Pourquoi ne faut-il pas utiliser le bouton ▷ **Run C/C++ File** en haut à droite de l'éditeur ?

Il **ignore votre `launch.json`**. Il faut toujours passer par le panneau **Exécuter et déboguer** et <kbd>F5</kbd>.

## Que se passe-t-il si on lance le débogage sans point d'arrêt ?

Le programme se termine en une fraction de seconde. Le débogueur se ferme et Memory Inspector n'a plus rien à lire.

## Quand Memory Inspector fonctionne-t-il ?

**Seulement quand le programme est en pause** sur un point d'arrêt.

## Quelles sont les deux méthodes pour ouvrir Memory Inspector ?

- **Méthode A** : palette de commandes → **Memory: Show Memory Inspector**. Elle marche toujours.
- **Méthode B** : dans le panneau **Variables**, clic droit sur une variable → **Show in Memory Inspector**. Elle n'apparaît pas toujours : ça dépend du débogueur et du type de variable.

## Que met-on dans les champs **Address**, **Offset** et **Length** de Memory Inspector ?

| Champ | Quoi mettre | Exemple |
|---|---|---|
| **Address** | L'adresse de la variable | `&number` |
| **Offset** | Décalage à partir de l'adresse | `0` |
| **Length** | Nombre d'octets à afficher | `16` |

## Que met-on dans **Address** avec le débogueur C/C++ Microsoft (`cppdbg`, ou macOS) ?

1. Ajouter `&number` dans la fenêtre **Watch**.
2. Copier l'adresse affichée (ex. `0x5ffeac`).
3. La coller dans **Address**.

Avec **GDB + CDT** (Windows, Linux), on tape directement `&number`.

## Pourquoi faut-il récupérer l'adresse d'une variable après chaque <kbd>F5</kbd> ?

Parce que l'adresse **change à chaque lancement** du programme.

## Dans Memory Inspector, que montrent `array` et `&array[2]` comme adresse ?

- `array` : le début du tableau (un tableau est déjà une adresse).
- `&array[2]` : le 3ᵉ élément du tableau.

## Pourquoi `0x12345678` apparaît-il comme `78 56 34 12` en mémoire ?

L'ordinateur range les octets en **petit-boutiste** (*little-endian*) : l'octet **le moins important** est rangé **en premier**, à l'adresse la plus basse.

| Adresse | +0 | +1 | +2 | +3 |
|---|---|---|---|---|
| Octet | `78` | `56` | `34` | `12` |

## Que voit-on si **Length** est plus grand que la taille de la variable ?

Memory Inspector affiche aussi les octets **qui suivent**. Ils appartiennent à d'autres variables ou à du remplissage (*padding*).

Un `uint32_t` fait 4 octets : mettez `Length = 4` pour ne voir que lui.

## Que signifie **MAU** dans Memory Inspector, et quelle valeur garder ?

*Minimum Addressable Unit* : la plus petite case qui a une adresse. Sur un PC, c'est **1 octet**. On garde **Bytes per MAU = 1**.

## Quelle valeur de **MAUs per group** choisir selon le type de la variable ?

| Type | Taille | MAUs per group |
|---|---|---|
| `char` | 1 octet | `1` |
| `short` | 2 octets | `2` |
| `int`, `uint32_t`, `float` | 4 octets | `4` |
| `double`, `long long`, pointeur | 8 octets | `8` |

## Avec **MAUs per group = 4**, qu'affichent **Little Endian** et **Big Endian** pour `0x12345678` ?

- **Little Endian** : `12345678` (la valeur, facile à lire).
- **Big Endian** : `78563412` (l'ordre réel en mémoire).

## Que signifie `<optimized out>` à la place d'une variable dans le débogueur ?

Le programme a été compilé **avec optimisation**. Il faut vérifier que `-g` et `-O0` sont dans `tasks.json`.

## Que faire si le type `gdb` est inconnu dans `launch.json` ?

L'extension **CDT GDB Debug Adapter** n'est pas installée. Il faut l'installer, puis faire **Developer: Reload Window**.

## Que signifie « No available options » dans Memory Inspector ?

- Si le programme n'est **pas en pause** : attendez qu'il soit arrêté sur le point d'arrêt.
- Si c'est avec `&number` et le débogueur **C/C++ Microsoft** (`cppdbg`) : utilisez l'adresse en chiffres copiée depuis **Watch**, ou la configuration **GDB + Memory Inspector**.
