#include <stdio.h>
#include<stdlib.h>
int main() {

    int noOfItems;
    printf("\nEnter Number of items : ");
    scanf("%d", &noOfItems);

    float *ptr = (float *)calloc(noOfItems,sizeof(float));
    if(ptr==NULL) {
        return 1;
    }

    for(int i = 0; i < noOfItems; i++) {
        printf("\nEnter Price of Item %d: ", i+1);
        scanf("%f", ptr+i);
    }

    float originalT = 0;
    int index = -1;
    float mostE;
    float discountedT = 0;
    float discount = 0;
    for(int i=0; i <noOfItems; i++) {
        originalT += *(ptr+i);

        if(i==0) {
            mostE = *(ptr+i);
            index = i;
        }

        if(*(ptr+i)>mostE) {
            mostE = *(ptr+i);
            index = i;
        }

        if(*(ptr+i)>2000) {
            float discountAmount = 0.15 * *(ptr+i);
            discount += discountAmount;
            printf("\nDiscount forProduct %d : %.2f", i+1,discountAmount);
            *(ptr+i) = *(ptr+i) * 0.85;
            discountedT += *(ptr+i);
        } else {
            discountedT += *(ptr+i);
        }
    }

    printf("\n----Summary Shopping Cart----");
    printf("\nOriginal Total = %.2f", originalT);
    printf("\nPaybale(Discounted) Total = %.2f", discountedT);
    printf("\nDiscount You Got : %.2f", discount);
    printf("\nMost Expensive Product : %d", index+1);
    printf("\nMost expensive Product Price %.2f", mostE);

    if(noOfItems>1) {
        int delete;
        printf("\nEnter Product Number to delete from Cart ? : ");
        scanf("%d", &delete);
        delete = delete-1;
        *(ptr+delete) = 0;//put 0 the item to delete

        for(int i = delete; i < noOfItems-1;i++) {//move zero to very end
            float temp = *(ptr+i);
            *(ptr+i) = *(ptr+i+1);
            *(ptr+i+1) = temp;
        }

        float *temp = (float *)realloc(ptr, (noOfItems-1)*sizeof(float));
        if(temp == NULL) {
            return 1;
        }
        ptr = temp;

        float finalPayAbleAmount = 0;
        for(int i = 0; i < noOfItems-1; i++) {
            finalPayAbleAmount += *(ptr+i);
        }  
        printf("\nFinal Payable Amount : %.2f", finalPayAbleAmount);
    } else {
        printf("\nYou cannot delete any item");
    }
    free(ptr);
    return 0;
}