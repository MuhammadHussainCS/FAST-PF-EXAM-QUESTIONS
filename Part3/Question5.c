#include <stdio.h>
#include<string.h>
#include<ctype.h>
int countFrequency(char str[],int ch,int i) {
    if(str[i]=='\0') {
        return 0;
    }
    if(ch==str[i]) {
        return 1+countFrequency(str,ch,i+1);
    }

    return countFrequency(str,ch,i+1);
}
int main() {
    int n;
    do {
        printf("\nEnter No of dictinoray words : ");
        scanf("%d", &n);
        getchar();
    }while(n<1 || n>20);
    char dictinoary[n][50];
    for(int i = 0; i < n; i++) {
        printf("\nWord %d : ", i+1);
        scanf("%49s", dictinoary[i]);

        for(int j = 0; dictinoary[i][j]!=0; j++) {
            dictinoary[i][j] = tolower(dictinoary[i][j]);
        }
    }

    char target[50];
    printf("\nEnter Target : ");
    scanf("%49s", target);
    for(int i = 0; target[i]!='\0'; i++) {
        target[i] = tolower(target[i]);
    }
    printf("\nValid ANAGRAMS:");
    int total = 0;
    for(int i = 0 ; i < n; i++) {
        int flag = 1;
        if(strlen(dictinoary[i])!=strlen(target)) {
            flag = 0;
        } else if(strcmp(dictinoary[i],target)==0) {
            flag = 0;
        } else {
            for(int j = 0; target[j]!='\0'; j++) {
                int a = countFrequency(target,target[j],0);
                int b = countFrequency(dictinoary[i],target[j],0);

                if(a!=b) {
                    flag = 0;
                    break;
                }
            }
        }
        if(flag == 1) {
            printf("\n%s", dictinoary[i]);
            total++;
        }
    }
    printf("\nTotal Angrams Count : %d", total);
    return 0;
}