# INF147 — Notes du cours 1

**Table des matières**

- [INF147 — Notes du cours 1](#inf147--notes-du-cours-1)
  - [1. Variables et mémoire](#1-variables-et-mémoire)
    - [1.1 Nom, valeur, type et adresse](#11-nom-valeur-type-et-adresse)
    - [1.2 Déclaration, initialisation et affectation](#12-déclaration-initialisation-et-affectation)
    - [1.3 Identificateurs et noms réservés](#13-identificateurs-et-noms-réservés)
      - [1.3.1 Mots-clés](#131-mots-clés)
      - [1.3.2 Noms réservés](#132-noms-réservés)
    - [1.4 Lecture d'une variable non initialisée](#14-lecture-dune-variable-non-initialisée)
  - [2. Types et représentation](#2-types-et-représentation)
    - [2.1 Qu'est-ce qu'un type ?](#21-quest-ce-quun-type-)
    - [2.2 Classification](#22-classification)
    - [2.3 Types arithmétiques](#23-types-arithmétiques)
      - [2.3.1 Types entiers](#231-types-entiers)
      - [2.3.2 Suffixes des constantes entières](#232-suffixes-des-constantes-entières)
      - [2.3.3 Type caractère](#233-type-caractère)
      - [2.3.4 Séquences d'échappement](#234-séquences-déchappement)
      - [2.3.5 Type booléen](#235-type-booléen)
      - [2.3.6 Types à virgule flottante](#236-types-à-virgule-flottante)
        - [2.3.6.1 Suffixes des constantes à virgule flottante](#2361-suffixes-des-constantes-à-virgule-flottante)
        - [2.3.6.2 Erreurs de représentation](#2362-erreurs-de-représentation)
    - [2.4 Comment choisir un type ?](#24-comment-choisir-un-type-)
    - [2.5 Représentation des types en mémoire](#25-représentation-des-types-en-mémoire)
      - [2.5.1 Taille des types](#251-taille-des-types)
  - [3. Expressions et conversions](#3-expressions-et-conversions)
    - [3.1 Comment déterminer le résultat d’une expression ?](#31-comment-déterminer-le-résultat-dune-expression)
    - [3.2 À quel moment une conversion intervient-elle ?](#32-à-quel-moment-une-conversion-intervient-elle)
    - [3.3 Pourquoi le type de destination ne protège-t-il pas du dépassement ?](#33-pourquoi-le-type-de-destination-ne-protège-t-il-pas-du-dépassement)
    - [3.4 Pour aller plus loin — Petits entiers et mélanges de signes](#34-pour-aller-plus-loin--petits-entiers-et-mélanges-de-signes)
  - [4. Affichage et valeurs de retour](#4-affichage-et-valeurs-de-retour)
  - [5. Constantes et prétraitement](#5-constantes-et-prétraitement)
  - [6. Fonctions et modules](#6-fonctions-et-modules)
    - [6.1 Le contrat d’une fonction](#61-le-contrat-dune-fonction)
    - [6.2 Exemple complet en trois fichiers](#62-exemple-complet-en-trois-fichiers)
    - [6.3 Que se passe-t-il à l’appel ?](#63-que-se-passe-t-il-à-lappel)
  - [7. Compilation et diagnostic](#7-compilation-et-diagnostic)
    - [7.1 Du texte à l’exécutable](#71-du-texte-à-lexécutable)
    - [7.2 Que contient chaque fichier intermédiaire ?](#72-que-contient-chaque-fichier-intermédiaire)
    - [7.3 Où chercher lorsqu’un programme échoue ?](#73-où-chercher-lorsquun-programme-échoue)
    - [7.4 Comment lire un arrêt dans le débogueur ?](#74-comment-lire-un-arrêt-dans-le-débogueur)
  - [8. Exercices de compréhension](#8-exercices-de-compréhension)
    - [8.1 Lire la mémoire](#81-lire-la-mémoire)
    - [8.2 Retrouver la fraction perdue](#82-retrouver-la-fraction-perdue)
    - [8.3 Choisir des données de test](#83-choisir-des-données-de-test)
    - [8.4 Prévoir un dépassement](#84-prévoir-un-dépassement)
    - [8.5 Distinguer substitution et calcul](#85-distinguer-substitution-et-calcul)
    - [8.6 Raisonner sur un appel](#86-raisonner-sur-un-appel)
    - [8.7 Localiser une erreur de construction](#87-localiser-une-erreur-de-construction)
    - [8.8 Concevoir une fonction moyenne](#88-concevoir-une-fonction-moyenne)
  - [Corrigé raisonné](#corrigé-raisonné)
  - [Repères dans la norme C17](#repères-dans-la-norme-c17)

<a id="variables"></a>

## 1. Variables et mémoire

### 1.1 Nom, valeur, type et adresse

Une **variable** est une région de stockage possédant un **nom** pouvant contenir une **valeur**. Le nom permet de désigner cet objet dans le programme, tandis que le **type** détermine la nature des valeurs qu'il peut représenter. Son **adresse** indique l'emplacement qu'il occupe en mémoire.

De manière générale, nous avons :

```text
identificateur = valeur;
```

À titre d'illustration, considérez la déclaration d'une variable nommée `temp_celsius`, de type `int`, initialisée à la valeur `-4` :

```c
int temp_celsius = -4;
```

| Notion | Dans cet exemple | Ce qu’elle indique |
|---|---|---|
| Identificateur | `temp_celsius` | Le nom employé dans le code. |
| Type | `int` | Les valeurs possibles et les règles de calcul. |
| Valeur | `-4` | Le contenu de la variable. |
| Adresse | `&temp_celsius` | L’emplacement de l’objet. |

### 1.2 Déclaration, initialisation et affectation

Une **déclaration** introduit un nom et précise son type. Une **définition** réserve un espace de stockage. Une **initialisation** donne à l'objet sa valeur initiale, tandis qu'une **affectation** modifie sa valeur.

Dans l'exemple précédent, la variable `temp_celsius` est **déclarée** de type entier (`int`) et **initialisée** à `-4`. Son identificateur indique qu'elle représente une température exprimée en degrés Celsius.

En C, chaque déclaration et chaque instruction se termine par un **point-virgule** (`;`) :

```c
int temp_celsius = -4;   // Déclaration avec initialisation
temp_celsius = 12;       // Affectation
```

Le **point-virgule** est nécessaire parce que le compilateur **ignore les espaces et les retours à la ligne** : pour lui, le code est une suite continue de symboles. La fin d'une ligne ne marque donc pas la fin d'une instruction. C'est le point-virgule qui joue ce rôle de **terminateur**. Par conséquent, une instruction peut s'étendre sur plusieurs lignes, et plusieurs instructions peuvent tenir sur une seule ligne (ce qui est toutefois **à éviter**) :

```c
int distance_m =
    150;                  // Une seule instruction sur deux lignes
int a = 1; int b = 2;     // Deux instructions sur une ligne
```

> [!ERROR]
> Lorsqu'un point-virgule manque, le compilateur ne s'en aperçoit souvent qu'en lisant le symbole suivant. L'erreur est alors signalée **à la ligne suivante**. Pensez à examiner la ligne qui précède celle indiquée dans le message d'erreur.

> [!IMPORTANT]
> Dans le cadre de ce cours, les règles de nommage suivantes doivent être respectées :
>
> - Les noms de variables sont **descriptifs**.
> - Les noms de variables sont écrits en **snake_case** : lettres minuscules et mots séparés par des traits de soulignement (`_`).
> - Lorsqu'une variable représente une grandeur physique, son unité est indiquée en **suffixe** (p. ex. `temp_celsius`, `distance_m`, `vitesse_ms`).

### 1.3 Identificateurs et noms réservés

Un **identificateur** est un nom choisi par le programmeur pour désigner une variable, une fonction, un type ou une macro. En C, il doit respecter les règles suivantes :

- Il est composé uniquement de **lettres** non accentuées (`a` à `z`, `A` à `Z`), de **chiffres** (`0` à `9`) et du **trait de soulignement** (`_`).
- Il ne commence **jamais par un chiffre**.
- Il ne contient ni espace, ni trait d'union (`-`), ni autre symbole.
- Il ne peut pas être un **mot-clé** du langage.
- Il est **sensible à la casse** : une majuscule et une minuscule sont des caractères différents.

Ainsi, `vitesse`, `Vitesse` et `VITESSE` sont trois identificateurs distincts. Le code suivant déclare donc deux variables indépendantes :

```c
int compteur = 2;
int Compteur = 3;   // Variable distincte de compteur
```

Une faute de casse produit une erreur de compilation si le nom mal écrit n'existe pas, ou un comportement inattendu s'il désigne une autre variable. C'est une raison de plus pour respecter systématiquement le **snake_case** en minuscules.

La sensibilité à la casse s'applique aussi aux mots-clés : `int` est réservé, mais `Int` ne l'est pas. Un tel nom est toutefois à proscrire, car il prête à confusion.

La norme garantit qu'au moins les 63 premiers caractères d'un identificateur sont significatifs, ce qui laisse amplement de place pour des noms descriptifs.

| Identificateur | Valide ? | Raison |
|---|---|---|
| `distance_m` | Oui | Lettres et trait de soulignement. |
| `capteur2` | Oui | Un chiffre est permis après le premier caractère. |
| `2e_capteur` | Non | Commence par un chiffre. |
| `temp-celsius` | Non | Le `-` est interprété comme une soustraction. |
| `vitesse max` | Non | Contient une espace. |
| `température` | À éviter | Les caractères accentués ne sont pas portables. |
| `int` | Non | Mot-clé du langage. |
| `Int` | À éviter | Valide, car différent de `int`, mais source de confusion. |

#### 1.3.1 Mots-clés

Les **mots-clés** ont un sens fixé par le langage et ne peuvent pas servir d'identificateurs. La norme C17 en définit 44 :

```text
auto       break      case       char       const      continue
default    do         double     else       enum       extern
float      for        goto       if         inline     int
long       register   restrict   return     short      signed
sizeof     static     struct     switch     typedef    union
unsigned   void       volatile   while
_Alignas   _Alignof   _Atomic    _Bool      _Complex   _Generic
_Imaginary _Noreturn  _Static_assert        _Thread_local
```

> [!NOTE]
> En C17, `bool`, `true` et `false` ne sont pas des mots-clés : ce sont des macros définies dans `<stdbool.h>` (voir la section 2.3.5). Elles doivent tout de même être traitées comme des noms réservés.

#### 1.3.2 Noms réservés

Certains identificateurs ne sont pas des mots-clés, mais sont **réservés** à l'implémentation (compilateur et bibliothèque standard). Les utiliser produit un **comportement indéfini**, même si le programme semble compiler correctement.

| Forme | Exemple | Réservé |
|---|---|---|
| Commence par `_` suivi d'une majuscule | `_Valeur` | Partout. |
| Commence par deux `_` | `__compteur` | Partout. |
| Commence par `_` | `_total` | Au niveau du fichier (hors des fonctions). |
| Nom de la bibliothèque standard | `printf`, `sqrt`, `INT_MAX` | Lorsque l'en-tête correspondant est inclus, et toujours pour les fonctions. |

La norme réserve aussi des préfixes pour de futures extensions de la bibliothèque, notamment `is` et `to` suivis d'une minuscule, `str`, `mem` et `wcs` suivis d'une minuscule, ainsi que `E` suivi d'un chiffre ou d'une majuscule.

> [!IMPORTANT]
> Dans le cadre de ce cours, aucun identificateur ne doit commencer par un trait de soulignement ni reprendre le nom d'un élément de la bibliothèque standard.

### 1.4 Lecture d'une variable non initialisée

En C, une variable peut être déclarée sans être initialisée :

```c
int temp_celsius;
```

Une variable locale non initialisée possède une **valeur indéterminée**. L'espace mémoire qui lui est réservé peut contenir des données résiduelles.

Le code suivant est syntaxiquement valide, mais la lecture d'une variable non initialisée entraîne un **comportement indéfini** :

```c
// Déclaration sans initialisation
int temp_celsius;
printf("%d\n", temp_celsius);

// Affectation de la valeur -4
temp_celsius = -4;
printf("%d\n", temp_celsius);
```

Dans cet exemple, la fonction `printf` affiche la valeur de son deuxième argument, `temp_celsius`, sous la forme d'un entier décimal (`%d`). Nous reviendrons sur cette fonction ultérieurement.

Aussi, les caractères `//` introduisent un **commentaire** qui s'étend jusqu'à la fin de la ligne. Les commentaires sont ignorés par le compilateur et servent à documenter le code sans en modifier le comportement.

Exemple de résultat possible :

```text
17256
-4
```

> [!IMPORTANT]
> Toute variable doit, dans la mesure du possible, être initialisée dès sa déclaration à une valeur cohérente avec ce qu'elle représente. Dans tous les cas, une valeur doit lui avoir été donnée avant sa première lecture.

> [!ERROR]
> Dans tous les cas, une variable doit avoir été initialisée avant sa première lecture.

Ce résultat n'est pas garanti et peut varier d'une exécution à l'autre. En toute rigueur, le comportement indéfini de la première lecture peut compromettre le déroulement de l'ensemble du programme, y compris le second affichage (c.-à-d. `-4`).

<a id="types"></a>

## 2. Types et représentation

### 2.1 Qu'est-ce qu'un type ?

Un **type** détermine :

- La nature des valeurs qu'un objet peut représenter.
- Les opérations qui peuvent être effectuées sur ces valeurs.
- La représentation de ces valeurs en mémoire.

Par exemple, les deux variables suivantes représentent une température, mais utilisent des types différents :

```c
int temp_celsius_int = -4;
double temp_celsius_dbl = -4.25;
```

La première représente un nombre entier, tandis que la seconde peut représenter un nombre comportant une partie fractionnaire.

### 2.2 Classification

Le C distingue plusieurs catégories de types. Voici une classification simplifiée des principales catégories :

```mermaid
flowchart TD
    A["Types arithmétiques"] --> B["Types entiers"]
    A --> C["Types à virgule flottante"]

    B --> D["Entiers signés"]
    B --> E["Entiers non signés"]
    B --> F["Caractères"]
    B --> G["Booléens"]

    D --> H["short<br/>int<br/>long<br/>long long"]
    E --> I["unsigned short<br/>unsigned int<br/>unsigned long<br/>unsigned long long"]
    F --> J["char"]
    G --> K["bool"]

    C --> L["float"]
    C --> M["double"]
    C --> N["long double"]
```

Nous nous intéressons pour l'instant aux types arithmétiques. Les autres types seront abordés ultérieurement.

### 2.3 Types arithmétiques

#### 2.3.1 Types entiers

Les types entiers permettent de représenter des nombres sans partie fractionnaire. Les types dits **signés** (*signed*) permettent de représenter des valeurs négatives, positives ou nulles :

| Type | Description | Intervalle sous Windows | Intervalle minimal garanti par C17 |
|---|---|---:|---:|
| `short` | Entier court | [−32 768, 32 767] | [−32 767, 32 767] |
| `int` | Entier | [−2 147 483 648, 2 147 483 647] | [−32 767, 32 767] |
| `long` | Entier long | [−2 147 483 648, 2 147 483 647] | [−2 147 483 647, 2 147 483 647] |
| `long long` | Entier long long | [−9 223 372 036 854 775 808, 9 223 372 036 854 775 807] | [−9 223 372 036 854 775 807, 9 223 372 036 854 775 807] |

Les intervalles présentés correspondent à l'environnement Windows utilisé dans ce cours. Sous macOS et Linux 64 bits, le type `long` possède généralement le même intervalle que `long long`, soit de −9 223 372 036 854 775 808 à 9 223 372 036 854 775 807.

La norme C17 impose des intervalles minimaux de valeurs représentables, mais laisse à chaque implémentation la possibilité d'offrir des intervalles plus étendus. Les limites propres à chaque implémentation sont définies dans l'en-tête `<limits.h>`.

La norme garantit également que la taille en mémoire des types `short`, `int`, `long` et `long long` est croissante au sens large. Ainsi, un `long` peut occuper autant de mémoire qu'un `int`, mais jamais moins.

Ces types sont signés par défaut, c'est-à-dire qu'ils permettent de représenter des valeurs négatives et positives. Voici le tableau équivalent pour les valeurs limitées aux positifs ou **non signées** :

| Type | Description | Intervalle sous Windows | Intervalle minimal garanti par C17 |
|---|---|---:|---:|
| `unsigned short` | Entier court non signé | [0, 65 535] | [0, 65 535] |
| `unsigned int` | Entier non signé | [0, 4 294 967 295] | [0, 65 535] |
| `unsigned long` | Entier long non signé | [0, 4 294 967 295] | [0, 4 294 967 295] |
| `unsigned long long` | Entier long long non signé | [0, 18 446 744 073 709 551 615] | [0, 18 446 744 073 709 551 615] |

Les mots-clés `signed` et `unsigned` sont des **spécificateurs de type** qui permettent de choisir entre la version signée et la version non signée d'un type entier. Pour les types `short`, `int`, `long` et `long long`, le mot-clé `signed` est implicite.

Certaines écritures sont donc équivalentes :

| Écriture complète | Écriture abrégée |
|---|---|
| `signed short int` | `short` |
| `signed int` | `int` ou `signed` |
| `signed long int` | `long` |
| `signed long long int` | `long long` |
| `unsigned int` | `unsigned` |

> [!NOTE]
> Le type `char` constitue un cas particulier : son caractère signé ou non signé dépend de l'implémentation.

> [!TIP]
> Envisagez l'emploi d'un type non signé lorsque la grandeur représentée ne peut jamais être négative par définition (p. ex. une distance ou une durée en temps).

#### 2.3.2 Suffixes des constantes entières

Le suffixe `LL` dans `4200000000LL` indique que la constante entière est de type `long long`. Le langage C permet d'ajouter différents suffixes aux constantes entières pour préciser leur type :

| Suffixe | Type | Exemple |
|---|---|---|
| Aucun | `int`¹ | `42` |
| `L` | `long` | `42L` |
| `LL` | `long long` | `42LL` |
| `U` | `unsigned int` | `42U` |
| `UL` | `unsigned long` | `42UL` |
| `ULL` | `unsigned long long` | `42ULL` |

¹ Le compilateur sélectionne automatiquement un type entier plus grand si la valeur ne peut pas être représentée par le type indiqué.

> [!NOTE]
> L'utilité des suffixes prendra tout son sens lorsque nous aborderons les expressions et les conversions de types. L'exemple suivant permet toutefois d'en illustrer l'intérêt dès maintenant.

```c
// Multiplication entre deux int : dépassement de capacité
long long resultat_1 = 1000000 * 1000000;
printf("%lld\n", resultat_1);

// Multiplication entre un long long et un int : calcul effectué en long long
long long resultat_2 = 1000000LL * 1000000;
printf("%lld\n", resultat_2);
```

Exemple de résultat possible :

```text
-727379968
1000000000000
```

Dans le premier cas, le dépassement de capacité survient avant l'affectation du résultat à `resultat_1`. Le comportement est donc indéfini. Dans le second cas, le suffixe `LL` permet d'effectuer la multiplication avec le type `long long`, dont l'intervalle de valeurs représentables est suffisant.

#### 2.3.3 Type caractère

Le type `char` est généralement employé pour représenter un caractère : une lettre, un chiffre, un symbole ou un caractère de contrôle.

Une constante caractère est délimitée par des guillemets simples.

```c
char lettre = 'A';
char chiffre = '7';
char symbole = '?';
char espace = ' ';
```

En C, `char` appartient à la catégorie des types entiers. Chaque caractère est représenté par un code numérique selon un système d'encodage. Sur les plateformes utilisées dans ce cours, les caractères suivants correspondent aux codes ASCII :

| Caractère | Code ASCII | Caractère | Code ASCII | Caractère | Code ASCII |
|---|---:|---|---:|---|---:|
| `'0'` à `'9'` | 48 à 57 | `'A'` à `'Z'` | 65 à 90 | `'a'` à `'z'` | 97 à 122 |
| `'\0'` | 0 | `'!'` | 33 | `'+'` | 43 |
| `'\t'` | 9 | `'"'` | 34 | `'-'` | 45 |
| `'\n'` | 10 | `'#'` | 35 | `'.'` | 46 |
| `'\r'` | 13 | `'$'` | 36 | `'/'` | 47 |
| `' '` | 32 | `'%'` | 37 | `':'` | 58 |
| `'\\'` | 92 | `'&'` | 38 | `';'` | 59 |
| `'_'` | 95 | `'\''` | 39 | `'?'` | 63 |
| `'~'` | 126 | `'*'` | 42 | `'@'` | 64 |

Il est donc possible d'afficher un caractère ou son code numérique :

```c
char lettre = 'A';

printf("%c\n", lettre); // Affichage du caractère
printf("%d\n", lettre); // Affichage du code numérique
```

Résultat :

```text
A
65
```

Puisque les constantes caractères sont de type entier, il est possible d'effectuer des opérations arithmétiques sur celles-ci :

```c
printf("%c\n", 'A' + 32); 
printf("%c\n", 'B' + ' ');
```

Résultat :

```text
a
b
```

Dans les deux cas, on exploite le fait que les codes ASCII des lettres minuscules sont supérieurs de 32 (c.-à-d. `'A'` = 65 et `'a'` = `'A'` + 32 = 97) à ceux des lettres majuscules. Le caractère espace (`' '`) possède lui-même le code ASCII 32 : '`a'` = `'A'` + `' '` = 65 + 32 = 97.

> [!WARNING]
> Ces exemples illustrent la nature entière des caractères. En pratique, on privilégiera les fonctions `tolower` et `toupper` de la bibliothèque standard (`<ctype.h>`) pour convertir des caractères en minuscules ou en majuscules.

> [!WARNING]
> Ne confondez pas le caractère `'7'` et l'entier `7`. Le caractère `'7'` possède le code numérique `55` dans l'encodage ASCII.

> [!ERROR]
> Ne confondez pas les guillemets simples (`'A'`), qui délimitent une constante caractère, et les guillemets doubles (`"A"`), qui délimitent une **chaîne de caractères**. Nous couvrirons ces dernières ultérieurement.

#### 2.3.4 Séquences d'échappement

Certains caractères ne possèdent pas de symbole visible, comme un saut de ligne (`\n`) ou une tabulation (`\t`). D'autres possèdent une signification particulière dans le langage C, comme les guillemets simples.

Les **séquences d'échappement** (*escape sequences*) permettent de représenter ces caractères. Elles commencent par une barre oblique inverse (`\`).

| Séquence | Description |
|---|---|
| `'\n'` | Saut de ligne |
| `'\t'` | Tabulation horizontale |
| `'\r'` | Retour chariot |
| `'\0'` | Caractère nul (_null byte_) |
| `'\\'` | Barre oblique inverse |
| `'\''` | Guillemet simple |
| `'\"'` | Guillemet double |

Les séquences d'échappement peuvent également être utilisées dans les chaînes de caractères :

```c
printf("Bonjour\nMonde\n");
printf("A\tB\tC\n");
printf("C:\\Documents\\INF147\n");
```

Résultat :

```text
Bonjour
Monde
A       B       C
C:\Documents\INF147
```

Nous utilisions déjà la séquence `\n` dans nos exemples précédents pour effectuer un saut de ligne après chaque affichage.

> [!NOTE]
> Bien qu'une séquence d'échappement soit écrite à l'aide de plusieurs caractères dans le code source, elle représente un seul caractère. Autrement dit, `\n` correspond 'a un caractère plutôt que deux.

> [!WARNING]
> Ne confondez pas le caractère nul `'\0'`, dont le code numérique est 0, et le caractère `'0'`, dont le code ASCII est 48.

#### 2.3.5 Type booléen

Un booléen représente l'une de deux valeurs logiques : vrai (`true`) ou faux (`false`).

En C17, on utilise généralement les définitions fournies par `<stdbool.h>`.

```c
// Inclusion de l'en-tête stdbool.h qui définit bool, true et false
#include <stdbool.h>

bool moteur_actif = true;
bool circuit_ouvert = false;
```

#### 2.3.6 Types à virgule flottante

Les types à virgule flottante (*floating-point types*) permettent de représenter des nombres pouvant comporter une partie fractionnaire. Ils sont notamment utilisés pour représenter des grandeurs physiques telles que la tension, la température, la vitesse ou la résistance électrique.

Le langage C propose trois types à virgule flottante :

| Type | Description | Chiffres significatifs usuels | Valeur maximale usuelle |
|---|---|---:|---:|
| `float` | Simple précision | Environ 7 | 3,4 × 10³⁸ |
| `double` | Double précision | Environ 15 à 16 | 1,8 × 10³⁰⁸ |
| `long double` | Précision étendue ou double | Dépend de l'implémentation | Dépend de l'implémentation |

Ces types se distinguent par deux propriétés :

- **Précision** : le nombre de chiffres significatifs qu'ils permettent de représenter.
- **Étendue** : l'intervalle des valeurs qu'ils permettent de représenter.

```c
float tension_v = 3.3F;
double resistance_ohm = 47.52;
long double distance_m = 123456.789L;
```

> [!ERROR]
> En C, le séparateur décimal est le point (`.`), et non la virgule (`,`).

Les constantes à virgule flottante peuvent aussi s'écrire en **notation exponentielle** (ou scientifique). La lettre `e` (ou `E`) se lit « fois dix puissance ».

| Notation exponentielle | Valeur | Notation décimale |
|---|---|---|
| `1e-2` | 1 × 10⁻² | `0.01` |
| `2.5e3` | 2,5 × 10³ | `2500.0` |
| `4.7E-6` | 4,7 × 10⁻⁶ | `0.0000047` |
| `6.022e23` | 6,022 × 10²³ | — |

Cette notation est particulièrement utile pour les grandeurs très petites ou très grandes, fréquentes en génie :

```c
double capacite_farad      = 4.7e-6;      // 4,7 µF
double frequence_hz        = 2.4e9;       // 2,4 GHz
double charge_electron_c   = -1.602e-19;  // Charge électrique de l'électron
float courant_ampere       = 1.5e-3F;     // 1,5 mA (suffixe F pour float)
```

> [!NOTE]
> Une constante écrite en notation exponentielle est toujours de type à virgule flottante, même sans point décimal : `1e3` est un `double` valant 1000,0, et non l'entier `1000`.

##### 2.3.6.1 Suffixes des constantes à virgule flottante

Comme pour les constantes entières, il est possible de préciser le type d'une constante à virgule flottante à l'aide d'un suffixe.

| Suffixe | Type | Exemple |
|---|---|---|
| Aucun | `double` | `3.14` |
| `F` | `float` | `3.14F` |
| `L` | `long double` | `3.14L` |

##### 2.3.6.2 Erreurs de représentation

Contrairement aux types entiers, les types à virgule flottante ne permettent pas de représenter exactement toutes les valeurs comprises dans leur intervalle.

Par exemple, le nombre décimal `0.1` ne peut pas être représenté exactement à l'aide d'un nombre fini de chiffres binaires. La valeur enregistrée en mémoire est donc une approximation.

```c
float a = 0.1F;
double b = 0.1;

printf("%.17f\n", a);
printf("%.17f\n", b);
```

Résultat sur les plateformes utilisées dans ce cours :

```text
0.10000000149011612
0.10000000000000001
```

On constate que le type `double` offre une approximation plus précise que le type `float`.

La représentation des nombres à virgule flottante repose généralement sur la norme [IEEE 754](https://standards.ieee.org/ieee/754/6210/), qui définit notamment les formats simple précision (`binary32`) et double précision (`binary64`).

L'outil interactif [IEEE-754 Floating Point Converter](https://www.h-schmidt.net/FloatConverter/IEEE754.html) permet de visualiser :

- La représentation binaire d'un nombre en simple précision.
- La valeur réellement représentée.
- L'erreur de représentation.

Nous reviendrons sur ces notions dans la section consacrée à la représentation interne des données.

> [!TIP]
> Privilégiez le type `double` pour les calculs numériques, à moins que des contraintes de mémoire, de performance ou de compatibilité matérielle ne justifient l'emploi d'un autre type.

### 2.4 Comment choisir un type ?

Le choix d'un type dépend de la nature des données à représenter et des opérations à effectuer.

| Donnée à représenter | Type suggéré |
|---|---|
| Nombre entier | `int` |
| Nombre entier de grande magnitude | `long long` |
| Nombre avec une partie fractionnaire | `double` |
| Caractère | `char` |
| État logique | `bool` |

> [!NOTE]
> En règle générale, privilégiez `int` pour les nombres entiers et `double` pour les nombres à virgule flottante, à moins qu'une contrainte particulière ne justifie l'emploi d'un autre type.

Certains problèmes imposent toutefois des contraintes supplémentaires, notamment sur la taille des données en mémoire ou leur précision.

### 2.5 Représentation des types en mémoire

#### 2.5.1 Taille des types

Un objet occupe un espace mémoire dont la taille dépend de son type et de l'implémentation du langage C.

Voici les tailles usuelles dans les environnements 64 bits utilisés dans ce cours :

| Type | Windows (MSYS2 UCRT64) | macOS et Linux |
|---|---:|---:|
| `char` | 1 octet | 1 octet |
| `short` | 2 octets | 2 octets |
| `int` | 4 octets | 4 octets |
| `long` | 4 octets | 8 octets |
| `long long` | 8 octets | 8 octets |
| `float` | 4 octets | 4 octets |
| `double` | 8 octets | 8 octets |

L'opérateur `sizeof` permet de déterminer la taille d'un type ou d'un objet.

```c
int temp_celsius = -4;

printf("%zu\n", sizeof(int));
printf("%zu\n", sizeof(temp_celsius));
```

Sur les plateformes utilisées dans le cours, ces deux expressions produisent le même résultat :

```text
4
4
```

<a id="expressions"></a>

## 3. Expressions et conversions

### 3.1 Comment déterminer le résultat d’une expression ?

Une **expression** combine des valeurs et des opérations. Ses **opérandes** sont les éléments sur lesquels agit un opérateur. Dans `5 / 2`, les deux opérandes ont le type `int`. Le quotient entier vaut 2. En C17, la division entière tronque vers zéro, donc `-5 / 2` vaut −2.

| Expression | Type du résultat | Valeur | Explication |
|---|---|---:|---|
| `5 / 2` | `int` | 2 | Division entière |
| `5 % 2` | `int` | 1 | Reste de la division entière |
| `5 / 2.0` | `double` | 2,5 | Le second opérande entraîne la conversion du premier. |
| `(double)5 / 2` | `double` | 2,5 | La conversion explicite précède la division. |
| `(double)(5 / 2)` | `double` | 2,0 | Les parenthèses imposent la division entière en premier. |
| `5 + 2 * 3` | `int` | 11 | La multiplication a priorité sur l’addition. |
| `(5 + 2) * 3` | `int` | 21 | Les parenthèses regroupent l’addition. |

Pour élever un nombre au carré, écrivez `x * x`. L’opérateur `^` effectue un OU exclusif bit à bit. Ainsi, `5 ^ 2` donne 7, car les bits `101` et `010` diffèrent aux trois positions.

### 3.2 À quel moment une conversion intervient-elle ?

Une conversion **implicite** découle des règles du langage. Une conversion **explicite** s’écrit entre parenthèses devant l’expression à convertir. On l’appelle aussi un *cast*.

```c
int x = 2.9;
double y = x * x;
```

1. Le littéral `2.9` a le type `double`. Pour initialiser `x`, le programme élimine la fraction et conserve 2.
2. Les deux opérandes de `x * x` ont le type `int`. Leur produit vaut 4.
3. La conversion en `double` donne 4,0. La fraction perdue à la première ligne est irrécupérable.

La conversion d’un flottant fini vers un entier tronque vers zéro **si la partie entière est représentable**. Sinon, le comportement est indéfini. Un *cast* exprime une conversion voulue sans en vérifier la validité.

**Application à un capteur.** Dans un modèle linéaire où les codes 0 et 4 095 correspondent à 0 V et 3,3 V, une lecture de 2 048 devrait donner environ 1,65 V.

```c
int lecture = 2048;
double a = (lecture / 4095) * 3.3;
double b = 3.3 * lecture / 4095;
```

Pour `a`, le quotient entier vaut zéro. Toutes les lectures de 0 à 4 094 produisent donc la même tension. Pour `b`, le produit fait intervenir un `double` dès le départ. Le quotient vaut environ 1,6504 V. Tester uniquement les deux extrémités du capteur laisserait passer l’erreur.

### 3.3 Pourquoi le type de destination ne protège-t-il pas du dépassement ?

Sur un poste où `INT_MAX` vaut 2 147 483 647, le carré de 50 000 vaut mathématiquement 2 500 000 000. Examinez séparément les deux écritures.

```c
int n = 50000;
// long long a = n * n;  // Dépassement signé sur un poste avec int de 32 bits
long long b = (long long)n * n;
```

Dans la ligne commentée, le produit de deux `int` doit déjà tenir dans un `int`. Le dépassement signé entraîne un **comportement indéfini**. Le langage ne garantit alors ni résultat particulier ni arrêt du programme. Dans la seconde écriture, le premier opérande devient un `long long`. Les règles de conversion amènent le second au même type avant la multiplication.

L’arithmétique non signée suit une autre règle. Si la valeur maximale est `UINT_MAX`, le calcul se fait modulo `UINT_MAX + 1` au sens mathématique. Par exemple, `0u - 1u` donne `UINT_MAX`. Un compteur non signé peut donc passer de zéro à une très grande valeur.

### 3.4 Pour aller plus loin — Petits entiers et mélanges de signes

Dans les calculs usuels, un `char` ou un `short` subit d’abord une **promotion entière** vers `int` si ce dernier accepte toutes ses valeurs, sinon vers `unsigned int`. Sur les postes du cours, deux `unsigned char` peuvent donc produire un résultat de type `int`.

```c
unsigned char a = 250;
unsigned char b = 10;
int somme = a + b;             // 260
unsigned char copie = somme;   // 4 sur huit bits
```

Le calcul donne bien 260. La réduction modulo 256 survient en copiant le résultat dans `copie`. Cette distinction entre le type du calcul et celui du stockage permet de localiser la perte d’information.

Autre piège, `-1 < 1u` est faux. Pour cette comparaison entre `int` et `unsigned int`, la valeur −1 devient `UINT_MAX`. Quand le compilateur signale une comparaison entre nombres signés et non signés, vérifiez si des valeurs négatives ont un sens avant de changer les types.

<a id="affichage"></a>

## 4. Affichage et valeurs de retour

Dans un programme exécuté depuis le terminal, `int main(void)` définit la fonction principale sans paramètre. `printf` écrit sur la sortie standard, normalement le terminal. `return 0;` termine `main` en indiquant au système que l’exécution a réussi.

```c
#include <stdio.h>

int main(void)
{
    int nombre = 5;
    printf("Le carre de %d est %d.\n", nombre, nombre * nombre);
    return 0;
}
```

Le premier `%d` correspond à `nombre`, le second à `nombre * nombre`. La séquence `\n` indique un changement de ligne. Le programme affiche `Le carre de 5 est 25.` Le code de retour peut être consulté immédiatement après l’exécution avec `$LASTEXITCODE` dans PowerShell ou `echo $?` dans Bash et Zsh.

| Format de `printf` | Argument usuel | Exemple |
|---|---|---|
| `%d` | `int` | `printf("%d", -4);` |
| `%u` | `unsigned int` | `printf("%u", 42u);` |
| `%ld` ou `%lld` | `long` ou `long long` | `printf("%lld", 42LL);` |
| `%zu` | `size_t` | `printf("%zu", sizeof(int));` |
| `%f` ou `%.2f` | `double` | `printf("%.2f", 2.5);` |
| `%c` | Caractère transmis comme `int` | `printf("%c", 'V');` |
| `%s` | Chaîne de caractères | `printf("%s", "volts");` |
| `%%` | Aucun argument supplémentaire | `printf("100 %%");` |

Les arguments de type `float` deviennent des `double` lorsqu’on les transmet dans la partie variable de `printf`. Le format décrit comment lire l’argument reçu. Ainsi, `printf("%f", 5);` a un comportement indéfini. Écrivez `printf("%f", 5.0);` pour fournir le type attendu.

**Caractère ou texte ?** En C, `'5'` est une constante de caractère de type `int`. Sa valeur est le code du caractère, soit 53 en ASCII. `5` est le nombre cinq. `"5"` est un tableau de deux `char`, le caractère `'5'` puis le caractère nul `'\0'` qui marque la fin de la chaîne. C’est pourquoi `sizeof("5")` vaut 2.

<a id="constantes"></a>

## 5. Constantes et prétraitement

| Écriture | Mécanisme | Conséquence |
|---|---|---|
| `5` | Constante entière écrite dans le code | Dans cet exemple, le type est `int`. |
| `#define NOMBRE 5` | Macro du préprocesseur | Chaque utilisation de la macro produit ici le jeton `5`. |
| `const int nombre = 5;` | Définition d’un objet qualifié `const` | L’objet a un type et une adresse. Une affectation à `nombre` est interdite. |

Le préprocesseur intervient avant l’analyse des expressions C. Il remplace les noms de macros par les éléments de code prévus dans leur définition. Il n’évalue pas d’abord leur valeur mathématique.

```c
#define NOMBRE 2 + 3
int resultat = NOMBRE * NOMBRE;
```

Après substitution, la déclaration devient `int resultat = 2 + 3 * 2 + 3;`. Le produit central vaut 6 et la somme vaut 11. Avec `#define NOMBRE (2 + 3)`, le produit devient `(2 + 3) * (2 + 3)` et donne 25. Un point-virgule placé à la fin de la macro ferait lui aussi partie du remplacement.

Pour une valeur locale dont le type importe, `const` fournit généralement une déclaration plus lisible. Une macro reste utile lorsque le préprocesseur lui-même doit connaître la valeur. En C17, un objet `const int` n’est pas en général une expression constante entière au sens de la norme.

<a id="fonctions"></a>

## 6. Fonctions et modules

### 6.1 Le contrat d’une fonction

Le **prototype** `int carre(int nombre);` annonce une fonction qui reçoit un `int` et retourne un `int`. La **définition** précise comment obtenir ce résultat. L’**appel** `carre(5)` demande une évaluation pour une valeur particulière.

Le prototype laisse une question ouverte. Pour quelles entrées le résultat est-il représentable ? Sur une machine où `INT_MAX` vaut 2 147 483 647, la fonction ci-dessous accepte les entiers de −46 340 à 46 340. Cette condition à respecter avant l’appel s’appelle une **précondition**.

### 6.2 Exemple complet en trois fichiers

**`calcul.h`** — L’interface indique ce que les autres fichiers peuvent appeler.

```c
#ifndef CALCUL_H
#define CALCUL_H

/* Precondition : le carre de nombre doit tenir dans un int. */
int carre(int nombre);

#endif
```

Lors de la première inclusion, `CALCUL_H` n’est pas encore défini. Le préprocesseur définit ce nom et conserve le prototype. Si le même en-tête revient au cours du prétraitement du même fichier source, la garde permet de sauter ce bloc.

**`calcul.c`** — L’implémentation contient le corps de la fonction.

```c
#include "calcul.h"

int carre(int nombre)
{
    return nombre * nombre;
}
```

Inclure son propre en-tête permet au compilateur de comparer la définition au prototype. Si l’un annonce `int` et l’autre `double` pour le même paramètre, le compilateur peut signaler la contradiction.

**`main.c`** — Le programme utilise le module et la bibliothèque standard.

```c
#include <stdio.h>
#include "calcul.h"

#define NOMBRE 5

int main(void)
{
    int resultat = carre(NOMBRE);
    printf("Le carre de %d est %d.\n", NOMBRE, resultat);
    return 0;
}
```

### 6.3 Que se passe-t-il à l’appel ?

L’**argument** est l’expression fournie par l’appelant. Le **paramètre** est la variable locale qui reçoit la valeur correspondante. Le C transmet les arguments **par valeur**. Dans `carre(x)`, modifier le paramètre `nombre` ne change donc pas la variable `x` de l’appelant.

Le prototype guide aussi les conversions. Avec `carre(2.5)`, le paramètre reçoit 2 et le retour vaut 4. Écrire `double r = carre(2.5);` donne 4,0. Pour calculer 6,25, il faut que le paramètre accepte la fraction et que le type de retour permette de la conserver. Il faut donc modifier l’interface, la définition, le stockage du résultat et son affichage.

En C17, `int lire(void);` déclare explicitement une fonction sans paramètre. La déclaration `int lire();` ne précise pas les paramètres. Préférez la première lorsque la fonction ne reçoit rien.

<a id="compilation"></a>

## 7. Compilation et diagnostic

### 7.1 Du texte à l’exécutable

Un **algorithme** décrit une méthode de résolution. Le **code source** exprime cette méthode dans un langage précis. Pour exécuter le programme sur une machine donnée, la chaîne de compilation traduit le code et réunit les éléments nécessaires. Dans le dossier qui contient les trois fichiers de la section 6, une commande suffit.

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -O0 main.c calcul.c -o programme
```

Avec Clang, remplacez `gcc` par `clang`. Pour lancer le résultat, utilisez `.\programme.exe` dans PowerShell sous Windows ou `./programme` dans un terminal macOS ou Linux.

| Option | Rôle |
|---|---|
| `-std=c17` | Sélectionne la version du langage utilisée dans le cours. |
| `-Wall -Wextra -Wpedantic` | Active plusieurs familles de diagnostics. Certains problèmes restent indétectables. |
| `-Wconversion` | Option supplémentaire pour repérer des conversions qui peuvent modifier une valeur. |
| `-g` | Ajoute des informations qui aident le débogueur à relier le code machine au code source. |
| `-O0` | Désactive la plupart des optimisations. Le premier caractère est la lettre O, le second le chiffre zéro. |
| `-o programme` | Donne un nom au fichier produit. |

### 7.2 Que contient chaque fichier intermédiaire ?

Les commandes suivantes décomposent la construction. Les fichiers intermédiaires restent sur le disque pour permettre leur examen.

| Étape | Commande | Résultat |
|---|---|---|
| Prétraitement | `gcc -std=c17 -E calcul.c -o calcul.i` | Le texte inclut le prototype provenant de `calcul.h`. |
| Compilation | `gcc -std=c17 -O0 -S calcul.i -o calcul.s` | Le code assembleur décrit les instructions de l’architecture cible. |
| Assemblage | `gcc -c calcul.s -o calcul.o` | Le fichier objet contient du code machine et des informations de liaison. |
| Construction de l’autre fichier objet | `gcc -std=c17 -O0 -c main.c -o main.o` | La commande effectue les trois étapes précédentes pour `main.c`. |
| Édition des liens | `gcc main.o calcul.o -o programme` | L’éditeur de liens associe les références aux définitions et produit l’exécutable avec les bibliothèques nécessaires. |

Chaque fichier `.c`, après prétraitement, forme une **unité de traduction**. Le prototype inclus dans `main.c` permet au compilateur de vérifier l’appel. Le code de `carre` se trouve dans `calcul.o`. C’est pourquoi `gcc main.o -o programme` échoue ici, même si `main.c` inclut bien `calcul.h`.

Quand vous lancez le programme, le système d’exploitation charge l’exécutable et prépare son exécution. Le code de démarrage appelle ensuite `main`. Modifier le texte d’un fichier `.c` ne change donc rien au programme déjà construit.

**Quels fichiers reconstruire ?** Si vous modifiez seulement le corps de `carre`, reconstruisez `calcul.o` puis refaites l’édition des liens. Si vous modifiez le prototype dans `calcul.h`, recompilez tous les fichiers qui en dépendent, ici `main.c` et `calcul.c`. Pour un petit projet, relancer la commande complète est souvent le plus simple.

### 7.3 Où chercher lorsqu’un programme échoue ?

| Symptôme | Première vérification |
|---|---|
| Le compilateur ne trouve pas `calcul.h`. | Confirmez le nom, la casse et l’emplacement de l’en-tête. |
| Le compilateur signale une erreur juste avant une accolade. | Examinez aussi la ligne précédente. Un point-virgule peut manquer. |
| Le compilateur signale un appel sans déclaration. | Vérifiez que le prototype est visible avant l’appel. |
| L’éditeur de liens signale `undefined reference to carre` ou `undefined symbol`. | Vérifiez que la commande de liaison contient `calcul.o` et que la définition porte le bon nom. |
| Le programme affiche encore l’ancien résultat. | Vérifiez que la construction a réussi et que vous lancez le bon exécutable. |
| Une tension intermédiaire vaut toujours zéro. | Examinez le type de chaque opérande avant la division. |

Dans VS Code, `tasks.json` peut préciser la commande de construction et `launch.json` le programme que le débogueur doit lancer. Si la tâche compile seulement le fichier actif, le module `calcul.c` risque de manquer. Consultez la commande réellement affichée dans le terminal.

### 7.4 Comment lire un arrêt dans le débogueur ?

Un point d’arrêt interrompt généralement le programme **avant** l’exécution de la ligne indiquée. Si cette ligne initialise `resultat`, attendez de l’avoir franchie avant d’interpréter sa valeur.

| Action | Question à laquelle elle répond |
|---|---|
| Entrer dans la fonction (*Step Into*) | Quelle valeur reçoit le paramètre de `carre` ? |
| Exécuter la ligne sans entrer dans l’appel (*Step Over*) | Quelle valeur obtient l’appelant une fois la ligne terminée ? |
| Sortir de la fonction (*Step Out*) | Où le programme reprend-il après le retour ? |
| Examiner la pile des appels (*Call Stack*) | Quelle fonction a appelé celle où je me trouve ? |

<a id="exercices"></a>

## 8. Exercices de compréhension

Pour chaque exercice, écrivez une prédiction et justifiez-la avant de consulter le corrigé. Les exemples supposent des octets de huit bits et des `int` de 32 bits en complément à deux.

### 8.1 Lire la mémoire

Un octet contient `11110110`. Calculez sa valeur si on l’interprète comme un `unsigned char`, puis comme un `signed char`. Quelle information manque si l’on connaît uniquement les bits ?

### 8.2 Retrouver la fraction perdue

Déterminez les valeurs de `a`, `b` et `c`. Pour chaque ligne, donnez le type de l’opération de division.

```c
double a = (5 + 8) / 2;
double b = (double)((5 + 8) / 2);
double c = (5 + 8) / 2.0;
```

### 8.3 Choisir des données de test

Un capteur renvoie une lecture de 0 à 1 023 pour une tension comprise entre 0 et 5 V. Un programme utilise `double volts = lecture / 1023 * 5.0;` avec une lecture de type `int`. Proposez trois lectures qui permettent de vérifier les deux bornes et de révéler l’erreur. Corrigez le calcul.

### 8.4 Prévoir un dépassement

Le carré de 46 341 tient-il dans un `int` de 32 bits ? Proposez une expression sûre pour calculer ce carré et le format de sortie correspondant.

### 8.5 Distinguer substitution et calcul

```c
#define PAS 1 + 2
int distance = 4 * PAS;
```

Quelle valeur obtient-on ? Donnez deux corrections, une avec une macro et l’autre avec une variable qualifiée `const`.

### 8.6 Raisonner sur un appel

Avec la fonction `carre` de la section 6, que valent `x` et `y` après les lignes suivantes ? Expliquez chaque conversion.

```c
double x = -3.8;
double y = carre(x);
```

### 8.7 Localiser une erreur de construction

Le fichier `main.c` inclut `calcul.h`. La commande `gcc -c main.c -o main.o` réussit. La commande `gcc main.o -o programme` échoue en mentionnant `carre`. Pourquoi la première commande a-t-elle réussi ? Donnez les commandes manquantes pour obtenir l’exécutable.

### 8.8 Concevoir une fonction moyenne

Écrivez une fonction `double moyenne(int a, int b)` qui donne 6,5 pour 5 et 8. Elle doit également fonctionner pour deux arguments égaux à `INT_MAX` sur les postes du cours. Expliquez pourquoi remplacer uniquement `2` par `2.0` peut être insuffisant.

---

<a id="corrige"></a>

## Corrigé raisonné

**8.1** La somme des poids donne 128 + 64 + 32 + 16 + 4 + 2 = **246**. En complément à deux, le poids de gauche devient −128. On obtient **−10**, soit 246 − 256. Il faut connaître le type et la convention de représentation.

**8.2** `a` et `b` valent **6,0**. Dans les deux expressions, la division a le type `int`. La conversion explicite de `b` arrive après la division. Pour `c`, le diviseur a le type `double`. La division produit **6,5**.

**8.3** Les lectures 0 et 1 023 donnent bien 0 et 5 V, même avec la formule fautive. À 512, le quotient entier donne zéro. Le calcul corrigé `5.0 * lecture / 1023` donne environ **2,5024 V**. Un test au milieu de l’intervalle distingue les deux formules.

**8.4** 46 341² = **2 147 488 281**, soit 4 634 de plus que `INT_MAX`. Écrivez `long long r = 46341LL * 46341;` puis `printf("%lld\n", r);`. Le suffixe `LL` élargit le calcul avant la multiplication.

**8.5** `4 * 1 + 2` vaut **6**. Avec `#define PAS (1 + 2)`, on obtient 12. L’autre solution consiste à déclarer `const int pas = 1 + 2;` puis à écrire `int distance = 4 * pas;`.

**8.6** `x` conserve sa valeur initiale, approximativement −3,8. Le paramètre entier reçoit −3 par troncature vers zéro. La fonction retourne l’entier 9, que l’initialisation de `y` convertit en **9,0**.

**8.7** Le prototype suffit pour compiler l’appel. Il reste à produire le fichier objet contenant la définition, puis à l’inclure dans la liaison.

```bash
gcc -std=c17 -c calcul.c -o calcul.o
gcc main.o calcul.o -o programme
```

**8.8** Dans `(a + b) / 2.0`, l’addition de deux `int` peut déborder avant la division. Convertir un opérande avant l’addition suffit ici.

```c
double moyenne(int a, int b)
{
    return ((double)a + b) / 2.0;
}
```

Sur les postes du cours, un `double` au format binaire64 représente exactement les entiers de 32 bits et toutes les sommes possibles de deux de ces entiers. La fonction donne donc aussi 2 147 483 647,0 pour deux arguments égaux à `INT_MAX`.

## Repères dans la norme C17

Pour approfondir une règle précise, ces numéros renvoient à **ISO/IEC 9899:2018**.

| Sujet | Sections |
|---|---|
| Démarrage et fin d’un programme hébergé | 5.1.2.2 |
| Portée, durée de vie, types et représentations | 6.2.1, 6.2.4 à 6.2.6 |
| Conversions arithmétiques | 6.3.1 |
| Identificateurs, mots-clés et noms réservés | 6.4.1, 6.4.2 et 7.1.3 |
| Appels, `sizeof`, conversions explicites et opérations multiplicatives | 6.5.2.2, 6.5.3.4, 6.5.4 et 6.5.5 |
| Déclarations, définitions de fonctions et prétraitement | 6.7, 6.9.1 et 6.10 |
| Sorties formatées | 7.21.6.1 et 7.21.6.3 |

