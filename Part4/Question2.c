#include <stdio.h>
#include<string.h>

struct Product{
    int productId;
    char productName[100];
    float unitPrice;
    int availStock;
    int reqQty;
};
struct Order{
    int customerId;
    char customerName[70];
    struct Product product[3];
};

int main() {
    int n;
    do {    
        printf("\nEnter No of Orders : ");
        scanf("%d", &n);
        if(n<0 || n>10) {
            printf("\nInvalid Number Entered");
        }   
    } while(n<0 || n>10);
    int index = -1;
    double highestC;
    struct Order Orders[n];
    double totalR = 0;
    for(int i = 0; i < n ; i++) {
        int isValid = 1;
        double subT = 0;
        float discountP = 0;
        printf("\nEnter Details For Order %d", i+1);
        printf("\nEnter Customer ID : ");
        scanf("%d", &Orders[i].customerId);
        getchar();
        char nameC[70];
        printf("\nEnter Customer Name : ");
        fgets(nameC,sizeof(nameC),stdin);
        nameC[strcspn(nameC,"\n")] = '\0';

        strcpy(Orders[i].customerName,nameC);

        for(int j = 0; j < 3; j++) {
            printf("\nEnter Details for product %d", j+1);
            printf("\nEnter Product ID : ");
            scanf("%d", &Orders[i].product[j].productId);
            getchar();
            char nameP[100];
            printf("\nEnter Product Name : ");
            fgets(nameP,sizeof(nameP),stdin);
            nameP[strcspn(nameP,"\n")] = '\0';

            strcpy(Orders[i].product[j].productName, nameP);

            printf("\nEnter Unit Price : ");
            scanf("%f", &Orders[i].product[j].unitPrice);
            printf("\nEnter Available Stock Quantity : ");
            scanf("%d", &Orders[i].product[j].availStock);
            printf("\nEnter Required Quantity : ");
            scanf("%d", &Orders[i].product[j].reqQty);

            if(Orders[i].product[j].reqQty>Orders[i].product[j].availStock) {
                isValid = 0;
                continue;
            }
        }
        printf("\n====Summary of order %d=====",i+1);
        if(isValid==1) {
            for(int j = 0; j < 3; j++) {
                subT += Orders[i].product[j].unitPrice * Orders[i].product[j].reqQty;
            }

            if(subT>10000) {
                discountP = 0.10;
                subT = subT - (subT*0.10);
            }
            totalR += subT;
            if(index==-1 || subT>highestC) {
                index = i;
                highestC = subT;
            }
        
            printf("\nOrder Status = CONFIRMED");
            printf("\nSubTOTAL (payable amount) : %.2lf", subT);
            printf("\nDiscount Percentage Applied : %.2f", discountP*100);
        } else {
            printf("\nOrder Status = REJECTED");
            printf("\nFinal Payable Amount = Rs. 0");
        }    
    } 
    if(index != -1) {
        printf("\nHighest Order Amount = %.2lf , Customer %d", highestC, Orders[index].customerId);
    } else {
        printf("\nNo any confirmed order yet");
    }
    printf("\nTotal Revenuec: %.2lf", totalR);
    return 0;
}