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

void findLowestAmount3(dict *first, dict *second, dict *third) {
    for (unsigned i = 0; i < hashsize; i++) {
        dict np;
        for(np = idTable[i]; np != NULL; np = np->next) {
            if (*first == np || *second == np || *third == np) {
                // sort in top 3
                if ((*first) && (*second) && ((*first)->quantity > (*second)->quantity)) {
                    //swap
                    dict tmp = (*first);
                    (*first) = (*second);
                    (*second) = tmp;
                } 

                if ((*first) && (*third) && ((*first)->quantity > (*third)->quantity)) {
                    //swap
                    dict tmp = (*first);
                    (*first) = (*third);
                    (*third) = tmp;
                } 

                if ((*second) && (*third) && ((*second)->quantity > (*third)->quantity)) {
                    //swap
                    dict tmp = (*second);
                    (*second) = (*third);
                    (*third) = tmp;
                } 

                continue;
            }

            if (*first == NULL || (np->quantity < (*first)->quantity)) {
                *third = *second;
                *second = *first;
                *first = np;
            } else if (*second == NULL || (np->quantity < (*second)->quantity)) {
                *third = *second;
                *second = np;
            } else if (*third == NULL || (np->quantity < (*third)->quantity)) {
                *third = np;
            }
        }
    }
}

void printTable() {
    for (unsigned i = 0; i < hashsize; i++) {
        dict np;
        for(np = idTable[i]; np != NULL; np = np->next) {
            printf("id: %s, quantity: %d\n", np->id, np->quantity);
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
    dict topThree_1 = NULL;
    dict topThree_2 = NULL;
    dict topThree_3 = NULL;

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

        if (topThree_1 == id || topThree_2 == id || topThree_3 == id) {
            // sort in top 3
            if (topThree_1 && topThree_2 && (topThree_1->quantity < topThree_2->quantity)) {
                //swap
                dict tmp = topThree_1;
                topThree_1 = topThree_2;
                topThree_2 = tmp;
            } 

            if (topThree_1 && topThree_3 && (topThree_1->quantity < topThree_3->quantity)) {
                //swap
                dict tmp = topThree_1;
                topThree_1 = topThree_3;
                topThree_3 = tmp;
            } 

            if (topThree_2 && topThree_3 && (topThree_2->quantity < topThree_3->quantity)) {
                //swap
                dict tmp = topThree_2;
                topThree_2 = topThree_3;
                topThree_3 = tmp;
            } 

            continue;
        }

        printf("sorting %s, %d\n", id->id, id->quantity);
        if (topThree_1 && topThree_2 && topThree_3)
            printf("current high: %s %s %s\n", topThree_1->id, topThree_2->id, topThree_3->id);

        if (topThree_1 == NULL || (id && topThree_1->quantity < id->quantity)) {
            topThree_3 = topThree_2;
            topThree_2 = topThree_1;
            topThree_1 = id;
        } else if (topThree_2 == NULL || (id && topThree_2->quantity < id->quantity)) {
            topThree_3 = topThree_2;
            topThree_2 = id;
        } else if (topThree_3 == NULL || (id && topThree_3->quantity < id->quantity)) {
            topThree_3 = id;
        }
        
    }

    char *endptr = NULL;
    if (topThree_1 && topThree_2 && topThree_3) {
        printf("Highest quantities:\n1: %s\n2: %s\n3: %s\n", topThree_1->id, topThree_2->id, topThree_3->id);
        long int result1 = strtol(topThree_1->id, &endptr, 0) * strtol(topThree_2->id, &endptr, 0) * strtol(topThree_3->id, &endptr, 0);
        printf("Multiplicated: %ld\n", result1);
    } else {
        printf("something failed.");
    }

    dict btmThree_1 = NULL;
    dict btmThree_2 = NULL;
    dict btmThree_3 = NULL;

    findLowestAmount3(&btmThree_1, &btmThree_2, &btmThree_3);

    if (btmThree_1 && btmThree_2 && btmThree_3) {
        printf("Lowest amount: %s, %s, %s\n", btmThree_1->id, btmThree_2->id, btmThree_3->id);
        long int result2 = strtol(btmThree_1->id, &endptr, 0) * strtol(btmThree_2->id, &endptr, 0) * strtol(btmThree_3->id, &endptr, 0);
        printf("Multiplicated: %ld\n", result2);
    } else {
        printf("something failed");
    }
}