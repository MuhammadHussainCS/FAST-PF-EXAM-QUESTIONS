#include <stdio.h>
#include<string.h>
int main() {
    FILE *fptr1 = fopen("customer_orders.txt","r");
    if(fptr1==NULL) {
        printf("\nError Opening File");
        return 1;
    }
    FILE *fptr2 = fopen("suspicious_customers.txt","w");
    if(fptr2==NULL) {
        printf("\nError Creating File");
        fclose(fptr1);
        return 1;
    }

    int paidCount = 0;
    int pendingCount = 0;
    int cus_id[50];
    int order_id;
    int amount;
    char status[20];
    int count  = 0;
    while(fscanf(fptr1,"%d %d %d %s",&cus_id[count],&order_id,&amount,status)==4) {
        if(strcmp(status,"PAID")==0) {
            paidCount++;
        } else {
            pendingCount++;
        }
        count++;
    }
    rewind(fptr1);

    int suspiciousCount = 0;
    int uniqueCustomers = 0;
    int highestId = -1;
    int highestPaidAmount = -1;

    for(int i = 0; i < count; i++) {
        int isalreadyCounted = 0;
        int id,orderId,am;
        char sts[20];
        while(fscanf(fptr1,"%d %d %d %s",&id,&orderId,&am, sts)==4) {
            for(int j = 0; j < i; j++) {
                if(cus_id[i]==cus_id[j]) {
                    isalreadyCounted = 1;
                    break;
                }
            }
            if(isalreadyCounted==0) {
                rewind(fptr1);
                uniqueCustomers++;
                int paidC = 0;
                char s[20];
                int id;
                int o;
                int a;
                int total = 0;
                while(fscanf(fptr1,"%d %d %d %s",&id,&o,&a,s)==4) {
                    if(cus_id[i]==id) {
                        if(strcmp(s,"PAID")==0) {
                            paidC++;
                            total += am;
                        }
                    }
                }
                if(paidC>=3 && total>10000) {
                    suspiciousCount++;
                    fprintf(fptr2,"%d %d %d\n", cus_id[i],paidC,total);
                }
                if(total>highestPaidAmount) {
                    highestId = cus_id[i];
                    highestPaidAmount = total;
                }
            }
        }
    }
    printf("\nUNIQUE CUSTOMERS COUNT : %d", uniqueCustomers);
    printf("\nSuspicious Customers  : %d",suspiciousCount);
    printf("\n%d has got the highest paid order (Rs.%d)",highestId,highestPaidAmount);

    fclose(fptr1);
    fclose(fptr2);
    return 0;
}