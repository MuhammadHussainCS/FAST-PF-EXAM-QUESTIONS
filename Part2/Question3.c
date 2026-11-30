#include <stdio.h>
#include<stdlib.h>
int main() {
    int totalNoEmp;
    printf("\nEnter No of employees : ");
    scanf("%d", &totalNoEmp);
    int *ptr = (int *)malloc(totalNoEmp*sizeof(int));
    if(ptr==NULL) {
        return 1;
    }

    int totalFailedA = 0;
    int index = -1;
    int highestF = 0;
    int susC = 0;

    for(int i = 0; i <totalNoEmp; i++) {
       printf("\nEnter Login Failed Count for Emp %d : ", i+1);
       scanf("%d", ptr+i);        
       totalFailedA += *(ptr+i);
       if(*(ptr+i)>5) {
            susC++;
            printf("\nEMP %d : FAILED LOGIN COUNT : %d", i+1,*(ptr+i));
       }
       if(i==0) {
            highestF = *(ptr+i);
            index = i;
       }
       if(*(ptr+i)>highestF) {
            highestF = *(ptr+i);
            index = i; 
       }

    }

    printf("\nTotal Failed Login Attempts: %d", totalFailedA);
    printf("\nEmp %d with highest Failed Login Count: %d", index+1,highestF);

    if(susC!=0){
        int *temp = (int *)malloc(susC*sizeof(int));
        if(temp==NULL) {
            free(ptr);
            return 1;
        }

        int index = 0;
        for(int i = 0; i <totalNoEmp; i++) {
            if(*(ptr+i)>5) {
                *(temp+index) = i+1;
                index++;
            }
        }

        printf("\n====Suspicious employee List====");
        for(int i = 0; i <index; i++) {
            printf("\nEMP %d ",*(temp+i));
        }
    free(temp);
    } else {
        printf("\nNo suspicous employee detected");
    }

    free(ptr);
    return 0;
}