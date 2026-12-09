#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define TAILLE_BUF 1024

int main(int argc, char* argv[]){
    int fd_src, fd_dst;
    char buf[TAILLE_BUF];
    ssize_t n;

    if (argc != 3) {
        fprintf(stderr, "Usage : %s fichier_source fichier_destination\n", argv[0]);
        return 1;
    }

    /* ouverture du fichier source en lecture seule */
    fd_src = open(argv[1], O_RDONLY);
    if (fd_src == -1) {
        perror("open source");
        return 1;
    }

    /* ouverture du fichier destination en écriture :
       créé s'il n'existe pas, vidé s'il existe déjà, droits rw-r--r-- */
    fd_dst = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dst == -1) {
        perror("open destination");
        close(fd_src);
        return 1;
    }

    /* on lit des blocs dans la source et on les écrit dans la destination
       jusqu'à ce que read renvoie 0 (fin de fichier) */
    while ((n = read(fd_src, buf, TAILLE_BUF)) > 0) {
        if (write(fd_dst, buf, n) != n) {
            perror("write");
            close(fd_src);
            close(fd_dst);
            return 1;
        }
    }

    if (n == -1) {
        perror("read");
    }

    close(fd_src);
    close(fd_dst);

    return 0;
}
