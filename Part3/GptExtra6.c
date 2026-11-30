#include <stdio.h>
#include<string.h>
#include<ctype.h>
void recursive(char str[],char corrected[],int i, int index) {
    if(str[i]=='\0') {
        corrected[index] = '\0';
        return;
    }
    if(isalpha(str[i])) {
        corrected[index] = toupper(str[i]);
        return recursive(str,corrected,i+1,index+1);
    }
    return recursive(str,corrected,i+1,index);
}
int main() {
    int n;
    do{
        printf("\nEnter No of emp : ");
        scanf("%d", &n);
        getchar();
    }while(n<1 || n>20);
    char employee_codes[n][60];
    char corrected[n][60];
    for(int i = 0; i< n; i++) {
        printf("\nEnter Emp details %d : ", i+1);
        fgets(employee_codes[i],sizeof(employee_codes[i]),stdin);
        employee_codes[i][strcspn(employee_codes[i],"\n")] = '\0';

        recursive(employee_codes[i],corrected[i],0,0);
    }

    printf("\nOriginal Codes\tGenerated Codes");
    for(int i = 0; i < n; i++) {
        printf("\n%s\t\t ",employee_codes[i]);
        if(strlen(corrected[i])>0) {
            printf(" %s ", corrected[i]);
        } else {
            printf(" INVALID EMPLOYEE CODE ");
        }
    }

    int uniqueCount = 0;
    int duplicateCount = 0;

    for(int i = 0; i < n; i++) {

        if(strlen(corrected[i])==0) {
            continue;
        }
        int isFound = 0;
        for(int j = i +1;j < n; j++) {
            if(strcmp(corrected[i],corrected[j])==0) {
                isFound = 1;
                break;
            }
        }
        if(isFound==0) {
            if(strlen(corrected[i])>0) {
                uniqueCount++;
            }
        } else {
            duplicateCount++;
        }
    }
    printf("\nUnique Valid Employess : %d", uniqueCount);
    printf("\nDuplicate Entries: %d", duplicateCount);
    return 0;
}