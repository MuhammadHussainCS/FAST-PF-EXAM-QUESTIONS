#include<stdio.h>
#include<stdlib.h>
int main() {
    int N;
    printf("\nEnter No of Stds : ");
    scanf("%d", &N);
    float *ptr1 = (float *)malloc(N*sizeof(float));
    if(ptr1==NULL) return 1;

    float highet;
    for(int i = 0 ; i <N; i++) {
        do {
            printf("\nEnter Raw Test Score for Student %d : ", i+1);
            scanf("%f", ptr1+i);

            if(*(ptr1+i)<0 || *(ptr1+i)>100) {
                printf("\nInvalid Marks Entered");
            }


        } while(*(ptr1+i)<0 || *(ptr1+i)>100);
        if(i==0) {
            highet = *(ptr1+i);
        }

        if(*(ptr1+i)>highet) {
            highet = *(ptr1+i);
        }
    }
    
    float *ptr2 = (float *)malloc(N*sizeof(float));

    if(ptr2==NULL) {
        free(ptr1);
        return 1;
    }

    if(highet==0) {
        for(int i =0; i <N; i++) {
            *(ptr2+i) = 0; 
        }
    } else {
        for(int i = 0; i <N; i++) {
            *(ptr2+i) = (*(ptr1+i)/highet) * 100;
        }
    }

    float sumN=0;
    int count60N = 0;

    for(int i = 0; i <N; i++) {
        printf("\nStudent %d:", i+1);
        printf("\nRaw Score : %.2f", *(ptr1+i));
        printf("\nNormalized Score : %.2f", *(ptr2+i));

        sumN += *(ptr2+i);

        if(*(ptr2+i)>=60) {
            count60N++;
        }
    }

    printf("\nNormalzsed Avg Score : %.2f", sumN/N);
    printf("\nNormalized Score count (60 or above) : %d", count60N);
    free(ptr1);
    free(ptr2);
    return 0;
}