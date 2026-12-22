#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct tableEntry {
    char *id;
    unsigned quantity;
    struct tableEntry *next;
};

typedef struct tableEntry *dict;

#define hashsize 101
static dict idTable[hashsize];


// djb2 hash function
unsigned hashIndex(char *s) {
    unsigned hashV = 5381;
    for (; *s != '\0'; s++) {
        hashV = (unsigned) *s + hashV * 33;
    }
    return hashV % hashsize;
}

// look for string in hashtable
dict lookup(char *s) {
    //printf("lookup\n");
    unsigned index = hashIndex(s);
    dict np;
    for (np = idTable[index]; np != NULL; np = np->next) {
        if (strcmp(np->id, s) == 0)
            return np; // found
    }
    return NULL; // not found
}

char *strdup (const char *s) {
    char *p = (char *) malloc(strlen(s) + 1);

    if (p != NULL) {
        strcpy(p, s);
    }
    return p;
}

// Add (id, 1) pair or increase quantity if it already exists
dict add(char *id) {
    //printf("add\n");
    dict np;
    if ((np = lookup(id)) == NULL) {
        //printf("back in add");
        np = (dict) malloc(sizeof(*np));
        if (np == NULL || (np->id = strdup(id)) == NULL) {
            return NULL; // malloc failed
        }
        np->quantity = 1;
        unsigned index = hashIndex(id);
        np->next = idTable[index]; // set next pointer to current pointer with same hash (in case of collision)
        idTable[index] = np;
    } else { // already there, just increase quantity
        np->quantity = np->quantity + 1;
    }
    return np;
}

void cleanup () {
    printf("cleanup\n");
    for (unsigned i=0; i<hashsize; i++) {
        dict np = idTable[i];
        while(np != NULL) {
            free(np->id);
            dict tmp = np->next;
            free(np);
            np = tmp;
        }
    }
}


int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <inputfile.txt>\n", argv[0]);
        return 1;
    }

    const char *inputFileName = argv[1];
    
    FILE *fp = fopen(inputFileName, "r");
    char buffer[4]; // only works with 3 digit IDs
    dict first = NULL;
    dict second = NULL;
    dict third = NULL;

    // init hashtable
    for (unsigned i=0; i<hashsize; i++) {
        idTable[i] = NULL;
    }

    if (fp == NULL) {
        printf("Unable to open file.");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), fp)) {
        if (!strcmp(buffer, "\n")) {
            continue;
        }
        dict id = add(buffer);

        if (first == id || second == id || third == id) {
            continue; // already tracking in top three
        }

        if (first == NULL || (id && first->quantity < id->quantity)) {
            first = id;
        } else if (second == NULL || (id && second->quantity < id->quantity)) {
            second = id;
        } else if (third == NULL || (id && third->quantity < id->quantity)) {
            third = id;
        }
        
    }

    if (first && second && third) {
        printf("Highest quantities:\n1: %s\n2: %s\n3: %s\n", first->id, second->id, third->id);
    } else {
        printf("something failed.");
    }
}