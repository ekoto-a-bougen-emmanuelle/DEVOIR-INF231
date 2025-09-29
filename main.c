#include <stdio.h>
#include <stdlib.h>

// Liste simplement chaînée
typedef struct Cellule {
    int val;
    struct Cellule* suiv;
} Cellule;

// Liste doublement chaînée
typedef struct DCellule {
    int val;
    struct DCellule* prec;
    struct DCellule* suiv;
} DCellule;

// Liste circulaire simplement chaînée
typedef struct CCellule {
    int val;
    struct CCellule* suiv;
} CCellule;

// Liste circulaire doublement chaînée
typedef struct DCCellule {
    int val;
    struct DCCellule* prec;
    struct DCCellule* suiv;
} DCCellule;

void afficher_liste(Cellule* tete) {
    Cellule* temp = tete;
    while (temp) {
        printf("%d -> ", temp->val);
        temp = temp->suiv;
    }
    printf("NULL\n");
}

void afficher_listeD(DCellule* tete) {
    DCellule* temp = tete;
    while (temp) {
        printf("%d <-> ", temp->val);
        temp = temp->suiv;
    }
    printf("NULL\n");
}

void afficher_listeC(CCellule* tete) {
    if (!tete) { printf("Liste vide\n"); return; }
    CCellule* temp = tete;
    do {
        printf("%d -> ", temp->val);
        temp = temp->suiv;
    } while (temp != tete);
    printf("(retour a la tete)\n");
}

void afficher_listeDC(DCCellule* tete) {
    if (!tete) { printf("Liste vide\n"); return; }
    DCCellule* temp = tete;
    do {
        printf("%d <-> ", temp->val);
        temp = temp->suiv;
    } while (temp != tete);
    printf("(retour a la tete)\n");
}

//1.Suppression occurrences
void suppression_occurences(Cellule** tete, int element) {
    Cellule* courant = *tete;
    Cellule* prec = NULL;

    while (courant) {
        if (courant->val == element) {
            Cellule* asupprimer = courant;
            if (!prec) { 
                *tete = courant->suiv;
                courant = *tete;
            } else {
                prec->suiv = courant->suiv;
                courant = courant->suiv;
            }
            free(asupprimer);
        } else {
            prec = courant;
            courant = courant->suiv;
        }
    }
}

//2.Insertion triée (simple)
void inserer_listetriee(Cellule** tete, int valeur) {
    Cellule* newCellule = (Cellule*)malloc(sizeof(Cellule));
    newCellule->val = valeur;
    newCellule->suiv = NULL;

    if (*tete == NULL || (*tete)->val >= valeur) {
        newCellule->suiv = *tete;
        *tete = newCellule;
        return;
    }

    Cellule* courant = *tete;
    while (courant->suiv && courant->suiv->val < valeur) {
        courant = courant->suiv;
    }
    newCellule->suiv = courant->suiv;
    courant->suiv = newCellule;
}

//3.Insertion triée (double)
void inserer_listetrieedoublement(DCellule** tete, int valeur) {
    DCellule* newCellule = (DCellule*)malloc(sizeof(DCellule));
    newCellule->val = valeur;
    newCellule->suiv = NULL;
    newCellule->prec = NULL;

    if (*tete == NULL || (*tete)->val >= valeur) {
        newCellule->suiv = *tete;
        if (*tete) (*tete)->prec = newCellule;
        *tete = newCellule;
        return;
    }

    DCellule* courant = *tete;
    while (courant->suiv && courant->suiv->val < valeur) {
        courant = courant->suiv;
    }

    newCellule->suiv = courant->suiv;
    if (courant->suiv) courant->suiv->prec = newCellule;
    newCellule->prec = courant;
    courant->suiv = newCellule;
}

// 4.Insertion tête et queu(simple circulaire)
void inserttiontete_lci(CCellule** tete, int valeur) {
    CCellule* newCellule = (CCellule*)malloc(sizeof(CCellule));
    newCellule->val = valeur;

    if (*tete == NULL) {
        newCellule->suiv = newCellule;
        *tete = newCellule;
        return;
    }

    CCellule* temp = *tete;
    while (temp->suiv != *tete) temp = temp->suiv;
    temp->suiv = newCellule;
    newCellule->suiv = *tete;
    *tete = newCellule;
}

void insertionqueue_lci(CCellule** tete, int valeur) {
    CCellule* newCellule = (CCellule*)malloc(sizeof(CCellule));
    newCellule->val = valeur;

    if (*tete == NULL) {
        newCellule->suiv = newCellule;
        *tete = newCellule;
        return;
    }

    CCellule* temp = *tete;
    while (temp->suiv != *tete) temp = temp->suiv;
    temp->suiv = newCellule;
    newCellule->suiv = *tete;
}
//Insertion têteet queue (double circulaire)
void insertiontete_ldci(DCCellule** tete, int valeur) {
    DCCellule* newCellule = (DCCellule*)malloc(sizeof(DCCellule));
    newCellule->val = valeur;

    if (*tete == NULL) {
        newCellule->suiv = newCellule;
        newCellule->prec = newCellule;
        *tete = newCellule;
        return;
    }

    DCCellule* tail = (*tete)->prec;
    newCellule->suiv = *tete;
    newCellule->prec = tail;
    tail->suiv = newCellule;
    (*tete)->prec = newCellule;
    *tete = newCellule;
}

void insertionqueue_ldci(DCCellule** tete, int valeur) {
    DCCellule* newCellule = (DCCellule*)malloc(sizeof(DCCellule));
    newCellule->val = valeur;

    if (*tete == NULL) {
        newCellule->suiv = newCellule;
        newCellule->prec = newCellule;
        *tete = newCellule;
        return;
    }

    DCCellule* tail = (*tete)->prec;
    newCellule->suiv = *tete;
    newCellule->prec = tail;
    tail->suiv = newCellule;
    (*tete)->prec = newCellule;
}

int main() {
    Cellule* list = NULL;
    DCellule* dlist = NULL;
    CCellule* clist = NULL;
    DCCellule* dclist = NULL;

    int choix, valeur, element;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Lire et supprimer occurrences (liste simple)\n");
        printf("2. Insertion triée (liste simple)\n");
        printf("3. Insertion triée (liste double)\n");
        printf("4. Insertion tete/queue (liste circulaire simple)\n");
        printf("5. Insertion tete/queue (liste circulaire double)\n");
        printf("0. Quitter\n");
        printf("Choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Entrez valeur a inserer (liste simple): ");
                scanf("%d", &valeur);
                inserer_listetriee(&list, valeur);
                afficher_liste(list);
                printf("Valeur a supprimer : ");
                scanf("%d", &element);
                suppression_occurences(&list, element);
                afficher_liste(list);
                break;

            case 2:
                printf("Entrez valeur a inserer (liste simple triee): ");
                scanf("%d", &valeur);
                inserer_listetriee(&list, valeur);
                afficher_liste(list);
                break;

            case 3:
                printf("Entrez valeur a inserer (liste double triee): ");
                scanf("%d", &valeur);
                inserer_listetrieedoublement(&dlist, valeur);
                afficher_listeD(dlist);
                break;

            case 4:
                printf("1 = Insertion tete | 2 = Insertion queue : ");
                scanf("%d", &element);
                printf("Entrez valeur : ");
                scanf("%d", &valeur);
                if (element == 1) inserttiontete_lci(&clist, valeur);
                else insertionqueue_lci(&clist, valeur);
                afficher_listeC(clist);
                break;

            case 5:
                printf("1 = Insertion tete | 2 = Insertion queue : ");
                scanf("%d", &element);
                printf("Entrez valeur : ");
                scanf("%d", &valeur);
                if (element == 1) insertiontete_ldci(&dclist, valeur);
                else insertionqueue_ldci(&dclist, valeur);
                afficher_listeDC(dclist);
                break;

            case 0:
                printf("Au revoir !\n");
                break;

            default:
                printf("Choix invalide.\n");
        }

    } while (choix != 0);

    return 0;
}