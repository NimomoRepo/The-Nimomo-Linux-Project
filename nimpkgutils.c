#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define REPO_URL "https://codeberg.org/NimomoRepo/nimpkgutils.git"
#define REPO_DIR "/var/lib/nimpkgutils/repo"
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("ERROR ! Missing arguments !\n");
        return 1;
    }

    if (strcmp(argv[1], "install") == 0) {
        if (argc < 3) {
            printf("ERROR: missing package argument !\n");
            return 1;
        }
        FILE *db = fopen("/var/lib/nimpkgutils/pkgs.txt", "r");
        if (db != NULL) { 
            char line[256];
            while (fgets(line, sizeof(line), db) != NULL) {
                line[strcspn(line, "\n")] = '\0';
                char name[128];
                sscanf(line, "%127s", name);
                if (strcmp(name, argv[2]) == 0) {
                    printf("%s is already installed!\n", argv[2]);
                    fclose(db);
                    return 1;
                }
            }
        fclose(db);
        }
        char answer;
        printf("Installing nimbuild directory for package: %s...\n", argv[2]);
        printf("Are you sure you want to nimbuild the package: [y/N] ");
        fflush(stdout);
        scanf(" %c", &answer);
        if (answer != 'y' && answer != 'Y') {
            printf("Aborting nimbuild !\n");
            return 1;
        }
        char path[512];
        snprintf(path, sizeof(path), "/var/lib/nimpkgutils/repo/%s", argv[2]);
        if (chdir(path) != 0) {
            printf("ERROR: wrong path !\n");
            return 1;
        }
        char version[64] = "unknown";
        FILE *var = fopen("variable", "r");
        if (var != NULL) {
            char line[256];
            while (fgets(line, sizeof(line), var) != NULL) {
                line[strcspn(line, "\n")] = '\0';
                if (strncmp(line, "version=", 8) == 0) {
                    snprintf(version, sizeof(version), "%s", line + 8);
                }
            }
        fclose(var);
        }   
        char pkgdir[512];
        snprintf(pkgdir, sizeof(pkgdir), "/tmp/nimpkg/%s/pkg", argv[2]);
        setenv("pkgdir", pkgdir, 1);
        if (system("chmod +x nimbuild.sh") != 0) {
            printf("ERROR: chmod +x failed !\n");
            return 1;
        }
        if (system("sh ./nimbuild.sh") != 0) {
            printf("ERROR: the file failed to build !\n");
            return 1;
        }
        FILE *pkg = fopen("/var/lib/nimpkgutils/pkgs.txt", "a");
        if (pkg == NULL) {
            printf("ERROR: can't open database!\n");
            return 1;
        }
        fprintf(pkg, "%s %s\n", argv[2], version);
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
        int found = 0;
        char line[512];
        FILE *db = fopen("/var/lib/nimpkgutils/pkgs.txt", "r");
        if (db == NULL) {
            printf("/var/lib/nimpkgutils/pkgs.txt does not exist, are you sure to have initialized the nimrepo ?\n");
            return 1;
        }
        while (fgets(line, sizeof(line), db) != NULL ) {
            line[strcspn(line, "\n")] = '\0';
            char name[128];
            sscanf(line, "%127s", name);
            if (strcmp(name, argv[2]) == 0) {
                found = 1;
                break;
            }
        }
        fclose(db);
        if (!found) {
            printf("Package is not installed ! Cannot remove !\n");
            return 1;
        }
        char answer;
        printf("Removing package: %s...\n", argv[2]);
        printf("Are you sure you want remove the package: [y/N] ");
        fflush(stdout);
        scanf(" %c", &answer);
        if (answer != 'y' && answer != 'Y') {
            printf("Aborting removal of the package !\n");
            return 1;
        }
        char listpath[512];
        snprintf(listpath, sizeof(listpath), "/var/lib/nimpkgutils/%s.files", argv[2]);
        FILE *list = fopen(listpath, "r");
        if (list == NULL) {
            printf("File doesn't exist !\n");
            return 1;
        }
        while (fgets(line, sizeof(line), list) != NULL) {
            line[strcspn(line, "\n")] = '\0';
            remove(line + 1);
        }
        fclose(list);
        remove(listpath);
        FILE *db2    = fopen("/var/lib/nimpkgutils/pkgs.txt", "r");  
        FILE *pkgtmp = fopen("/var/lib/nimpkgutils/pkgs.tmp", "w");   
        while (fgets(line, sizeof(line), db2) != NULL) {
            line[strcspn(line, "\n")] = '\0';
            char name[128];
            sscanf(line, "%127s", name);
            if (strcmp(name, argv[2]) != 0) {
                fprintf(pkgtmp, "%s\n", line);       
            }
        }
        fclose(db2); fclose(pkgtmp);
        remove("/var/lib/nimpkgutils/pkgs.txt");
        rename("/var/lib/nimpkgutils/pkgs.tmp", "/var/lib/nimpkgutils/pkgs.txt");
        printf("Package successfully removed !\n");
    }
    else if (strcmp(argv[1], "upgrade") == 0 ) {
        char answer;
        printf("Upgrading entire system set.\n");
        printf("Are you sure you want to upgrade the packages: [y/N] ");
        fflush(stdout);
        scanf(" %c", &answer);
        if (answer != 'y' && answer != 'Y') {
            printf("Aborting upgrade !\n");
            return 1;
        }
        int count = 0;
        FILE *db = fopen("/var/lib/nimpkgutils/pkgs.txt", "r");
        if (db == NULL) {
            printf("Error: file does not exist or run via root !\n");
            return 1;
        }
        char line[512];
        FILE *tmp = fopen("/var/lib/nimpkgutils/pkgs.tmp", "w");
        if (tmp == NULL) {
            printf("Are you running as root ?\n");
            fclose(db);
            return 1;
        }
        while (fgets(line, sizeof(line), db) != NULL) {
            line[strcspn(line, "\n")] = '\0';
            char name[128];
            char version[64];
            sscanf(line, "%127s %63s", name, version);
            char path[512];
            snprintf(path, sizeof(path), "/var/lib/nimpkgutils/repo/%s/variable", name);
            char repover[64] = "unknown";
            FILE *var = fopen(path, "r");
            if (var != NULL) {
                char varline[64];
                while (fgets(varline, sizeof(varline), var) != NULL) {
                if (strncmp(varline, "version=", 8) == 0) {
                    varline[strcspn(varline, "\n")] = '\0';
                    snprintf(repover, sizeof(repover), "%s", varline + 8);
                }
            }
            fclose(var); 
            if (strcmp(repover, version) == 0) {
               printf("Package %s is up to date !\n", name); 
               fprintf(tmp, "%s\n", line);
            }
            else {
                printf("%s is outdated ! Repo version: %s\nInstalled version: %s\n", name, repover, version);
                printf("Upgrading package...\n");
                count = count + 1;
                char pkgdir[512];
                char pkgrepo[512];
                snprintf(pkgdir, sizeof(pkgdir), "/tmp/nimpkg/%s/pkg", name);
                setenv("pkgdir", pkgdir, 1);
                snprintf(pkgrepo, sizeof(pkgrepo), "/var/lib/nimpkgutils/repo/%s/", name);
                if (chdir(pkgrepo) != 0 ) {
                    printf("ERROR: path failed !\n");
                    fprintf(tmp, "%s\n", line);
                    continue;
                }
                if (system("chmod +x nimbuild.sh") != 0) {
                    printf("ERROR: chmod +x failed !\n");
                    fprintf(tmp, "%s\n", line); 
                    continue;
                }
                if (system("sh ./nimbuild.sh") != 0) {
                    printf("ERROR: the file failed to build !\n");
                    fprintf(tmp, "%s\n", line); 
                    continue;
                }
                printf("Package succesfully upgraded !\n");
                fprintf(tmp, "%s %s\n", name, repover);
            } 
        }
        else { fprintf(tmp, "%s\n", line); }
        }
        fclose(tmp);
        fclose(db);
        remove("/var/lib/nimpkgutils/pkgs.txt");
        rename("/var/lib/nimpkgutils/pkgs.tmp", "/var/lib/nimpkgutils/pkgs.txt");
    }
    else {
        printf("Command unknown refer to the man page !\n");
        return 1;
    }
    return 0;
}