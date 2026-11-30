#include <stdio.h>
#include<string.h>
#include<ctype.h>
int countKeyword(char str[],char key[],int i) {
    if(str[i]=='\0') {
        return 0;
    }
    int len = strlen(key);
    if(strncmp(str+i,key,len)==0) {
        if((i==0 || !isalnum(str[i-1])) && !isalnum(str[i+len])) {
            return 1+countKeyword(str,key,i+len);
        }
    }
    return countKeyword(str,key,i+1);
}
int main() {
    int n;
    do {
        printf("\nNo of feedback : ");
        scanf("%d", &n);
        getchar();
    }while(n<=0 || n>10);

    char feedback[n][100];
    for(int i = 0; i < n; i++) {
        printf("\nFeedback %d: ",i+1);
        fgets(feedback[i],sizeof(feedback[i]),stdin);
        feedback[i][strcspn(feedback[i],"\n")] = '\0';

        for(int j = 0; feedback[i][j] != '\0'; j++) {
            feedback[i][j] = tolower(feedback[i][j]);
        }
    }
    int maxTotal = -1;
    int maxIdex = -1;
    printf("\nResults");
    for(int i = 0; i < n; i++) {
        int late = countKeyword(feedback[i],"late",0);
        int broken = countKeyword(feedback[i],"broken",0);
        int refund = countKeyword(feedback[i],"refund",0);

        int total = late+broken+refund;
       
        if(total>maxTotal) {
            maxTotal = total;
            maxIdex = i;
        }
        printf("\nFeedback %d : %d points ",i+1,total);
        if(total>=2) {
            printf(" - High Priority");
        } else {
            printf(" - Normal");
        }
        printf("\n");
    }
    printf("\nMax Keyword Feedback : %s : points : %d", feedback[maxIdex],maxTotal);
    return 0;
}