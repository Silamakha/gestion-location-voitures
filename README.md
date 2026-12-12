# Gestion d'une agence de location de voitures (C)

Application console en langage C pour gérer l'agence de location de voitures fictive Tukki ak jamm, basée à Dakar : clients, voitures et locations, avec sauvegarde dans des fichiers texte. 

## Fonctionnalités

L'application propose un menu principal avec trois sous-menus.

**Gestion des clients**
- Ajouter un client
- Afficher la liste des clients
- Rechercher un client à partir de son numéro
- Modifier un client
- Supprimer un client

**Gestion des voitures**
- Ajouter une voiture
- Afficher la liste des voitures
- Rechercher une voiture à partir de son code
- Modifier une voiture
- Supprimer une voiture

**Gestion des locations**
- Ajouter une nouvelle location (avec contrôle de l'existence du client et de la voiture)
- Afficher la liste des locations
- Rechercher les locations d'un même client
- Rechercher les locations d'une même voiture
- Modifier l'état d'une location
- Supprimer une location
- Afficher les voitures les plus fréquemment louées
- Afficher les clients ayant effectué le plus de locations

## Structures de données

Trois structures C (`Client`, `Voiture`, `Location`) et une structure `Date`, stockées dans des tableaux de taille fixe.

| Structure | Champs |
|---|---|
| `Client` | numéro, nom, profession |
| `Voiture` | code, marque, modèle, nombre d'exemplaires total, nombre d'exemplaires disponibles, tarif journalier |
| `Location` | numéro de location, numéro de client, code de voiture, date de début, nombre de jours, tarif, coût total, état |

Capacités maximales : 14 clients, 15 voitures, 20 locations (constantes `MaxClient`, `MaxVoiture`, `MaxLocation`).

## Fichiers de données

Les données sont lues au démarrage puis réécrites à chaque modification. Les fichiers sont cherchés dans le **dossier courant** : ils doivent se trouver à côté de l'exécutable.

| Fichier | Format d'une ligne |
|---|---|
| `client.txt` | `numéro nom profession` |
| `voiture.txt` | `code marque modèle total disponibles tarif` |
| `location.txt` | `numLocation numClient codeVoiture jj/mm/aaaa nbJours tarif coûtTotal ÉTAT` |


## Compilation et exécution (Windows)

Avec Code::Blocks : ouvrir `projet.cbp`, puis compiler et lancer le projet.

En ligne de commande, avec GCC (MinGW) installé, depuis le dossier du projet :

```
gcc main.c -o main.exe
main.exe
```

> Le programme utilise `system("cls")` et des caractères de dessin de la console Windows : il est prévu pour Windows. Sous Linux ou macOS, remplace `cls` par `clear` dans le code.


## Auteur

Silamakha DRAME 