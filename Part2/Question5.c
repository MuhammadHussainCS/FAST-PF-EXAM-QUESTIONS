#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int main() {
    int n;
    printf("\nEnter No of Recorded Days : ");
    scanf("%d", &n);

    float *ptr = (float *)malloc(n*sizeof(float));
    if(ptr==NULL) {
        return 1;
    }

    for(int i = 0; i <n; i++) {
        printf("\nEnter Recorded Temperature for day %d : ", i+1);
        scanf("%f", ptr+i);
    }
    float highest;
    float lowest;
    for(int i = 0; i <n; i++) {
        if(i==0) {
            highest = *(ptr+i);
            lowest = *(ptr+i);
        }

        if(*(ptr+i)>highest) {
            highest = *(ptr+i);
        }
        if(*(ptr+i)<lowest) {
            lowest = *(ptr+i);
        }
    }

    for(int i = 0; i <n-1; i++) {
        float d = *(ptr+i) - *(ptr+i+1);
        d = fabs(d);
        if(d>8) {
            printf("\nDAY PAIR : %d : %d", i+1,i+2);
        }
    }

    float *temp = (float *)realloc(ptr,(n+1)*sizeof(float));
    if(temp==NULL) {
        free(ptr);
        return 1;
    }
    ptr = temp;

    printf("\nEnter one Additional Reading : ");
    scanf("%f", ptr+n);

    if(*(ptr+n)>highest) {
        highest = *(ptr+n);
    } 

    if(*(ptr+n)<lowest) {
        lowest = *(ptr+n);
    }

    float diff = fabs(*(ptr+n) - *(ptr+(n-1)));
    if(diff>8) {
        printf("\nDAY PAIR : %d : %d", n,n+1);
    }
    float sum = 0;
    for(int i = 0; i < n+1; i++) {
        sum += *(ptr+i);
    }

    printf("\nHighest Reading : %.2f", highest);
    printf("\nLowest Reading : %.2f", lowest);
    printf("\nAvg Temp : %.2f", sum/(n+1));

    free(ptr);
    return 0;
}