#include <stdio.h>
#include<string.h>
int main() {
    FILE *fptr1 = fopen("bookings.txt","r");
    if(fptr1==NULL) {
        printf("\nError Opening File");
        return 1;
    }

    FILE *fptr2 = fopen("cancelled_archive.txt","a");
    if(fptr2==NULL) {
        printf("\nError Opening File");
        fclose(fptr1);
        return 1;
    }

    FILE *fptr3 = fopen("temporary.txt","w");
    if(fptr3==NULL) {
        printf("\nError Opening File");
        fclose(fptr1);
        fclose(fptr2);
        return 1;
    }

    int id;
    char departure[40];
    char arrival[40];
    char status[40];
    int cancelledC = 0;
    int activeC = 0;
    int totalC=0;

    while(fscanf(fptr1,"%d %s %s %s",&id,departure,arrival,status)==4) {
        if(strcmp(status,"CANCELLED")==0) {
            cancelledC++;
            fprintf(fptr2,"%d %s %s %s\n",id,departure,arrival,status);
        }
        if(strcmp(status,"ACTIVE")==0) {
            activeC++;
            fprintf(fptr3,"%d %s %s %s\n",id,departure,arrival,status);
        }
        totalC++;
    }
    fclose(fptr1);
    fclose(fptr3);
    int res = remove("bookings.txt");
    if(res==0) {
        printf("\nDeleted Successfully");
    } else {
        perror("\nNot able to delete bookings.txt");
    }

    int k = rename("temporary.txt","bookings.txt");

    if(k==0) {
        printf("\nRenamed Successfully");
    } else {
        printf("\nNot able to rename temporary.txt");
    }
    printf("\nSuccessfully bookings.txt now contains only successful while cancelled_archive.txt contains cancelled status");
    printf("\nSee the files");
    printf("\nTotal Bookings Processed: %d", totalC);
    printf("\nActive Count : %d",activeC);
    printf("\nCancelled Count : %d",cancelledC);
    return 0;
}