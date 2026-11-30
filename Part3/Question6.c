#include <stdio.h>
#include<string.h>
#include<ctype.h>

void normalization(char ticket[],char normal[],int i, int index) {
    if(ticket[i]=='\0') {
        normal[index] = '\0';
        return;
    }
    if(isalnum(ticket[i])) {
        normal[index] = toupper(ticket[i]);
        return normalization(ticket,normal,i+1,index+1);
    }

    return normalization(ticket,normal,i+1,index);

}



int main() {
    int n;
    do {
        printf("\nEnter No of ticket codes : ");
        scanf("%d", &n);
        getchar();
    }while(n<1 || n>20);
    char ticketCodes[n][60];
    char normalizeCodes[n][60];
    for(int i = 0; i < n; i++) {
        printf("\nEnter Ticket %d : ", i+1);
        fgets(ticketCodes[i],sizeof(ticketCodes[i]),stdin);
        ticketCodes[i][strcspn(ticketCodes[i],"\n")]='\0';
        normalization(ticketCodes[i],normalizeCodes[i],0,0);
    }
    printf("\nOriginal Code\tNormalised Code");
    for(int i = 0; i < n; i++) {
        printf("\n%s\t\t",ticketCodes[i]);
        if(strlen(normalizeCodes[i])>1) {
            printf("%s", normalizeCodes[i]);
        } else {
            printf("N/A");
        }
    }

    int uniqueCount = 0;
    int duplicateCount = 0;
    for(int i = 0; i < n; i++) {
        int isFound = 0;
        for(int j = i+1;j < n; j++) {
            if(strcmp(normalizeCodes[i],normalizeCodes[j])==0) {
                isFound = 1;
                break;
            }
        }
        if(isFound==0) {
            uniqueCount++;
        } else {
            duplicateCount++;
        }
    }
    printf("\nUnique Valid Tickets : %d",uniqueCount);
    printf("\nDuplicate Entries : %d",duplicateCount);
    return 0;
}