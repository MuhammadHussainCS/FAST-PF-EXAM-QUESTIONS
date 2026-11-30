#include <stdio.h>
#include<stdlib.h>
int main() {
    int N;
    printf("\nEnter The Number Of storage Compartments : ");
    scanf("%d", &N);
    int *ptr = (int *)malloc(N*sizeof(int));
    if(ptr==NULL) return 1;
    for(int i = 0; i <N; i++) {
        printf("\nEnter No of Products in Compartment %d : ", i+1);
        scanf("%d", ptr+i);
    }

    int pos = 0;
    for(int i = 0; i <N; i++) {
        if(*(ptr+i)!=0) {
            *(ptr+pos) = *(ptr+i);
            pos++;
        }
    }
    if(pos==0) {
        printf("\nWEARHOUSE EMPTY");
        free(ptr);
        return 1;
    }

    int totalR = 0;
    int zeroC = 0;
    for(int i = pos; i <N; i++) {
        zeroC++;
        *(ptr+i) = 0;
    }
    
    int *temp = (int *)realloc(ptr, (N-zeroC)*sizeof(int));
      
    if(temp==NULL) {
        free(ptr);
        return 1;
    }

    ptr = temp;
    printf("\n----Update Inventory----\n");
    for(int i = 0; i < N-zeroC; i++) {
        printf("%d ", *(ptr+i));
        totalR += *(ptr+i);
    }

    printf("\nNo of Removed Compartments = %d", zeroC);
    printf("\nTotal Remaining Quantities : %d", totalR);

    free(ptr);

    return 0;
}