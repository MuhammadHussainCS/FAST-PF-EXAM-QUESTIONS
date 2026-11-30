#include <stdio.h>
#include<string.h>
int occurence(char str[][100],char motif[],int i,int n) {
    if(str[n][i]=='\0') {
        return 0;
    }
    int len = strlen(motif);
    if(strncmp(&str[n][i],motif,len)==0) {
        return 1 + occurence(str,motif,i+len, n);
    }
    return occurence(str,motif,i+1,n);
}
int main() {
    int n;
    do{  
        printf("\nEnter No of DNA: ");
        scanf("%d", &n);
        getchar();
    } while(n<=0 || n>10);
    char dna[n][100];
    for(int i = 0; i < n; i++) {
        printf("\nDNA %d sequence : ", i+1);
        scanf("%99s", dna[i]);
    }
    char motif[21];
    printf("\nSerach Motif : ");
    scanf("%20s", motif);
    int highestIndex = -1;
    int highest = -1;
    int noMotifC = 0;
    for(int i = 0; i < n; i++) {
        int totalOccurence = occurence(dna,motif,0,i);
        if(totalOccurence==0) {
            noMotifC++;
        }
        if(totalOccurence>highest) {
            highest = totalOccurence;
            highestIndex = i;
        } 
        printf("\nSample %d : %d occurence",i+1,totalOccurence);
   }
   printf("\nHighest occurences : %d", highestIndex+1);
   printf("\nSample Without Motif : %d", noMotifC);
    return 0;
}