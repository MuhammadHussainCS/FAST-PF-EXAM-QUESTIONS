#include <stdio.h>

int main() {
    FILE *fptr1 = fopen("theory.txt","r");
    if(fptr1==NULL) {
        printf("\nError Opening file theory.txt");
        return 1;
    }
    FILE *fptr2 = fopen("lab.txt","r");
    if(fptr2==NULL) {
        printf("\nError Opening file lab.txt");
        fclose(fptr1);
        return 1;
    }

    FILE *fptr3 = fopen("final_results.txt","w");
    if(fptr3==NULL) {
        printf("\nError Creating final_results.txt");
        fclose(fptr1);
        fclose(fptr2);
        return 1;
    }

    int roll[50];
    int marks[50];
    int count = 0;
    while(fscanf(fptr1,"%d %d",&roll[count],&marks[count])==2) {
        count++;
    }
    int passCount = 0;
    int failedCount = 0;
    int highestMarks = -1;
    int highestId = -1;

    int rollN;
    int mark; 
    while(fscanf(fptr2,"%d %d",&rollN,&mark)==2) {
        for(int i = 0; i < count; i++) {
            if(rollN==roll[i]) {
                int total = mark + marks[i];
                fprintf(fptr3,"%d %d %d %d ",roll[i],marks[i],mark,total);
                if(marks[i]>=20 && mark>=10 && total>=40) {
                    fprintf(fptr3, "%s\n", "PASS");
                    passCount++;
                } else {
                    fprintf(fptr3,"%s\n","FAIL");
                    failedCount++;
                }

                if(highestId==-1 && highestMarks==-1) {
                    highestMarks = total;
                    highestId = roll[i];
                }
                if(total>highestMarks) {
                    highestMarks = total;
                    highestId = roll[i];
                }
            }
        }
    }
    printf("\nSee final_results.txt");
    printf("\nPassed Count : %d", passCount);
    printf("\nFailed Count : %d", failedCount);
    printf("\nHighest Marks %d achieved bu %d roll no", highestMarks,highestId);

    fclose(fptr1);
    fclose(fptr2);
    fclose(fptr3);
    return 0;
}