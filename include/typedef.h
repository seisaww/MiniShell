/**
 * @file typedef.h
 * @brief Toutes les structures et constantes partagées du shell (CT02).
 *
 * Ce fichier est le « contrat » entre les deux parties du projet :
 *  - la partie Évaluation (découpage + analyse) REMPLIT une Ligne ;
 *  - la partie Exécution LIT cette Ligne et lance les commandes.
 * Toute modification de ce fichier se décide à deux.
 *
 * Conventions de nommage :
 *  - types, constantes et valeurs d'énumération en PascalCase : Commande, NbMaxCommandes, LienEt ;
 *  - fonctions et champs en camelCase : analyserLigne, nbArguments ;
 *  - paramètres avec un article : uneLigne, unTexte, leShell.
 */
#ifndef TypedefH
#define TypedefH

/* ------------------------------------------------------------------ */
/*  Limites                                                           */
/* ------------------------------------------------------------------ */

#define NbMaxCommandes  3   /**< Le sujet limite une ligne à 3 commandes. */
#define NbMaxArguments  64  /**< Arguments par commande (sans le NULL final). */
#define NbMaxJetons     128 /**< Jetons produits par l'automate pour une ligne. */
#define NbMaxAlias      32  /**< Nombre d'alias mémorisés. */

/* ------------------------------------------------------------------ */
/*  1. Découpage : l'automate transforme le texte en jetons            */
/* ------------------------------------------------------------------ */

/**
 * @brief États de l'automate de découpage.
 *
 * L'automate lit la ligne caractère par caractère. Son état dit
 * « où il en est » et décide de ce qu'il fait du caractère lu.
 */
typedef enum {
    EtatEntreMots,          /**< On saute des espaces, aucun mot en cours. */
    EtatDansMot,            /**< On accumule les caractères d'un mot. */
    EtatGuillemetsSimples,  /**< Entre '...' : tout est pris tel quel. */
    EtatGuillemetsDoubles,  /**< Entre "..." : espaces et opérateurs gardés. */
    EtatOperateur           /**< On lit un opérateur : & | ; < > */
} Etat;

/** @brief Nature d'un jeton produit par l'automate. */
typedef enum {
    JetonMot,          /**< Un mot : nom de commande, argument, nom de fichier. */
    JetonSequence,     /**< ;  */
    JetonEt,           /**< && */
    JetonOu,           /**< || */
    JetonTube,         /**< |  */
    JetonArrierePlan,  /**< &  */
    JetonEntree,       /**< <  */
    JetonSortie,       /**< >  */
    JetonAjout,        /**< >> */
    JetonHeredoc       /**< << */
} TypeJeton;

/** @brief Un jeton : sa nature, et son texte quand c'est un mot. */
typedef struct {
    TypeJeton type;   /**< Nature du jeton. */
    char     *texte;  /**< Texte alloué (JetonMot), NULL sinon. */
} Jeton;

/* ------------------------------------------------------------------ */
/*  2. Analyse : les jetons sont rangés dans une Ligne                 */
/* ------------------------------------------------------------------ */

/** @brief Opérateur qui relie une commande à la suivante. */
typedef enum {
    LienAucun,     /**< Pas de commande après (dernière de la ligne). */
    LienSequence,  /**< ;  : la suivante s'exécute dans tous les cas. */
    LienEt,        /**< && : la suivante seulement si code retour == 0. */
    LienOu,        /**< || : la suivante seulement si code retour != 0. */
    LienTube       /**< |  : la sortie de l'une devient l'entrée de l'autre. */
} Lien;

/** @brief Mode d'ouverture du fichier de sortie. */
typedef enum {
    SortieEcrase,  /**< >  : O_WRONLY | O_CREAT | O_TRUNC  */
    SortieAjoute   /**< >> : O_WRONLY | O_CREAT | O_APPEND */
} ModeSortie;

/** @brief Une commande simple et ses redirections. */
typedef struct {
    char      *arguments[NbMaxArguments + 1]; /**< arguments[0] = nom ; terminé par NULL (pour execvp). */
    int        nbArguments;                   /**< Nombre d'arguments, nom compris. */
    char      *fichierEntree;                 /**< Fichier de <, ou NULL. */
    char      *fichierSortie;                 /**< Fichier de > ou >>, ou NULL. */
    ModeSortie modeSortie;                    /**< > ou >> (si fichierSortie != NULL). */
    char      *delimiteur;                    /**< Mot de fin du <<, ou NULL. */
} Commande;

/** @brief Une ligne complète tapée au prompt (3 commandes au plus). */
typedef struct {
    Commande commandes[NbMaxCommandes]; /**< Les commandes, dans l'ordre. */
    Lien     liens[NbMaxCommandes];     /**< liens[i] relie commandes[i] et commandes[i+1]. */
    int      nbCommandes;               /**< Nombre de commandes remplies (0 à 3). */
    int      arrierePlan;               /**< 1 si la ligne se termine par &. */
} Ligne;

/* ------------------------------------------------------------------ */
/*  3. État du shell, partagé par tous les modules                     */
/* ------------------------------------------------------------------ */

/** @brief Un alias : ll -> ls -al. */
typedef struct {
    char *nom;     /**< Nom de l'alias (ll). */
    char *valeur;  /**< Texte qui le remplace (ls -al). */
} Alias;

/** @brief Ce que le shell doit retenir d'une ligne à l'autre. */
typedef struct {
    int   dernierCode;           /**< Code retour de la dernière commande ($?). */
    int   quitter;               /**< Mis à 1 par la commande interne exit. */
    int   modeBatch;             /**< 1 si lancé avec -c. */
    Alias lesAlias[NbMaxAlias];  /**< Table des alias. */
    int   nbAlias;               /**< Nombre d'alias dans la table. */
} Shell;

#endif /* TypedefH */
