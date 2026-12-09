#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char* argv[]){
    int somme = 0;
    int n;

    if (argc < 2) {
        fprintf(stderr, "Usage : %s entier1 entier2 ...\n", argv[0]);
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        /* conversion avec sscanf (on pourrait aussi faire n = atoi(argv[i])) */
        if (sscanf(argv[i], "%d", &n) != 1) {
            fprintf(stderr, "Argument invalide : %s\n", argv[i]);
            return 1;
        }
        somme += n;
    }

    printf("Somme = %d\n", somme);

    return 0;
}