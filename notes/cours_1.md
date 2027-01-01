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
    - [2.1 Rôle d'un type](#21-rôle-dun-type)
    - [2.2 Classification](#22-classification)
    - [2.3 Types arithmétiques](#23-types-arithmétiques)
      - [2.3.1 Types entiers](#231-types-entiers)
      - [2.3.2 Constantes entières](#232-constantes-entières)
      - [2.3.3 Type caractère](#233-type-caractère)
      - [2.3.4 Séquences d'échappement](#234-séquences-déchappement)
      - [2.3.5 Type booléen](#235-type-booléen)
      - [2.3.6 Types à virgule flottante](#236-types-à-virgule-flottante)
        - [2.3.6.1 Suffixes des constantes à virgule flottante](#2361-suffixes-des-constantes-à-virgule-flottante)
        - [2.3.6.2 Erreurs de représentation](#2362-erreurs-de-représentation)
    - [2.4 Représentation des types en mémoire](#24-représentation-des-types-en-mémoire)
      - [2.4.1 Taille des types](#241-taille-des-types)
      - [2.4.2 Représentation des entiers](#242-représentation-des-entiers)
      - [2.4.3 Ordre des octets](#243-ordre-des-octets)
  - [3. Expressions et conversions](#3-expressions-et-conversions)
    - [3.1 Opérateurs usuels](#31-opérateurs-usuels)
      - [3.1.1 Opérateurs arithmétiques](#311-opérateurs-arithmétiques)
      - [3.1.2 Opérateurs de comparaison](#312-opérateurs-de-comparaison)
      - [3.1.3 Opérateurs logiques](#313-opérateurs-logiques)
      - [3.1.4 Opérateurs bit à bit et décalages](#314-opérateurs-bit-à-bit-et-décalages)
      - [3.1.5 Affectation composée, incrémentation et décrémentation](#315-affectation-composée-incrémentation-et-décrémentation)
      - [3.1.6 Priorité des opérateurs](#316-priorité-des-opérateurs)
    - [3.2 Type du résultat d’une expression arithmétique](#32-type-du-résultat-dune-expression-arithmétique)
    - [3.3 Conversions implicites et explicites](#33-conversions-implicites-et-explicites)
    - [3.4 Dépassement de capacité](#34-dépassement-de-capacité)
    - [3.5 Conversions implicites des entiers et risques de perte d'information](#35-conversions-implicites-des-entiers-et-risques-de-perte-dinformation)
      - [Promotions entières et perte d'information](#promotions-entières-et-perte-dinformation)
      - [Mélanges de types signés et non signés](#mélanges-de-types-signés-et-non-signés)
      - [Avertissements du compilateur](#avertissements-du-compilateur)
  - [4. Entrées, sorties et valeur de retour](#4-entrées-sorties-et-valeur-de-retour)
  - [5. Constantes et prétraitement](#5-constantes-et-prétraitement)
  - [6. Introduction aux fonctions et aux modules](#6-introduction-aux-fonctions-et-aux-modules)
    - [6.1 Le contrat d’une fonction](#61-le-contrat-dune-fonction)
    - [6.2 Arguments, paramètres et passage par valeur](#62-arguments-paramètres-et-passage-par-valeur)
    - [6.3 Valeur de retour](#63-valeur-de-retour)
    - [6.4 Exemple complet](#64-exemple-complet)
  - [7. Compilation et diagnostic](#7-compilation-et-diagnostic)
    - [7.1 Du texte à l’exécutable](#71-du-texte-à-lexécutable)
    - [7.2 Étapes de construction et fichiers intermédiaires](#72-étapes-de-construction-et-fichiers-intermédiaires)
    - [7.3 Diagnostic des erreurs courantes](#73-diagnostic-des-erreurs-courantes)

<a id="variables"></a>

## 1. Variables et mémoire

Un programme manipule des données conservées en mémoire. Cette section présente la **variable**, l'outil de base pour nommer et conserver ces données : ses caractéristiques (nom, type, valeur et adresse), la façon de la déclarer et de la modifier, les règles que doit respecter son nom et le danger de lire une variable qui n'a pas encore reçu de valeur.

### 1.1 Nom, valeur, type et adresse

Une **variable** est une région de stockage possédant un **nom** pouvant contenir une **valeur**. Le nom permet de désigner cet objet dans le programme, tandis que le **type** détermine la nature des valeurs qu'il peut représenter. Son **adresse** indique l'emplacement qu'il occupe en mémoire.

De manière générale, une déclaration avec initialisation prend la forme suivante :

```text
type identificateur = valeur;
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
> - Les constantes symboliques définies avec `#define` sont écrites en **majuscules** (p. ex. `PI`, `TAUX_TPS`). Voir la section 5.

### 1.3 Identificateurs et noms réservés

Un **identificateur** est un nom choisi par le programmeur pour désigner une variable, une fonction, un type ou une macro. En C, il doit respecter les règles suivantes :

- Il est composé uniquement de **lettres** non accentuées (`a` à `z`, `A` à `Z`), de **chiffres** (`0` à `9`) et du **trait de soulignement** (`_`).
- Il ne commence **jamais par un chiffre**.
- Il ne contient ni espace, ni trait d'union (`-`), ni autre symbole.
- Il ne peut pas être un **mot-clé** du langage.
- Il est **sensible à la casse** : une majuscule et une minuscule sont des caractères différents.

Ainsi, `vitesse`, `Vitesse` et `VITESSE` sont trois identificateurs distincts, et `Int` est un nom valide puisqu'il diffère du mot-clé `int`. Une faute de casse provoque une erreur de compilation si le nom mal écrit n'existe pas, ou un comportement inattendu s'il désigne une autre variable. C'est une raison de plus pour écrire systématiquement les noms de variables en minuscules.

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

Certains identificateurs, sans être des mots-clés, sont **réservés** à l'implémentation (compilateur et bibliothèque standard). C'est le cas, notamment, des noms qui commencent par un trait de soulignement et des noms de la bibliothèque standard (`printf`, `sqrt`, `INT_MAX`, etc.). Les utiliser produit un **comportement indéfini**, même si le programme semble compiler correctement.

> [!IMPORTANT]
> Dans le cadre de ce cours, aucun identificateur ne doit commencer par un trait de soulignement ni reprendre le nom d'un élément de la bibliothèque standard.

### 1.4 Lecture d'une variable non initialisée

En C, une variable peut être déclarée sans être initialisée :

```c
int temp_celsius;
```

Une variable **locale**, c'est-à-dire déclarée à l'intérieur d'une fonction comme `main`, possède alors une **valeur indéterminée** : l'espace mémoire qui lui est réservé peut contenir des données résiduelles. À l'inverse, une variable déclarée hors de toute fonction est automatiquement initialisée à zéro.

Le code suivant est syntaxiquement valide, mais la lecture d'une variable non initialisée entraîne un **comportement indéfini** :

```c
// Déclaration sans initialisation
int temp_celsius;
printf("%d\n", temp_celsius);

// Affectation de la valeur -4
temp_celsius = -4;
printf("%d\n", temp_celsius);
```

La fonction `printf` affiche ici la valeur de `temp_celsius` sous la forme d'un entier décimal (`%d`). Elle est présentée à la section 4. Les caractères `//` introduisent un commentaire (voir la section 5).

Exemple de résultat possible :

```text
17256
-4
```

Ce résultat n'est pas garanti et peut varier d'une exécution à l'autre. En toute rigueur, le comportement indéfini de la première lecture peut compromettre le déroulement de l'ensemble du programme, y compris le second affichage.

> [!IMPORTANT]
> Toute variable doit, dans la mesure du possible, être initialisée dès sa déclaration à une valeur cohérente avec ce qu'elle représente. Dans tous les cas, une valeur doit lui avoir été donnée avant sa première lecture.

<a id="types"></a>

## 2. Types et représentation

Toute donnée manipulée en C possède un **type**. Cette section explique le rôle d'un type, puis passe en revue les types arithmétiques (entiers, caractères, booléens et nombres à virgule flottante) et l'écriture de leurs constantes. Elle se termine par la représentation des valeurs en mémoire, octet par octet.

### 2.1 Rôle d'un type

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

Nous nous intéressons pour l'instant aux types arithmétiques. Les autres types seront abordés plus tard.

### 2.3 Types arithmétiques

Les **types arithmétiques** regroupent tous les types qui représentent des nombres et sur lesquels on peut effectuer des calculs. Ils se divisent en deux familles :

- Les **types entiers**, qui représentent des valeurs sans partie fractionnaire. Cette famille comprend aussi les caractères (`char`) et les booléens (`bool`), car ils sont codés par des entiers.
- Les **types à virgule flottante**, qui représentent des valeurs pouvant comporter une partie fractionnaire, de façon approximative.

```c
int nombre_eleves = 32;        // Entier
char note_lettre = 'A';        // Caractère, codé par un entier
bool porte_ouverte = false;    // Booléen, codé par un entier
double tension_v = 3.3;        // Virgule flottante
```

#### 2.3.1 Types entiers

Les types entiers permettent de représenter des nombres sans partie fractionnaire. Les types dits **signés** (*signed*) permettent de représenter des valeurs négatives, positives ou nulles :

| Type | Description | Intervalle sous Windows | Intervalle minimal garanti par C17 |
|---|---|---:|---:|
| `short` | Entier court | [−32 768, 32 767] | [−32 767, 32 767] |
| `int` | Entier | [−2 147 483 648, 2 147 483 647] | [−32 767, 32 767] |
| `long` | Entier long | [−2 147 483 648, 2 147 483 647] | [−2 147 483 647, 2 147 483 647] |
| `long long` | Entier long long | [−9 223 372 036 854 775 808, 9 223 372 036 854 775 807] | [−9 223 372 036 854 775 807, 9 223 372 036 854 775 807] |

La norme C17 impose des intervalles minimaux, mais chaque implémentation peut offrir des intervalles plus étendus. Par exemple, `long` occupe 8 octets sous macOS et Linux, contre 4 sous Windows (voir la section 2.4.1). La norme garantit seulement que les tailles de `short`, `int`, `long` et `long long` sont croissantes au sens large.

Les limites réelles de l'implémentation sont fournies par des macros de l'en-tête `<limits.h>` :

```c
#include <limits.h>

printf("%d\n", INT_MIN);       // -2147483648
printf("%d\n", INT_MAX);       // 2147483647
printf("%u\n", UINT_MAX);      // 4294967295
printf("%lld\n", LLONG_MAX);   // 9223372036854775807
```

Ces types sont signés par défaut. Voici le tableau équivalent pour les versions **non signées**, limitées aux valeurs positives ou nulles :

| Type | Description | Intervalle sous Windows | Intervalle minimal garanti par C17 |
|---|---|---:|---:|
| `unsigned short` | Entier court non signé | [0, 65 535] | [0, 65 535] |
| `unsigned int` | Entier non signé | [0, 4 294 967 295] | [0, 65 535] |
| `unsigned long` | Entier long non signé | [0, 4 294 967 295] | [0, 4 294 967 295] |
| `unsigned long long` | Entier long long non signé | [0, 18 446 744 073 709 551 615] | [0, 18 446 744 073 709 551 615] |

Les mots-clés `signed` et `unsigned` sont des **spécificateurs de type** qui permettent de choisir entre la version signée et la version non signée d'un type entier. Le mot-clé `signed` est implicite : `int` équivaut à `signed int`, et `unsigned` seul équivaut à `unsigned int`.

> [!NOTE]
> Le type `char` constitue un cas particulier : son caractère signé ou non signé dépend de l'implémentation.

> [!WARNING]
> Préférez `int` par défaut, même pour une grandeur qui ne peut pas être négative. Une soustraction non signée dont le résultat mathématique serait négatif « fait le tour » de l'intervalle : `3u - 5u` vaut 4 294 967 294. Les mélanges de types signés et non signés réservent aussi des surprises (voir la section 3.5). Réservez les types non signés à la manipulation de bits.

#### 2.3.2 Constantes entières

Une constante entière s'écrit habituellement en base 10, mais le C accepte aussi deux autres bases, signalées par un **préfixe** :

| Base | Préfixe | Exemple | Valeur décimale |
|---|---|---|---:|
| Décimale | Aucun | `1500` | 1500 |
| Hexadécimale | `0x` ou `0X` | `0x5DC` | 1500 |
| Octale | `0` | `02734` | 1500 |

La notation hexadécimale est très utilisée pour décrire le contenu de la mémoire, car chaque chiffre hexadécimal représente exactement 4 bits (voir la section 2.4.2).

> [!WARNING]
> Un zéro en tête change la base : `010` vaut 8, et non 10. N'ajoutez jamais de zéros pour aligner des nombres décimaux.

Un **suffixe** permet en outre de préciser le type d'une constante entière :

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

En C, `char` appartient à la catégorie des types entiers. Chaque caractère est représenté par un code numérique selon un système d'encodage. Sur les plateformes utilisées dans ce cours, il s'agit des codes ASCII, dont il suffit de retenir les plages suivantes :

| Caractères | Codes ASCII |
|---|---:|
| `'0'` à `'9'` | 48 à 57 |
| `'A'` à `'Z'` | 65 à 90 |
| `'a'` à `'z'` | 97 à 122 |
| `' '` (espace) | 32 |

La [table ASCII complète](https://fr.wikipedia.org/wiki/American_Standard_Code_for_Information_Interchange) peut être consultée au besoin.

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

Puisque les constantes caractères sont de type entier, il est possible d'effectuer des opérations arithmétiques sur celles-ci. Par exemple, `printf("%c\n", 'A' + 32);` affiche `a`, car le code de chaque lettre minuscule est supérieur de 32 à celui de la majuscule correspondante (`'a'` = 65 + 32 = 97).

> [!WARNING]
> - En pratique, on privilégie les fonctions `tolower` et `toupper` de `<ctype.h>` pour changer la casse d'un caractère.
> - Ne confondez pas le caractère `'7'`, dont le code ASCII est 55, et l'entier `7`.
> - Les guillemets simples délimitent une constante caractère (`'A'`), tandis que les guillemets doubles délimitent une **chaîne de caractères** (`"A"`). Nous couvrirons les chaînes de caractères plus tard.

#### 2.3.4 Séquences d'échappement

Certains caractères ne possèdent pas de symbole visible, comme un saut de ligne (`\n`) ou une tabulation (`\t`). D'autres possèdent une signification particulière dans le langage C, comme les guillemets simples.

Les **séquences d'échappement** (*escape sequences*) permettent de représenter ces caractères. Elles commencent par une barre oblique inverse (`\`).

| Séquence | Description | Code ASCII |
|---|---|---:|
| `'\n'` | Saut de ligne | 10 |
| `'\t'` | Tabulation horizontale | 9 |
| `'\r'` | Retour chariot | 13 |
| `'\0'` | Caractère nul (_null byte_) | 0 |
| `'\\'` | Barre oblique inverse | 92 |
| `'\''` | Guillemet simple | 39 |
| `'\"'` | Guillemet double | 34 |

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

> [!NOTE]
> Bien qu'une séquence d'échappement soit écrite à l'aide de plusieurs caractères dans le code source, elle représente un seul caractère. Autrement dit, `\n` correspond à un caractère plutôt que deux.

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

En C, un booléen est un entier : `true` vaut `1` et `false` vaut `0`. Ainsi, `printf("%d\n", moteur_actif);` affiche `1`.

Inversement, toute valeur numérique peut servir de condition : `0` est faux, et **toute valeur non nulle est vraie**. Nous exploiterons cette règle avec l'instruction `if`.

#### 2.3.6 Types à virgule flottante

Les types à virgule flottante (*floating point*) permettent de représenter des nombres pouvant comporter une partie fractionnaire. Ils sont notamment utilisés pour représenter des grandeurs physiques telles que la tension, la température, la vitesse ou la résistance électrique.

Le langage C propose trois types à virgule flottante :

| Type | Description | Chiffres significatifs usuels | Valeur maximale usuelle |
|---|---|---:|---:|
| `float` | Simple précision | Environ 6 | 3,4 × 10³⁸ |
| `double` | Double précision | Environ 15 | 1,8 × 10³⁰⁸ |
| `long double` | Précision étendue ou double | Dépend de l'implémentation | Dépend de l'implémentation |

Ces types se distinguent par deux propriétés :

- **Précision** : le nombre de chiffres significatifs qu'ils permettent de représenter.
- **Étendue** : l'intervalle des valeurs qu'ils permettent de représenter.

Les limites exactes sont fournies par l'en-tête `<float.h>` (p. ex. `FLT_MAX` et `DBL_MAX`).

```c
float tension_v = 3.3F;
double resistance_ohm = 47.52;
long double distance_m = 123456.789L;
```

> [!ERROR]
> En C, le séparateur décimal est le point (`.`), et non la virgule (`,`).

Les constantes à virgule flottante peuvent aussi s'écrire en **notation exponentielle** (ou scientifique). La lettre `e` (ou `E`) se lit « fois dix puissance » : `1e-2` vaut 1 × 10⁻², soit `0.01`, et `2.5e3` vaut 2,5 × 10³, soit `2500.0`.

Cette notation est particulièrement utile pour les grandeurs très petites ou très grandes, fréquentes en génie :

```c
double capacite_farad      = 4.7e-6;      // 4,7 µF
double frequence_hz        = 2.4e9;       // 2,4 GHz
float courant_ampere       = 1.5e-3F;     // 1,5 mA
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

On constate que le type `double` offre une approximation plus précise que le type `float`. Ces représentations suivent la norme [IEEE 754](https://standards.ieee.org/ieee/754/6210/) (formats `binary32` et `binary64`), que l'outil [IEEE-754 Floating Point Converter](https://www.h-schmidt.net/FloatConverter/IEEE754.html) permet d'explorer.

Conséquence directe : deux calculs mathématiquement égaux peuvent produire des valeurs différentes.

```c
double somme = 0.1 + 0.2;
printf("%d\n", somme == 0.3);   // Affiche 0 : la comparaison est fausse
```

> [!WARNING]
> Ne comparez pas deux nombres à virgule flottante avec `==`. Vérifiez plutôt que leur écart, en valeur absolue (`fabs`, de `<math.h>`), est inférieur à une tolérance adaptée au problème (ex: `1e-9`) :
>
> ```c
> if (fabs(somme - 0.3) < 1e-9) {...}
> ```
> Ou encore mieux avec des constantes symboliques :
>
> ```c
> if (fabs(somme - SOMME_ATTENDUE) < EPSILON) {...}
> ```

> [!TIP]
> Privilégiez le type `double` pour les calculs numériques, à moins que des contraintes de mémoire, de performance ou de compatibilité matérielle ne justifient l'emploi d'un autre type.

### 2.4 Représentation des types en mémoire

Toute valeur est finalement stockée en mémoire sous la forme d'une suite de bits. Cette section précise combien d'octets occupe chaque type, comment les bits d'un entier sont interprétés et dans quel ordre les octets d'une valeur sont rangés. Ces notions permettent de lire directement le contenu de la mémoire, par exemple dans le débogueur.

#### 2.4.1 Taille des types

La mémoire est organisée en octets de 8 bits, chacun possédant sa propre adresse. On dit alors que la mémoire est **adressable par octet** (byte-addressable), puisque **l’octet constitue la plus petite unité de mémoire individuellement adressable**. Un objet occupe un ou plusieurs octets consécutifs, dont le nombre dépend de son type et de l'implémentation du langage C.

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

L'opérateur `sizeof` permet de déterminer la taille d'un type ou d'un objet **mesurée en octets**. Le résultat est de type `size_t`, un type entier non signé défini dans `<stddef.h>` (et repris par `<stdio.h>`), qui s'affiche avec `%zu` (voir la section 4).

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

#### 2.4.2 Représentation des entiers

Un entier non signé est stocké en **binaire** : chaque bit possède un poids qui est une puissance de 2. Sur un octet :

| Position | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Puissance | $2^7$ | $2^6$ | $2^5$ | $2^4$ | $2^3$ | $2^2$ | $2^1$ | $2^0$ ||---|---:|---:|---:|---:|---:|---:|---:|---:|
| Poids | $128$ | $64$ | $32$ | $16$ | $8$ | $4$ | $2$ | $1$ |


Par exemple, `00001101` vaut
$$2^3 + 2^2 + 2^0 = 13$$

Les entiers signés sont représentés en **complément à deux** : le bit de gauche reçoit un poids **négatif**, soit $-2^7=−128$ sur un octet. Les autres valeurs demeurent inchangées.

| Bits | Comme `unsigned char` | Comme `signed char` |
|---|---:|---:|
| `00000000` | 0 | 0 |
| `01111111` | 127 | 127 |
| `10000000` | 128 | −128 |
| `11111111` | 255 | −1 |

Par exemple, que vaut `10101010` ?

$$-2^7+2^5+2^3+2^1=-128+32+8+2=-86$$

**Activité.** Utilisez Memory Inspector pour observer que cela est bel et bien le cas.

> [!IMPORTANT]
> Une même suite de bits peut représenter des valeurs différentes. Pour interpréter le contenu de la mémoire, il faut connaître le **type** de l'objet.

Comme les suites de bits sont longues, on les écrit en **hexadécimal** : chaque chiffre hexadécimal (`0` à `9`, puis `A` à `F`) représente 4 bits. Un octet s'écrit donc avec deux chiffres, par exemple `11111111` = `0xFF` et `11011100` = `0xDC`.

#### 2.4.3 Ordre des octets

Un `int` de 4 octets occupe 4 adresses consécutives. Les processeurs utilisés dans ce cours (x86-64 et ARM) rangent l'octet de **poids faible** à la plus petite adresse. On parle d'ordre **petit-boutiste** (*little-endian*).

```c
int salaire = 1500;   // 1500 = 0x000005DC
```

| Adresse | `&salaire` | `+1` | `+2` | `+3` |
|---|---|---|---|---|
| Octet | `dc` | `05` | `00` | `00` |

C'est ce qu'affiche Memory Inspector. Pour retrouver la valeur `0x000005DC`, il faut donc lire les octets dans l'ordre inverse ou, mieux encore, cliquer sur ⚙️ changer **MAUs per Group** de 1 à 4 pour regrouper les $4 \times 8 = 32$ bits d'un `int`.

<a id="expressions"></a>

## 3. Expressions et conversions

Une **expression** est une combinaison de valeurs (constantes, variables, appels de fonction) et d’**opérateurs** qui **produit une valeur** d’un type donné.

Une **conversion** change le type d’une valeur, ce qui peut la modifier. Elle est **implicite** lorsque le langage l’effectue automatiquement, et **explicite** lorsque le programmeur l’écrit en plaçant le type voulu entre parenthèses devant l’expression. On parle alors de *cast* :

```c
double x = 7;               // Implicite : l’int 7 devient le double 7.0
int y = 3.9;                // Implicite : la fraction est perdue, y vaut 3
double z = (double)7 / 2;   // Explicite : 7.0 / 2 vaut 3.5
```

### 3.1 Opérateurs usuels

Un **opérateur** agit sur un ou deux opérandes pour produire une valeur. Les sous-sections suivantes présentent les opérateurs usuels, regroupés par famille.

#### 3.1.1 Opérateurs arithmétiques

| Opérateur | Signification | Exemple | Résultat |
|---|---|---|---:|
| `+` | Addition | `7 + 2` | 9 |
| `-` | Soustraction (ou opposé : `-x`) | `7 - 2` | 5 |
| `*` | Multiplication | `7 * 2` | 14 |
| `/` | Division | `7 / 2` | 3 |
| `%` | Reste de la division entière (modulo) | `7 % 2` | 1 |

La division de deux entiers donne un quotient entier (section 3.2). L’opérateur `%` n’accepte que des opérandes entiers.

> [!WARNING]
> Le C ne possède pas d’opérateur de puissance : `^` est le OU exclusif bit à bit (section 3.1.4). Pour un carré, écrivez `x * x`.

#### 3.1.2 Opérateurs de comparaison

| Opérateur | Signification | Exemple | Résultat |
|---|---|---|---:|
| `==` | Égal à | `7 == 2` | 0 |
| `!=` | Différent de | `7 != 2` | 1 |
| `<` | Inférieur à | `7 < 2` | 0 |
| `<=` | Inférieur ou égal à | `7 <= 7` | 1 |
| `>` | Supérieur à | `7 > 2` | 1 |
| `>=` | Supérieur ou égal à | `2 >= 7` | 0 |

Une comparaison produit l’`int` **1** si elle est vraie et **0** si elle est fausse.

> [!ERROR]
> Ne confondez pas l’affectation `=` et la comparaison `==`. La condition `if (x = 0)` affecte 0 à `x`, puis la teste : elle est toujours fausse.

#### 3.1.3 Opérateurs logiques

Les opérateurs logiques combinent des conditions. Rappelons que toute valeur non nulle est considérée comme vraie (section 2.3.5).

| Opérateur | Nom | Vrai lorsque… |
|---|---|---|
| `&&` | ET logique | les deux opérandes sont vrais. |
| `\|\|` | OU logique | au moins un opérande est vrai. |
| `!` | NON logique | l’opérande est faux. |

Table de vérité, où 0 signifie faux et 1 signifie vrai :

| `a` | `b` | `a && b` | `a \|\| b` | `!a` |
|:---:|:---:|:---:|:---:|:---:|
| 0 | 0 | 0 | 0 | 1 |
| 0 | 1 | 0 | 1 | 1 |
| 1 | 0 | 0 | 1 | 0 |
| 1 | 1 | 1 | 1 | 0 |

```c
bool temp_dans_plage = (temp_celsius >= 0) && (temp_celsius <= 100);
```

Les opérateurs `&&` et `||` évaluent leur opérande de gauche en premier et s’arrêtent dès que le résultat est connu. C’est l’**évaluation en court-circuit**. Dans `(nombre != 0) && (10 / nombre > 2)`, la division n’est jamais effectuée lorsque `nombre` vaut 0.

> [!NOTE]
> Il n’existe pas de OU exclusif logique en C. Pour deux conditions, `(a != 0) != (b != 0)` joue ce rôle.

#### 3.1.4 Opérateurs bit à bit et décalages

Les opérateurs bit à bit appliquent une opération logique à **chaque bit** de leurs opérandes entiers, indépendamment des autres bits.

| Opérateur | Nom | Exemple sur 4 bits | Résultat |
|---|---|---|---|
| `&` | ET bit à bit | `0101 & 0011` | `0001` |
| `\|` | OU bit à bit | `0101 \| 0011` | `0111` |
| `^` | OU exclusif (XOR) | `0101 ^ 0011` | `0110` |
| `~` | Complément (inverse chaque bit) | `~0101` | `1010` |
| `<<` | Décalage à gauche | `0101 << 1` | `1010` |
| `>>` | Décalage à droite | `0101 >> 1` | `0010` |

Table de vérité, appliquée à chaque paire de bits :

| `a` | `b` | `a & b` | `a \| b` | `a ^ b` | `~a` |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 | 0 | 0 | 0 | 0 | 1 |
| 0 | 1 | 0 | 1 | 1 | 1 |
| 1 | 0 | 0 | 1 | 1 | 0 |
| 1 | 1 | 1 | 1 | 0 | 0 |

Le **OU exclusif** vaut 1 lorsque les deux bits sont **différents**. Ainsi, `5 ^ 3` vaut 6, car `0101 ^ 0011` donne `0110`.

Un décalage de `n` positions vers la gauche multiplie un entier non signé par 2ⁿ. Un décalage vers la droite le divise par 2ⁿ, en éliminant les bits sortants : `5u << 1` vaut 10 et `5u >> 1` vaut 2. L’expression `1u << n` produit un entier dont seul le bit `n` vaut 1, ce qui sert à construire des **masques** :

```c
unsigned int etat = 0x0Cu;                    // 1100
bool bit_2_actif = (etat & (1u << 2)) != 0;   // 1 : le bit 2 vaut 1
```

> [!WARNING]
> Ne confondez pas `&` et `&&`, ni `|` et `||`. Réservez les opérateurs bit à bit et les décalages aux types **non signés** : décaler une valeur négative, ou décaler d’un nombre de positions négatif ou supérieur ou égal à la largeur du type, donne un résultat indéfini ou dépendant de l’implémentation.

#### 3.1.5 Affectation composée, incrémentation et décrémentation

Une **affectation composée** combine une opération et une affectation. `x += 3` équivaut à `x = x + 3`. Les formes `-=`, `*=`, `/=`, `%=`, `&=`, `|=`, `^=`, `<<=` et `>>=` suivent le même principe.

Les opérateurs `++` et `--` ajoutent ou retirent 1 à une variable. En **préfixe** (`++x`), l’expression vaut la nouvelle valeur. En **suffixe** (`x++`), elle vaut l’ancienne valeur.

```c
int compteur = 5;
int a = compteur++;   // a vaut 5, puis compteur vaut 6
int b = ++compteur;   // compteur vaut 7, puis b vaut 7
```

> [!TIP]
> Utilisez `++` et `--` seuls sur leur ligne (`compteur++;`). Modifier une variable et la lire ailleurs dans la même expression, comme dans `i = i++ + 1;`, entraîne un comportement indéfini.

#### 3.1.6 Priorité des opérateurs

Lorsqu’une expression contient plusieurs opérateurs, la **priorité** détermine l’ordre des opérations. Du plus prioritaire au moins prioritaire :

| Priorité | Opérateurs |
|---:|---|
| 1 | `x++` `x--` (suffixes), appel de fonction `f()` |
| 2 | `++x` `--x` `-x` `!` `~` `(type)` `sizeof` `&` (adresse) |
| 3 | `*` `/` `%` |
| 4 | `+` `-` |
| 5 | `<<` `>>` |
| 6 | `<` `<=` `>` `>=` |
| 7 | `==` `!=` |
| 8 | `&` |
| 9 | `^` |
| 10 | `\|` |
| 11 | `&&` |
| 12 | `\|\|` |
| 13 | `? :` (opérateur conditionnel : `c ? a : b` vaut `a` si `c` est vrai, sinon `b`) |
| 14 | `=` `+=` `-=` et les autres affectations |

À priorité égale, l’évaluation se fait de gauche à droite, sauf pour les niveaux 2, 13 et 14 (de droite à gauche). Ainsi, `10 - 4 - 3` vaut 3, et `a = b = 0` affecte 0 à `b`, puis à `a`.

> [!TIP]
> En cas de doute, ajoutez des parenthèses. Elles sont indispensables avec les opérateurs bit à bit, dont la priorité est plus faible que celle des comparaisons : `x & 1 == 0` est interprété comme `x & (1 == 0)`. Écrivez `(x & 1) == 0`.

### 3.2 Type du résultat d’une expression arithmétique

Les **opérandes** sont les éléments sur lesquels agit un opérateur, et leur type détermine celui du résultat. Lorsque les deux opérandes ont le même type, le calcul s’effectue dans ce type. Dans `5 / 2`, les deux opérandes sont des `int` : le quotient est un `int` qui vaut 2, car **la division entière tronque vers zéro**.

Lorsque les opérandes ont des types différents, l’opérande dont le type est le moins étendu est d’abord converti implicitement vers le type de l’autre. Par exemple, un `int` combiné à un `double` devient un `double`. Ces règles portent le nom de **conversions arithmétiques usuelles**.

| Expression | Types des opérandes | Type du résultat | Valeur |
|---|---|---|---:|
| `5 / 2` | `int` et `int` | `int` | 2 |
| `-5 / 2` | `int` et `int` | `int` | −2 |
| `5 % 2` | `int` et `int` | `int` | 1 |
| `5 / 2.0` | `int` et `double` | `double` | 2,5 |
| `5.0 / 2` | `double` et `int` | `double` | 2,5 |
| `5 / 2.0F` | `int` et `float` | `float` | 2,5 |

> [!WARNING]
> La conversion s’applique opération par opération, et non à l’expression entière. Dans `1 / 2 * 4.0`, la division `1 / 2` est effectuée en premier, entre deux `int`, et vaut 0. Le résultat est donc 0,0, et non 2,0.

### 3.3 Conversions implicites et explicites

Une conversion implicite se produit aussi lors d’une initialisation ou d’une affectation, lorsque la valeur doit prendre le type de la variable. L’exemple suivant enchaîne deux conversions implicites :

```c
int x = 2.9;
double y = x * x;
```

1. Le littéral `2.9` a le type `double`. Pour initialiser `x`, le programme élimine la fraction et conserve 2.
2. Les deux opérandes de `x * x` ont le type `int`. Leur produit vaut 4.
3. La conversion en `double` donne 4,0. La fraction perdue à la première ligne est irrécupérable.

La conversion d’un flottant fini vers un entier tronque vers zéro **si la partie entière est représentable**. Sinon, le comportement est indéfini.

Une conversion **explicite**, ou *cast*, impose le type d’une valeur. Elle prend la forme générale suivante :

```text
(type) expression
```

Le *cast* s’applique uniquement à l’opérande qui le suit immédiatement, et il est effectué avant les opérations arithmétiques (section 3.1.6). Il exprime une conversion voulue, sans en vérifier la validité.

| Expression | Valeur | Explication |
|---|---:|---|
| `(double)5 / 2` | 2,5 | `5` est converti en `double` avant la division. |
| `(double)(5 / 2)` | 2,0 | Les parenthèses imposent d’abord la division entière. La conversion arrive trop tard. |

Le *cast* sert surtout à imposer le type d’un calcul :

```c
int somme_notes = 17;
int nombre_notes = 2;

double moyenne_1 = somme_notes / nombre_notes;           // 8.0 : division entière, puis conversion
double moyenne_2 = (double)somme_notes / nombre_notes;   // 8.5 : conversion, puis division réelle
int tension_v = (int)3.79;                               // 3 : troncature voulue et explicite
```

Pour `moyenne_2`, `somme_notes` devient le `double` 17,0. La division fait alors intervenir un `double`, et `nombre_notes` est converti implicitement à son tour. Dans la dernière ligne, le *cast* ne change pas le résultat, mais il indique au lecteur et au compilateur que la perte de la fraction est voulue.

### 3.4 Dépassement de capacité

Sur un poste où `INT_MAX` vaut 2 147 483 647, le carré de 50 000 vaut mathématiquement 2 500 000 000. Examinez séparément les deux écritures.

```c
int n = 50000;
// long long a = n * n;  // Dépassement signé sur un poste avec int de 32 bits
long long b = (long long)n * n;
```

Dans la ligne commentée, le produit de deux `int` doit déjà tenir dans un `int`. Le dépassement signé entraîne un **comportement indéfini**. Le langage ne garantit alors ni résultat particulier ni arrêt du programme. Dans la seconde écriture, le premier opérande devient un `long long`. Les règles de conversion amènent le second au même type avant la multiplication.

L’arithmétique non signée suit une autre règle. Si la valeur maximale est `UINT_MAX`, le calcul se fait modulo `UINT_MAX + 1` au sens mathématique. Par exemple, `0u - 1u` donne `UINT_MAX`. Un compteur non signé peut donc passer de zéro à une très grande valeur et inversement.

### 3.5 Conversions implicites des entiers et risques de perte d'information

Dans les calculs usuels, les types entiers de rang inférieur à `int`, comme `char` et `short`, subissent une **promotion entière** vers `int` ou `unsigned int`. Le type utilisé pour effectuer un calcul peut donc différer de celui utilisé pour stocker son résultat.

```c
unsigned char a = 250;
unsigned char b = 10;
int somme = a + b;             // 260
unsigned char copie = somme;   // 4 sur huit bits
```

Le calcul donne bien 260. La perte d'information survient lors du stockage du résultat dans `copie`.

Le mélange de types signés et non signés peut également entraîner des résultats inattendus. Par exemple, `-1 < 1u` est faux.

**Bonnes pratiques**

- Éviter de mélanger les types signés et non signés dans une même expression.
- Choisir les types en fonction de l'ensemble des valeurs qu'ils devront représenter.
- Vérifier les limites du type de destination avant d'y stocker un résultat (`limits.h` et `float.h`).
- Porter une attention particulière aux avertissements du compilateur ().

<details>
<summary><strong>Cliquez ici pour une explication détaillée</strong></summary>

#### Promotions entières et perte d'information

Un `char` ou un `short` subit une promotion entière vers `int` si ce dernier peut représenter toutes ses valeurs, sinon vers `unsigned int`.

```
1. Promotion entière de unsigned chars (8 bits) vers int (32 bits)

   unsigned char a                                     11111010  (250)
   unsigned char b                                     00001010  (10)
                                                           │
                                                           ▼
   int a                    00000000 00000000 00000000 11111010
   int b                    00000000 00000000 00000000 00001010

2. Addition effectuée sur des int (32 bits)

                            00000000 00000000 00000000 11111010
                          + 00000000 00000000 00000000 00001010
                            ───────────────────────────────────
   int somme                00000000 00000000 00000001 00000100  (260)

3. Conversion vers unsigned char (32 bits → 8 bits)

                            00000000 00000000 00000001 00000100
                            └───────────┬────────────┘ └───┬──┘
                                    bits éliminés     bits conservés
                                                           │
                                                           ▼
   unsigned char copie                                 00000100  (4)
```

La conservation des huit bits de poids faible équivaut à une réduction modulo 256, soit 260 % 256 = 4.

Les constantes de `<limits.h>`, comme `UCHAR_MAX`, permettent de vérifier qu'une valeur est représentable dans le type de destination. Une conversion explicite (*cast*) ne prévient pas la perte d'information, mais signale que la conversion est volontaire.

#### Mélanges de types signés et non signés

Lorsqu'une opération implique des types différents, les **conversions arithmétiques usuelles** permettent de déterminer un type commun.

Lorsque deux types entiers de même rang ne diffèrent que par leur signe, l'opérande signé est converti vers le type non signé.

```c
-1 < 1u   // Faux !
```

Dans cet exemple, la valeur −1, de type `int`, est convertie en `unsigned int` et devient `UINT_MAX` avant la comparaison.

Lorsqu'un avertissement signale un mélange de types signés et non signés, il faut déterminer si les valeurs négatives ont un sens dans le contexte du problème avant de modifier les types.

#### Avertissements du compilateur

GCC propose notamment les options suivantes :

| Option | Description |
|---|---|
| `-Wconversion` | Conversions implicites susceptibles de modifier une valeur. |
| `-Wsign-conversion` | Conversions implicites susceptibles de modifier le signe d'une valeur. |
| `-Wsign-compare` | Comparaisons problématiques entre entiers signés et non signés. |

</details>


<a id="affichage"></a>

## 4. Entrées, sorties et valeur de retour

Un programme exécuté dans un terminal communique avec l’utilisateur par du texte. Cette section présente la structure minimale d’un programme (la fonction `main` et sa valeur de retour), l’affichage formaté avec `printf` et la lecture de valeurs au clavier avec `scanf`.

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

Le premier `%d` correspond à `nombre`, le second à `nombre * nombre`. La séquence `\n` indique un changement de ligne. Le programme affiche `Le carre de 5 est 25.`

| Format de `printf` | Argument usuel | Exemple |
|---|---|---|
| `%d` | `int` | `printf("%d", -4);` |
| `%u` | `unsigned int` | `printf("%u", 42u);` |
| `%ld` ou `%lld` | `long` ou `long long` | `printf("%lld", 42LL);` |
| `%zu` | `size_t` | `printf("%zu", sizeof(int));` |
| `%f` ou `%.2f` | `double` | `printf("%.2f", 2.5);` |
| `%c` | Caractère transmis comme `int` | `printf("%c", ’V’);` |
| `%s` | Chaîne de caractères | `printf("%s", "volts");` |
| `%%` | Aucun argument supplémentaire | `printf("100 %%");` |

Un format a la forme générale suivante, où les parties entre crochets sont facultatives :

```
%[-][largeur][.précision][longueur]conversion
```

- **-** : aligne l’affichage à gauche dans la largeur ; `printf("[%-5d]", 42);` affiche `[42   ]`.
- **largeur** : nombre *minimal* de caractères affichés, complété par des espaces à gauche (alignement à droite par défaut) ; `printf("[%5d]", 42);` affiche `[   42]`.
- **précision** : pour `%f`, nombre de chiffres après la virgule, avec arrondi ; `printf("%.2f", 2.5);` affiche `2.50`. Sans précision, `%f` affiche six décimales (`2.500000`).
- **longueur** : taille de l’argument, par exemple `l` dans `%ld`, `ll` dans `%lld` ou `z` dans `%zu`.
- **conversion** : type de l’argument et manière de l’afficher, par exemple `d`, `u`, `f`, `c` ou `s`.

Dans le tableau suivant, l’affichage est encadré de crochets pour rendre les espaces visibles :

| Format | Argument | Affichage | Interprétation |
|---|---|---|---|
| `%d` | `-4` | `[-4]` | Un `int` en décimal |
| `%5d` | `42` | `[   42]` | Un `int` sur au moins 5 caractères, aligné à droite |
| `%-5d` | `42` | `[42   ]` | Un `int` sur au moins 5 caractères, aligné à gauche |
| `%u` | `42u` | `[42]` | Un `unsigned int` en décimal |
| `%ld` | `123456L` | `[123456]` | Un `long` en décimal |
| `%zu` | `sizeof(int)` | `[4]` | Un `size_t` en décimal |
| `%f` | `3.14159` | `[3.141590]` | Un `double` avec six décimales |
| `%.2f` | `3.14159` | `[3.14]` | Un `double` arrondi à deux décimales |
| `%.0f` | `2.7` | `[3]` | Un `double` arrondi à l’entier, sans virgule |
| `%8.3f` | `3.14159` | `[   3.142]` | Un `double` à trois décimales, sur au moins 8 caractères |
| `%c` | `'A'` | `[A]` | Un caractère |
| `%6s` | `"volt"` | `[  volt]` | Une chaîne sur au moins 6 caractères, alignée à droite |
| `%-6s` | `"volt"` | `[volt  ]` | Une chaîne sur au moins 6 caractères, alignée à gauche |

**Pour `printf`, `%f` et `%lf` sont équivalents** : un argument `float` est automatiquement converti en `double` avant d’être transmis. En revanche, un entier n’est pas converti en `double` : le format indique seulement à `printf` comment interpréter l’argument reçu. Ainsi, `printf("%f", 5);` a un comportement indéfini. Écrivez `printf("%f", 5.0);` pour fournir le type attendu.

La fonction **`scanf` lit des valeurs saisies au clavier**. Elle reçoit l’**adresse** de chaque variable dans laquelle elle doit stocker une valeur. Cette adresse est obtenue à l’aide de l’opérateur `&` : par exemple, `&x` désigne l’adresse mémoire de la variable `x`. :

```c
// Saisir un entier signé
int nb_composants = 0;
printf("Saissez le nombre de composants: ");
scanf("%d", &nb_composants);

// Saisir un nombre à virgule en double précision
double tension_v = 0.0;
printf("Saisissez une tension en volts: ");
scanf("%lf", &tension_v);
```

> [!WARNING]
> Contrairement à `printf`, pour lequel `%f` et `%lf` sont équivalents, scanf distingue les types float (`%f`) et double (`%lf`). Cette distinction s'explique par le fait que scanf reçoit l'adresse de la variable à modifier plutôt que sa valeur. L'utilisation d'un spécificateur de format incompatible ou l'oubli de l'opérateur `&` devant une variable scalaire entraîne un comportement indéfini. Le compilateur peut généralement détecter ces erreurs et émettre un avertissement.

**Caractère, nombre ou chaîne.** En C, `'5'` est une constante de caractère de type `int`. Sa valeur est le code du caractère, soit 53 en ASCII. `5` est le nombre cinq. `"5"` est un tableau de deux `char`, le caractère `'5'` puis le caractère nul `'\0'` qui marque la fin de la chaîne. C’est pourquoi `sizeof("5")` vaut 2.

<a id="constantes"></a>

## 5. Constantes et prétraitement

Le **préprocesseur** transforme le texte du code source avant la compilation : il traite les **directives**, qui commencent par `#` (`#include`, `#define`, `#ifndef`, etc.), et **retire les commentaires**. Cette section compare trois façons d’écrire une valeur qui ne change pas pendant l’exécution (constante littérale, macro et `const`), montre le piège de la substitution textuelle des macros et présente les commentaires.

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

Après substitution, la déclaration devient :

```c
int resultat = 2 + 3 * 2 + 3;
```

Le produit central vaut 6 et la somme vaut 11 plutôt que $5^2 = 25$. Avec `#define NOMBRE (2 + 3)`, le produit devient `(2 + 3) * (2 + 3)` et donne la valeur attendue de 25. **Pour éviter ce piège, il est coutume d'utiliser librement les parenthèses avec la directive `#define`.**

> [!WARNING]
> Une directive ne se termine pas par un point-virgule. Placé à la fin de la macro (`#define NOMBRE 2 + 3;`), il ferait lui aussi partie du remplacement et mènerait à une erreur de compilation :
>
> ```c
> int resultat = 2 + 3; * 2 + 3;;
> ```

Pour une valeur locale dont le type importe, `const` fournit généralement une déclaration **plus lisible**. Une macro reste utile lorsque le préprocesseur lui-même doit connaître la valeur.

**Commentaires.** Les caractères `//` introduisent un commentaire qui s’étend jusqu’à la fin de la ligne, tandis que `/* ... */` délimite un commentaire pouvant couvrir plusieurs lignes. Les commentaires sont retirés par le préprocesseur. **Ils documentent donc le code sans en modifier le comportement.**

<a id="fonctions"></a>

## 6. Introduction aux fonctions et aux modules

Une **fonction** regroupe des instructions sous un nom. Elle reçoit des valeurs en entrée et peut retourner un résultat. Un **module** regroupe des fonctions apparentées dans deux fichiers : 

1. Un **en-tête** (`.h`), qui annonce ce que le module offre.

2. Un **fichier source** (`.c`), qui l’implémente. 

Cette section présente le contrat d’une fonction, la transmission des arguments et la valeur de retour, puis un exemple complet réparti en trois fichiers qui réunit ces notions.

### 6.1 Le contrat d’une fonction

Le **contrat** d’une fonction est l’entente entre la fonction et le code qui l’appelle : *si l’appelant fournit des entrées valides, la fonction garantit le résultat annoncé*. Comme un contrat entre deux personnes, il permet à chacun de compter sur l’autre en faisant **abstraction** de son fonctionnement interne.

Trois éléments du code se rattachent à ce contrat :

| Élément | Exemple | Rôle |
|---|---|---|
| **Prototype** | `int carre(int nombre);` | Énonce la partie du contrat que le compilateur peut vérifier : le nom, le type des entrées et le type du résultat. |
| **Définition** | `int carre(int nombre) { return nombre * nombre; }` | Respecte le contrat : elle précise *comment* le résultat est obtenu. |
| **Appel** | `carre(5)` | Utilise le contrat : il fournit une entrée et reçoit le résultat. |

**Le prototype ne dit pas tout.** Il indique qu’un `int` entre et qu’un `int` sort, mais pas pour quelles entrées le résultat est valide. Sur une machine où `INT_MAX` vaut 2 147 483 647, le carré ne tient dans un `int` que pour les entiers de −46 340 à 46 340 puisque $\sqrt{2147483647} \approx 46340$. Cette condition, que l’appelant doit respecter avant l’appel, s’appelle une **précondition**, car le compilateur ne peut pas la vérifier.

### 6.2 Arguments, paramètres et passage par valeur

L’**argument** est l’expression fournie par l’appelant. Le **paramètre** est la variable locale qui reçoit la valeur correspondante. Le C transmet les arguments **par valeur** : la fonction reçoit une **copie** de la valeur de l’argument, rangée dans son paramètre, et non la variable de l’appelant elle-même. Dans `carre(x)`, modifier le paramètre `nombre` ne change donc pas la variable `x` de l’appelant.

> [!WARNING]
> Le prototype impose deux conversions automatiques, effectuées sans erreur ni avertissement avec `-Wall -Wextra` :
>
> 1. **Chaque argument est converti dans le type du paramètre.** Avec `carre(2.5)`, le paramètre `nombre` de type `int` reçoit 2 : la partie fractionnaire est perdue.
> 2. **La valeur du `return` est convertie dans le type de retour.** Avec `int moitie(int n) { return n / 2.0; }`, le calcul de `moitie(5)` donne 2,5, mais la fonction renvoie 2.
>
> Ranger le résultat dans un `double` ne récupère rien : `double r = carre(2.5);` donne 4,0 et non 6,25. Pour conserver la fraction, il faut changer le type du paramètre et le type de retour dans le prototype et la définition. L’option `-Wconversion` de gcc signale ces conversions avec perte.

En C17, `int lire(void);` déclare explicitement une fonction sans paramètre. La déclaration `int lire();` ne précise pas les paramètres. **Utilisez toujours la première lorsque la fonction ne reçoit rien.**

### 6.3 Valeur de retour

Le type écrit devant le nom de la fonction est le **type de retour**. L’instruction `return expression;` termine immédiatement la fonction et transmet la valeur de l’expression à l’appelant, **après conversion dans le type de retour** (voir l’avertissement de la section 6.2). À l’appel, cette valeur remplace l’expression `carre(5)` : dans `int resultat = carre(5) + 1;`, `resultat` vaut 26. Une fonction de type `void` ne renvoie aucune valeur.

La fonction `main` obéit aux mêmes règles. Son appelant est le système d’exploitation, et la valeur qu’elle renvoie devient le **code de sortie** du programme. Par convention, 0 signifie que l’exécution a réussi et toute autre valeur signale un échec. L’en-tête `<stdlib.h>` définit deux macros plus lisibles : `EXIT_SUCCESS` (0) et `EXIT_FAILURE`. Ce code n’est pas affiché ; il sert au programme qui a lancé l’exécutable, par exemple un script ou l’outil de compilation. On peut le consulter immédiatement après l’exécution avec `$LASTEXITCODE` dans PowerShell ou `echo $?` sur Linux.

Les fonctions de la bibliothèque standard renvoient aussi une valeur qui fait partie de leur contrat. **Par exemple, `scanf` renvoie le nombre de valeurs lues et stockées avec succès.** Comparer ce nombre au nombre attendu permet de détecter une saisie invalide et de terminer le programme avec un code d’échec :

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    double tension_v = 0.0;
    printf("Saisissez une tension en volts : ");

    // scanf renvoie 1 si une valeur a été lue et stockée dans tension_v
    if (scanf("%lf", &tension_v) != 1)
    {
        printf("Saisie invalide.\n");
        return EXIT_FAILURE;
    }

    printf("Tension : %.2f V\n", tension_v);
    return EXIT_SUCCESS;
}
```

Voici un exemple d'échec sur Windows (PowerShell) :

```
PS> .\tension.exe
Saisissez une tension en volts : abc
Saisie invalide.
PS> $LASTEXITCODE
1
```

### 6.4 Exemple complet

> [!NOTE]
> L’exemple qui suit ne contient pas de commentaires afin de faciliter la lecture.

**`calcul.h`** — L’interface indique ce que les autres fichiers peuvent appeler.

```c
#ifndef CALCUL_H
#define CALCUL_H

int carre(int nombre);

#endif
```

Ces trois directives (`#`) forment une **garde d’inclusion** (_include guard_) :

- `#ifndef CALCUL_H` (*if not defined*) conserve le texte qui suit jusqu’au `#endif` correspondant, seulement si la macro `CALCUL_H` n’est pas encore définie. Sinon, le préprocesseur saute tout ce bloc.
- `#define CALCUL_H` définit la macro, sans valeur. Elle sert uniquement de marqueur.
- `#endif` termine le bloc conditionnel.

Lors de la première inclusion, `CALCUL_H` n’est pas encore défini. Le préprocesseur le définit et conserve le prototype. Si le même en-tête est inclus une seconde fois dans le même fichier source, directement ou par l’intermédiaire d’un autre en-tête, le bloc est sauté. La garde évite ainsi les déclarations en double. **Par convention, le nom de la macro reprend celui du fichier en majuscules : `calcul.h` → `CALCUL_H`.**

**`calcul.c`** — L'implémentation contient le corps de la fonction, c'est-à-dire **la logique qui produit le résultat**.

```c
#include "calcul.h"

int carre(int nombre)
{
    return nombre * nombre;
}
```

**Inclure son propre en-tête permet au compilateur de comparer la définition au prototype.** Si l’un annonce `int` et l’autre `double` pour le même paramètre, le compilateur peut signaler la contradiction.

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

<a id="compilation"></a>

## 7. Compilation et diagnostic

Le code source n’est pas directement exécutable : la **chaîne de compilation** doit le traduire en code machine. Cette section décrit les étapes de cette traduction et les fichiers qu’elle produit, puis propose une démarche pour diagnostiquer les erreurs à l’aide des messages du compilateur et du débogueur.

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

### 7.2 Étapes de construction et fichiers intermédiaires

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

**Fichiers à reconstruire.** Si vous modifiez seulement le corps de `carre`, reconstruisez `calcul.o` puis refaites l’édition des liens. Si vous modifiez le prototype dans `calcul.h`, recompilez tous les fichiers qui en dépendent, ici `main.c` et `calcul.c`. Pour un petit projet, relancer la commande complète est souvent le plus simple.

### 7.3 Diagnostic des erreurs courantes

| Symptôme | Première vérification |
|---|---|
| Le compilateur ne trouve pas `calcul.h`. | Confirmez le nom, la casse et l’emplacement de l’en-tête. |
| Le compilateur signale une erreur juste avant une accolade. | Examinez aussi la ligne précédente. Un point-virgule peut manquer. |
| Le compilateur signale un appel sans déclaration. | Vérifiez que le prototype est visible avant l’appel. |
| L’éditeur de liens signale `undefined reference to carre` ou `undefined symbol`. | Vérifiez que la commande de liaison contient `calcul.o` et que la définition porte le bon nom. |
| Le programme affiche encore l’ancien résultat. | Vérifiez que la construction a réussi et que vous lancez le bon exécutable. |
| Une tension intermédiaire vaut toujours zéro. | Examinez le type de chaque opérande avant la division. |

Dans VS Code, `tasks.json` peut préciser la commande de construction et `launch.json` le programme que le débogueur doit lancer. Si la tâche compile seulement le fichier actif, le module `calcul.c` risque de manquer. Consultez la commande réellement affichée dans le terminal.