#include <stdio.h>
#include<string.h>
struct Date{
    int day;
    int month;
    int year;
};
struct Medicine{
    int medicine_ID;
    char name[70];
    int qty;
    float unitP;
    struct Date manufacturingDate;
    struct Date expiringDate;

};
int main() {
    int n;
    do {
        printf("\nEnter the no of medicine batches : ");
        scanf("%d",&n);
    } while(n<=0 || n>20);
    struct Medicine m[n];
    const int cur_dd = 15;
    const int cur_mm = 12;
    const int cur_yy = 2026;

    float expiredV = 0;
    int countES = 0;
    int index = -1;
    int expC=0;
    float highest;

    for(int i = 0; i < n; i++) {
        printf("\nEnter Medicine Details For Batch %d", i+1);
        printf("\nEnter Medicine ID : ");
        scanf("%d", &m[i].medicine_ID);
        getchar();
        char name[70];
        printf("\nEnter Medicine Name : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(m[i].name,name);
        printf("\nEnter Qty : ");
        scanf("%d", &m[i].qty);
        printf("\nEnter Unit Price : ");
        scanf("%f", &m[i].unitP);
        printf("\nEnter Manufacturing details for Batch %d (DD MM YYYY): ",i+1);
        scanf("%d %d %d", &m[i].manufacturingDate.day,&m[i].manufacturingDate.month,&m[i].manufacturingDate.year);
        printf("\nEnter Expiry Date (DD MM YYYY): ");
        scanf("%d %d %d", &m[i].expiringDate.day,&m[i].expiringDate.month,&m[i].expiringDate.year);

        if((m[i].expiringDate.year<cur_yy) || 
           (m[i].expiringDate.year==cur_yy && m[i].expiringDate.month<cur_mm) ||
            (m[i].expiringDate.year==cur_yy && m[i].expiringDate.month==12 && m[i].expiringDate.day<=14)) {
                printf("\nBatch %d : Status : Expired",i+1);
                expiredV += (m[i].unitP*m[i].qty);
                if(expC==0) {
                    index = i;
                    highest = expiredV;
                }
                if((m[i].unitP*m[i].qty)>highest) {
                    highest = m[i].unitP*m[i].qty;
                    index = i;
                }
                expC++;
        } else if((m[i].expiringDate.year==cur_yy && m[i].expiringDate.month ==12)
                || (m[i].expiringDate.year==cur_yy+1 && m[i].expiringDate.month == 1 && m[i].expiringDate.day<=14)) {
                    printf("\nBatch %d : Status : Expiring Soon", i+1);
                    countES++;
        } else {
            printf("\nBatch %d : Status : SAFE", i+1);
        }
    }

    if(expC==0) {
        printf("\nNo Medicines Expired");
    } else {
        printf("\nValue of Expired Medicines : %.2f", expiredV);
        printf("\nExpired Batches count : %d", expC);
        printf("\nHighest expired Value : %.2f , Batch %d", highest,index+1);
    }
    printf("\nMedicine Expiring Soon Count %d", countES);
    return 0;
}