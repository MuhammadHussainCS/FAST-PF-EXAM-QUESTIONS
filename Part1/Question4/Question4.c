#include <stdio.h>

int main() {
    FILE *fptr1 = fopen("book_returns.txt", "r");
    if(fptr1 == NULL) {
        printf("\nERROR OPENING FILE");
        return 1;
    }
    FILE *fptr2 = fopen("fine_report.txt", "w");
    if(fptr2==NULL) {
        printf("\nError creating file");
        fclose(fptr1);
        return 1;
    }
    int id;
    char title[50];
    int dueDate;
    int returnDate;
    int booksReturnedC=0;
    int lateReturnC = 0;
    int fine = 0;
    int highestFine = -1;
    int highestFineId = -1;
    while(fscanf(fptr1,"%d %s %d %d", &id,title,&dueDate,&returnDate)==4) {
        booksReturnedC++;
        if(returnDate>dueDate) {
            lateReturnC++;
            int late = returnDate - dueDate;
            int fineCharges = late*20;
            fine += fineCharges;
            if(highestFine==-1 && highestFineId==-1){
                highestFine = fineCharges;
                highestFineId = id;
            }
            if(fineCharges>highestFine) {
                highestFine = fineCharges;
                highestFineId = id;
           }
            fprintf(fptr2,"%d %s %d %d\n", id,title,late,fineCharges);
        }
    }
    printf("\nNo of Books Returned : %d", booksReturnedC);
    printf("\nNo of Late Books Returned Count : %d", lateReturnC);
    printf("\nFine revenue : %d", fine);
    printf("\nBook %d got highest Fine : %d", highestFineId,highestFine);\
    printf("\nSee fine_report.txt");
    return 0;
}