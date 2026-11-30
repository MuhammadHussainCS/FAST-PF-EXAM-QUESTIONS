#include <stdio.h>
#include<string.h>
#include<ctype.h>
int countKeyword(char str[],char key[], int i) {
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
        printf("\nEnter No Of server Logs : ");
        scanf("%d", &n);
        getchar();
    }while(n<=0 || n>10);
    char logs[n][100];
    int none = 0;
    int whole = 0;
    int highest = -1;
    int index = -1;
    for(int i = 0; i < n; i++) {
        printf("\nLog %d : ", i+1);
        fgets(logs[i],sizeof(logs[i]),stdin);
        logs[i][strcspn(logs[i],"\n")] = '\0';
        int total = 0;
       int attack = countKeyword(logs[i],"attack",0);
       int virus = countKeyword(logs[i],"virus",0);
       int malware = countKeyword(logs[i],"malware",0);

        total = attack+malware+virus;
        printf("\nTotal Keyword Count : %d", total);
        if(attack>0 && virus>0 && malware>0) {
            printf("\nContains All three keywords");
        } else {
            printf("\nDo not contain all three keywords");
        }

        if(attack==0 && malware==0 && virus==0) none++;

        whole += total;

        if(total>highest) {
            highest = total;
            index = i;
        }
    }
    printf("\nHighest Log : %d , keyword count : %d ,LOG msg %s",index+1,highest,logs[index]);
    printf("\nLog with zero keyword match count : %d",none);
    printf("\nTotal Keyword Count : %d",whole);
    return 0;
}