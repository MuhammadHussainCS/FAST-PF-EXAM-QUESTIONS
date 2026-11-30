#include <stdio.h>
#include<string.h>
struct Student {
    int rollN;
    char name[70];
    int sem;
};
struct Room {
    int roomN;
    int floorN;
    int noOfOccupants;
    int maxCapacity;
    struct Student s[3];
};
int main() {
    int n;
    do {
        printf("\nEnter No of rooms : ");
        scanf("%d", &n);
    } while (n<=0 || n>15);
    struct Room r[n];
    int totalStdCount = 0;

    for(int i = 0; i < n; i++) {
        printf("\nEnter Room %d Details : ",i+1);
        printf("\nEnter Room Number : ");
        scanf("%d", &r[i].roomN);
        printf("\nEnter Floor Number : ");
        scanf("%d", &r[i].floorN);
        do {
            printf("\nEnter No of Occupants (0-3): ");
            scanf("%d", &r[i].noOfOccupants);
        } while(r[i].noOfOccupants<0 || r[i].noOfOccupants>3);

        totalStdCount += r[i].noOfOccupants;
        
        r[i].maxCapacity = 3;
        for(int j = 0; j < r[i].noOfOccupants; j++) {
            printf("\nEnter Student %d Details : ",j+1);
            printf("\nRoll No : ");
            scanf("%d", &r[i].s[j].rollN);
            getchar();
            char name[70];
            printf("\nName : ");
            fgets(name,sizeof(name),stdin);
            name[strcspn(name,"\n")] = '\0';
            strcpy(r[i].s[j].name,name);
            printf("\nSemester : ");
            scanf("%d", &r[i].s[j].sem);
        }
    }

    int searchRoll;
    printf("\nEnter the roll No for searching : ");
    scanf("%d", &searchRoll);
    int found = 0;
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < r[i].noOfOccupants; j++) {
            if(searchRoll==r[i].s[j].rollN) {
                found = 1;
                printf("\nRoll No : %d", r[i].s[j].rollN);
                printf("\nName : %s", r[i].s[j].name);
                printf("\nSemester : %d", r[i].s[j].sem);
                printf("\nAllocated Room No : %d", r[i].roomN);
            }
        }
    }
    if(found==0) {
        printf("\nUnable to find the student with roll No %d", searchRoll);
    }
    int totalBedCount = 0;
    for(int i = 0; i < n; i++) {
        printf("\nNo of Available beds in Room %d  :%d",r[i].roomN,r[i].maxCapacity-r[i].noOfOccupants);
        totalBedCount += r[i].maxCapacity-r[i].noOfOccupants;
    }
    
    printf("\nTotal Students in Hostel: %d",totalStdCount);
    printf("\nTotal Available Beds : %d", totalBedCount);

    
    int highestOccupancy = r[0].noOfOccupants;
    for(int i = 1; i < n; i++) {
        if(r[i].noOfOccupants>highestOccupancy) {
            highestOccupancy = r[i].noOfOccupants;
        }
    }
    for(int i = 0; i < n;i++) {
        if(r[i].noOfOccupants==highestOccupancy) {
            printf("\nRoom %d : Occupancy %d",r[i].roomN,r[i].noOfOccupants);
        }
    }
    return 0;
}