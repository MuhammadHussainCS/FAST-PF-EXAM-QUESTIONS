#include <stdio.h>
#include<string.h>
int commonPrefixLen(char str[][30],int n,int pos) {
    if(str[0][pos]=='\0') {
        return 0;
    }
    char ch = str[0][pos];
    for(int i = 1; i < n; i++) {
        if(str[i][pos]!=ch) {
            return pos;
        }
    }
    return commonPrefixLen(str,n,pos+1);
}
int main() {
    int n;
    do {
        printf("\nNo of Products : ");
        scanf("%d", &n);
        getchar();
    } while(n<=0 || n > 20);
    char batch[n][30];
    int len8OrMore = 0;
    for(int i = 0; i < n; i++) {
        printf("\nEnter Batch code for Product %d : ");
        scanf("%29s", batch[i]);
        if(strlen(batch[i])>=8) {
            len8OrMore++;
        }
    }
    int len = commonPrefixLen(batch,n,0);
    if(len==0) {
        printf("\nNo common Prefix");
    } else {
        for(int i = 0; i < len; i++) {
            printf("%c", batch[0][i]);
        }
        printf("\nLength of prefix : %d", len);
        if(len>=4) {
            printf("\nSAME PRODUCTION SERIES");
        } else {
            printf("\nDIFFERENT PRODUCTION SERIES");
        }

       
    } 
    int shortestLen = strlen(batch[0]);
    int shortestIndex = 0;
    for(int i = 1; i < n;i++) {
            if(strlen(batch[i])<shortestLen) {
                shortestLen = strlen(batch[i]);
                shortestIndex = i;
            }
    }
    printf("\nBatch Code Length 8 or Greater : %d", len8OrMore);
    printf("\nShortest Batch Code : Batch %d : Code : %s (length %d)",shortestIndex+1,batch[shortestIndex],shortestLen);

    
    return 0;
}