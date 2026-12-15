# La chaîne de compilation

Lorsque vous appuyez sur <kbd>F5</kbd> dans VS Code, votre fichier source (.c) est automatiquement transformé en un fichier exécutable, puis exécuté. Cette automatisation simplifie le travail du programmeur en lui évitant d'effectuer manuellement plusieurs opérations.

Cependant, elle masque aussi une partie importante du fonctionnement des outils de programmation. En réalité, la transformation d'un fichier source en un fichier exécutable se déroule en quatre étapes distinctes, faisant intervenir plusieurs outils, dont le compilateur n'est que l'un d'entre eux.

Dans ce guide, vous découvrirez chacune de ces étapes en les réalisant manuellement. **L'objectif est de comprendre ce qui se passe en arrière-plan lorsque VS Code construit votre programme.**

> [!NOTE]
> En génie électrique, vous serez amené(e)s à développer des logiciels qui interagissent avec le monde physique, par exemple pour lire les données d'un capteur de température, contrôler la vitesse d'un moteur ou piloter un circuit électronique.
>
> Dans ce type d'application, on travaille souvent très près du matériel, d'où l'expression « près du métal » (_close to the metal_). Il est donc important de comprendre comment votre code est traduit en instructions que le processeur peut exécuter et comment ces instructions utilisent les ressources matérielles à leur disposition.
>
> Cette compréhension vous permettra notamment de mieux évaluer les conséquences de vos choix de programmation sur le temps d'exécution de vos programmes et leur utilisation de la mémoire, deux aspects particulièrement importants lorsque les ressources matérielles sont limitées.

> [!IMPORTANT]
> Ce guide suppose que vous avez déjà installé un compilateur et un débogueur. Pour vérifier leur installation, ouvrez un terminal et exécutez, une à la fois, les commandes correspondant à votre système d'exploitation :
>
> | Windows et Linux | macOS |
> |---|---|
> | `gcc --version` | `clang --version` |
> | `gdb --version` | `lldb --version` |
>
> Si les outils sont correctement installés et accessibles depuis le terminal, ces commandes afficheront leur numéro de version. **Dans le cas contraire, consultez le guide d'installation prévu à cet effet avant de poursuivre.**

## Vue d'ensemble

Voici le chemin que suit votre code, du fichier `.c` jusqu'au programme :

```mermaid
flowchart LR
    A["main.c<br/>(votre code)"] -->|"préprocesseur<br/>gcc -E"| B["main.i<br/>(code C complet)"]
    B -->|"compilateur<br/>gcc -S"| C["main.s<br/>(assembleur)"]
    C -->|"assembleur<br/>gcc -c"| D["main.o<br/>(code objet)"]
    D -->|"éditeur de liens<br/>gcc"| E["main.exe / main<br/>(programme)"]
```

- **Préprocesseur**: Traite les lignes qui commencent par `#` (`#include`, `#define`…) et retire les commentaires.
- **Compilateur**: Traduit le C en **assembleur**, un langage proche du processeur.
- **Assembleur**: Traduit l'assembleur en **code machine** (des octets).
- **Éditeur de liens** (*linker*): Rassemble tous les morceaux de code machine en un seul programme.

Chaque étape lit le fichier produit par l'étape précédente :

| Étape | Option | Mnémonique | Entrée | Sortie | Lisible ? |
|---|---|---|---|---|:---:|
| Préprocesseur | `-E` | **e**xpand | `main.c` | `main.i` | ✅ |
| Compilateur | `-S` | a**s**semble | `main.i` | `main.s` | ✅ |
| Assembleur | `-c` | **c**ompile | `main.s` | `main.o` | ❌ |
| Éditeur de liens | *(aucune)* | - | `main.o` + `calcul.o` | `main.exe` / `main` | ❌ |

> [!NOTE]
> `gcc` n'est pas un seul programme. C'est un **chef d'orchestre** qui appelle d'autres outils dans le bon ordre. Les options `-E`, `-S` et `-c` lui disent simplement **où s'arrêter**.

---

## Étape 1 : Préparer les fichiers

1. Créez un dossier nommé `inf147_chaine`.
2. Dans VS Code : **Fichier → Ouvrir le dossier…** et choisissez ce dossier.
3. Créez les trois fichiers suivants.

```mermaid
flowchart TD
    P["inf147_chaine/"] --> M["main.c"]
    P --> H["calcul.h"]
    P --> C["calcul.c"]
```

**`calcul.h`** : annonce la fonction `carre` (sa **déclaration**).

```c
#ifndef CALCUL_H
#define CALCUL_H

int carre(int x);

#endif
```

**`calcul.c`** : contient le code de la fonction `carre` (sa **définition**).

```c
#include "calcul.h"

int carre(int x)
{
    return x * x;
}
```

**`main.c`** : utilise la fonction `carre`.

```c
#include <stdio.h>
#include "calcul.h"

#define VALEUR 7

int main(void)
{
    // Calcule le carré de VALEUR
    int resultat = carre(VALEUR);

    printf("%d x %d = %d\n", VALEUR, VALEUR, resultat);

    return 0;
}
```

Chaque élément de `main.c` a été choisi pour être visible à une étape précise :

| Élément | Visible à l'étape |
|---|---|
| Le commentaire `// Calcule…` | [Préprocesseur](#étape-2--lancer-le-préprocesseur) : il disparaît. |
| `#define VALEUR 7` | [Préprocesseur](#étape-2--lancer-le-préprocesseur) : `VALEUR` est remplacé par `7`. |
| `#include` | [Préprocesseur](#étape-2--lancer-le-préprocesseur) : le contenu des fichiers `.h` est copié. |
| L'appel à `carre` | [Éditeur de liens](#étape-5--faire-lédition-de-liens) : il faut trouver son code dans `calcul.o`. |
| L'appel à `printf` | [Éditeur de liens](#étape-5--faire-lédition-de-liens) : son code vient de la bibliothèque standard C. |

### Ouvrir un terminal

Toutes les commandes de ce guide se tapent dans un terminal ouvert **dans le dossier** `inf147_chaine`.

1. Dans VS Code, ouvrez le terminal intégré : menu **Terminal → Nouveau terminal** (ou <kbd>Ctrl</kbd>+<kbd>`</kbd>, aussi sur Mac).
2. Le terminal s'ouvre directement dans le dossier du projet.
3. Vérifiez que le compilateur répond :

   ```bash
   gcc --version
   ```

> [!NOTE]
> Sur macOS, `gcc` est un autre nom pour `clang`. Vous pouvez taper `gcc` ou `clang` : toutes les commandes de ce guide fonctionnent avec les deux.

---

## Étape 2 : Lancer le préprocesseur

Le préprocesseur prépare le code avant la vraie compilation. Il ne comprend pas le C : il fait seulement du **copier-coller** et du **remplacement de texte**.

```bash
gcc -E main.c -o main.i
```

| Option | Explication simple |
|---|---|
| `-E` | Arrête `gcc` **après le préprocesseur**. |
| `-o main.i` | Nom du fichier créé. Le `.i` est l'extension habituelle d'un fichier prétraité. |

Ouvrez `main.i` dans VS Code et allez **tout en bas** du fichier (<kbd>Ctrl</kbd>+<kbd>End</kbd>, <kbd>Cmd</kbd>+<kbd>↓</kbd> sur Mac).

### Ce qui a changé

Vous devriez voir ceci à la fin du fichier :

```c
int main(void)
{

    int resultat = carre(7);

    printf("%d x %d = %d\n", 7, 7, resultat);

    return 0;
}
```

| Avant (`main.c`) | Après (`main.i`) | Pourquoi |
|---|---|---|
| `// Calcule le carré de VALEUR` | *(ligne vide)* | Les commentaires sont retirés. |
| `carre(VALEUR)` | `carre(7)` | `#define` remplace le texte `VALEUR` par `7`. |
| `#include <stdio.h>` | Des centaines de lignes | Le contenu de `stdio.h` est **copié** dans le fichier. |
| `#include "calcul.h"` | `int carre(int x);` | Le contenu de `calcul.h` est **copié** dans le fichier. |

Remontez maintenant au début du fichier. `main.c` fait 14 lignes, mais `main.i` en fait **plus de 1 500** sous Windows. Presque tout vient de `stdio.h`. Vous y trouverez entre autres la déclaration de `printf`.

> [!TIP]
> Les lignes qui ressemblent à `# 3 "main.c" 2` sont des **repères** pour le compilateur : elles lui disent de quel fichier et de quelle ligne vient le code. C'est grâce à elles que les messages d'erreur indiquent la bonne ligne de `main.c`. Pour les masquer, ajoutez l'option `-P` : `gcc -E -P main.c -o main.i`.

> [!NOTE]
> **À essayer :** dans `main.c`, remplacez `"calcul.h"` par `"calul.h"`, puis relancez la commande. Le préprocesseur s'arrête avec `fatal error: calul.h: No such file or directory`. Ce type d'erreur est détecté **à cette étape**. Remettez ensuite le bon nom.

---

## Étape 3 : Compiler en assembleur

Le compilateur lit le code C complet (`main.i`), vérifie qu'il respecte les règles du langage, puis le traduit en **assembleur**.

```bash
gcc -S -O0 main.i -o main.s
```

| Option | Explication simple |
|---|---|
| `-S` | Arrête `gcc` **après la compilation**. Le résultat est un fichier texte en assembleur. Le `.s` est l'extension habituelle d'un fichier en assembleur. |
| `-O0` | Pas d'optimisation : l'assembleur reste proche de votre code C. |

### Lire le fichier `main.s`

Ouvrez `main.s` dans VS Code. Ne cherchez pas à tout comprendre : repérez seulement la partie qui commence par `main:`. Voici ce qu'on obtient sous Windows :

```asm
main:
	pushq	%rbp
	...
	call	__main
	movl	$7, %ecx
	call	carre
	movl	%eax, -4(%rbp)
	...
	leaq	.LC0(%rip), %rax
	movq	%rax, %rcx
	call	printf
	movl	$0, %eax
	...
	ret
```

| Ligne | Ce qu'elle fait |
|---|---|
| `main:` | Une **étiquette** : le début de la fonction `main`. |
| `movl $7, %ecx` | Place la valeur `7` dans un **registre** (une petite case de mémoire dans le processeur) pour la passer à `carre`. |
| `call carre` | Appelle la fonction `carre`. |
| `call printf` | Appelle la fonction `printf`. |
| `movl $0, %eax` | Prépare la valeur de retour `0` (le `return 0;`). |
| `ret` | Quitte la fonction `main`. |

Le texte `"%d x %d = %d\n"` se trouve plus haut dans le fichier, sous l'étiquette `.LC0`.

> [!NOTE]
> L'assembleur dépend du **processeur** et du **système**. Sur Linux, les lignes qui commencent par `.seh_` et l'appel à `__main` n'apparaissent pas. Sur un Mac avec puce Apple de la série M, le processeur est ARM64 : les instructions sont différentes (par exemple `bl _carre` au lieu de `call carre`). L'idée reste la même.

> [!NOTE]
> **À essayer :** dans `main.c`, retirez le `;` à la fin de la ligne `int resultat = carre(VALEUR);`, puis lancez `gcc -S main.c`. Le compilateur affiche `error: expected ',' or ';' before 'printf'`. Les erreurs de syntaxe sont détectées **à cette étape**. Remettez ensuite le `;`.

---

## Étape 4 : Assembler en code objet

L'assembleur traduit chaque instruction en **code machine**, c'est-à-dire en octets que le processeur sait exécuter. Le résultat est un **fichier objet** (*object file*).

```bash
gcc -c main.s -o main.o
```

| Option | Explication simple |
|---|---|
| `-c` | Arrête `gcc` **avant l'édition de liens**. Le `c` signifie <em>compile</em>. Le `.o` vient de *object*. |

Essayez d'ouvrir `main.o` dans VS Code : il est **illisible**. Ce n'est plus du texte, ce sont des octets.

### Lire les symboles avec `nm`

L'outil `nm` liste les **symboles** d'un fichier objet : les noms de fonctions et de variables qu'il définit ou qu'il utilise.

```bash
nm -g main.o
```

Résultat sous Windows :

```text
                 U __main
                 U carre
0000000000000000 T main
                 U printf
```

| Lettre | Signification | Exemple |
|---|---|---|
| `T` | Le code de ce symbole est **dans ce fichier** (le `T` vient de la section *text*, qui contient le code). | `main` |
| `U` | Le symbole est utilisé, mais son code est **ailleurs** (*undefined*). | `carre`, `printf` |

`main.o` sait donc qu'il doit appeler `carre` et `printf`, mais il **ne sait pas où** elles se trouvent. C'est le travail de l'étape suivante.

| Option | Explication simple |
|---|---|
| `-g` | Affiche seulement les symboles **globaux**, visibles par les autres fichiers. Sans cette option, `nm` affiche aussi des lignes internes comme `.text` ou `.data`. |

> [!NOTE]
> Le symbole `__main` n'existe que sous Windows. C'est une petite fonction de démarrage ajoutée par le compilateur. Vous pouvez l'ignorer. Sur macOS, les noms commencent par un `_` : `_main`, `_carre`, `_printf`.

### Compiler `calcul.c`

Il faut aussi un fichier objet pour `calcul.c`. Cette fois, on fait les étapes 2, 3 et 4 **en une seule commande** :

```bash
gcc -c calcul.c -o calcul.o
```

Sans `-E` ni `-S`, l'option `-c` fait tout le travail jusqu'au fichier objet : le préprocesseur, la compilation et l'assemblage. Les fichiers `.i` et `.s` sont créés en mémoire, puis effacés.

Vérifiez les symboles :

```bash
nm -g calcul.o
```

```text
0000000000000000 T carre
```

`calcul.o` **contient** le code de `carre` (`T`). C'est exactement ce qui manque à `main.o` (`U carre`).

<details>
<summary><strong>Pour aller plus loin : voir le code machine avec <code>objdump</code></strong></summary>

L'outil `objdump` affiche le code machine (les octets) à côté de l'assembleur :

```bash
objdump -d -r main.o
```

Extrait sous Windows :

```text
   d:	b9 07 00 00 00       	mov    $0x7,%ecx
  12:	e8 00 00 00 00       	call   17 <main+0x17>
			13: IMAGE_REL_AMD64_REL32	carre
```

- `b9 07 00 00 00` : les octets de l'instruction `mov $0x7,%ecx`. On reconnaît la valeur `07`, rangée en **petit-boutiste** (voir [Memory Inspector](configuration_environnement.md#pourquoi-78-56-34-12-et-pas-12-34-56-78-)).
- `e8 00 00 00 00` : l'instruction `call`. L'adresse de `carre` est remplacée par des **zéros**, car elle n'est pas encore connue.
- La ligne en dessous est une **relocalisation** (*relocation*) : une note qui dit à l'éditeur de liens « remplace ces zéros par l'adresse de `carre` ».

| Option | Explication simple |
|---|---|
| `-d` | Désassemble : traduit les octets en instructions lisibles. Le `d` signifie <em>disassemble</em>. |
| `-r` | Affiche les relocalisations. Le `r` signifie <em>relocation</em>. |

</details>

---

## Étape 5 : Faire l'édition de liens

L'éditeur de liens (*linker*) rassemble les fichiers objets en un seul programme. Pour chaque symbole `U`, il cherche un fichier qui le définit (`T`), puis il remplit l'adresse manquante.

Commencez par une erreur volontaire : donnez-lui **seulement** `main.o`.

```bash
gcc main.o -o main
```

```text
ld.exe: main.o:main.c:(.text+0x13): undefined reference to `carre'
collect2.exe: error: ld returned 1 exit status
```

L'éditeur de liens (`ld`) cherche le code de `carre` et ne le trouve nulle part. Le code C était pourtant correct : cette erreur n'apparaît **qu'à cette étape**.

Donnez-lui maintenant les deux fichiers objets :

```bash
gcc main.o calcul.o -o main
```

Puis lancez le programme :

```bash
./main
```

```text
7 x 7 = 49
```

| Option | Explication simple |
|---|---|
| *(aucune)* | Sans `-E`, `-S` ni `-c`, `gcc` va **jusqu'au bout** et fait l'édition de liens. |
| `-o main` | Nom du programme créé. Sous Windows, `gcc` ajoute automatiquement `.exe` : le fichier s'appelle `main.exe`. |

```mermaid
flowchart LR
    M["main.o<br/>T main<br/>U carre<br/>U printf"] --> L{"éditeur<br/>de liens"}
    C["calcul.o<br/>T carre"] --> L
    S["bibliothèque C<br/>T printf"] --> L
    L --> E["main.exe / main<br/>(tous les U sont résolus)"]
```

> [!NOTE]
> Sur macOS, le message d'erreur est différent mais veut dire la même chose : `Undefined symbols for architecture arm64: "_carre", referenced from: _main in main.o`.

### D'où vient `printf` ?

Vous n'avez jamais écrit le code de `printf`, et pourtant l'éditeur de liens ne s'en plaint pas. Son code se trouve dans la **bibliothèque standard C**, que `gcc` ajoute **automatiquement** à l'édition de liens.

Rappel :

- `stdio.h` contient seulement la **déclaration** de `printf`. Il dit au compilateur comment l'appeler.
- La bibliothèque standard contient la **définition** de `printf`, c'est-à-dire son code machine.

C'est la même séparation que pour `calcul.h` (déclaration) et `calcul.c` (définition).

| Système | Bibliothèque standard C |
|---|---|
| Windows (MSYS2 UCRT64) | UCRT (*Universal C Runtime*) de Microsoft |
| macOS | `libSystem` d'Apple |
| Linux | `glibc` du projet GNU |

---

## Étape 6 : Tout faire en une seule commande

En pratique, on ne fait jamais ces étapes à la main. Une seule commande suffit :

```bash
gcc -std=c17 -Wall -Wextra -g -O0 main.c calcul.c -o main
```

C'est ce que fait la tâche **Compiler C** de votre `tasks.json` (voir l'[étape 4 de la configuration](configuration_environnement.md#étape-4--configurer-le-projet)). Les options `-std=c17`, `-Wall`, `-Wextra` et `-g` y sont expliquées.

Deux options permettent de voir ce que `gcc` fait en coulisses :

| Option | Explication simple |
|---|---|
| `-save-temps` | Garde les fichiers intermédiaires (`.i`, `.s`, `.o`) dans le dossier au lieu de les effacer. Leur nom peut varier selon la version de `gcc`. |
| `-v` | Affiche chaque outil appelé par `gcc`. Le `v` signifie <em>verbose</em> (bavard). |

Avec `-v`, vous retrouverez dans le texte affiché les outils de chaque étape :

| Outil | Étape |
|---|---|
| `cc1` | Préprocesseur et compilateur (C → assembleur) |
| `as` | Assembleur (assembleur → code objet) |
| `collect2` / `ld` | Éditeur de liens |

> [!NOTE]
> Sur macOS, `clang` fait le préprocesseur, la compilation et l'assemblage lui-même : vous verrez `clang -cc1`, puis `ld` pour l'édition de liens.

> [!WARNING]
> La tâche **Compiler C** de `tasks.json` compile seulement le fichier ouvert (`${file}`). Avec un projet de plusieurs fichiers `.c` comme celui-ci, <kbd>F5</kbd> échoue avec `undefined reference to 'carre'`, pour la raison vue à l'[étape 5](#étape-5--faire-lédition-de-liens).

---

## Résumé

| Étape | Commande | Fichier produit | Erreurs détectées à cette étape |
|---|---|---|---|
| Préprocesseur | `gcc -E main.c -o main.i` | `main.i` | Fichier `#include` introuvable |
| Compilateur | `gcc -S main.i -o main.s` | `main.s` | Erreurs de syntaxe et de type, avertissements |
| Assembleur | `gcc -c main.s -o main.o` | `main.o` | Rares pour du code C |
| Éditeur de liens | `gcc main.o calcul.o -o main` | `main.exe` / `main` | Fonction introuvable (`undefined reference`) |

> [!TIP]
> Savoir **à quelle étape** une erreur apparaît aide à la corriger. `No such file or directory` vient du préprocesseur : vérifiez le nom du fichier `.h`. `undefined reference` vient de l'éditeur de liens : le code C est correct, mais un fichier `.c` (ou `.o`) manque dans la commande.

---

## Dépannage

| Problème | Cause probable | Solution |
|---|---|---|
| `gcc` : « commande introuvable » | Compilateur pas installé, ou PATH pas à jour | Refaites l'[étape 2 de la configuration](configuration_environnement.md#étape-2--installer-le-compilateur-et-le-débogueur), puis fermez et rouvrez VS Code. |
| `fatal error: calcul.h: No such file or directory` | Le fichier `.h` n'est pas dans le dossier, ou son nom est mal écrit | Vérifiez que `calcul.h` est à côté de `main.c` et que le terminal est ouvert dans ce dossier. |
| `undefined reference to 'carre'` | `calcul.o` (ou `calcul.c`) manque dans la commande | Ajoutez-le : `gcc main.o calcul.o -o main`. |
| `Undefined symbols for architecture arm64` | **macOS** : même cause que `undefined reference` | Même solution. |
| `nm` ou `objdump` : « commande introuvable » | Outils pas installés (Linux) | Installez `binutils` : `sudo apt install binutils` (Ubuntu / Debian). Sous Windows et macOS, ils sont installés avec le compilateur. |
| `main` : « commande introuvable » en lançant le programme | Le terminal ne cherche pas dans le dossier courant | Tapez `./main` (avec `./` au début). |
| **Windows** : les messages mentionnent `Strawberry`, `CodeBlocks` ou un autre dossier que `msys64` | Un autre `gcc` passe avant MSYS2 dans le PATH | Placez `C:\msys64\ucrt64\bin` en haut du PATH (voir l'[avertissement de la configuration](configuration_environnement.md#windows-avec-msys2)). Vérifiez avec `Get-Command gcc` dans PowerShell. |
