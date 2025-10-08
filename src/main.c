#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "ppm_io.h"         
#include "ppm_operations.h"

#define MAX_LINE 1024
#define MAX_ARGS 16

// Prototypes des fonctions de commande (pour le main)
static void print_help(void);
static int split_cmdline(char *line, char **argv, int max);
static void cmd_size(const char *infile);
static void cmd_simple_op(const char *cmd, void (*op_func)(ImagePPM*), const char *infile, const char *outfile);
static void cmd_dom(char channel, int val, const char *infile, const char *outfile);
static void cmd_cut(const char *infile, int l1, int l2, int c1, int c2, const char *outfile);
static void cmd_fil(const char *infile, const char *outfile);


/* Les commandes de gestion d'image (wrapper pour I/O + Opérations) */

static void cmd_size(const char *infile) {
    ImagePPM *img = read_p3(infile);
    if (!img) { fprintf(stderr, "Fichier non trouve ou invalide.\n"); return; }
    printf("%dx%d\n", img->largeur, img->hauteur);
    printf("Nombre de pixels: %d\n", img->largeur * img->hauteur);
    free_image(img);
}

// Wrapper pour les opérations qui modifient l'image sur place (gris, neg)
static void cmd_simple_op(const char *cmd, void (*op_func)(ImagePPM*), const char *infile, const char *outfile) {
    ImagePPM *img = read_p3(infile);
    if (!img) { fprintf(stderr, "Fichier non trouve ou invalide\n"); return; }
    
    op_func(img); // Appel de la fonction d'opération (op_gris ou op_neg)
    
    if (!write_p3(outfile, img)) fprintf(stderr, "Echec ecriture %s\n", outfile);
    else printf("operation '%s' effectuee; %s cree\n", cmd, outfile);
    free_image(img);
}

static void cmd_dom(char channel, int val, const char *infile, const char *outfile) {
    if (channel != 'R' && channel != 'G' && channel != 'B') {
        fprintf(stderr, "Erreur: Le canal dominant doit être R, G ou B.\n");
        return;
    }
    ImagePPM *img = read_p3(infile);
    if (!img) { fprintf(stderr, "Fichier non trouve ou invalide\n"); return; }
    
    op_dom(img, channel, val);
    
    if (!write_p3(outfile, img)) fprintf(stderr, "Echec ecriture %s\n", outfile);
    else printf("operation 'dom %c %d' effectuee; %s cree\n", channel, val, outfile);
    free_image(img);
}

static void cmd_cut(const char *infile, int l1, int l2, int c1, int c2, const char *outfile) {
    ImagePPM *src_img = read_p3(infile);
    if (!src_img) { fprintf(stderr, "Fichier non trouve ou invalide\n"); return; }
    
    // Validation des paramètres de coupe (1-based)
    if (!(1 <= l1 && l1 <= l2 && l2 <= src_img->hauteur && 1 <= c1 && c1 <= c2 && c2 <= src_img->largeur)) {
        fprintf(stderr, "Parametres de coupe invalides (Assurez-vous: 1<=l1<=l2<=hauteur, 1<=c1<=c2<=largeur)\n");
        free_image(src_img);
        return;
    }
    
    ImagePPM *out_img = op_cut(src_img, l1, l2, c1, c2); // Création de la nouvelle image
    
    if (!out_img) {
        fprintf(stderr, "Erreur: Échec de l'allocation pour la coupe.\n");
    } else if (!write_p3(outfile, out_img)) {
        fprintf(stderr, "Echec ecriture %s\n", outfile);
    } else {
        printf("operation 'cut' effectuee; %s cree (%dx%d)\n", outfile, out_img->largeur, out_img->hauteur);
    }
    
    free_image(src_img);
    free_image(out_img);
}

static void cmd_fil(const char *infile, const char *outfile) {
    ImagePPM *src_img = read_p3(infile);
    if (!src_img) { fprintf(stderr, "Fichier non trouve ou invalide\n"); return; }
    
    ImagePPM *out_img = op_fil(src_img); // Création de la nouvelle image filtrée
    
    if (!out_img) {
        fprintf(stderr, "Erreur: Échec de l'allocation pour le filtre médian.\n");
    } else if (!write_p3(outfile, out_img)) {
        fprintf(stderr, "Echec ecriture %s\n", outfile);
    } else {
        printf("operation 'fil' effectuee; %s cree\n", outfile);
    }
    
    free_image(src_img);
    free_image(out_img);
}


/* Utilitaires du Menu */

static void print_help(void) {
    printf("Commandes disponibles:\n");
    printf("  size <fichier.ppm>\n");
    printf("  dom <R|G|B> <val> <infile.ppm> <outfile.ppm>   # val < 0: éclaircir, val >= 0: foncer\n");
    printf("  gris <infile.ppm> <outfile.ppm>                # Niveaux de gris (moyenne simple)\n");
    printf("  neg <infile.ppm> <outfile.ppm>                 # Négatif (complément à 255)\n");
    printf("  cut <infile.ppm> <l1> <l2> <c1> <c2> <outfile.ppm>  # l/c 1-based inclusifs\n");
    printf("  fil <infile.ppm> <outfile.ppm>                 # Filtre médian 3x3\n");
    printf("  help\n");
    printf("  quit\n");
}

// Découpe une ligne en arguments (similaire à argv)
static int split_cmdline(char *line, char **argv, int max) {
    int argc = 0;
    char *p = line;
    while (*p && argc < max) {
        while (isspace((unsigned char)*p)) p++;
        if (!*p) break;
        // Gestion simple des arguments non-quotés
        argv[argc++] = p;
        while (*p && !isspace((unsigned char)*p)) p++;
        if (*p) { *p = '\0'; p++; }
    }
    return argc;
}

/* Fonction Principale */
int main(void) {
    char line[MAX_LINE];
    char *argv[MAX_ARGS];
    
    printf("Application de traitement d'images PPM.\n");
    printf("Tapez 'help' pour la liste des commandes.\n");
    
    while (1) {
        printf("ppmviewer > ");
        if (!fgets(line, sizeof(line), stdin)) break;
        
        // Supprimer le saut de ligne
        size_t L = strlen(line);
        if (L > 0 && line[L-1] == '\n') line[L-1] = '\0';
        
        int argc = split_cmdline(line, argv, MAX_ARGS);
        if (argc == 0) continue;
        
        char *cmd = argv[0];
        
        if (strcmp(cmd, "quit") == 0) break;
        else if (strcmp(cmd, "help") == 0) print_help();
        
        else if (strcmp(cmd, "size") == 0) {
            if (argc < 2) { fprintf(stderr, "Usage: size <fichier.ppm>\n"); continue; }
            cmd_size(argv[1]);
        } 
        
        else if (strcmp(cmd, "dom") == 0) {
            if (argc < 5) { fprintf(stderr, "Usage: dom <R|G|B> <val> <infile> <outfile>\n"); continue; }
            
            char *channel_str = argv[1];
            int val = atoi(argv[2]);
            const char *infile = argv[3];
            const char *outfile = argv[4];
            
            if (strlen(channel_str) != 1) {
                fprintf(stderr, "Erreur: Le canal doit être R, G ou B (un seul caractère).\n"); continue;
            }
            char channel = toupper(channel_str[0]);
            
            cmd_dom(channel, val, infile, outfile);
        } 
        
        else if (strcmp(cmd, "gris") == 0) {
            if (argc < 3) { fprintf(stderr, "Usage: gris <infile> <outfile>\n"); continue; }
            cmd_simple_op(cmd, op_gris, argv[1], argv[2]);
        } 
        
        else if (strcmp(cmd, "neg") == 0) {
            if (argc < 3) { fprintf(stderr, "Usage: neg <infile> <outfile>\n"); continue; }
            cmd_simple_op(cmd, op_neg, argv[1], argv[2]);
        } 
        
        else if (strcmp(cmd, "cut") == 0) {
            if (argc < 7) { fprintf(stderr, "Usage: cut <infile> <l1> <l2> <c1> <c2> <outfile>\n"); continue; }
            // Les arguments sont argv[1]=infile, argv[2]=l1, argv[3]=l2, argv[4]=c1, argv[5]=c2, argv[6]=outfile
            int l1 = atoi(argv[2]);
            int l2 = atoi(argv[3]);
            int c1 = atoi(argv[4]);
            int c2 = atoi(argv[5]);
            cmd_cut(argv[1], l1, l2, c1, c2, argv[6]);
        } 
        
        else if (strcmp(cmd, "fil") == 0) {
            if (argc < 3) { fprintf(stderr, "Usage: fil <infile> <outfile>\n"); continue; }
            cmd_fil(argv[1], argv[2]);
        } 
        
        else {
            fprintf(stderr, "Commande inconnue: %s (tapez 'help')\n", cmd);
        }
    }
    printf("Au revoir.\n");
    return 0;
}
