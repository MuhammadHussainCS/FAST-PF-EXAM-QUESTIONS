#include <stdio.h>
#include<string.h>
int maximumStreak(char str[],int i,char ch,int count,int max,int *p) {
    if(str[i]=='\0') {
        return max;
    }
    if(str[i]==ch) {
        *p= *p+1;
        count++;
        if(count>max) {
            max = count;
        }
        return maximumStreak(str,i+1,ch,count,max,p);
    }
    count = 0;
    return maximumStreak(str,i+1,ch,count,max,p);
}
int main() {
    int n;
    do{
        printf("\nEnter No of Students : ");
        scanf("%d", &n);
    }while(n<1 || n>20);
    int d;
    do{
        printf("\nEnter Days : ");
        scanf("%d", &d);
        getchar();
    } while(d<1 || d>30);
    char attendance[n][d+1];

    for(int i = 0; i < n ; i++) {

        int count = 0;
        int max = 0;
        int absentC = 0;
        int prsentC = 0;
        if(i!=0) getchar();
        printf("\nStudent %d : ", i+1);
        fgets(attendance[i],sizeof(attendance[i]),stdin);

        attendance[i][strcspn(attendance[i],"\n")] = '\0';
        int maxPStreak = maximumStreak(attendance[i],0,'P',count,max,&prsentC);
        int maxAStreak = maximumStreak(attendance[i],0,'A',count,max,&absentC);
        printf("%d Maximum Present", maxPStreak);
        printf("%d Maximum Absent Streak",maxAStreak);

        printf("\nABSENT COUNT : %d", absentC);
        printf("\nPrsent Count: %d", prsentC);
        float percentage = ((d-absentC)/d)*100.00;
        if(percentage>=75 && maxAStreak<3) {
            printf("\nELIGIBLE");
        } else {
            printf("\nNOT ELIGIBLE");
        }
    }
    return 0;
}