#!/bin/sh -e
set -e

case "$1" in
    basestrap)
        echo "Are you sure that you wish to basestrap nimutils ? (Don't if you've already done it) [y/N] "
        read input
        if [ "$input" != y ]; then
            echo "Aborting basestrap"
            exit 1
        fi
        git clone https://github.com/NimomoRepo/The-Nimomo-Linux-Project /usr/src/nimomo
        cd /usr/src/nimomo
        echo "Compiling nimutils..."
        gcc nimpkgutils.c -o nimpkg
        gcc nimanager.c -o nimanager
        mv nimanager /usr/bin/nimanager
        mv nimpkg /usr/bin/nimpkg
        echo "Running initialization script"
        nimanager init
        echo "Nimutils successfully compiled and installed !"
        ;;
    update)
        echo "Do you wish to update nimutils [y/N] "
        read input
        if [ "$input" != y ]; then
            echo "Aborting update"
            exit 1
        fi
        cd /usr/src/nimomo
        git pull
        echo "Compiling nimutils..."
        gcc nimpkgutils.c -o nimpkg
        gcc nimanager.c -o nimanager
        mv nimanager /usr/bin/nimanager
        mv nimpkg /usr/bin/nimpkg
        echo "Successfully updated"
        ;;
    *)
        echo "usage: niminit basestrap|update"
        exit 1
        ;;
esac