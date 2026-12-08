# Flashcards : La chaîne de compilation

Source : [`chaine_compilation.md`](../chaine_compilation.md).

À ouvrir avec [.md flashcards](https://iannickgagnon.github.io/dot-md-flashcards/).

Les exemples utilisent les fichiers `main.c`, `calcul.h` et `calcul.c` du guide. `calcul.h` déclare `int carre(int x);`, `calcul.c` la définit, et `main.c` l'appelle avec `carre(VALEUR)` où `#define VALEUR 7`.

## Quelles sont les quatre étapes de la chaîne de compilation, dans l'ordre ?

1. **Préprocesseur** : `main.c` → `main.i`
2. **Compilateur** : `main.i` → `main.s` (assembleur)
3. **Assembleur** : `main.s` → `main.o` (code objet)
4. **Éditeur de liens** (*linker*) : `main.o` + `calcul.o` → `main.exe` / `main`

## `gcc` est-il un seul programme qui fait tout ?

Non. C'est un **chef d'orchestre** qui appelle d'autres outils dans le bon ordre. Les options `-E`, `-S` et `-c` lui disent simplement **où s'arrêter**.

## Quelle option arrête `gcc` après chaque étape ?

| Option | S'arrête après | Fichier produit |
|---|---|---|
| `-E` | le préprocesseur | `.i` |
| `-S` | la compilation | `.s` |
| `-c` | l'assemblage | `.o` |
| *(aucune)* | l'édition de liens | `.exe` / programme |

## Quelle commande lance seulement le préprocesseur sur `main.c` ?

```bash
gcc -E main.c -o main.i
```

## Que fait le préprocesseur ?

Il traite les lignes qui commencent par `#` et retire les commentaires. Il ne comprend pas le C : il fait seulement du **copier-coller** et du **remplacement de texte**.

- `#include` : copie le contenu du fichier.
- `#define` : remplace un nom par un texte.
- Commentaires : retirés.

## Avec `#define VALEUR 7`, que devient `carre(VALEUR)` dans `main.i` ?

```c
carre(7)
```

Le préprocesseur remplace le texte `VALEUR` par `7`.

## Pourquoi `main.i` fait-il plus de 1 500 lignes alors que `main.c` en fait 14 ?

Parce que `#include <stdio.h>` **copie** tout le contenu de `stdio.h` dans le fichier. Et `stdio.h` inclut lui-même d'autres en-têtes, qui en incluent d'autres.

## Que sont les lignes comme `# 3 "main.c" 2` dans `main.i` ?

Des **marqueurs de ligne** (*linemarkers*). Ils disent au compilateur de quel fichier et de quelle ligne vient le code qui suit.

Grâce à eux, une erreur est signalée à la bonne ligne de `main.c`, et non à la ligne 1 500 de `main.i`.

## Quelle est la forme d'un marqueur de ligne ?

```text
# <numéro de ligne> "<fichier>" <drapeaux>
```

Exemple : `# 3 "main.c" 2` → « la ligne qui suit est la ligne 3 de `main.c` ».

## Que signifient les drapeaux `1`, `2` et `3` d'un marqueur de ligne ?

| Drapeau | Sens |
|---|---|
| `1` | On **entre** dans un nouveau fichier (un `#include` vient d'être ouvert). |
| `2` | On **revient** au fichier précédent (l'`#include` est terminé). |
| `3` | Le fichier est un **en-tête système** : pas d'avertissements dedans. |

## Comment trouve-t-on le numéro d'origine d'une ligne de `main.i` ?

On repart du **dernier marqueur** au-dessus de la ligne : il donne le numéro de la ligne qui le suit. Ensuite, chaque ligne avance d'un numéro.

Les lignes vides peuvent être approximatives, mais **un marqueur fait toujours foi**.

## Pourquoi `main.i` contient-il des lignes vides là où il y avait un `#define` ou un commentaire ?

Le préprocesseur remplace ces lignes par des lignes vides pour **garder la numérotation** du fichier d'origine. Ainsi, `int main(void)` reste à la même ligne que dans `main.c`.

Quand le compte est décalé ou que trop de lignes sont sautées, il écrit plutôt un nouveau marqueur pour se recaler.

## Que représentent `<built-in>` et `<command-line>` au début de `main.i` ?

Des **pseudo-fichiers** :

- `<built-in>` : les macros que `gcc` définit lui-même (`__GNUC__`, `_WIN32`, `__x86_64__`…).
- `<command-line>` : les macros passées en ligne de commande avec `-D`.

## Quelle option masque les marqueurs de ligne dans `main.i` ?

`-P` :

```bash
gcc -E -P main.c -o main.i
```

## Quelle erreur est détectée par le préprocesseur ?

Un fichier `#include` **introuvable** :

```text
fatal error: calul.h: No such file or directory
```

## Quelle commande transforme `main.i` en assembleur ?

```bash
gcc -S -O0 main.i -o main.s
```

## Qu'est-ce que l'assembleur (le langage) ?

Un langage **proche du processeur** : chaque ligne correspond à peu près à une instruction machine. Le fichier `main.s` est encore du **texte lisible**.

## Dans `main.s`, que font `movl $7, %ecx` et `call carre` ?

- `movl $7, %ecx` : place la valeur `7` dans un **registre** (une petite case de mémoire dans le processeur) pour la passer à `carre`.
- `call carre` : appelle la fonction `carre`.

## Pourquoi l'assembleur produit n'est-il pas le même sur tous les ordinateurs ?

Il dépend du **processeur** et du **système**. Par exemple, un Mac avec puce Apple de la série M est en **ARM64** (`bl _carre`), alors qu'un PC Windows ou Linux est en **x86-64** (`call carre`).

## Quelle erreur est détectée par le compilateur (étape `-S`) ?

Les **erreurs de syntaxe et de type**, et les avertissements. Exemple avec un `;` oublié :

```text
error: expected ',' or ';' before 'printf'
```

## Quelle commande transforme `main.s` en fichier objet ?

```bash
gcc -c main.s -o main.o
```

## Qu'est-ce qu'un fichier objet (`.o`) ?

Le résultat de l'assembleur : du **code machine** (des octets que le processeur sait exécuter), pas encore un programme complet. Il est **illisible** dans un éditeur de texte.

## À quoi sert la commande `nm -g main.o` ?

Elle liste les **symboles globaux** du fichier objet : les noms de fonctions et de variables qu'il définit ou qu'il utilise.

Sans `-g`, `nm` affiche aussi des lignes internes comme `.text` ou `.data`.

## Dans la sortie de `nm`, que signifient `T` et `U` ?

| Lettre | Signification |
|---|---|
| `T` | Le code du symbole est **dans ce fichier** (section *text*, qui contient le code). |
| `U` | Le symbole est utilisé, mais son code est **ailleurs** (*undefined*). |

## Qu'affiche `nm -g main.o` pour notre exemple, et qu'est-ce que ça veut dire ?

```text
                 U __main
                 U carre
0000000000000000 T main
                 U printf
```

`main.o` **contient** `main`, mais il **ne sait pas où** se trouvent `carre` et `printf`.

## Qu'est-ce que le symbole `__main` dans `nm` sous Windows ?

Une petite fonction de démarrage ajoutée par le compilateur MinGW. On peut l'ignorer. Elle n'existe pas sous Linux ni macOS.

## Pourquoi les symboles commencent-ils par `_` sur macOS (`_main`, `_carre`) ?

C'est une convention du système : macOS ajoute un `_` devant les noms des symboles C.

## Que fait `gcc -c calcul.c -o calcul.o` ?

Les étapes **préprocesseur, compilation et assemblage** en une seule commande. Les fichiers `.i` et `.s` sont créés en mémoire, puis effacés.

## Quelle est la différence entre une déclaration et une définition de fonction ?

- **Déclaration** (`calcul.h`) : annonce que la fonction existe, avec ses paramètres et son type de retour. `int carre(int x);`
- **Définition** (`calcul.c`) : le **code** de la fonction. `int carre(int x) { return x * x; }`

## Pourquoi le code de `carre` n'apparaît-il pas dans `main.i` ?

Parce que `main.c` inclut seulement `calcul.h`, qui ne contient que la **déclaration**. Le préprocesseur copie uniquement les fichiers nommés dans un `#include`.

Le code de `carre` est dans `calcul.c`, compilé **séparément** en `calcul.o`. Les deux ne se rencontrent qu'à l'édition de liens.

## Comment le compilateur peut-il compiler `carre(7)` sans connaître le code de `carre` ?

La **déclaration** lui suffit pour vérifier l'appel : nombre d'arguments, types, type de retour. Il laisse un « trou » pour l'adresse de la fonction (le `U carre` de `nm`), que l'éditeur de liens comblera.

## Pourquoi ne faut-il pas écrire `#include "calcul.c"` ?

Le code de `carre` serait copié dans `main.c`. Si `calcul.c` est aussi compilé de son côté, l'éditeur de liens trouve `carre` **deux fois** :

```text
multiple definition of 'carre'
```

## Que fait l'éditeur de liens ?

Il rassemble les fichiers objets en **un seul programme**. Pour chaque symbole `U`, il cherche un fichier qui le définit (`T`), puis il remplit l'adresse manquante.

## Que se passe-t-il avec `gcc main.o -o main`, et pourquoi ?

Erreur d'édition de liens :

```text
undefined reference to `carre'
```

`main.o` utilise `carre` (`U`), mais aucun fichier fourni ne la définit. Il faut ajouter `calcul.o` :

```bash
gcc main.o calcul.o -o main
```

## Quelle erreur est détectée uniquement par l'éditeur de liens ?

Une **fonction introuvable** : `undefined reference to ...` (sur macOS : `Undefined symbols for architecture arm64`).

Le code C est correct, mais un fichier `.c` ou `.o` manque dans la commande.

## D'où vient le code de `printf`, puisqu'on ne l'a jamais écrit ?

De la **bibliothèque standard C**, que `gcc` ajoute **automatiquement** à l'édition de liens.

`stdio.h` ne contient que la **déclaration** de `printf`. La bibliothèque contient sa **définition**.

## Quelle est la bibliothèque standard C sur chaque système ?

| Système | Bibliothèque |
|---|---|
| Windows (MSYS2 UCRT64) | UCRT (*Universal C Runtime*) |
| macOS | `libSystem` |
| Linux | `glibc` |

## Sous Windows, quel fichier produit `gcc main.o calcul.o -o main` ?

`main.exe` : `gcc` ajoute automatiquement l'extension `.exe`.

## Comment lance-t-on le programme créé depuis le terminal ?

```bash
./main
```

Le `./` indique au terminal de chercher le programme dans le **dossier courant**. Cela fonctionne aussi dans PowerShell.

## Que montre `objdump -d -r main.o` à propos de l'appel à `carre` ?

```text
  12:	e8 00 00 00 00       	call   17 <main+0x17>
			13: IMAGE_REL_AMD64_REL32	carre
```

- `e8` est l'instruction `call`, suivie de **zéros** : l'adresse de `carre` n'est pas encore connue.
- La ligne en dessous est une **relocalisation** : une note qui dit à l'éditeur de liens de remplacer ces zéros par l'adresse de `carre`.

## Que font les options `-d` et `-r` de `objdump` ?

- `-d` : **désassemble**, c'est-à-dire traduit les octets en instructions lisibles.
- `-r` : affiche les **relocalisations**.

## Quelle commande unique fait toute la chaîne pour notre exemple, avec les options du cours ?

```bash
gcc -std=c17 -Wall -Wextra -g -O0 main.c calcul.c -o main
```

## À quoi sert l'option `-save-temps` ?

Elle **garde les fichiers intermédiaires** (`.i`, `.s`, `.o`) dans le dossier au lieu de les effacer.

## À quoi sert l'option `-v` de `gcc` ?

Elle affiche **chaque outil appelé** par `gcc`. Le `v` signifie *verbose* (bavard).

## Quels outils voit-on avec `gcc -v`, et à quelle étape correspond chacun ?

| Outil | Étape |
|---|---|
| `cc1` | Préprocesseur et compilateur |
| `as` | Assembleur |
| `collect2` / `ld` | Éditeur de liens |

Sur macOS, `clang -cc1` fait les trois premières étapes, puis `ld` fait l'édition de liens.

## Pourquoi <kbd>F5</kbd> échoue-t-il avec `undefined reference` dans un projet à plusieurs fichiers `.c` ?

La tâche **Compiler C** de `tasks.json` compile seulement le fichier ouvert (`${file}`). Les autres fichiers `.c` ne sont pas donnés à l'éditeur de liens.

## Quelle étape détecte quel type d'erreur ?

| Étape | Erreur typique |
|---|---|
| Préprocesseur | `No such file or directory` (`#include` introuvable) |
| Compilateur | Erreurs de syntaxe et de type, avertissements |
| Assembleur | Rares pour du code C |
| Éditeur de liens | `undefined reference` (fonction introuvable) |
