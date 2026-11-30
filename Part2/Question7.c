#include <stdio.h>
#include<stdlib.h>
int main() {
    int noOfRides;
    printf("\nEnter the number of Rides : ");
    scanf("%d", &noOfRides);
    float *ptr1 = (float *)malloc(noOfRides*sizeof(float));
    if(ptr1==NULL) return 1;

    float *ptr2 = (float *)malloc(noOfRides*sizeof(float));
    if(ptr2==NULL) {
        free(ptr1);
        return 1;
    }

    float companyC = 0;
    float driverC = 0;
    float highestR;
    int index = -1;

    for(int i = 0; i < noOfRides; i++) {
        printf("\nEnter Earning From Ride %d : ", i+1);
        scanf("%f", ptr1+i);

        *(ptr2+i) = *(ptr1+i) * 0.90;

        companyC += *(ptr1+i)*0.10;
        driverC += *(ptr1+i)*0.90;

        if(i==0) {
            highestR = *(ptr2+i);
            index = i;
        }

        if(*(ptr2+i)>highestR) {
            index = i;
            highestR = *(ptr2+i);
        }
    }
    printf("\nHighest Earning(comission for driver) ride  %d , Cost %.2f", index+1,highestR);
    printf("\nTotal Company Comission : %.2f",companyC);
    printf("\nTotal Driver Earnings : %.2f", driverC);

    float minEarThreshold;
    printf("\nEnter Minimum Threshold For Rides : ");
    scanf("%f", &minEarThreshold);
    int thresholdC=0;
    for(int i =0; i <noOfRides; i++) {
        if(*(ptr2+i)>=minEarThreshold) {
            thresholdC++;
        }
    }
    if(thresholdC==0) {
        printf("\nNo qualifying Rides");
        free(ptr1);
        free(ptr2);
        return 1;
    }
    float *ptr3 = (float *)malloc(thresholdC*sizeof(float));
    if(ptr3==NULL) {
        free(ptr1);
        free(ptr2);
        return 1;
    }

    int pos = 0;
    for(int i = 0; i <noOfRides; i++) {
        if(*(ptr2+i)>=minEarThreshold) {
            *(ptr3+pos) = *(ptr2+i);
            pos++; 
        }
    }
    printf("\n---Rides Above Threshold---\n");

    for(int i = 0; i <pos; i++) {
        printf("%.2f  ", *(ptr3+i));
    }
    free(ptr1);
    free(ptr2);
    free(ptr3);
    
    return 0;
}