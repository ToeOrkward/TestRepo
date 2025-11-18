#ifndef MEMBRE_H_INCLUDED
#define MEMBRE_H_INCLUDED

#define MAX_STR 128

typedef struct {
    int cin;  // identifiant unique
    char firstname[30];
    char lastname[30];
    char dateofbirth[20];
    char gender[10]; // "Male" ou "Female"
    char phonenumber[20];
    char emailaddress[50];
    char address[100];
    char membershiptype[30]; // combo box
    char subscriptionstartdate[20];
    char subscriptionenddate[20];
    char paymentmethod[20]; // combo box
    float amountpaid;
    char paymentstatus[20]; // combo box
    char username[30];
    char password[30];
    char confirmpassword[30];
} membre;

/* Fonctions CRUD */
int ajouter_membre(const char *filename, membre m);
int modifier_membre(const char *filename, int cin, membre nouv);
int supprimer_membre(const char *filename, int cin);
membre chercher_membre(const char *filename, int cin);
int charger_membres(const char *filename, membre *tab, int max);
int rechercher_membres_par_nom(const char *filename, const char *critere, membre *tab, int max);

#endif /* MEMBRE_H_INCLUDED */

