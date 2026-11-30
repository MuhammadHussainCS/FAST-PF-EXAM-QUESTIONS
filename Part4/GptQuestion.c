#include <stdio.h>
#include<string.h>
struct Date{
    int dd;
    int mm;
    int yy;
};
struct Transaction{
    int tranID;
    int tranT;
    float amount;
    struct Date transD;
};
struct Account {
    int accN;
    char name[70];
    int accT;
    float openB;
    int totalNTrans;
    struct Transaction trans[5];
};
int main() {
    int n;
    do {
        printf("\nEnter the number Of customers : ");
        scanf("%d", &n);
    } while(n<=0 || n>15);
    struct Account acc[n];
    int successful_depositC = 0;
    int successful_withdrawalC = 0;
    int rejected = 0;
    int index = -1;
    float highest;
    int count = 0;
    int openC = 0; 
    int maxSuccessAccountNo;
    int max = 0;
    for(int i = 0; i < n; i++) {

        printf("\nEnter Details For Account %d : ",i+1);
        printf("\nAccount Number : ");
        scanf("%d", &acc[i].accN);
        getchar();
        char name[70];
        printf("\nName : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(acc[i].name,name);
        do {
            printf("\nEnter Account Type : (1=Savings/2=Current) : ");
            scanf("%d", &acc[i].accT);
        } while(acc[i].accT<1 || acc[i].accT>2);
        printf("\nEnter Opening Balance : ");
        scanf("%f", &acc[i].openB);
        
        float openingBal = acc[i].openB;
        do {
                
            printf("\nEnter Total Number Of Transactions : ");
            scanf("%d", &acc[i].totalNTrans);
        } while(acc[i].totalNTrans<=0 || acc[i].totalNTrans>5);
        
        int running_trans = 0;
        for(int j = 0; j < acc[i].totalNTrans; j++) {
            printf("\nEnter Details For Transaction %d : ",j+1);
            printf("\nTransaction ID : ");
            scanf("%d", &acc[i].trans[j].tranID);
            do {     
                printf("\nTransaction Type: (1=Deposit/2=Withdraw): ");
                scanf("%d", &acc[i].trans[j].tranT);
            } while(acc[i].trans[j].tranT<1 || acc[i].trans[j].tranT>2);

            printf("\nEnter Amount : ");
            scanf("%f", &acc[i].trans[j].amount);
            printf("\nEnter DD MM YYYY : ");
            scanf("%d %d %d",&acc[i].trans[j].transD.dd,
                            &acc[i].trans[j].transD.mm,
                            &acc[i].trans[j].transD.yy);
            
            switch (acc[i].trans[j].tranT)
            {
            case 1:
                acc[i].openB += acc[i].trans[j].amount;
                printf("\nSuccessfully Deposited %.2f", acc[i].trans[j].amount);
                successful_depositC++;
                running_trans++;
                break;
            case 2:
                switch (acc[i].accT)
                {
                case 1:
                    if(acc[i].openB-acc[i].trans[j].amount>=5000) {
                        acc[i].openB -= acc[i].trans[j].amount;
                        successful_withdrawalC++;
                        running_trans++;
                        printf("\nSuccessfully Withdraw %.2f",acc[i].trans[j].amount);
                    } else {
                        rejected++;
                        printf("\nNo sufficient Balance.After Withdarw Balance must be >=5000");
                    }
                    break;
                case 2:
                    if(acc[i].openB-acc[i].trans[j].amount>=0 ) {
                        acc[i].openB -= acc[i].trans[j].amount;
                        printf("\nSuccessfully Withdraw %.2f",acc[i].trans[j].amount);
                        successful_withdrawalC++;
                        running_trans++;
                    } else {
                        rejected++;
                        printf("\nNo sufficient Balance");
                    }
                    break;
                }
                break;
            }
        }
        if(count==0) {
            maxSuccessAccountNo = acc[i].accN;
            max = running_trans;
        }
        if(running_trans>max) {
            max = running_trans;
            maxSuccessAccountNo = acc[i].accN;
        }

        if(count == 0) {
            highest = acc[i].openB;
            index = i;
        }
        if(acc[i].openB>highest) {
            index = i;
            highest = acc[i].openB;
        }
        count++;
        if(acc[i].openB<openingBal) {
            openC++;
        }
        printf("\nFinal Balace : %.2f", acc[i].openB);
    }
    printf("\nTotal Successful Deposits Count : %d",successful_depositC);
    printf("\nTotal Successful Withdrawal Count %d", successful_withdrawalC);
    printf("\nNumber of rejected Transactions : %d",rejected);
    printf("\nCustomer %d has the highest final balance Rs.%.2f", index+1,acc[index].openB);
    printf("\nNo of customer whoose final balnace is < opening Bal : %d", openC);
    printf("\nAccount No : %d have teh highest successful transaction %d", maxSuccessAccountNo,max);
    return 0;
}