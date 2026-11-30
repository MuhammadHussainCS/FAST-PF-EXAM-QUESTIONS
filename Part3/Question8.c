#include <stdio.h>
#include<string.h>
void toCompress(char str[],char comp[],int i,int freq) {
    if(str[i]=='\0') {
        return;
    }
    if(str[i]==str[i+1]) {
        freq++;
        return toCompress(str,comp,i+1,freq);
    } else {
        char temp[2];
        temp[0] = str[i];
        temp[1] = '\0';
        strcat(comp,temp);
        char num[12];
        sprintf(num,"%d",freq);
        strcat(comp,num);
        freq=1;
        return toCompress(str,comp,i+1,freq);
    }
}
int main() {
    int n;
    do{
        printf("\nEnter no of delivery logs : ");
        scanf("%d", &n);
        getchar();
    }while(n<1 || n>10);

    char deliveryLogs[n][80];
    char compressed[n][80];
    for(int i = 0; i < n; i++) {
        int freq = 1;
        printf("\nLog %d : ", i+1);
        scanf("%79s", deliveryLogs[i]);
        compressed[i][0] = '\0';
        toCompress(deliveryLogs[i],compressed[i],0,freq);
    }
    printf("\nOriginal\tCompressed\tOriginal length\tCompressed Length");
    int reduceLen = 0;
    for(int i = 0; i < n; i++) {
        printf("\n%s",deliveryLogs[i]);
        printf("\t%s", compressed[i]);
        printf("\t\t%d", strlen(deliveryLogs[i]));
        printf("\t%d", strlen(compressed[i]));

        if(strlen(compressed[i])<strlen(deliveryLogs[i])) reduceLen++;
    }
    printf("\nLogs With Reduced Length : %d", reduceLen);
    return 0;
}