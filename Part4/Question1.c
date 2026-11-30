#include <stdio.h>
#include<string.h>
struct Room {
    int roomType;
    float dailyCharge;
};
struct Patient {
    int patientID;
    char name[70];
    int age;
    int noOfDays;
    float treatmentCharges;
    struct Room room;
};
int main() {
    int n;
    do {
        printf("\nEnter Number Of Patients : ");
        scanf("%d", &n);
    } while(n<0 || n>20);
    struct Patient patient[n];

    double hospitalR = 0;
    float highestB = 0;
    int index = -1;
    for(int i = 0; i <n; i++) {
        printf("\nEnter Details for Patient %d : ", i+1);
        printf("\nEnter Patient ID : ");
        scanf("%d", &patient[i].patientID);
        getchar();
        char name[70];
        printf("\nEnter Name : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(patient[i].name,name);
        printf("\nEnter Age : ");
        scanf("%d", &patient[i].age);
        printf("\nEnter No Of Stay Days : ");
        scanf("%d", &patient[i].noOfDays);
        printf("\nEnter Treatment Charges : ");
        scanf("%f", &patient[i].treatmentCharges);
        printf("\nEnter Room Type (1=GENERAL/2=SEMI-PRIVATE/3=PRIVATE): ");
        scanf("%d", &patient[i].room.roomType);

        switch (patient[i].room.roomType)
        {
        case 1:
            patient[i].room.dailyCharge = 2000;
            break;
        case 2:
            patient[i].room.dailyCharge = 4000;
            break;
        case 3:
            patient[i].room.dailyCharge = 7000;
            break;
        default:
            printf("\nNo Valid Choice, Assuming to be General");
            patient[i].room.dailyCharge = 2000;
            break;
        }

        float discountP = 0;
        if(patient[i].age>=60) {
            discountP = 0.10;
        }
        float totalBill = (patient[i].room.dailyCharge*patient[i].noOfDays)+patient[i].treatmentCharges;
        if(discountP!=0) {
            totalBill = totalBill - (totalBill*0.10);
            printf("\nDiscount Applied Due To Seniority : %.2f",totalBill*0.10);
        }
        printf("\nFinal Payable Bill For Patient %d : %.2f",i+1,totalBill);
        hospitalR += totalBill;

        if(i==0) {
            index = i;
            highestB = totalBill;
        }

        if(totalBill>highestB) {
            highestB = totalBill;
            index = i;
        }
    }
    printf("\n======SUMMARY=========");
    printf("\n\nPatient With Highest Bill %d , Bill = %.2f", index+1,highestB);
    printf("\nTotal Hospital Revenue : %.2f", hospitalR);
    return 0;
}