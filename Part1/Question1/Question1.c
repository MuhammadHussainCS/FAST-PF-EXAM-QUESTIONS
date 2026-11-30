#include <stdio.h>

int main() {
    FILE *fptr1 = fopen("patients.txt","r");
    if(fptr1 == NULL) {
        printf("\nError Opening File");
        return 1;
    }
    int id;
    char name[50];
    int prority_Level;
    int waiting_Time;
    FILE *fptr2 = fopen("urgent_patient.txt","w");
    int urgentCount = 0;
    int patientCount = 0;
    int sum = 0;
    while(fscanf(fptr1, "%d %49s %d %d", &id,name,&prority_Level,&waiting_Time)==4) {
        patientCount++;
        sum += waiting_Time;
        printf("\n%d %s %d %d",id,name,prority_Level,waiting_Time);

        if(prority_Level==1 || waiting_Time>60) {
            urgentCount++;
            fprintf(fptr2,"%d %s %d %d\n", id,name,prority_Level,waiting_Time);
        }
    }
    printf("\nAvg waiting time %d", sum/patientCount);
    printf("\nPatient Count : %d", patientCount);
    printf("\nUrgent Count : %d", urgentCount);
    fclose(fptr1);
    return 0;
}