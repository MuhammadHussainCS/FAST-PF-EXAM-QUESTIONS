#include <stdio.h>
#include <string.h>

int occurence(char str[], char motif[], int i) {

    if(str[i] == '\0') {
        return 0;
    }

    int len = strlen(motif);

    if(strncmp(&str[i], motif, len) == 0) {
        return 1 + occurence(str, motif, i + len);
    }

    return occurence(str, motif, i + 1);
}

int main() {

    int n;

    do {
        printf("\nEnter No of DNA: ");
        scanf("%d", &n);
        getchar();
    } while(n <= 0 || n > 10);

    char dna[n][100];

    for(int i = 0; i < n; i++) {
        printf("\nDNA %d sequence: ", i + 1);
        scanf("%99s", dna[i]);
    }

    char motif[21];

    printf("\nSearch Motif: ");
    scanf("%20s", motif);

    int highestIndex = -1;
    int highest = -1;
    int noMotifC = 0;

    for(int i = 0; i < n; i++) {

        int totalOccurence = occurence(dna[i], motif, 0);

        if(totalOccurence == 0) {
            noMotifC++;
        }

        if(totalOccurence > highest) {
            highest = totalOccurence;
            highestIndex = i;
        }

        printf("\nSample %d: %d occurrences", i + 1, totalOccurence);
    }

    printf("\n\nHighest occurrences: %d", highest);
    printf("\nSample with highest occurrences: %d", highestIndex + 1);
    printf("\nSamples without motif: %d", noMotifC);

    return 0;
}
