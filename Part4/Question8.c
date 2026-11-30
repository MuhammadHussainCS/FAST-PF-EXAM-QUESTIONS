#include <stdio.h>
#include<string.h>
struct Family{
    int familyID;
    char familyHeadN[70];
    int noOfMembers;
};
struct Camp{
    int campID;
    char locationN[100];
    int availFoodPack;
    int noOfFamilies;
    struct Family f[5];
};
int main() {
    int n;
    do{
        printf("\nEnter no of Camps : ");
        scanf("%d", &n);
    } while(n<=0 || n>10);
    struct Camp c[n];
    int highestShortage;
    int index = -1;
    int totalPackReq = 0;
    int count = 0;
    for(int i = 0; i < n; i++) {
        int packageReqCamp = 0;
        int totalPop = 0;
        printf("\nEnter Camp %d details", i+1);
        printf("\nCamp ID : ");
        scanf("%d", &c[i].campID);
        getchar();
        char name[100];
        printf("\nLocation Name : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(c[i].locationN,name);
        printf("\nAvailable Food Packages : ");
        scanf("%d", &c[i].availFoodPack);
        do {
            printf("\nNo of Families : ");
            scanf("%d", &c[i].noOfFamilies);
        }while(c[i].noOfFamilies<=0 || c[i].noOfFamilies>5);

        for(int j=0;j<c[i].noOfFamilies;j++) {
            printf("\nFamily %d Details",j+1);
            printf("\nFamily ID : ");
            scanf("%d", &c[i].f[j].familyID);
            getchar();
            char name[100];
            printf("\nFamily Head Name : ");
            fgets(name,sizeof(name),stdin);
            name[strcspn(name,"\n")] = '\0';
            strcpy(c[i].f[j].familyHeadN,name);
            printf("\nNo of Members : ");
            scanf("%d", &c[i].f[j].noOfMembers);
            totalPop += c[i].f[j].noOfMembers;

            int packageReqEachFam = 0;
            switch (c[i].f[j].noOfMembers)
            {
            case 1 ... 3:
                packageReqEachFam = 2;
                break;
            case 4 ... 6:
                packageReqEachFam = 4;
                break;
            default:
                packageReqEachFam = 6;
                break;
            }

            printf("\nRequired Package %d for Family %d", packageReqEachFam,j+1);
            packageReqCamp += packageReqEachFam;
        }

        printf("\n=====SUMMARY OF CAMP %d=====", i+1);
        printf("\nTOTAL POPULATION : %d", totalPop);
        printf("\nRequired Food Packages : %d",packageReqCamp);
        printf("\nAvailable food Packages : %d", c[i].availFoodPack);
        if(packageReqCamp<=c[i].availFoodPack) {
            printf("\nSUFFICIENT");
        } else {
            printf("\nSHORTAGE");
            count++;
            totalPackReq += packageReqCamp-c[i].availFoodPack;
            if(index==-1) {
                index = i;
                highestShortage = packageReqCamp-c[i].availFoodPack;
            }


            if(packageReqCamp-c[i].availFoodPack>highestShortage) {
                index = i;
                highestShortage = packageReqCamp-c[i].availFoodPack;
            }
        }

    }
    if(count==0) {
        printf("\nNo Supply Shortage");
    } else {
        printf("\nHighest Shortage : %d Camp %d package Shortage",c[index].campID,highestShortage);
        printf("\nTotal Additional Package Required Count : %d", totalPackReq);
    }
    return 0;
}