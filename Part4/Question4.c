#include <stdio.h>
#include<string.h>
struct FinancialDetails{
    float monthly_in;
    float monthlyE;
    float existingL;
};
struct Credit {
    float creditS;
    float requestedL;
};
struct Applicant {
    int applicantID;
    char applicantN[70];
    struct FinancialDetails f;
    struct Credit c;
};
int main() {
    int n;
    do {
        printf("\nEnter No of Loan Applicants : ");
        scanf("%d", &n);
    } while(n<=0 || n>20);
    struct Applicant a[n];

    int countL = 0;
    float totalL = 0;
    int index = -1;
    float highestC;

    for(int i = 0; i < n; i++) {
        printf("\nEnter Details for Loan Applicant %d : ", i+1);
        printf("\nEnter Applicant ID : ");
        scanf("%d", &a[i].applicantID);
        getchar();
        char name[70];
        printf("\nEnter Applicant Name : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(a[i].applicantN,name);
        printf("\nEnter Monthly Income : ");
        scanf("%f", &a[i].f.monthly_in);
        printf("\nEnter Monthly Expense : ");
        scanf("%f", &a[i].f.monthlyE);
        printf("\nEnter Existing Loan Amount : ");
        scanf("%f", &a[i].f.existingL);
        printf("\nEnter Credit Score : ");
        scanf("%f", &a[i].c.creditS);
        printf("\nEnter Requested Loan : ");
        scanf("%f", &a[i].c.requestedL);

        float DTI = ((a[i].f.monthlyE+a[i].f.existingL)/a[i].f.monthly_in) * 100;

        if(a[i].f.monthly_in>=50000 && DTI<=40 && a[i].c.creditS>=650) {
            printf("\nAPPLICANT ID : %d", a[i].applicantID);
            printf("\nDTI : %.2f", DTI);
            printf("\nCredit Score : %.2f", a[i].c.creditS);
            printf("\nEligibily Status : ACCEPTED");
            
            if(countL==0) {
                index = i;
                highestC = a[i].c.creditS;
            }
            countL++;
            if(a[i].c.creditS>highestC) {
                highestC = a[i].c.creditS;
                index = i;
            }
            totalL += a[i].c.requestedL;
        } else {
            printf("\nApplicat ID : %d", a[i].applicantID);
            printf("\nDTI : %.2f",DTI);
            printf("\nCredit Score : %.2f", a[i].c.creditS);
            printf("\nEligibility Status : REJECTED");
        }
    }  
    if(countL==0) {
        printf("\nNO ELIGIBLE APPLOCANTS");
    } else {
        printf("\nApplicant %d with highest Credit Score %.2f", a[index].applicantID,highestC);
        printf("\nTotal Loan Amount : %.2f", totalL);
    }
    return 0;
}