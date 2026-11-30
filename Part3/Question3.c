#include <stdio.h>
#include<string.h>
int common(char codes[][30],int n,int pos) {
    if(codes[0][pos]=='\0') {
        return 0;
    }

    char ch = codes[0][pos];
    for(int i = 1; i < n; i++) {
        if(codes[i][pos]!=ch) {
            return pos;
        }
    }
    return common(codes,n,pos+1);
}
int main() {
    int n;
    do {    
        printf("\nEnter No of Tracking code : ");
        scanf("%d", &n);
        getchar();
    }while(n<1 || n >20);
    char codes[n][30];
    for(int i = 0; i < n; i++) {
        printf("\nTracking code %d : ",i+1);
        scanf("%29s", codes[i]);
    }
    int len = common(codes,n,0);
    printf("\nPrefix Length : %d\n", len);
    if(len!=0) {
        for(int i = 0; i < len; i++) {
            printf("%c", codes[0][i]);
        }
        if(len<3) {
            printf("\nMIXED DISPATCH BATCH");
        } else {
            printf("\nCOMMON DISPATCH ROUTE");
        }
    } else {
        printf("\nNo common Prefix Exists");
    }
    int shortestIndex = 0;
    int shortestLen = strlen(codes[0]);
    for(int i = 1; i < n; i++) {
        if(strlen(codes[i])<shortestLen) {
            shortestLen = strlen(codes[i]);
            shortestIndex = i;
        }
    }
    printf("\nShortest Tracking code : Length %d : Code %s", shortestLen,codes[shortestIndex]);

    return 0;
}