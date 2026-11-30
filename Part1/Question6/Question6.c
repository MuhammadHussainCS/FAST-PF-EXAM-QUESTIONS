#include <stdio.h>
#include<string.h>
int main() {
    FILE *fptr1 = fopen("login_logs.txt","r");
    if(fptr1==NULL) {
        printf("\nError Opening File");
        return 1;
    }

    FILE *fptr2 = fopen("suspicious_users.txt","w");
    if(fptr2==NULL) {
        printf("\nError Opening File");
        fclose(fptr1);
        return 1;
    }

    char name[50][50];
    char loginStatus[20];
    int successC = 0;
    int failedC = 0;
    int uniqueC =0;
    char userWithHighestF[50];
    int  highestFailedCount = -1;

    int count = 0;
    while(fscanf(fptr1,"%s %s",name[count],loginStatus)==2) {
        if(strcmp(loginStatus,"SUCCESS")==0) {
            successC++;
        } else {
            failedC++;
        }
        count++;
    }

    for(int i = 0; i < count; i++) {
        rewind(fptr1);
        int alreadyCounted = 0;

        for(int j = 0 ; j  < i; j++) {
            if(strcmp(name[i],name[j])==0) {
                alreadyCounted = 1;
                break;
            }
        }
        int failedCount = 0;
        if(alreadyCounted==0) {
            uniqueC++;
            char user[50],status[50];
            while (fscanf(fptr1,"%s %s",user,status)==2){
                if(strcmp(name[i],user)==0) {
                    if(strcmp(status,"FAIL")==0) {
                        failedCount++;
                    }
                }
            }
            if(failedCount>=3) {
                fprintf(fptr2,"%s %d\n", name[i],failedCount);
            }
            
            if(highestFailedCount==-1) {
                highestFailedCount = failedCount;
                strcpy(userWithHighestF,name[i]);
            }
            if(failedCount>highestFailedCount) {
                highestFailedCount = failedCount;
                strcpy(userWithHighestF,name[i]);
            }
        }
    }
    printf("\nTotal Failed Attempts : %d",failedC);
    printf("\nTotal Success Count : %d",successC);
    printf("\nUnique User Count : %d", uniqueC);
    printf("\nHighest Failed Count : %d ,userName : %s",highestFailedCount,userWithHighestF);
    fclose(fptr1);
    fclose(fptr2);
    return 0;
}
