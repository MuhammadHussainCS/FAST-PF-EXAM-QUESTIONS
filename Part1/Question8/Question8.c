#include <stdio.h>

int main() {
    FILE *fptr1 = fopen("orders.txt","a+");//append(write in append mode)+read
    if(fptr1==NULL) {
        printf("\nERROR CREATING FILE");
        return 1;
    }
    int n;
    do{
        printf("\nHom many New order to register ? : ");
        scanf("%d", &n);
    }while(n<1 || n>10);
    
    for(int i =1;i<=n;i++) {
        printf("\nEnter Order %d : ",i);
        int id;
        char name[50];
        int qty;
        float unitP;
        printf("Id : ");
        scanf("%d", &id);
        printf("name: ");
        scanf("%s", name);
        printf("\nQuantity : ");
        scanf("%d", &qty);
        printf("\nUnit Price : ");
        scanf("%f", &unitP);
        fprintf(fptr1,"%d %s %d %.2f\n",id,name,qty,unitP);
    }
    rewind(fptr1);
    int id;
    char itemName[50];
    int qty;
    float unitP; 
    float revenue = 0;
    int orderC = 0;
    float sum = 0;
    int highetOrderID = -1;
    float highestOrderAmount = -1;


    FILE *fptr2 = fopen("daily_sales.txt","w");
    if(fptr2==NULL) {
        printf("\nError Creating file");
        fclose(fptr1);
        return 1;
    }
    while(fscanf(fptr1,"%d %s %d %f",&id,itemName,&qty,&unitP)==4) {
        float totalAmount = qty*unitP;
        sum+=totalAmount;
        revenue += totalAmount;

        if(highestOrderAmount == -1 && highetOrderID==-1) {
            highestOrderAmount = totalAmount;
            highetOrderID = id;
        }
        if(totalAmount>highestOrderAmount) {
            highestOrderAmount = totalAmount;
            highetOrderID = id;
        }
        fprintf(fptr2,"%d %s %.2f\n",id,itemName,totalAmount);
        orderC++;
    }

    printf("\nTotal Order Count : %d",orderC);
    printf("\nDaily Revenue : %.2f", revenue);
    printf("\nAvg order amount : %.2f",sum/orderC);
    printf("\nHighest Order Id : %d ,Amount %.2f", highetOrderID,highestOrderAmount);

    fclose(fptr1);
    fclose(fptr2);
    return 0;
}