#include <stdio.h>

int main() {
    FILE *fptr1 = fopen("votes.txt", "r");
    if(fptr1==NULL) {
        printf("\nError Opening File");
        return 1;
    }
    int A = 0;
    int B =0;
    int C = 0;
    char ch;
    int valid = 0;
    int invalid = 0;
    while(fscanf(fptr1," %c",&ch)==1) {
        if(ch=='A') {
            valid++;
            A++;
        } else if(ch=='B') {
            valid++;
            B++;
        } else if(ch=='C') {
            valid++;
            C++;
        } else {
            invalid++;
        }
    }
    FILE *fptr2 = fopen("election_results.txt","w");
    if(fptr2==NULL) {
        printf("\nError Creating File");
        fclose(fptr1);
        return 1;
    }
    fprintf(fptr2,"%c %d\n",'A',A);
    fprintf(fptr2,"%c %d\n",'B',B);
    fprintf(fptr2,"%c %d\n",'C',C);
    fprintf(fptr2,"%s %d\n","Valid Votes Count : ",valid);
    fprintf(fptr2,"%s %d\n","Invalid Votes Count : ", invalid);
    if(A>B && A>C) {
        fprintf(fptr2,"%s %d", "A IS THE WINNER With votes Count : ",A);
    } else if(B>A && B>C) {
        fprintf(fptr2,"%s %d", "B IS THE WINNER With votes Count : ",B);
    } else if(C>A && C>B) {
        fprintf(fptr2,"%s %d", "C IS THE WINNER With votes Count : ",C);
    } else {
        fprintf(fptr2,"%s", "ELECTION TIED");
    }
    printf("\nSee election_result.txt");
    fclose(fptr1);
    fclose(fptr2);
    return 0;
}