#include <stdio.h>
#include<string.h>
struct FoodItem{
    char itemN[100];
    int qty;
    float unitP;
};
struct Order{
    int orderId;
    char customerN[100];
    struct FoodItem f[3];
};
int main() {
    int n;
    do {
        printf("\nEnter No of orders :");
        scanf("%d", &n);
    }while(n<=0 || n>20);   

    struct Order o[n];
    float totalRevenue = 0;
    float totalDiscountAmount = 0;
    int index = -1;
    float highestBill;
    for(int i = 0; i < n; i++) {
        printf("\nEnter Order %d details:", i+1);
        printf("\nOrder Id : ");
        scanf("%d", &o[i].orderId);
        getchar();
        char name[100];
        printf("\nName : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(o[i].customerN,name);
        float subtotal = 0;
        for(int j = 0; j < 3; j++) {
            printf("\nEnter Food Item %d details : ",j+1);
            char name[100];
            printf("\nName : ");
            fgets(name,sizeof(name),stdin);
            name[strcspn(name,"\n")] = '\0';
            strcpy(o[i].f[j].itemN,name);
            printf("\nQuantity : ");
            scanf("%d", &o[i].f[j].qty);
            printf("\nUnit Price : ");
            scanf("%f", &o[i].f[j].unitP);
            getchar();
            subtotal += o[i].f[j].qty*o[i].f[j].unitP;
        }

        printf("\n----Summary For Order %d----", i+1);
        for(int k = 0; k < 3; k++) {
            printf("\nItem %d : %s", k+1,o[i].f[k].itemN);
            printf("\nPrice : %.2f", o[i].f[k].qty*o[i].f[k].unitP);
        }
        printf("\nSubtotal = %.2f", subtotal);
        float dis = 0;

        if(subtotal>5000) {
            dis = 0.10;
            totalDiscountAmount += (subtotal*dis);
        }
        float service_charge = subtotal*0.05;
        subtotal += service_charge;
    
        printf("\nService Charge : %.2f",service_charge);
        subtotal = subtotal - (subtotal*dis);
        printf("\nDiscount : %.2f%%",dis*100);
        printf("\nFinal Payable Amount : %.2f", subtotal);
        totalRevenue+=subtotal;

        if(i==0) {
            index = i;
            highestBill = subtotal;
        }

        if(subtotal>highestBill) {
            highestBill = subtotal;
            index = i;
        }
    }

    printf("\nTotal Revenue : %.2f", totalRevenue);
    printf("\nTotal Discount Provided : %.2f", totalDiscountAmount);
    printf("\nOrder %d has the highest Bill Rs %.2f", index+1,highestBill);

    return 0;
}