#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#define MaxClient 14
#define MaxVoiture 15
#define MaxLocation 20
struct Date
{
    int jours;
    int mois;
    int annee;
};
typedef struct Date Date;
//****************Structure pour représenter un client******************
struct Client
{
    int numClient;
    char nomClient[20];
    char professClient[50];
};
typedef struct Client Client;
//****************Structure pour représenter une voiture***************
struct Voiture
{
    int codeVoiture;
    char marqVoiture[50];
    char modVoiture[50];
    int nbrExTotal;
    int nbrExDispo;
    int tarifVoiture;
};
typedef struct Voiture Voiture;
//*****************Structure pour représnter une location**************
struct Location
{
    int numClient;
    int numLoc;
    int codeVoiture;
    Date datDebut;
    int nbrJours;
    int tarStanVoiture;
    int coutTotal;
    char etatLocation[50];
};
typedef struct Location Location;
int Nbclients=0;
int Nbvoitures=0;
int Nblocations=0;
Client ListeClient[MaxClient];
Voiture ListeVoiture[MaxVoiture];
Location ListeLocation[MaxLocation];
void Menu()
{
	int choixPrincipal,LN;
	 choixPrincipal=MenuPrincipal();

		switch(choixPrincipal)
		{
			case 1 :  system("cls");
			GestionClient();
		    break;
		    case 2 : system("cls");
		    GestionVoiture();
		    break;
		    case 3 : system("cls");
		    GestionLocation();
		    case 4 :
		    	 exit(0);
		    default : printf("\n\t Erreur");
		}

}
void SauvegardeClient()
{
    int i=0;
    FILE *fichier;
    fichier=fopen("client.txt", "w+");
    if (fichier==NULL)
    {
        printf("Erreur: Impossible d'ouvrir le fichier de SauvegardeClient");
    }
    for(i=0;i<Nbclients;i++)
    {
        fprintf(fichier, "%d %s %s\n", ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient);
    }
    fclose(fichier);
}
int ChargementClient()
    {
        FILE *fichier=NULL;
        fichier=fopen("client.txt", "r");
        if(fichier != NULL)
        {
                while(fscanf(fichier, "%d %s %s\n", &ListeClient[Nbclients].numClient, ListeClient[Nbclients].nomClient, ListeClient[Nbclients].professClient) != EOF)
               {
                   Nbclients++;
               }
        }
        return Nbclients;
        fclose(fichier);
    }

int Recherche(int numrech)
	{
	    int i;
	    for (i=0;i<Nbclients;i++)
        {
           if(ListeClient[i].numClient==numrech)
           {
               return 1;
           }
        }
        return -1;
	}

void ajoutClient()
    {
        int i,rep,reponse,r,num;
        Client cl;
        do
        {
            if(Nbclients>=MaxClient)
                {
                    printf("\n\t Nombre maximal de client est atteint\n");
                    return;
                }
            printf("\t Numero client               : ");
            scanf("%d", &num);
            while(num<0)
            {
                printf("\n\t Numero incorrect, donnez un bon numero    : ");
                scanf("%d", &num);
            }
            for (i=0;i<Nbclients;i++)
            {
                while(ListeClient[i].numClient==num)
                {
                    printf("\n\t Erreur: Numero client deja utilise");
                    printf("\n\t Entrer un nouveau numero de client : ");
                    scanf("%d", &num);
                }
            }
            cl.numClient = num;
            printf("\n\t Nom client                  : ");
            scanf("%s", cl.nomClient);
            printf("\n\t Profession client           : ");
            scanf("%s", cl.professClient);
            if(cl.numClient==NULL || strcmp(cl.nomClient,"")==NULL || strcmp(cl.professClient,"")==NULL)
            {
                printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                return;
            }
            ListeClient[Nbclients] = cl;
            Nbclients++;
            SauvegardeClient();
        printf("\n\t OK\n");
        printf("\n\t Souhaitez-vous ajouter un autre client 1(oui)/2(non)? : ");
        scanf("%d", &r);
        system("cls");
        }
        while(r==1);
    }
    void afficheClients()
    {
        int i;
        if (Nbclients==0)
        {
            printf("\n\t Erreur: La liste est vide");
        }
        else
        {
            printf("--------------------------------------------------------------------------------------\n");
            printf("-NUMERO_CLIENT------------------------NOM -------------------------PROFESSION---------\n");
            printf("--------------------------------------------------------------------------------------\n");
    	for (i=0;i<Nbclients;i++)
        {
            printf("   %d                                 %s                          %s\n", ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient);
        }
        printf("\n\n Nombre de clients charges    : %d", Nbclients);
        }
}

void rechercheClient()
{

        int i;
	    int numR;
        if (Nbclients==0)
        {
            printf("\n\t Erreur: La liste est vide");
        }
        else
        {
            printf("\n\t Entrer le numero client a rechercher\n");
            scanf("%d", &numR);
            for (i=0; i<Nbclients; i++)
            {
                if (ListeClient[i].numClient==numR)
                {
                printf("-------------------------------------------------------------------\n");
                printf("*******************Information du client numero %d ****************\n", numR);
                printf("\n\t -Nom: %s\n", ListeClient[i].nomClient);
                printf("\n\t -Profession: %s\n", ListeClient[i].professClient);
                return;
                }
            }
            if (ListeClient[i].numClient != numR)
            {
            printf("\n\t Ce client n'est pas dans la liste des clients");
            }
        }

}
void modifierClient()
{
    Client cl;
    int i,num,choix,k=0;
        if(Nbclients==0)
        {
            printf("\n\t Erreur: La liste est vide");
            return;
        }
        for (i=0;i<Nbclients;i++)
        {
            printf(" %d    %s    %s\n", ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient);

	    }
	 printf("\n\t\t Saisir le numero de Client que vous souhaitez modifier : ");
	 scanf("%d",&num);
    system("cls");
    for (i=0;i<Nbclients;i++)
    {
        if(ListeClient[i].numClient==num)
        {
            printf("\n %d  %s  %s",ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient);
            do
        		{
        		printf("\n\n\t     Veuillez choisir Ce que Vous voulez Modifier  : \n");
        		printf("\t\t\t Numero       ------------- 1\n");
        		printf("\t\t\t Nom          ------------- 2\n");
        		printf("\t\t\t Profession   ------------- 3\n");
        		printf("\t\t\t\t CHOIX : ");
        		scanf("%d",&choix);
        		system("cls");
        		}
            while(choix<1 || choix>3);
        		switch(choix)
        		{
        			case 1 : system("cls");
					printf("\n\t Entrer le nouveau numero      : ");
					scanf("%d",&cl.numClient);
                    while(cl.numClient<0)
                    {
                        printf("\n\t Numero incorrect, donnez un bon numero    : ");
                        scanf("%d", &cl.numClient);
                    }
                    while(Recherche(cl.numClient)==1)
                        {
                           printf("\n\t Erreur: Numero client deja utilise\n");
                            printf("\n\t Entrer un nouveau numero de client    : ");
                            scanf("%d", &cl.numClient);
                        }
                        if(cl.numClient==NULL)
                        {
                            printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                            return;
                        }
                     ListeClient[i].numClient=cl.numClient;
                    SauvegardeClient();
                    break;
                    case 2 : system("cls");
                    printf("\n\t nouveau Nom       : ");
                    scanf("%s",ListeClient[i].nomClient);
                    if(strcmp(ListeClient[i].nomClient, "")==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    return;
                    }
                    SauvegardeClient();
                    break;
                    case 3 : system("cls");
                    printf("\n\t nouvelle profession    : ");
                    scanf("%s",ListeClient[i].professClient);
                    if(strcmp(ListeClient[i].professClient, "")==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    return;
                    }
                    SauvegardeClient();
                    break;
        		}
        		k=1;
        }
    }
    if(k==1)
    {
       printf("\n\t La modifiction a bien ete effectue");
   }
   else
    {
        printf("\n\t Ce numero ne correspond pas a aucun client de liste des clients");
    }
}
void supprimerClient()
{
    int i,num,k=0,rep,j;
    if(Nbclients==0)
    {
        printf("\n\t Erreur: La liste est vide");
        return;
    }
    for (i=0;i<Nbclients;i++)
    {
        printf(" %d    %s    %s\n", ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient);
    }
    printf("\n\t\t Saisir le numero du Client que vous souhaitez supprimer : ");
    scanf("%d",&num);
    system("cls");
    for (i=0;i<Nbclients;i++)
    {
        if(ListeClient[i].numClient==num)
        {
            debut:
            printf("\n %d  %s  %s  ",ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient);
            printf("\n\t Voulez-vous vraiment supprimer ce client ? 1(oui)/2(non) : ");
            scanf("%d", &rep);
            break;
        }
    }
    if (rep==1)
    {
        for (j=i;j<Nbclients;j++)
        {
            ListeClient[j]=ListeClient[j+1];
        }
    Nbclients--;
    k=1;
        if(k==1)
        {
            printf("\n\t La suppression de ce client a ete effectuee avec succes ! ");
        }
    }
    else if(rep==2)
    {
        goto fin;
    }
    else
    {
        printf("\n\t Le client que vous souhaitez supprimer n'existe pas dans la liste des clients");
    }
    fin:
    SauvegardeClient();
}

int GestionClient()
{
	int choix,numClient,num;
	int R;
	menu:
	printf("\n                               \xda\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xbf");
	printf("\n                               \xb3 Gestion client  \xb3");
	printf("\n                               \xc0\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xd9");
	printf("\n\n");
    printf("\n               \xc9\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbb");
    printf("\n               \xba                                               \xba");
    printf("\n               \xba    Ajouter client.........................1   \xba");
    printf("\n               \xba    Afficher la liste des Clients..........2   \xba");
    printf("\n               \xba    Rechercher client......................3   \xba");
    printf("\n               \xba    Modifier client........................4   \xba");
    printf("\n               \xba    Supprimer client.......................5   \xba");
    printf("\n               \xba    Retour.................................6   \xba");
    printf("\n               \xba                                               \xba");
    printf("\n               \xc8\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbc");
    printf("\n\n                                Votre choix  :  ");
    scanf("%d",&choix);
     switch(choix)
    {
    	case 1 : system("cls");
    	ajoutClient();
    	debut:
		printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
		    GestionClient();
		}
		else if(R==0)
        {
           exit(0);
        }
		else
        {
            goto debut;
        }
    	case 2 : system("cls");
		afficheClients();
		printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
			system("cls");
	     	GestionClient();
	     }
		else if(R==0)
        {
          exit(0);
        }
    	else
        {
            goto debut;
        }
    	case 3 :system("cls");
    	rechercheClient();
    	printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
	     	GestionClient();
	     }
		else if(R==0)
        {
            exit(0);
        }
        else
    	{
    	    goto debut;
    	}
    	case 4 : system("cls");
    	    modifierClient();
    	printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
            system("cls");
	     	GestionClient();
	     }
		else if (R==0)
        {
           exit(0);
        }
    	else
        {
            goto debut;
        }
    	case 5: system("cls");
    	    supprimerClient();
    	printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		     system("cls");
	     	GestionClient();
        }
		else if(R==0)
        {
          exit(0);
        }
    	else
        {
            goto debut;
        }
    	case 6 :  system("cls");
    		Menu();
    		break;
    	default : system("cls");
    	    goto menu;

    }
}

int MenuPrincipal()
{
    int choix;

	printf("\n                               \xda\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xbf");
	printf("\n                               \xb3 Menu Principal  \xb3");
	printf("\n                               \xc0\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xd9");

    printf("\n\n");

    printf("\n               \xc9\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbb");
    printf("\n               \xba                                              \xba");
    printf("\n               \xba    Gestion clients.......................1   \xba");
    printf("\n               \xba    Gestion voitures......................2   \xba");
    printf("\n               \xba    Location..............................3   \xba");
    printf("\n               \xba    Quitter...............................4   \xba");
    printf("\n               \xba                                              \xba");
    printf("\n               \xc8\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbc");
    printf("\n\n                                Votre choix  :  ");

    scanf("%d",&choix);

    return choix;
}

void SauvegardeVoiture()
{
    int i;
    FILE *fichier;
    fichier=fopen("voiture.txt","w+");
    if (fichier==NULL)
    {
        printf("Erreur: Impossible d'ouvrir le fichier de SauvegardeVoiture");
    }
    else
    {
        for(i=0;i<Nbvoitures;i++)
        {
            fprintf(fichier,"%d        %s        %s       %d       %d      %d \n", ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, ListeVoiture[i].nbrExTotal, ListeVoiture[i].nbrExDispo, ListeVoiture[i].tarifVoiture);
        }
    }
    fclose(fichier);
}

int ChargementVoiture()
{
    FILE *fichier=NULL;
    fichier=fopen("voiture.txt", "r");
    if(fichier != NULL)
    {
                while(fscanf(fichier, "%d %s %s %d %d %d \n", &ListeVoiture[Nbvoitures].codeVoiture, ListeVoiture[Nbvoitures].marqVoiture, ListeVoiture[Nbvoitures].modVoiture, &ListeVoiture[Nbvoitures].nbrExTotal, &ListeVoiture[Nbvoitures].nbrExDispo, &ListeVoiture[Nbvoitures].tarifVoiture) != EOF)
               {
                   Nbvoitures++;
               }
    }
    return Nbvoitures;
    fclose(fichier);
}

int RechercheCode(int coderech)
{
    int i;
    for (i=0;i<Nbvoitures;i++)
        {
            if(ListeVoiture[i].codeVoiture==coderech)
            {
                return 1;
            }
        }
        return -1;
}
void ajoutVoiture()
{
    Voiture voit;
    int i,rep,num;
    do
    {
        if(Nbvoitures>=MaxVoiture)
            {
                printf("\n\t Nombre maximal de voiture est atteint\n");
                return;
            }
        printf("\n\t Code voiture                     : ");
        scanf("%d", &num);
        while(num<0)
            {
                printf("\n\t Code incorrect, donnez un bon code    : ");
                scanf("%d", &num);
            }
        for(i=0;i<Nbvoitures;i++)
        {
            while(ListeVoiture[i].codeVoiture==num)
            {
                printf("\n\t Erreur: Code voiture deja utilise");
                printf("\n\t Entrer un nouveau code de voiture : ");
                scanf("%d", &num);
            }
        }
        voit.codeVoiture=num;
        printf("\n\t Marque voiture                  : ");
        scanf("%s", voit.marqVoiture);
        printf("\n\t Modele voiture                  : ");
        scanf("%s", voit.modVoiture);
        printf("\n\t Nombre d'exemplaire total       : ");
        scanf("%d", &voit.nbrExTotal);
        while(voit.nbrExTotal<0)
            {
                printf("\n\t Erreur, donnez un nombre correct : ");
                scanf("%d", &voit.nbrExTotal);
            }
        printf("\n\t Nombre d'exemplaire disponible  : ");
        scanf("%d", &voit.nbrExDispo);
        while(voit.nbrExDispo<0)
            {
                printf("\n\t Erreur, donnez un nombre correct : ");
                scanf("%d", &voit.nbrExDispo);
            }
        while(voit.nbrExDispo>voit.nbrExTotal)
            {
                printf("\n\t Erreur: Nombre d'exemplaire disponible ne peut pas superieur a nombre d'exemplaire total");
                printf("\n\t Nombre d'exemplaire disponible  : ");
                scanf("%d", &voit.nbrExDispo);
            }
        printf("\n\t Tarif journalier                : ");
        scanf("%d", &voit.tarifVoiture);
        while(voit.tarifVoiture<0)
        {
            printf("\n\t Erreur: Tarif incorrect");
            printf("\n\t Donner un bon tarif journalier                : ");
            scanf("%d", &voit.tarifVoiture);
        }
        if (voit.codeVoiture==NULL || strcasecmp(voit.marqVoiture,"")==0 || strcasecmp(voit.modVoiture,"")==0 || voit.nbrExTotal==NULL || voit.tarifVoiture==NULL)
        {
            printf("\n\t Erreur: Donnees insufissantes en entrees\n");
            return;
        }
        ListeVoiture[Nbvoitures]=voit;
        Nbvoitures++;
        SauvegardeVoiture();
        printf("\n\t OK\n");
        printf("\n\t Souhaitez-vous ajouter une autre voiture 1(oui)/2(non)? : ");
        scanf("%d",&rep);
        system("cls");
        }
        while(rep==1);
}
void afficheVoiture()
{
        int i;
        if(Nbvoitures==0)
        {
            printf("\n\t Erreur: La liste est Vide");
        }
        else
        {
            printf("-----------------------------------------------------------------------------------------------------------------------------------\n");
            printf("CODE-----MARQUE ------------ MODELE --------- NOMBRE D'EXEMPLAIRE TOTAL ----- NOMBRE D'EXEMPLAIRE DISPONIBLE ----- TARIF JOURNALIER\n");
            printf("-----------------------------------------------------------------------------------------------------------------------------------\n");
    	for(i=0;i<Nbvoitures;i++)
        {
            printf("%d       %s                  %s                   %d                                  %d                             %d FCFA\n",ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, ListeVoiture[i].nbrExTotal, ListeVoiture[i].nbrExDispo, ListeVoiture[i].tarifVoiture);
        }
        printf("\n\n Nombre de voitures chargees    : %d", Nbvoitures);
        }
}
void rechercheVoiture()
{
    int i;
    int numR;
    if(Nbvoitures==0)
    {
        printf("\n\t Erreur: La liste est Vide");
        return;
    }
    printf("\n\t Entrer le code de voiture a rechercher\n");
    scanf("%d", &numR);
    for (i=0; i<Nbvoitures; i++)
    {
        if (ListeVoiture[i].codeVoiture==numR)
        {
                printf("---------------------------------------------------------------------\n");
                printf("*******************Information du voiture de code %d ****************\n", numR);
                printf("\n\t -Marque                        : %s\n", ListeVoiture[i].marqVoiture);
                printf("\n\t -Modele                        : %s\n", ListeVoiture[i].modVoiture);
                printf("\n\t -Nombre d'exempliare total     : %d\n", ListeVoiture[i].nbrExTotal);
                printf("\n\t -Nombre d'exemplaire disponible: %d\n", ListeVoiture[i].nbrExDispo);
                printf("\n\t -Tarif journalier              : %d FCFA\n", ListeVoiture[i].tarifVoiture);
                return;
        }
    }
    if (ListeVoiture[i].codeVoiture != numR)
        {
            printf("\n\t Cette voiture n'existe pas dans le fichier");
        }
}

void modifierVoiture()
{
    Voiture voit;
    int i,choix,k=0,code;
    if(Nbvoitures==0)
    {
        printf("\n\t Erreur: La liste est Vide");
        return;
    }
        for (i=0;i<Nbvoitures;i++)
        {
            printf("%d       %s       %s           %d        %d          %d FCFA\n",ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, ListeVoiture[i].nbrExTotal, ListeVoiture[i].nbrExDispo, ListeVoiture[i].tarifVoiture);
	    }
	 printf("\n\t\t Saisir le code de voiture que vous souhaitez modifier : ");
	 scanf("%d",&code);
    system("cls");
    for (i=0;i<Nbvoitures;i++)
    {
        if(ListeVoiture[i].codeVoiture==code)
        {
            printf("%d       %s       %s           %d        %d          %d FCFA\n",ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, ListeVoiture[i].nbrExTotal, ListeVoiture[i].nbrExDispo, ListeVoiture[i].tarifVoiture);
            do
        		{
        		    printf("\n \t     Veuillez choisir Ce que Vous voulez Modifier  : \n");
                    printf("\t\t\t Code                           --------- 1\n");
                    printf("\t\t\t Marque                         --------- 2\n");
                    printf("\t\t\t Modele                         --------- 3\n");
                    printf("\t\t\t Nombre d'exemplaire total      --------- 4\n");
                    printf("\t\t\t Nombre d'exemplaire disponible --------- 5\n");
                    printf("\t\t\t Tarif jounalier                --------- 6\n");
                    printf("\t\t\t\t CHOIX : ");
                    scanf("%d",&choix);
        		}while(choix<1 || choix>6);

        		switch(choix)
        		{
        			case 1 : system("cls");
					printf("\t \t Entrer le nouveau code      : ");
					scanf("%d",&voit.codeVoiture);
                    while(voit.codeVoiture<0)
                    {
                        printf("\n\t Code incorrect, donnez un bon code    : ");
                        scanf("%d", &voit.codeVoiture);
                    }
                    while(RechercheCode(voit.codeVoiture)==1)
                        {
                           printf("\n\t Erreur: Code voiture deja utilise\n");
                            printf("\n\t Entrer un nouveau code de voiture    : ");
                            scanf("%d", &voit.codeVoiture);
                        }
                    if (voit.codeVoiture==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    return;
                    }
                    ListeVoiture[i].codeVoiture=voit.codeVoiture;
                    SauvegardeVoiture();
                    break;
                    case 2 : system("cls");
                    printf("\t\t Nouvelle marque       : ");
                    scanf("%s",ListeVoiture[i].marqVoiture);
                    if (strcmp(ListeVoiture[i].marqVoiture, "")==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    return;
                    }
                    SauvegardeVoiture();
                    break;
                    case 3 : system("cls");
                    printf("\t\t Nouveau modele        : ");
                    scanf("%s",ListeVoiture[i].modVoiture);
                    if(strcmp(ListeVoiture[i].modVoiture, "")==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    return;
                    }
                    SauvegardeVoiture();
                    break;
                    case 4 : system("cls");
                    printf("\t\t Nombre d'exemplaire total        : ");
                    scanf("%d",&ListeVoiture[i].nbrExTotal);
                    if(ListeVoiture[i].nbrExTotal==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    return;
                    }
                    SauvegardeVoiture();
                    break;
                    case 5 : system("cls");
                    printf("\t\t Nombre d'exemplaire disponible        : ");
                    scanf("%d",&ListeVoiture[i].nbrExDispo);
                    while(ListeVoiture[i].nbrExDispo>ListeVoiture[i].nbrExTotal)
                    {
                        printf("\n\t Erreur: Nombre d'exemplaire disponible ne peut pas superieur a nombre d'exemplaire total\n");
                        printf("\n\t Nombre d'exemplaire disponible  : ");
                        scanf("%d", &ListeVoiture[i].nbrExDispo);
                    }
                    SauvegardeVoiture();
                    break;
                    case 6 : system("cls");
                    printf("\t\t Tarif journalier        : ");
                    scanf("%d",&ListeVoiture[i].tarifVoiture);
                    while (ListeVoiture[i].tarifVoiture==0)
                    {
                    printf("\n\t Erreur: Donnees insufissantes en entrees\n");
                    }
                    SauvegardeVoiture();
                    break;
        		}
        		k=1;
            }
    }
    if(k==1)
    {
       printf("\n\t La modification a bien ete effectue");
    }
    else
    {
        printf("\n\t ce code ne correspond pas à aucune voiture dans la liste des voiture");
    }
}

void supprimerVoiture()
{
    int i,code,k=0,rep,j;
    if(Nbvoitures==0)
    {
        printf("\n\t Erreur: La liste est Vide");
        return;
    }
    for (i=0;i<Nbvoitures;i++)
        {
            printf("%d         %s                  %s                   %d                    %d                   %d FCFA\n",ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, ListeVoiture[i].nbrExTotal, ListeVoiture[i].nbrExDispo, ListeVoiture[i].tarifVoiture);
	    }
    printf("\n\t\t Saisir le code de voiture que vous souhaitez supprimer : ");
    scanf("%d",&code);
    system("cls");
    for (i=0;i<Nbclients;i++)
    {

        if(ListeVoiture[i].codeVoiture==code)
        {
            debut:
            printf("%d       %s        %s        %d          %d        %d FCFA\n",ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, ListeVoiture[i].nbrExTotal, ListeVoiture[i].nbrExDispo, ListeVoiture[i].tarifVoiture);
            printf("\n\n\t Voulez-vous vraiment supprimer cette voiture ? 1(oui)/2(non) : ");
            scanf("%d", &rep);
            break;
        }
    }
    if (rep==1)
    {
        for(j=i;j<Nbvoitures;j++){
            ListeVoiture[j]=ListeVoiture[j+1];
        }
        Nbvoitures--;
        k=1;
        if(k==1)
        {
            printf("\n\t\t La suppression de cette voiture a ete effectuee avec succes ! ");
        }
    }
    else if(rep==2)
    {
        goto fin;
    }
    else
    {
        printf("\n\t Erreur: La voiture que vous souhaitez supprimer n'existe pas dans la liste des voiture");
    }
    fin:
    SauvegardeVoiture();
}

int GestionVoiture()
{
	int choix;
	int R;
	menu:
	printf("\n                               \xda\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xbf");
	printf("\n                               \xb3 Gestion Voiture \xb3");
	printf("\n                               \xc0\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xd9");
	printf("\n\n");
    printf("\n               \xc9\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbb");
    printf("\n               \xba                                               \xba");
    printf("\n               \xba    Ajouter voiture.........................1  \xba");
    printf("\n               \xba    Afficher la liste des voitures..........2  \xba");
    printf("\n               \xba    Rechercher voiture......................3  \xba");
    printf("\n               \xba    Modifier voiture........................4  \xba");
    printf("\n               \xba    Supprimer voiture.......................5  \xba");
    printf("\n               \xba    Retour..................................6  \xba");
    printf("\n               \xba                                               \xba");
    printf("\n               \xc8\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbc");
    printf("\n\n                                Votre choix  :  ");
    scanf("%d",&choix);
     switch(choix)
    {
    	case 1 : system("cls");
    	     ajoutVoiture();
    	     debut:
		printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
		    GestionVoiture();
		}
		else if(R==0)
        {
           exit(0);
        }
		else
        {
            goto debut;
        }
    	case 2 :system("cls");
    	    afficheVoiture();
		printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
	     	GestionVoiture();
	     }
		else if(R==0)
        {
           exit(0);
        }
        else
        {
            goto debut;
        }
    	case 3 :system("cls");
    	rechercheVoiture();
    	printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
	     	GestionVoiture();
	     }
		else if(R==0)
        {
           exit(0);
        }
    	else
        {
            goto debut;
        }
    	case 4 : system("cls");
    	    modifierVoiture();
    	printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
	     	GestionVoiture();
	     }
		else if (R==0)
        {
           exit(0);
        }
        else
        {
             goto debut;
        }
    	case 5: system("cls");
    	    supprimerVoiture();
    	printf("\n\n \t \t Voulez-vous continuez ? 1(oui)/0(non) :   ");
		scanf("%d",&R);
		if(R==1)
		{
		    system("cls");
	     	GestionVoiture();
        }
		else if(R==0)
        {
           exit(0);
        }
    	else
        {
            goto debut;
        }
    	case 6 :  system("cls");
    		Menu();
    		break;
    	default : system("cls");
                goto menu;
    }
}

void SauvegardeLocation()
{
    int i;
    FILE *fichier;
    fichier=fopen("location.txt", "w+");
    if (fichier==NULL)
    {
        printf("Erreur: Impossible d'ouvrir le fichier de SauvegardeLocation");
    }
    else
    {
        for(i=0;i<Nblocations;i++)
        {
            fprintf(fichier, "%d  %d   %d   %d/%d/%d   %d   %d   %d   %s \n",ListeLocation[i].numLoc, ListeLocation[i].numClient, ListeLocation[i].codeVoiture, ListeLocation[i].datDebut.jours, ListeLocation[i].datDebut.mois, ListeLocation[i].datDebut.annee, ListeLocation[i].nbrJours, ListeLocation[i].tarStanVoiture, ListeLocation[i].coutTotal, ListeLocation[i].etatLocation);
        }
    }
    fclose(fichier);
}
int ChargementLocation()
{
    FILE *fichier=NULL;
    fichier=fopen("location.txt", "r");
    if(fichier != NULL)
    {
        while(fscanf(fichier, "%d %d %d %d/%d/%d %d %d %d %s \n", &ListeLocation[Nblocations].numLoc, &ListeLocation[Nblocations].numClient, &ListeLocation[Nblocations].codeVoiture, &ListeLocation[Nblocations].datDebut.jours, &ListeLocation[Nblocations].datDebut.mois, &ListeLocation[Nblocations].datDebut.annee, &ListeLocation[Nblocations].nbrJours, &ListeLocation[Nblocations].tarStanVoiture, &ListeLocation[Nblocations].coutTotal, ListeLocation[Nblocations].etatLocation) != EOF)
        {
            Nblocations++;
        }
    }
    return Nblocations;
    fclose(fichier);
}
int RechNumLoc(int num)
{
    int i;
    for(i=0;i<Nblocations;i++)
    {
        if(num==ListeLocation[i].numLoc)
        {
            return 1;
        }
    }
    return -1;
}
void ajoutLocation()
{
    system("cls");
    int rp,k=0,i,index;
    Location Loc;
    Voiture V;
    do
    {
        if(Nblocations>=MaxLocation)
        {
            printf("\n\t Nombre maximal de location est atteint");
            return;
        }
        printf("\n\t Veillez entrer les informations suivants : \n");
        printf("\n\t Numero location : ");
        scanf("%d",&Loc.numLoc);
        while(RechNumLoc(Loc.numLoc)==1)
        {
        printf("\n\t Erreur: Numero location deja utilise, donner un nouveau numero de location : ");
        scanf("%d",&Loc.numLoc);
        }
        printf("\n\t Numero Client   : ");
        scanf("%d",&Loc.numClient);
        if(Recherche(Loc.numClient)==-1)
        {
        printf("\n\t Erreur: Client inconnu\n");
        return;
        }
        printf("\n\t Code Voiture    : ");
        scanf("%d",&Loc.codeVoiture);
        if (RechercheCode(Loc.codeVoiture)==-1)
        {
            printf("\n\t Erreur: Voiture inconnue\n");
            return;
        }
        else
        {
           for (i=0;i<Nbvoitures;i++)
            {
                if(ListeVoiture[i].codeVoiture==Loc.codeVoiture)
                {
                index=i;
                break;
                }
            }
        }
        if (ListeVoiture[i].nbrExDispo==0)
        {
        printf("\n\t Erreur: Pas d'exemplaire disponible pour cette voiture");
        return;
        }
        else
        {
        ListeVoiture[index].nbrExDispo--;
        ListeVoiture[i].nbrExDispo=ListeVoiture[index].nbrExDispo;
        }
        printf("\n\t Date de debut jj/mm/aaaa    : ");
        scanf("%d %d %d", &Loc.datDebut.jours,&Loc.datDebut.mois,&Loc.datDebut.annee);
        while(Loc.datDebut.jours<1 || Loc.datDebut.jours>31 || Loc.datDebut.mois<0 || Loc.datDebut.mois>12 || Loc.datDebut.annee<1000 )
        {
        printf("Erreur: Format de incorrect");
        printf("\n\t Date de debut jj/mm/aaaa    : \n");
        scanf("%d %d %d", &Loc.datDebut.jours,&Loc.datDebut.mois,&Loc.datDebut.annee);

        }
        printf("\n\t Nombre de jour  : ");
        scanf("%d", &Loc.nbrJours);
        for (i=0;i<ListeVoiture;i++)
        {
        if(ListeVoiture[i].codeVoiture==Loc.codeVoiture)
        {
            Loc.tarStanVoiture=ListeVoiture[i].tarifVoiture;
            break;
        }
        }
        Loc.coutTotal=Loc.tarStanVoiture*Loc.nbrJours;
        printf("\n\t Etat du Voiture : ");
        scanf("%s", Loc.etatLocation);
        if(Loc.numLoc==NULL || Loc.numClient==NULL || Loc.codeVoiture==NULL || Loc.nbrJours==NULL || Loc.tarStanVoiture==NULL || strcmp(Loc.etatLocation,"")==0)
        {
        printf("\n\t Erreur: Donnees insuffusant en entrees");
        return;
        }
        ListeLocation[Nblocations]=Loc;
        Nblocations++;
        SauvegardeLocation();
        SauvegardeVoiture();
         printf("\n\t OK\n");
         printf("\n\t Souhaitez-vous ajouter une autre location 1(oui)/0(non) : ");
         scanf("%d",&rp);
         system("cls");
        }
        while(rp==1);
	}
void afficheLocation()
	{
	    int i;
	    if (Nblocations==0)
        {
            printf("\n\t Erreur: La liste est vide");
        }
        else
        {
            printf("\n\t\t NUMERO LOCATION || NUMERO CLIENT  || CODE VOITURE   || DATE DE DEBUT       || NOMBRE DE JOUR || TARIF STANDART   ||   COUT TOTAL     || ETAT DE LOCATION  ");
            printf("\n\t\t   ------------    ----------------   ---------------        ---------------   ---------------       -----------     ------------------   -----------------");
            for (i=0;i<Nblocations;i++)
            {
            printf("\n\t\t     %d           ||    %d           ||  %d             || %d/%d/%d          || %d             || %d FCFA     || %d FCFA    || %s \n                  ",ListeLocation[i].numLoc,ListeLocation[i].numClient,ListeLocation[i].codeVoiture,ListeLocation[i].datDebut.jours,ListeLocation[i].datDebut.mois,ListeLocation[i].datDebut.annee,ListeLocation[i].nbrJours,ListeLocation[i].tarStanVoiture,ListeLocation[i].coutTotal,ListeLocation[i].etatLocation);
            }
        }
	}

void RechLocClient()
{
    int num,i,k=0,l=0;
    if (Nblocations==0)
    {
        printf("\n\t Erreur: La liste est vide");
        return;
    }
    printf("\n\t Numero client: ");
    scanf("%d", &num);
    for(i=0;i<Nblocations;i++)
    {
        if(num==ListeLocation[i].numClient)
        {
            k++;
            l=1;
        }
    }
    if(l==1)
    {
    printf("\n\t\t *********************************** Informations de location du client numero %d *********************************** \n",num);
    for(i=0;i<Nbclients;i++)
    {
        if(ListeClient[i].numClient==num)
        {
            printf("\n\t NOM: %s", ListeClient[i].nomClient);
            printf("\n\t Profession: %s\n", ListeClient[i].professClient);
        }
    }
    printf("\n\t\t CODE VOITURE   || DATE DE DEBUT       || NOMBRE DE JOUR || TARIF STANDART   ||   COUT TOTAL     || ETAT DE LOCATION  ");
    printf("\n\t\t  ----------------   ---------------        ---------------   ---------------       -----------        ------------------");
    for(i=0;i<k;i++)

    {
            printf("\n\t             %d          || %d/%d/%d          || %d             || %d FCFA       || %d FCFA  || %s \n                 \n ",ListeLocation[i].codeVoiture,ListeLocation[i].datDebut.jours,ListeLocation[i].datDebut.mois,ListeLocation[i].datDebut.annee,ListeLocation[i].nbrJours,ListeLocation[i].tarStanVoiture,ListeLocation[i].coutTotal,ListeLocation[i].etatLocation);
    }
    }
    else
    {
        printf("\n\t Erreur: Client inconnu \n");
    }
}
void RechLocVoiture()
{
    int code,k=0,l=0,i;
    if (Nblocations==0)
    {
        printf("\n\t Erreur: La liste est vide");
        return;
    }
    printf("\n\t Code voiture: ");
    scanf("%d", &code);
    for(i=0;i<Nblocations;i++)
    {
        if(code==ListeLocation[i].codeVoiture)
        {
            k++;
            l=1;
        }
    }
    if(l==1)
    {
        printf("\n*********************************Informations de location du voiture de code %d *******************************************\n", code);
        for(i=0;i<Nbvoitures;i++)
        {
            if(code==ListeVoiture[i].codeVoiture)
            {
                printf("\n\t Marque : %s", ListeVoiture[i].marqVoiture);
                printf("\n\t Modele : %s\n", ListeVoiture[i].modVoiture);
            }
        }
    printf("\n\t\t NUMERO CLIENT   || DATE DE DEBUT       || NOMBRE DE JOUR || TARIF STANDART   ||   COUT TOTAL     || ETAT DE LOCATION  ");
    printf("\n\t\t  ----------------   ---------------        ---------------   ---------------       -----------        ------------------");
    for(i=0;i<k;i++)

    {
            printf("\n\t             %d           || %d/%d/%d          || %d             || %d FCFA      || %d FCFA  || %s \n                 \n ",ListeLocation[i].numClient,ListeLocation[i].datDebut.jours,ListeLocation[i].datDebut.mois,ListeLocation[i].datDebut.annee,ListeLocation[i].nbrJours,ListeLocation[i].tarStanVoiture,ListeLocation[i].coutTotal,ListeLocation[i].etatLocation);
    }
    }
    else
    {
        printf("\n\t Erreur: Voiture inconnu \n");
    }
}
void modifierEtaLoc()
{
   int i,num,k;
   if (Nblocations==0)
        {
            printf("\n\t Erreur: La liste est vide");
        }
        else
        {
            printf("\n\t\t NUMERO LOCATION  ||  NUMERO CLIENT  || CODE VOITURE   || DATE DE DEBUT       || NOMBRE DE JOUR || TARIF STANDART   ||    COUT TOTAL      || ETAT DE LOCATION  ");
            printf("\n\t\t  ------------      ----------------   ---------------        ---------------   ---------------       -----------        ---------------   ------------------");
            for (i=0;i<Nblocations;i++)
            {
            printf("\n\t\t      %d           ||     %d           ||  %d             || %d/%d/%d          || %d             || %d FCFA     || %d FCFA      ||       %s \n                  ",ListeLocation[i].numLoc,ListeLocation[i].numClient,ListeLocation[i].codeVoiture,ListeLocation[i].datDebut.jours,ListeLocation[i].datDebut.mois,ListeLocation[i].datDebut.annee,ListeLocation[i].nbrJours,ListeLocation[i].tarStanVoiture,ListeLocation[i].coutTotal,ListeLocation[i].etatLocation);
            }
        }
        printf("\n\t Entrer le numero de location que vous souhaitez modifier son etat de location ? : ");
        scanf("%d",&num);
        for(i=0;i<Nblocations;i++)
        {
            if(num==ListeLocation[i].numLoc)
            {
                printf("\n\t Nouveau etat de location : ");
                scanf("%s", ListeLocation[i].etatLocation);
                k=1;
                break;
            }
        }
        if(k==1)
        {
           printf("\n\t La modification a ete effectuee avec succes! \n");
        }
         else
        {
            printf("\n\t Erreur: Cette location n'existe pas \n");
            return;
        }
        SauvegardeLocation();
}
void supprimerLocation()
{
    int num,rep,j,k=0,i,index;
    Location Loc;
    if (Nblocations==0)
        {
            printf("\n\t Erreur: La liste est vide");
        }
        else
        {
            printf("\n\t\t NUMERO LOCATION  ||  NUMERO CLIENT  || CODE VOITURE   || DATE DE DEBUT       || NOMBRE DE JOUR || TARIF STANDART   ||    COUT TOTAL      || ETAT DE LOCATION  ");
            printf("\n\t\t  ------------      ----------------   ---------------        ---------------   ---------------       -----------        ---------------   ------------------");
            for (i=0;i<Nblocations;i++)
            {
            printf("\n\t\t      %d           ||     %d           ||  %d             || %d/%d/%d          || %d             || %d FCFA     || %d FCFA      ||       %s \n                  ",ListeLocation[i].numLoc,ListeLocation[i].numClient,ListeLocation[i].codeVoiture,ListeLocation[i].datDebut.jours,ListeLocation[i].datDebut.mois,ListeLocation[i].datDebut.annee,ListeLocation[i].nbrJours,ListeLocation[i].tarStanVoiture,ListeLocation[i].coutTotal,ListeLocation[i].etatLocation);
            }
            printf("\n\t Saisir le numero de location que vous souhaitez  supprimer : ");
            scanf("%d", &num);
            for(i=0;i<Nblocations;i++)
            {
                if(ListeLocation[i].numLoc==num)
                {
                    system("cls");
                printf("\n\t\t NUMERO LOCATION  ||  NUMERO CLIENT  || CODE VOITURE   || DATE DE DEBUT       || NOMBRE DE JOUR || TARIF STANDART   ||    COUT TOTAL      || ETAT DE LOCATION  ");
                printf("\n\t\t  ------------      ----------------   ---------------        ---------------   ---------------       -----------        ---------------   ------------------");
                printf("\n\t\t      %d           ||     %d           ||  %d             || %d/%d/%d          || %d             || %d FCFA     || %d FCFA      ||       %s \n                  ",ListeLocation[i].numLoc,ListeLocation[i].numClient,ListeLocation[i].codeVoiture,ListeLocation[i].datDebut.jours,ListeLocation[i].datDebut.mois,ListeLocation[i].datDebut.annee,ListeLocation[i].nbrJours,ListeLocation[i].tarStanVoiture,ListeLocation[i].coutTotal,ListeLocation[i].etatLocation);
                printf("\n\t Voulez-vous vraiment supprimer cette location ? 1(oui)/2(non) : ");
                scanf("%d", &rep);
                break;
                }
            }
            if(rep==1)
            {

                for(j=i;j<Nblocations;j++)
                {
                    ListeLocation[j]=ListeLocation[j+1];
                }
                Nblocations--;
                for (i=0;i<Nbvoitures;i++)
                {
                if(ListeVoiture[i].codeVoiture==Loc.codeVoiture)
                {
                index=i;
                break;
                }
                }
                ListeVoiture[index].nbrExDispo++;
                ListeVoiture[i].nbrExDispo=ListeVoiture[index].nbrExDispo;
                k=1;
            }
                if(k=1)
                    {
                    printf("\n\t La suppression de cette location a ete effectuee avec succes ! \n");
                    }
            else if(rep==2)
            {
                goto fin;
            }
            else
            {
               printf("\n\t Aucune location avec ce client");
            }
        }
        fin:
        SauvegardeLocation();
}
void afficherVoituresPlusfreq()
{
    int i, j, max = 0,c;
    int Max[Nbvoitures];
    int plusLouees[Nbvoitures];
    for (i = 0; i < Nbvoitures; i++)
    {
        c = 0;
        for (j = 0; j < Nblocations; j++)
        {
            if (ListeLocation[j].codeVoiture == ListeVoiture[i].codeVoiture)
            {
                c++;
            }
        }
        Max[i] = c;
        if (Max[i] > max)
        {
            max = Max[i];
        }
    }
    if (max > 0)
    {
        printf("\n\t Voitures les plus frequemment louees :\n");
        for (i = 0; i < Nbvoitures; i++)
        {
            if (Max[i] == max)
            {
                printf("\n Code : %d \n Marque : %s\n Modele : %s \n Nombre de locations : %d\n",  ListeVoiture[i].codeVoiture, ListeVoiture[i].marqVoiture, ListeVoiture[i].modVoiture, max);
            }
        }
    }
    else
    {
        printf("\n\t Aucune location\n");
    }
}
void ClientsPlusFreq()
{
    int i, j, max = 0,c;
    int Max[Nbclients];
    for (i = 0; i < Nbclients; i++)
    {
        c = 0;
        for (j = 0; j < Nblocations; j++)
        {
            if (ListeLocation[j].numClient == ListeClient[i].numClient)
            {
                c++;
            }
        }
        Max[i] = c;
        if (Max[i] > max)
        {
            max = Max[i];
        }
    }
    if (max > 0)
    {
        printf("\n\t Clients ayant effectue le plus de locations :\n");
        for (i = 0; i < Nbclients; i++)
        {
            if (Max[i] == max)
            {
                printf("\n- Client numero %d \n- NOM : %s \n -Profession : %s \n- Nombre de locations : %d\n", ListeClient[i].numClient, ListeClient[i].nomClient, ListeClient[i].professClient, max);
            }
        }
    }
    else
    {
        printf("\n\t Aucune reservation\n");
    }
}


int GestionLocation()
{
	int rep,Id;
	int choix;
	menu:
	printf("\n                               \xda\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xbf");
	printf("\n                               \xb3     Location    \xb3");
	printf("\n                               \xc0\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xc4\xd9");
	printf("\n\n");
	printf("\n               \xc9\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbb");
    printf("\n               \xba                                                                 \xba");
    printf("\n               \xba    Ajouter une nouvelle Location.......................1        \xba");
    printf("\n               \xba    Afficher la liste des locations.....................2        \xba");
    printf("\n               \xba    Rechercher les locations pour un meme client........3        \xba");
    printf("\n               \xba    Rechercher les locations pour une meme voiture......4        \xba");
    printf("\n               \xba    Modifier l'etat d'une location......................5        \xba");
    printf("\n               \xba    Supprimer une location..............................6        \xba");
    printf("\n               \xba    Voitures les plus frequemment louees................7        \xba");
    printf("\n               \xba    Clients ayant effectue le plus de locations.........8        \xba");
    printf("\n               \xba    Retour..............................................9        \xba");
    printf("\n               \xba                                                                 \xba");
    printf("\n               \xc8\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xcd\xbc");
    printf("\n\n                                Votre choix  :  ");
    scanf("%d",&choix);
    switch(choix)
    {
    	case 1 : ajoutLocation();
    	debut:
    	printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep==1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 2 : system("cls");
            afficheLocation();
		printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 3 : system("cls");
            RechLocClient();
		printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 4 : system("cls");
            RechLocVoiture();
		printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 5 : system("cls");
            modifierEtaLoc();
		printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 6 : system("cls");
            supprimerLocation();
        printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 7 : system("cls");
           afficherVoituresPlusfreq();
        printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
        case 8 : system("cls");
           ClientsPlusFreq();
        printf("\n\t\t Voulez-vous Continuer ? 1(oui)/0(non) : ");
    	scanf("%d",&rep);
    	if(rep=1)
    	{
    		system("cls");
    		GestionLocation();
		}
		else if(rep==0)
		{
			exit(0);
		}
		else
        {
            goto debut;
        }
		case 9 : system("cls");
		   Menu();
    		break;
    	default : system("cls");
                goto menu;


    }
}
int main()
{
    ChargementVoiture();
    ChargementClient();
    ChargementLocation();
    int choixPrincipal,LN;
    debut:
    choixPrincipal=MenuPrincipal();
		switch(choixPrincipal)
		{

			case 1 : system("cls");
			GestionClient();
		    break ;
		    case 2 :system("cls");
		    GestionVoiture();
		    case 3 : system("cls");
		    GestionLocation();
		    case 4 :
		    	 exit(0);
		    default : system("cls");
		        goto debut;
		}
        return 0;
}
