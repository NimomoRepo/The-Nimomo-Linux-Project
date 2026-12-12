#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Missing arguments\n");
        return 1;
    }
    if (strcmp(argv[1], "init") == 0) {
        if (access("/var/lib/nimpkgutils/repo/.git", F_OK) == 0) {
            printf("Already initialized! Use sync to update.\n");
            return 1;
        }
        if (chdir("/var/lib/nimpkgutils/repo") != 0) {
            if (system("mkdir -p /var/lib/nimpkgutils/repo") !=0 ) {
                printf("Couldn't create folder ! Are you root ?\n");
                return 1;
            }
            chdir("/var/lib/nimpkgutils/repo");
            }
            if (system("git clone https://codeberg.org/NimomoRepo/nimpkg-official-repo/ .") != 0) {
                printf("ERROR clonning the repo ! Are you connected to the internet ?\n");
                return 1;
            }
            printf("Repo initialized with success !\n");
            printf("Creating core nimpkgutils core files !");
            FILE *pkg = fopen("/var/lib/nimpkgutils/pkgs.txt", "w");
            if (pkg == NULL) { printf("ERROR: can't create file\n"); return 1; }
            fclose(pkg);
    }
    return 0;
}