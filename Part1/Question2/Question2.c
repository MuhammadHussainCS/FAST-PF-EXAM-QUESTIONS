#include <stdio.h>

int main() {
    FILE *fptr1 = fopen("inventory.txt", "r");
    if(fptr1==NULL) {
        printf("\nError Opening Inventory File");
        return 1;
    }
    FILE *fptr2 = fopen("sales.txt","r");
    if(fptr2==NULL) {
        printf("\nError opening Sales File");
        fclose(fptr1);
        return 1;
    }
    FILE *fptr3 = fopen("updated_inventory.txt", "w");
    if(fptr3==NULL) {
        printf("\nError creating updated_inventory.txt");
        fclose(fptr1);
        fclose(fptr2);
        return 1;
    }
    int id;
    char name[50];
    int qty;
    int unitP;
    int totalR= 0;
    int lowestProductQty = -1;
    int lowestProductId=-1;
    while(fscanf(fptr1,"%d %s %d %d",&id,name,&qty,&unitP)==4) {
        int productId,qtySold;
        while(fscanf(fptr2, "%d %d", &productId,&qtySold)==2) {
            if(qty-qtySold>=0) {
                totalR += (qty-qtySold)*unitP;
                fprintf(fptr3,"%d %s %d %d\n",id,name,qty-qtySold,unitP);

                if(lowestProductId==-1 && lowestProductQty==-1) {
                    lowestProductQty = qty-qtySold;
                    lowestProductId = id;
                }
                if(qty-qtySold<lowestProductQty) {
                    lowestProductQty = qty-qtySold;
                    lowestProductId = id;
                }
                break;
            } else {
                printf("\nInsufficient Stock Warning\n");
                fprintf(fptr3,"%d %s %d %d\n",id,name,qty,unitP);
                
                if(lowestProductId==-1 && lowestProductQty==-1) {
                    lowestProductQty = qty;
                    lowestProductId = id;
                }
                if(qty<lowestProductQty) {
                    lowestProductQty = qty;
                    lowestProductId = id;
                }
                break;
            }
        }
    }
    printf("\nTotal Revenue : %d", totalR);
    printf("\nLowest Product ID : %d : Lowest Stock Qty: %d", lowestProductId,lowestProductQty);
    return 0;
}