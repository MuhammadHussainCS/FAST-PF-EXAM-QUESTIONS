#include <stdio.h>
#include<stdlib.h>
int main() {
    int N;
    printf("\nEnter no of Stds : ");
    scanf("%d", &N);

    int *ptr = (int *)malloc(N*sizeof(int));
    if(ptr==NULL) {
        return 1;
    }

    for(int i =0; i <N; i++) {
        do {
            printf("\nEnter Marks for Student %d : ", i+1);
            scanf("%d", ptr+i);
            if(*(ptr+i)<0 || *(ptr+i)>100) {
                printf("\nEInvalid Marks Entered.Enter Agian");
            }
        } while(*(ptr+i)<0 || *(ptr+i)>100);
    }
    for(int i = 0; i < N; i++) {
        for(int j = i+1; j <N; j++) {
            if(*(ptr+i)<*(ptr+j)) {
                int temp = *(ptr+i);
                *(ptr+i) = *(ptr+j);
                *(ptr+j) = temp; 
            }
        }
    }
    int sum = 0;
    int count70 = 0;
    for(int i = 0; i <N; i++) {
        sum += *(ptr+i);
        printf("\nStudent %d Marks : %d ", i+1,*(ptr+i));
        if(*(ptr+i)>=70) count70++;
    }

    int additionalStds;
    printf("\nHow many Additional Students have registered ? : ");
    scanf("%d", &additionalStds);

    int *temp = (int *)realloc(ptr,(N+additionalStds)*sizeof(int));
    if(temp==NULL) {
        return 1;
    }
    ptr = temp;
    int totalStds = N+additionalStds;

    for(int i = N; i < totalStds; i++) {
        do {
            printf("\nEnter Marks for Student %d : ", i+1);
            scanf("%d", ptr+i);
            if(*(ptr+i)<0 || *(ptr+i)>100) {
                printf("\nEInvalid Marks Entered.Enter Agian");
            }
        } while(*(ptr+i)<0 || *(ptr+i)>100);
    }
    
    for(int i = 0; i < totalStds; i++) {
        for(int j = i+1; j <totalStds; j++) {
            if(*(ptr+i)<*(ptr+j)) {
                int temp = *(ptr+i);
                *(ptr+i) = *(ptr+j);
                *(ptr+j) = temp; 
            }
        }
    }
    sum = 0;
    count70 = 0;
    for(int i = 0; i <totalStds; i++) {
        sum += *(ptr+i);
        printf("\nStudent %d Marks : %d ", i+1,*(ptr+i));
        if(*(ptr+i)>=70) count70++;
    }

    printf("\nTOTAL MARKS = %d", sum);
    printf("\nAt leat 70 or plus tsds count = %d", count70);
    printf("\nAvg Test Score = %.2f", sum*1.00/totalStds);

    free(ptr);
    return 0;
}