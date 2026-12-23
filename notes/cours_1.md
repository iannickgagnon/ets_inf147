# INF147 — Notes du cours 1

**Table des matières**

- [1. Variables et mémoire](#variables)
- [2. Types et représentation](#types)
- [3. Expressions et conversions](#expressions) 
- [4. Affichage et valeurs de retour](#affichage)
- [5. Constantes et prétraitement](#constantes)
- [6. Fonctions et modules](#fonctions)
- [7. Compilation et diagnostic](#compilation)
- [8. Exercices](#exercices) et [corrigé](#corrige)

<a id="variables"></a>

## 1. Variables et mémoire

### Nom, valeur, type et adresse

Une **variable** est un **objet** auquel on associe un **nom**. En C, un objet est une région de stockage pouvant contenir une **valeur**. Le nom permet de désigner cet objet dans le programme, tandis que le **type** détermine la nature des valeurs qu'il peut représenter. Son **adresse** indique l'emplacement qu'il occupe en mémoire.

Pour illustrer ces différentes notions, considérons la déclaration d'une variable nommée `temp_celsius`, de type `int`, initialisée à la valeur `-4` :

```c
int temp_celsius = -4;
```

| Notion | Dans cet exemple | Ce qu’elle indique |
|---|---|---|
| Identificateur | `temp_celsius` | Le nom employé dans le code. |
| Type | `int` | Les valeurs possibles et les règles de calcul. |
| Valeur | `-4` | Le contenu de la variable. |
| Adresse | `&temp_celsius` | L’emplacement de l’objet. |

### Déclaration, initialisation et affectation

Une **déclaration** introduit un nom et précise son type. Une **définition** réserve un espace de stockage. Une **initialisation** donne à l'objet sa valeur initiale, tandis qu'une **affectation** modifie sa valeur.

Dans l'exemple précédent, la variable `temp_celsius` est **déclarée** de type entier (`int`) et **initialisée** à `-4`. Son identificateur indique qu'elle représente une température exprimée en degrés Celsius.

> [!NOTE]
> Dans le cadre de ce cours, les règles de nommage suivantes doivent être respectées :
>
> - Les noms de variables sont **descriptifs**.
> - Les noms de variables sont écrits en **snake_case** : lettres minuscules et mots séparés par des traits de soulignement (`_`).
> - Lorsqu'une variable représente une grandeur physique, son unité est indiquée en **suffixe** (p. ex. `temp_celsius`, `distance_m`, `vitesse_ms`).

### Lecture d'une variable non initialisée

En C, une variable peut être déclarée sans être initialisée :

```c
int temp_celsius;
```

Une variable locale non initialisée possède une **valeur indéterminée**. L'espace mémoire qui lui est réservé peut contenir des données résiduelles.

Le code suivant est syntaxiquement valide, mais la lecture d'une variable non initialisée entraîne un **comportement indéfini** :

```c
// Déclaration sans affectation
int temp_celsius;
printf("%d\n", temp_celsius);

// Affectation de la valeur -4
temp_celsius = -4;
printf("%d\n", temp_celsius);
```

Dans cet exemple, la fonction `printf` affiche la valeur de son deuxième argument, `temp_celsius`, sous la forme d'un entier décimal (`%d`). Nous reviendrons sur cette fonction ultérieurement.

Exemple de résultat possible :

```text
17256
-4
```

Ce résultat n'est pas garanti et peut varier d'une exécution à l'autre. En toute rigueur, le comportement indéfini de la première lecture peut compromettre le déroulement de l'ensemble du programme, y compris le second affichage (c.-à-d. `-4`).

### Portée et durée de vie (TODO: À déplacer dans le cours sur les fonctions)

La **portée** concerne la visibilité de l'identificateur dans le code, tandis que la **durée de vie** concerne l'existence de l'objet en mémoire pendant l'exécution.

#### Notion de portée

La portée d'une variable locale s'étend de sa déclaration jusqu'à la fin du bloc dans lequel elle est déclarée. Un bloc est délimité par des accolades (`{ }`) et peut lui-même contenir d'autres blocs.

```c
int a = 10;

{
    int b = 20;
    printf("%d\n", a); // Valide
    printf("%d\n", b); // Valide
}

printf("%d\n", a); // Valide
printf("%d\n", b); // Invalide
```

La variable `a` est accessible depuis le bloc interne, mais la variable `b` n'est pas accessible depuis le bloc externe.

#### Notion de durée de vie

Une variable locale ordinaire possède une durée de stockage dite **automatique**. Son existence est liée à l'exécution du bloc auquel elle appartient. Lorsque l'exécution quitte ce bloc, l'objet cesse d'exister et l'espace mémoire qu'il occupait peut être réutilisé.

Chaque appel de fonction crée donc de nouveaux objets pour ses variables locales ordinaires.

```c
void exemple(void)
{
    int compteur = 0;
    compteur = compteur + 1;
    printf("%d\n", compteur);
}

int main(void)
{
    exemple();
    exemple();
    return 0;
}
```

Résultat :

```text
1
1
```

La variable `compteur` ne conserve pas sa valeur entre les deux appels. Le second appel crée un nouvel objet, qui est à son tour initialisé à `0`.

Cela ne signifie pas que les deux objets occupent nécessairement des adresses différentes. Un même emplacement mémoire peut être réutilisé par plusieurs objets dont les durées de vie ne se chevauchent pas.

> [!NOTE]
> La portée répond à la question **« où peut-on employer ce nom dans le code ? »**, tandis que la durée de vie répond à la question **« quand cet objet existe-t-il en mémoire ? »**.

<a id="types"></a>

## 2. Types et représentation

### 2.1 Comment choisir un type ?

Commencez par préciser ce que représente la donnée, les valeurs extrêmes possibles et les calculs prévus. Un capteur peut fournir une lecture entière de 0 à 4 095 et une tension de 0 à 3,3 V. Les deux nombres décrivent la même mesure à des étapes différentes.

| Besoin | Déclaration possible | Justification |
|---|---|---|
| Température entière, parfois négative | `int degres = -4;` | Un entier signé accepte des valeurs négatives. |
| Nombre d’impulsions | `unsigned int impulsions = 12u;` | Le compteur possède une plage non négative. Il faut prévoir ce qui arrive à sa limite. |
| Tension calculée | `double tension = 1.65;` | Le calcul conserve une partie fractionnaire. |
| Nombreuses mesures de précision modérée | `float mesure = 1.65f;` | Un `float` occupe généralement moins de mémoire qu’un `double`. |
| Symbole d’unité | `char unite = 'V';` | Un seul caractère du jeu de base suffit. |
| État d’un interrupteur | `bool ferme = true;` | Le nom et le type expriment une réponse oui/non. |

En C17, `<stdbool.h>` fournit `bool`, `true` et `false`. Lors de la conversion d’un nombre en booléen, zéro donne faux et toute autre valeur, même négative, donne vrai. Le type `void` sert notamment à indiquer qu’une fonction ne retourne aucune valeur ou que sa liste de paramètres est vide.

### 2.2 Comment lire un octet ?

Un **bit** peut prendre deux valeurs. Avec trois bits, on forme 2 × 2 × 2 = 8 combinaisons. Avec huit bits, on en forme 256. La valeur maximale d’un entier non signé sur huit bits est 255, puisque zéro utilise déjà une combinaison.

Pour décoder `00011001` en binaire non signé, associez une puissance de deux à chaque position en partant de la droite.

| Poids | 128 | 64 | 32 | 16 | 8 | 4 | 2 | 1 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| Bit | 0 | 0 | 0 | 1 | 1 | 0 | 0 | 1 |
| Contribution | 0 | 0 | 0 | 16 | 8 | 0 | 0 | 1 |

La somme vaut 16 + 8 + 1 = **25**. En hexadécimal, on regroupe les bits par quatre. Les groupes `0001` et `1001` donnent `0x19`. Dans le code C, `25` et `0x19` désignent donc la même valeur.

### 2.3 Comment représenter un entier négatif ?

Sur les machines du cours, les entiers signés utilisent le **complément à deux**. Pour un entier signé de huit bits, le bit de gauche a un poids de −128. Les sept autres conservent leurs poids positifs.

| Bits | Lecture non signée | Lecture signée en complément à deux |
|---|---:|---:|
| `00000000` | 0 | 0 |
| `01111111` | 127 | 127 |
| `10000000` | 128 | −128 |
| `11111011` | 251 | −5 |
| `11111111` | 255 | −1 |

Pour `11111011`, les sept bits de droite valent 123. La lecture signée donne −128 + 123 = −5. La lecture non signée donne 128 + 123 = 251. **Les bits seuls ne suffisent donc pas pour déterminer la valeur.**

Sur *n* bits sans remplissage, l’intervalle non signé va de 0 à 2ⁿ − 1. En complément à deux, l’intervalle signé va de −2ⁿ⁻¹ à 2ⁿ⁻¹ − 1. Le côté négatif possède une valeur de plus parce que le côté positif partage ses combinaisons avec zéro.

### 2.4 Quelle place occupe chaque type ?

Les tailles suivantes sont courantes dans les environnements 64 bits du cours. C17 permet d’autres représentations. `short` signifie `short int` et `unsigned` signifie `unsigned int`.

| Type | Windows avec MSYS2 UCRT64 | macOS et Linux usuels |
|---|---:|---:|
| `char`, `signed char`, `unsigned char` | 1 octet | 1 octet |
| `short` | 2 octets | 2 octets |
| `int` | 4 octets | 4 octets |
| `long` | 4 octets | 8 octets |
| `long long` | 8 octets | 8 octets |
| `float` | 4 octets | 4 octets |
| `double` | 8 octets | 8 octets |

Le C garantit `sizeof(char) == 1`. La macro `CHAR_BIT` indique le nombre de bits de cette unité de mémoire, soit huit sur les postes usuels. `char`, `signed char` et `unsigned char` sont trois types distincts. Le choix du signe de `char` dépend de l’implémentation.

**Programme de vérification** — `tailles.c`

```c
#include <limits.h>
#include <stdio.h>

int main(void)
{
    printf("Bits par unite : %d\n", CHAR_BIT);
    printf("Taille de int : %zu\n", sizeof(int));
    printf("Taille de long : %zu\n", sizeof(long));
    printf("Intervalle de int : %d a %d\n", INT_MIN, INT_MAX);
    printf("Maximum de unsigned int : %u\n", UINT_MAX);
    return 0;
}
```

`sizeof` est un opérateur. Son résultat a le type entier non signé `size_t`. Les parenthèses sont obligatoires autour d’un nom de type, comme dans `sizeof(int)`. Pour une variable ordinaire, `sizeof mesure` et `sizeof(mesure)` sont équivalents.

**Quand la largeur fait partie du problème.** Un protocole qui réserve exactement 16 bits à une mesure justifie `uint16_t`, fourni par `<stdint.h>` sur les plateformes qui disposent de ce type. Un convertisseur de 12 bits peut produire 4 096 codes de 0 à 4 095. Ils tiennent dans un `uint16_t`, mais le type accepte aussi 4 096. Le programme doit donc vérifier séparément les limites du capteur.

### 2.5 Pourquoi les flottants sont-ils approximatifs ?

À droite du point binaire, les positions valent 1/2, 1/4, 1/8, etc. Ainsi, 2,5 s’écrit exactement 10.1 en base deux. Pour 0,1, il faudrait une infinité de chiffres binaires, comme pour 1/3 en décimal. La machine conserve une approximation.

Un nombre flottant normalisé se décrit par un signe, une partie significative et un exposant. La partie significative détermine la précision. L’exposant permet de représenter des ordres de grandeur très différents. À précision fixe, l’écart entre deux valeurs représentables augmente en général avec leur grandeur.

```c
float a = 0.1f;
double b = 0.1;
printf("%.12f\n", a);
printf("%.12f\n", b);
```

Sur les plateformes usuelles du cours, on obtient `0.100000001490` et `0.100000000000`. La deuxième approximation est assez proche pour que l’arrondi à douze décimales masque l’écart. Demander plus de chiffres à `printf` ne rend pas la mesure plus précise.

Un `float` courant offre environ 7 chiffres significatifs et un `double` environ 16. Ces chiffres se comptent à partir du premier chiffre significatif, y compris ceux avant la virgule. Pour les calculs du cours, `double` est un bon choix de départ.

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

### A. Lire la mémoire

Un octet contient `11110110`. Calculez sa valeur si on l’interprète comme un `unsigned char`, puis comme un `signed char`. Quelle information manque si l’on connaît uniquement les bits ?

### B. Retrouver la fraction perdue

Déterminez les valeurs de `a`, `b` et `c`. Pour chaque ligne, donnez le type de l’opération de division.

```c
double a = (5 + 8) / 2;
double b = (double)((5 + 8) / 2);
double c = (5 + 8) / 2.0;
```

### C. Choisir des données de test

Un capteur renvoie une lecture de 0 à 1 023 pour une tension comprise entre 0 et 5 V. Un programme utilise `double volts = lecture / 1023 * 5.0;` avec une lecture de type `int`. Proposez trois lectures qui permettent de vérifier les deux bornes et de révéler l’erreur. Corrigez le calcul.

### D. Prévoir un dépassement

Le carré de 46 341 tient-il dans un `int` de 32 bits ? Proposez une expression sûre pour calculer ce carré et le format de sortie correspondant.

### E. Distinguer substitution et calcul

```c
#define PAS 1 + 2
int distance = 4 * PAS;
```

Quelle valeur obtient-on ? Donnez deux corrections, une avec une macro et l’autre avec une variable qualifiée `const`.

### F. Raisonner sur un appel

Avec la fonction `carre` de la section 6, que valent `x` et `y` après les lignes suivantes ? Expliquez chaque conversion.

```c
double x = -3.8;
double y = carre(x);
```

### G. Localiser une erreur de construction

Le fichier `main.c` inclut `calcul.h`. La commande `gcc -c main.c -o main.o` réussit. La commande `gcc main.o -o programme` échoue en mentionnant `carre`. Pourquoi la première commande a-t-elle réussi ? Donnez les commandes manquantes pour obtenir l’exécutable.

### H. Concevoir une fonction moyenne

Écrivez une fonction `double moyenne(int a, int b)` qui donne 6,5 pour 5 et 8. Elle doit également fonctionner pour deux arguments égaux à `INT_MAX` sur les postes du cours. Expliquez pourquoi remplacer uniquement `2` par `2.0` peut être insuffisant.

---

<a id="corrige"></a>

## Corrigé raisonné

**A.** La somme des poids donne 128 + 64 + 32 + 16 + 4 + 2 = **246**. En complément à deux, le poids de gauche devient −128. On obtient **−10**, soit 246 − 256. Il faut connaître le type et la convention de représentation.

**B.** `a` et `b` valent **6,0**. Dans les deux expressions, la division a le type `int`. La conversion explicite de `b` arrive après la division. Pour `c`, le diviseur a le type `double`. La division produit **6,5**.

**C.** Les lectures 0 et 1 023 donnent bien 0 et 5 V, même avec la formule fautive. À 512, le quotient entier donne zéro. Le calcul corrigé `5.0 * lecture / 1023` donne environ **2,5024 V**. Un test au milieu de l’intervalle distingue les deux formules.

**D.** 46 341² = **2 147 488 281**, soit 4 634 de plus que `INT_MAX`. Écrivez `long long r = 46341LL * 46341;` puis `printf("%lld\n", r);`. Le suffixe `LL` élargit le calcul avant la multiplication.

**E.** `4 * 1 + 2` vaut **6**. Avec `#define PAS (1 + 2)`, on obtient 12. L’autre solution consiste à déclarer `const int pas = 1 + 2;` puis à écrire `int distance = 4 * pas;`.

**F.** `x` conserve sa valeur initiale, approximativement −3,8. Le paramètre entier reçoit −3 par troncature vers zéro. La fonction retourne l’entier 9, que l’initialisation de `y` convertit en **9,0**.

**G.** Le prototype suffit pour compiler l’appel. Il reste à produire le fichier objet contenant la définition, puis à l’inclure dans la liaison.

```bash
gcc -std=c17 -c calcul.c -o calcul.o
gcc main.o calcul.o -o programme
```

**H.** Dans `(a + b) / 2.0`, l’addition de deux `int` peut déborder avant la division. Convertir un opérande avant l’addition suffit ici.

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
| Appels, `sizeof`, conversions explicites et opérations multiplicatives | 6.5.2.2, 6.5.3.4, 6.5.4 et 6.5.5 |
| Déclarations, définitions de fonctions et prétraitement | 6.7, 6.9.1 et 6.10 |
| Sorties formatées | 7.21.6.1 et 7.21.6.3 |

