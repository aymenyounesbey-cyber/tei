#include <stdio.h>
#include <stdlib.h>
#include "projet.h"

int main() {
    char buffer[256];
    
    printf("--- Calculette RPN & Gnuplot ---\n");
    printf("Entrez votre expression RPN (ex: x 2 ^ sin) : ");
    
    if (fgets(buffer, 256, stdin) == NULL) return 1;

    Pile p = traduction(buffer);

    // 1. Generation du fichier de donnees
    FILE *f = fopen("points.dat", "w");
    if (!f) return 1;

    for (float x = -10.0; x <= 10.0; x += 0.05) {
        fprintf(f, "%f %f\n", x, evalpile(&p, x));
    }
    fclose(f);

    printf("Lancement de Gnuplot...\n");

    // 2. Commande Gnuplot
    // On utilise des guillemets simples autour de toute la commande pour Windows
    const char* gnuplotPath = "C:\\Program Files\\gnuplot\\bin\\gnuplot.exe";
    const char* gnuplotOpts = "set grid; set xzeroaxis; set yzeroaxis; plot 'points.dat' with lines lw 2 title 'f(x)'";
    char command[1024];

    // Syntaxe specifique Windows pour gerer les espaces : " "Chemin" "Options" "
    sprintf(command, "\"\"%s\" -p -e \"%s\"\"", gnuplotPath, gnuplotOpts);

    system(command);

    return 0;
}