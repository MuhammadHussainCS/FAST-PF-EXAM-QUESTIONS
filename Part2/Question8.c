#include <stdio.h>
#include<stdlib.h>
int main() {
    int noOfRegisteredF;
    printf("\nEnter Number Of Registered Familes : ");
    scanf("%d", &noOfRegisteredF);

    int *ptr1 = (int *)malloc(noOfRegisteredF*sizeof(int));
    if(ptr1==NULL) {
        return 1;
    }
    int *ptr2 = (int *)malloc(noOfRegisteredF*sizeof(int));
    if(ptr2==NULL) {
        free(ptr1);
        return 1;
    }
    int totalReqPack = 0;
    for(int i = 0; i <noOfRegisteredF; i++) {
        printf("\nEnter no of members in Family %d : ", i+1);
        scanf("%d", ptr1+i);

        if(*(ptr1+i)>=1 && *(ptr1+i)<=3) {
            *(ptr2+i) = 2;
        } else if(*(ptr1+i)>=4 && *(ptr1+i)<=6) {
            *(ptr2+i) = 4;
        } else {
            *(ptr2+i) = 6;
        }

        totalReqPack += *(ptr2+i);
    }
    printf("\nTotal Number oF required Packages : %d", totalReqPack);

    int FamiliesAdded;
    printf("\nHow many New Families have been Added ? ");
    scanf("%d", &FamiliesAdded);

    int *temp1 = (int *)realloc(ptr1,(noOfRegisteredF+FamiliesAdded)*sizeof(int));

    if(temp1==NULL) {
        free(ptr1);
        free(ptr2);
        return 1;
    }
    ptr1 = temp1;
    int *temp2 = (int *)realloc(ptr2,(noOfRegisteredF+FamiliesAdded)*sizeof(int));
    if(temp2==NULL) {
        free(ptr1);
        free(ptr2);
        return 1;
    }
    ptr2 = temp2;
    for(int i = noOfRegisteredF; i < noOfRegisteredF+FamiliesAdded; i++) {
        printf("\nEnter no of members in Family %d : ", i+1);
        scanf("%d", ptr1+i);

        
        if(*(ptr1+i)>=1 && *(ptr1+i)<=3) {
            *(ptr2+i) = 2;
        } else if(*(ptr1+i)>=4 && *(ptr1+i)<=6) {
            *(ptr2+i) = 4;
        } else {
            *(ptr2+i) = 6;
        }

        totalReqPack += *(ptr2+i);
    }
    
    printf("\nUpdated Total Number oF required Packages : %d", totalReqPack);

    free(ptr1);
    free(ptr2);
    return 0;
}