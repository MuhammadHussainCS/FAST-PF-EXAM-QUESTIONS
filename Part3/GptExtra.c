#include <stdio.h>
#include<ctype.h>
#include<string.h>
int countKeyword(char str[],char key[],int i) {
    if(str[i]=='\0') {
        return 0;
    } 
    int len = strlen(key);
    if(strncmp(str+i,key,len)==0) {
        if((i==0 || !isalnum(str[i-1])) && !isalnum(str[i+len])) {
            return 1 + countKeyword(str,key,i+len);
        }
    }
    return countKeyword(str,key,i+1);
}
int main() {
    int n;
    do {
        printf("\nEnter No of Stds : ");
        scanf("%d", &n);
        getchar();
    }while(n<=0 || n>10);

    char remarks[n][100];
    for(int i=0; i < n; i++) {
        printf("\nStudent %d Remarks : ",i+1);
        fgets(remarks[i],sizeof(remarks[i]),stdin);
        remarks[i][strcspn(remarks[i],"\n")]='\0';

        for(int j = 0; remarks[i][j]!='\0'; j++) {
            remarks[i][j] = tolower(remarks[i][j]);
        }
    }
    int alertC = 0;
    int highest = -1;
    int index = -1;
    for(int i = 0; i < n; i++) {
        int absent = countKeyword(remarks[i],"absent",0);
        int late = countKeyword(remarks[i],"late",0);
        int warning = countKeyword(remarks[i],"warning",0);

        int total = absent + late+warning;

        if(total>=2) {
            printf("\nATTENDANCE Alert");
            alertC++;
        }
        if(total>highest) {
            highest = total;
            index = i;
        }
    }  
    printf("\nAlert Count : %d", alertC);
    printf("\nHighest Points: %d , Student %d", highest,index+1);
    printf("\nHighest Scoring Remarks : %s",remarks[index]);
    return 0;
}