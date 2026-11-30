#include <stdio.h>
#include<string.h>
int binarySearch(char str[][50],char *toSearch,int low,int high) {
    if(low>high) {
        return -1;
    }
    int mid = (low+high)/2;
    int res = strcmp(str[mid],toSearch);
    if(res==0) {
        return mid;
    } else if(res<0) {
        binarySearch(str,toSearch,mid+1,high);
    } else {
        binarySearch(str,toSearch,low,mid-1);
    }
}
int main() {
    int n;
    do {
        printf("\nEnter No of Books : ");
        scanf("%d", &n);
        getchar();
    } while(n<=0 || n>20);
    char titles[n][50];
    for(int i =0; i < n ;i++) {
        printf("\nEnter Book %d title : ", i+1);
        fgets(titles[i],sizeof(titles[i]),stdin);
        titles[i][strcspn(titles[i],"\n")] = '\0';
    }
    for(int i = 0; i < n-1; i++) {
        for(int j = i+1; j < n; j++) {
            int res = strcmp(titles[i],titles[j]);
            if(res>0) {
                char temp[50];
                strcpy(temp, titles[i]);
                strcpy(titles[i],titles[j]);
                strcpy(titles[j],temp);
            }
        }
    }
    for(int i = 0; i  <n; i++) {
        printf("\n%d.%s", i+1,titles[i]);
    }
    char titleToSearch[50];
    printf("\nEnter A title to search: ");
    fgets(titleToSearch,sizeof(titleToSearch),stdin);
    titleToSearch[strcspn(titleToSearch,"\n")] = '\0';
    int res = binarySearch(titles,titleToSearch,0,n-1);
    if(res==-1) {
        printf("\nNot found");
    } else {
        printf("\nFound AT index %d position %d", res,res+1);
    }
    return 0;
}