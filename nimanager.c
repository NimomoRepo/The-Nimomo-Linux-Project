#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void help(void) {
    printf("The Nimanager official help section:\n");
    printf("nimanager init: initialize the base nimrepo, used only once.\n");
    printf("nimanager sync: synchronize the base nimrepo, used to update the system later on\n");
    printf("nimanager help: pops this up !\n");
    printf("Have fun !\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        help();
        return 1;
    }
    if (strcmp(argv[1], "init") == 0) {
        if (access("/var/lib/nimpkgutils/repo/.git", F_OK) == 0) {
            printf("Nimrepo already initialized ! Run sync !\n");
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
    else if (strcmp(argv[1], "sync") == 0) {
        if (access("/var/lib/nimpkgutils/repo/.git", F_OK) != 0) {
            printf("Please initialize the repo via the nimanager init command !\n");
            return 1;
        }
        if (chdir("/var/lib/nimpkgutils/repo/") != 0) {
            printf("Failed to chdir ! Are you running as root ?\n");
            return 1;
        }
        if (system("git pull") != 0) {
            printf("Failed to git pull the repo ! Are you connected to the Internet ?\n");
            return 1;
        }
        else {
            printf("Nimrepo succesfully synced !\n");
        }
    }
    else if (strcmp(argv[1], "help") == 0) {
        help();
    }
    else { printf("Command not found ! Refer to nimanager help !\n"); return 1;}
    return 0;
}