# Configuration de l'environnement

Ce guide explique comment installer tout ce qu'il faut pour écrire, compiler, déboguer un programme C et inspecter le contenu de la mémoire avec l'extension Memory Inspector.

Il couvre Windows, macOS et Linux.

## Table des matières

- [Configuration de l'environnement](#configuration-de-lenvironnement)
  - [Table des matières](#table-des-matières)
  - [Vue d'ensemble](#vue-densemble)
  - [Étape 1 : Installer VS Code](#étape-1--installer-vs-code)
    - [Windows](#windows)
    - [macOS](#macos)
    - [Linux](#linux)
  - [Étape 2 : Installer le compilateur et le débogueur](#étape-2--installer-le-compilateur-et-le-débogueur)
    - [Windows (avec MSYS2)](#windows-avec-msys2)
    - [macOS (avec les outils Xcode)](#macos-avec-les-outils-xcode)
    - [Linux](#linux-1)
    - [Vérifier l'installation](#vérifier-linstallation)
  - [Étape 3 : Installer les extensions VS Code](#étape-3--installer-les-extensions-vs-code)
  - [Étape 4 : Configurer le projet](#étape-4--configurer-le-projet)
    - [Que veulent dire les options de compilation ?](#que-veulent-dire-les-options-de-compilation-)
  - [Étape 5 : Tester avec un petit programme](#étape-5--tester-avec-un-petit-programme)
  - [Étape 6 : Utiliser Memory Inspector](#étape-6--utiliser-memory-inspector)
    - [Ouvrir Memory Inspector](#ouvrir-memory-inspector)
    - [Lire une variable](#lire-une-variable)
    - [Pourquoi `78 56 34 12` et pas `12 34 56 78` ?](#pourquoi-78-56-34-12-et-pas-12-34-56-78-)
    - [Regrouper les octets](#regrouper-les-octets)
  - [Dépannage](#dépannage)

---

## Vue d'ensemble

Voici le chemin que suit votre code, du fichier `.c` jusqu'à l'affichage de la mémoire :

```mermaid
flowchart LR
    A["main.c<br/>(votre code)"] -->|"compilateur<br/>gcc ou clang"| B["main.exe / main<br/>(programme)"]
    B -->|"débogueur<br/>gdb ou lldb"| C["Programme en pause<br/>sur un point d'arrêt"]
    C -->|"Memory Inspector"| D["Octets en mémoire<br/>78 56 34 12 ..."]
```

- **Compilateur**: Transforme votre code en programme.
- **Débogueur**: Lance le programme et peut l'arrêter sur une ligne.
- **Memory Inspector**: Lit la mémoire du programme pendant qu'il est en pause.

Ce que vous allez installer selon votre système :

| | Windows | macOS | Linux |
|---|---|---|---|
| Éditeur | VS Code | VS Code | VS Code |
| Compilateur | `gcc` (MSYS2) | `clang` (Xcode) | `gcc` |
| Débogueur | `gdb` (MSYS2) | `lldb` (Xcode) | `gdb` |
| Extensions | C/C++, Memory Inspector, CDT GDB | C/C++, Memory Inspector | C/C++, Memory Inspector, CDT GDB |

---

GCC et Clang sont deux compilateurs distincts : ils lisent du C ou du C++, vérifient le code et produisent un programme exécutable. GCC fait partie du projet GNU ([lien](https://www.gnu.org)); Clang est le compilateur du projet LLVM ([lien](https://llvm.org)). Ils prennent largement en charge les mêmes langages et options, mais peuvent différer dans leurs extensions (ex: fonctions imbriquées), leurs messages d’erreur et certains détails de compilation.

## Étape 1 : Installer VS Code

VS Code est l'éditeur où vous écrivez votre code.

### Windows

1. Allez sur <https://code.visualstudio.com/>.
2. Cliquez sur **Download for Windows**.
3. Lancez le fichier téléchargé.
4. Pendant l'installation, cochez **Ajouter à PATH** (c'est souvent coché par défaut).
5. Terminez l'installation, puis ouvrez VS Code.

### macOS

1. Allez sur <https://code.visualstudio.com/>.
2. Cliquez sur **Download for Mac**.
3. Ouvrez le fichier `.zip` téléchargé.
4. Glissez **Visual Studio Code** dans le dossier **Applications**.
5. Ouvrez VS Code depuis **Applications**.
6. Pour pouvoir taper `code` dans le Terminal : dans VS Code, ouvrez la palette de commandes (<kbd>Cmd</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>) et lancez **Shell Command: Install 'code' command in PATH**.

### Linux

**Ubuntu / Debian :**

1. Allez sur <https://code.visualstudio.com/>.
2. Téléchargez le fichier **.deb**.
3. Installez-le dans un terminal :

   ```bash
   sudo apt install ./code_*.deb
   ```

**Fedora :** téléchargez le fichier **.rpm** puis :

```bash
sudo dnf install ./code-*.rpm
```

> [!TIP]
> Pour vérifier que VS Code est bien installé, ouvrez un terminal et tapez `code --version`. Un numéro de version doit s'afficher.

---

## Étape 2 : Installer le compilateur et le débogueur

### Windows (avec MSYS2)

Sur Windows, on installe `gcc` et `gdb` avec **MSYS2** qui est un environnement qui fournit un terminal de type Unix. Ce dernier contient des outils de développement et un **gestionnaire de paquets** qui permet d'installer un compilateur comme GCC. Après l'installation, vous verrez plusieurs versions telles que MINGW64, CLANG64, CLANGARM64 et **UCRT64** qui est celle que l'on utilise.

1. Allez sur <https://www.msys2.org/> et téléchargez l'installateur.
2. Lancez-le et gardez le dossier proposé : `C:\msys64`.
3. À la fin, laissez cochée la case pour ouvrir MSYS2. Une fenêtre de terminal s'ouvre.
4. Dans cette fenêtre, installez le compilateur et le débogueur :

   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-gdb
   ```

   Appuyez sur <kbd>Entrée</kbd> pour accepter, puis sur <kbd>Y</kbd> pour confirmer.

5. Ajoutez le dossier des outils au **PATH** de Windows. Le PATH est la liste des dossiers où Windows cherche les programmes.
   1. Dans le menu Démarrer, cherchez **Modifier les variables d'environnement pour votre compte**.
   2. Sélectionnez la variable **Path**, puis cliquez sur **Modifier**.
   3. Cliquez sur **Nouveau** et ajoutez :

      ```text
      C:\msys64\ucrt64\bin
      ```

   4. Utilisez **Monter** pour placer cette ligne **tout en haut** de la liste.
   5. Cliquez sur **OK** dans toutes les fenêtres.

6. **Fermez et rouvrez** VS Code et vos terminaux pour que le changement soit pris en compte.

> [!WARNING]
> Si un autre compilateur est déjà installé (Strawberry Perl, Code::Blocks, un ancien MinGW…), il peut entrer en conflit avec MSYS2. Le symptôme : la compilation échoue sans message, avec seulement `exit code 1`. La solution : placer `C:\msys64\ucrt64\bin` **au-dessus** des autres dans le PATH.

### macOS (avec les outils Xcode)

Sur Mac, Apple fournit `clang` (compilateur) et `lldb` (débogueur).

1. Ouvrez l'application **Terminal**.
2. Tapez :

   ```bash
   xcode-select --install
   ```

3. Une fenêtre s'ouvre. Cliquez sur **Installer** et attendez la fin.

> [!NOTE]
> Sur Mac, on n'utilise pas `gdb`. Il ne fonctionne pas sur les Mac avec puce Apple de la série M. On utilise `lldb` à la place. Cela change un petit détail dans Memory Inspector (voir l'[étape 6](#étape-6--utiliser-memory-inspector)).

### Linux

Ouvrez un terminal et tapez la commande de votre distribution.

**Ubuntu / Debian :**

```bash
sudo apt update
sudo apt install build-essential gdb
```

**Fedora :**

```bash
sudo dnf install gcc gdb
```

**Arch Linux :**

```bash
sudo pacman -S gcc gdb
```

### Vérifier l'installation

Ouvrez un **nouveau** terminal et tapez :

| Système | Commandes |
|---|---|
| Windows / Linux | `gcc --version` puis `gdb --version` |
| macOS | `clang --version` puis `lldb --version` |

Chaque commande doit afficher un numéro de version. Si vous voyez « commande introuvable », revoyez l'étape du PATH (Windows) ou relancez l'installation.

---

## Étape 3 : Installer les extensions VS Code

Les extensions ajoutent des fonctions à VS Code.

1. Ouvrez VS Code.
2. Cliquez sur l'icône **Extensions** dans la barre de gauche (ou <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd>, <kbd>Cmd</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd> sur Mac).
3. Cherchez et installez chaque extension du tableau :

| Extension | Éditeur | À quoi elle sert | Windows | macOS | Linux |
|---|---|---|:---:|:---:|:---:|
| **C/C++** | Microsoft | Coloration, autocomplétion, débogage | ✅ | ✅ | ✅ |
| **Memory Inspector** | Eclipse CDT | Afficher la mémoire du programme | ✅ | ✅ | ✅ |
| **CDT GDB Debug Adapter Extension** | Eclipse CDT | Débogueur GDB qui marche bien avec Memory Inspector | ✅ | ❌ | ✅ |

Vous pouvez aussi les installer dans un terminal :

```bash
# Windows, Linux et macOS
code --install-extension ms-vscode.cpptools
code --install-extension eclipse-cdt.memory-inspector

# Windows et Linux seulement
code --install-extension eclipse-cdt.cdt-gdb-vscode 
```

4. Rechargez VS Code : Ouvrez la palette de commandes (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>) et cliquez sur **Developer: Reload Window**.

> [!TIP]
> Pourquoi l'extension **CDT GDB** ? Avec elle, on peut taper directement `&number` dans Memory Inspector. Avec le débogueur de l'extension C/C++ seul, il faut copier l'adresse à la main (ex. `0x5ffeac`) comme sur macOS.

---

## Étape 4 : Configurer le projet

1. Créez un dossier pour votre projet, par exemple `inf147_demo`.
2. Dans VS Code : **Fichier → Ouvrir le dossier…** et choisissez ce dossier.
3. Dans ce dossier, créez un sous-dossier nommé **`.vscode`** (avec le point au début). Le point au début sert à cacher le dossier dans certains espaces de travail et est utilisé par convention.
4. Dans `.vscode`, créez les deux fichiers de votre système : `tasks.json` et `launch.json`.

```mermaid
flowchart TD
    P["inf147_demo/"] --> V[".vscode/"]
    P --> M["main.c"]
    V --> T["tasks.json"]
    V --> L["launch.json"]
```

- `tasks.json` dit à VS Code **comment compiler**.
- `launch.json` dit à VS Code **comment lancer le débogueur**.



<details>
<summary><strong>Cliquez ici pour les configurations Windows</strong></summary>

**`.vscode/tasks.json`**

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Compiler C",
            "type": "process",
            "command": "C:/msys64/ucrt64/bin/gcc.exe",
            "options": {
                "env": {
                    "PATH": "C:\\msys64\\ucrt64\\bin;${env:PATH}"
                }
            },
            "args": [
                "-std=c17", "-Wall", "-Wextra", "-g", "-O0",
                "${file}",
                "-o", "${fileDirname}/${fileBasenameNoExtension}.exe"
            ],
            "group": { "kind": "build", "isDefault": true },
            "problemMatcher": ["$gcc"]
        }
    ]
}
```

**`.vscode/launch.json`**

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Déboguer C (GDB + Memory Inspector)",
            "type": "gdb",
            "request": "launch",
            "program": "${fileDirname}/${fileBasenameNoExtension}.exe",
            "cwd": "${workspaceFolder}",
            "gdb": "C:/msys64/ucrt64/bin/gdb.exe",
            "gdbAsync": false,
            "preLaunchTask": "Compiler C"
        },
        {
            "name": "Déboguer C (C/C++ Microsoft)",
            "type": "cppdbg",
            "request": "launch",
            "program": "${fileDirname}/${fileBasenameNoExtension}.exe",
            "cwd": "${workspaceFolder}",
            "MIMode": "gdb",
            "miDebuggerPath": "C:/msys64/ucrt64/bin/gdb.exe",
            "externalConsole": false,
            "preLaunchTask": "Compiler C"
        }
    ]
}
```

- Le bloc `options.env` met MSYS2 en premier dans le PATH pendant la compilation. Cela évite les conflits avec d'autres compilateurs.
- `"gdbAsync": false` rend GDB plus stable sous Windows.

</details>

<details>
<summary><strong>Cliquez ici pour les configurations macOS</strong></summary>

**`.vscode/tasks.json`**

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Compiler C",
            "type": "process",
            "command": "clang",
            "args": [
                "-std=c17", "-Wall", "-Wextra", "-g", "-O0",
                "${file}",
                "-o", "${fileDirname}/${fileBasenameNoExtension}"
            ],
            "group": { "kind": "build", "isDefault": true },
            "problemMatcher": ["$gcc"]
        }
    ]
}
```

**`.vscode/launch.json`**

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Déboguer C (LLDB)",
            "type": "cppdbg",
            "request": "launch",
            "program": "${fileDirname}/${fileBasenameNoExtension}",
            "cwd": "${workspaceFolder}",
            "MIMode": "lldb",
            "externalConsole": false,
            "preLaunchTask": "Compiler C"
        }
    ]
}
```

</details>

<details>
<summary><strong>Cliquez ici pour les configurations Linux</strong></summary>

**`.vscode/tasks.json`**

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Compiler C",
            "type": "process",
            "command": "gcc",
            "args": [
                "-std=c17", "-Wall", "-Wextra", "-g", "-O0",
                "${file}",
                "-o", "${fileDirname}/${fileBasenameNoExtension}"
            ],
            "group": { "kind": "build", "isDefault": true },
            "problemMatcher": ["$gcc"]
        }
    ]
}
```

**`.vscode/launch.json`**

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Déboguer C (GDB + Memory Inspector)",
            "type": "gdb",
            "request": "launch",
            "program": "${fileDirname}/${fileBasenameNoExtension}",
            "cwd": "${workspaceFolder}",
            "gdb": "gdb",
            "preLaunchTask": "Compiler C"
        },
        {
            "name": "Déboguer C (C/C++ Microsoft)",
            "type": "cppdbg",
            "request": "launch",
            "program": "${fileDirname}/${fileBasenameNoExtension}",
            "cwd": "${workspaceFolder}",
            "MIMode": "gdb",
            "miDebuggerPath": "/usr/bin/gdb",
            "externalConsole": false,
            "preLaunchTask": "Compiler C"
        }
    ]
}
```

</details>

### Que veulent dire les options de compilation ?

| Option | Explication simple |
|---|---|
| `-std=c17` | Utilise la version C17 du langage. |
| `-Wall`<br> `-Wextra` | Affiche plus d'avertissements pour trouver les erreurs. Les options qui commencent par `W` servent à activer ou désactiver des avertissements lors de la compilation du code. Le `W` signifie <em>warning</em>. |
| `-g` | Ajoute les informations pour le débogueur. **Obligatoire** pour déboguer. |
| `-O0` | Pas d'optimisation : les variables restent visibles dans le débogueur. Le `O` signifie <em>optimize</em>. |
| `-o` | Nom du programme créé. Le `o` signifie <em>output</em>. |

---

## Étape 5 : Tester avec un petit programme

1. Créez le fichier `main.c` dans votre dossier :

   ```c
   #include <stdio.h>
   #include <stdint.h>

   int main(void)
   {
       uint32_t number = 0x12345678;
       int array[] = {10, 20, 30, 40};

       printf("number = %u\n", number);   // <- point d'arrêt ici
       printf("array[0] = %d\n", array[0]);

       return 0;
   }
   ```

2. Placez un **point d'arrêt** : cliquez dans la marge à gauche du numéro de la ligne du premier `printf`. Un **point rouge** apparaît.
3. Ouvrez le panneau **Exécuter et déboguer** (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd>, <kbd>Cmd</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd> sur Mac).
4. En haut, choisissez la configuration **Déboguer C (…)** de votre système.
5. Cliquez dans l'onglet `main.c`, puis appuyez sur <kbd>F5</kbd>.
6. Le programme se compile, démarre, puis **s'arrête** sur la ligne du point d'arrêt (ligne surlignée en jaune).

> [!WARNING]
> N'utilisez pas le bouton ▷ **Run C/C++ File** / **Debug C/C++ File** en haut à droite de l'éditeur. Il ignore votre `launch.json`. Passez toujours par le panneau **Exécuter et déboguer** et <kbd>F5</kbd>.

> [!NOTE]
> Sans point d'arrêt, le programme se termine en une fraction de seconde. Le débogueur se ferme et Memory Inspector n'a plus rien à lire.

---

## Étape 6 : Utiliser Memory Inspector

> [!IMPORTANT]
> Memory Inspector fonctionne **seulement quand le programme est en pause** sur un point d'arrêt.

### Ouvrir Memory Inspector

Pendant que le programme est en pause, choisissez une méthode :

- **Méthode A** : palette de commandes (<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>) → **Memory: Show Memory Inspector**. Un onglet **Memory** s'ouvre.
- **Méthode B** : dans le panneau **Variables**, faites un clic droit sur une variable → **Show in Memory Inspector**.

> [!NOTE]
> Le clic droit (méthode B) n'apparaît pas toujours. Ça dépend du débogueur et du type de variable. La méthode A marche toujours.

### Lire une variable

Dans l'onglet **Memory**, remplissez les champs :

| Champ | Quoi mettre | Exemple |
|---|---|---|
| **Address** | L'adresse de la variable | `&number` |
| **Offset** | Décalage à partir de l'adresse | `0` |
| **Length** | Nombre d'octets à afficher | `16` |

Puis cliquez sur **Go**.

Ce qu'il faut écrire dans **Address** dépend du débogueur :

```mermaid
flowchart TD
    Q{"Quel débogueur ?"} -->|"GDB + CDT<br/>(Windows, Linux)"| A["Tapez directement<br/>#amp;number"]
    Q -->|"C/C++ Microsoft<br/>(macOS, ou cppdbg)"| B["1. Ajoutez #amp;number dans la fenêtre Watch"]
    B --> C["2. Copiez l'adresse affichée<br/>ex. 0x5ffeac"]
    C --> D["3. Collez 0x5ffeac<br/>dans Address"]
```

> [!NOTE]
> L'adresse change à chaque lancement du programme. Récupérez-la de nouveau après chaque <kbd>F5</kbd>.

Autres exemples à essayer :

| Address | Ce que vous voyez |
|---|---|
| `&number` | Les 4 octets de `number` |
| `array` | Le début du tableau (un tableau est déjà une adresse) |
| `&array[2]` | Le 3ᵉ élément du tableau |

### Pourquoi `78 56 34 12` et pas `12 34 56 78` ?

Votre ordinateur range les octets en **petit-boutiste** (*little-endian*) : l'octet **le moins important** est rangé **en premier**.

```mermaid
flowchart LR
    subgraph V["Valeur : 0x12345678"]
        direction LR
        v1["12"] --- v2["34"] --- v3["56"] --- v4["78"]
    end
    subgraph M["En mémoire (adresses croissantes →)"]
        direction LR
        m1["78<br/>+0"] --- m2["56<br/>+1"] --- m3["34<br/>+2"] --- m4["12<br/>+3"]
    end
    V -->|"petit-boutiste"| M
```

> [!NOTE]
> Dans les options (⚙️) de Memory Inspector, si le paramètre **Length** est plus grand que la taille de la variable, Memory Inspector affiche aussi les octets **qui suivent**. Ils appartiennent à d'autres variables ou à du remplissage (*padding*). Un `uint32_t` fait 4 octets : mettez `Length = 4` pour ne voir que lui.

### Regrouper les octets

Cliquez sur l'icône ⚙️ dans l'onglet **Memory** pour ouvrir les options d'affichage.

| Option | Explication simple |
|---|---|
| **Bytes per MAU** | MAU = *Minimum Addressable Unit*, la plus petite case qui a une adresse. Sur un PC, c'est **1 octet**. Conservez cette valeur.|
| **MAUs per group** | Nombre d'octets affichés ensemble. |
| **Endianness** | Ordre des octets **dans un groupe**. |

Choisissez **MAUs per group** selon le type de la variable :

| Type | Taille | MAUs per group |
|---|---|---|
| `char` | 1 octet | `1` |
| `short` | 2 octets | `2` |
| `int`, `uint32_t`, `float` | 4 octets | `4` |
| `double`, `long long`, pointeur | 8 octets | `8` |

Avec **MAUs per group = 4** :

- **Little Endian** affiche `12345678` (la valeur, facile à lire).
- **Big Endian** affiche `78563412` (l'ordre réel en mémoire).

Pour garder ces réglages par défaut, ajoutez-les dans vos paramètres VS Code (palette de commandes → **Preferences: Open User Settings (JSON)**) :

```json
"memory-inspector.groupings.MAUsPerGroup": 4,
"memory-inspector.endianness": "Little Endian"
```

---

## Dépannage

| Problème | Cause probable | Solution |
|---|---|---|
| `The preLaunchTask 'Compiler C' terminated with exit code 1` et le terminal dit `failed to launch` | **Windows** : un autre compilateur passe avant MSYS2 dans le PATH | Placez `C:\msys64\ucrt64\bin` en haut du PATH et gardez le bloc `options.env` dans `tasks.json`. Redémarrez VS Code. |
| `gcc` ou `gdb` : « commande introuvable » | Outil pas installé, ou PATH pas à jour | Refaites l'[étape 2](#étape-2--installer-le-compilateur-et-le-débogueur), puis fermez et rouvrez le terminal. |
| Le programme se termine tout de suite | Pas de point d'arrêt, ou bouton ▷ utilisé | Placez un point rouge et lancez avec <kbd>F5</kbd> depuis **Exécuter et déboguer**. |
| Memory Inspector affiche « No available options » | Programme pas en pause | Attendez que le programme soit arrêté sur le point d'arrêt. |
| « No available options » avec `&number` | Débogueur C/C++ Microsoft (`cppdbg`) | Utilisez l'adresse en chiffres copiée depuis **Watch**, ou la configuration **GDB + Memory Inspector**. |
| Le clic droit **Show in Memory Inspector** n'existe pas | Le débogueur ne fournit pas l'adresse de cette variable | Utilisez **Memory: Show Memory Inspector** dans la palette de commandes. |
| Le type `gdb` est inconnu dans `launch.json` | Extension CDT GDB pas installée | Installez **CDT GDB Debug Adapter Extension**, puis **Developer: Reload Window**. |
| Les variables affichent `<optimized out>` | Compilé avec optimisation | Vérifiez que `-g` et `-O0` sont dans `tasks.json`. |
