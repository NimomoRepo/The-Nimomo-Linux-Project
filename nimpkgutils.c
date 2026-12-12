#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define REPO_URL "https://codeberg.org/NimomoRepo/nimpkgutils.git"
#define REPO_DIR "/var/lib/nimpkgutils/repo"
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("ERROR ! Missing arguments !");
        return 1;
    }

    if (strcmp(argv[1], "install") == 0) {
        if (argc < 3) {
            printf("ERROR: missing package argument !");
            return 1;
        }
        FILE *pkg = fopen("/var/lib/nimpkgutils/pkgs.txt", "a");
        if (pkg == NULL) {
            printf("ERROR: can't open database!\n");
            return 1;
        }
        if (strcmp(argv[2], ))
        char answer;
        printf("Installing nimbuild directory for package: %s...\n", argv[2]);
        printf("Are you sure you want to nimbuild the package: [y/N] ");
        scanf(" %c", &answer);
        if (answer != 'y' && answer != 'Y') {
            printf("Aborting nimbuild !\n");
            return 1;
        }
        char path[512];
        snprintf(path, sizeof(path), "/var/lib/nimpkgutils/repo/%s", argv[2]);
        if (chdir(path) != 0) {
            printf("ERROR: wrong path !");
            return 1;
        }
        char pkgdir[512];
        snprintf(pkgdir, sizeof(pkgdir), "/tmp/nimpkg/%s/pkg", argv[2]);
        setenv("pkgdir", pkgdir, 1);
        if (system("chmod +x nimbuild.sh") != 0) {
            printf("ERROR: chmod +x failed !");
            return 1;
        }
        if (system("sh ./nimbuild.sh") != 0) {
            printf("ERROR: the file failed to build !");
            return 1;
        }
        FILE *pkg = fopen("/var/lib/nimpkgutils/pkgs.txt", "a");
        if (pkg == NULL) {
            printf("ERROR: can't open database!\n");
            return 1;
        }
        fprintf(pkg, "%s\n", argv[2]);
        fclose(pkg);
        printf("Package succesfully installed !\n");
    } 
    else if (strcmp(argv[1], "list") == 0) { 
        FILE *pkg = fopen("/var/lib/nimpkgutils/pkgs.txt", "r");
        if (pkg == NULL) {
            printf("ERROR: can't open database!\n");
            return 1;
        }
        char line[256];
        while (fgets(line, sizeof(line), pkg) != NULL) {
            printf("- %s", line);
        }
        fclose(pkg);
    }
    else if (strcmp(argv[1], "remove") == 0) {
        if (argc < 3) { printf("ERROR: missing package argument!\n"); return 1; }
        FILE *pkg = fopen("pkgs.txt", "r");
        if (pkg == NULL) {
            printf("ERROR: can't open database!\n");
            return 1;
        }
        FILE *pkgtmp = fopen("pkgs.tmp", "w");
        if (pkgtmp == NULL) {
            printf("ERROR: can't open database!\n");
            return 1;
        }
        printf("Removing package: %s\n", argv[2]);
        char line[256];
        while (fgets(line, sizeof(line), pkg) != NULL) {
            line[strcspn(line, "\n")] = '\0';
            if (strcmp(line, argv[2]) != 0) {
                fprintf(pkgtmp, "%s\n", line);
            }
        }
        fclose(pkg);
        fclose(pkgtmp);
        remove("pkgs.txt");
        rename("pkgs.tmp", "pkgs.txt");
        printf("Successfully removed package: %s\n", argv[2]);
    }
    else {
        printf("Command unknown refer to the man page !");
    }
    return 0;
}