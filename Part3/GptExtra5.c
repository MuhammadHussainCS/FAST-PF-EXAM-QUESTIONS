#include <stdio.h>
#include<string.h>
#include<ctype.h>
int countFreq(char str[],char ch,int i) {
    if(str[i]=='\0') {
        return 0;
    }
    if(str[i]==ch) {
        return 1+countFreq(str,ch,i+1);
    }
    return countFreq(str,ch,i+1);
}
int main() {
    int n;
    do {    
        printf("\nEnter No of Words : ");
        scanf("%d", &n);
        getchar();   
    }while(n<1 || n>20);
    char words[n][50];
    for(int i=0; i < n;i++) {
        printf("\nWord %d : ", i+1);
        scanf("%49s", words[i]);
        for(int j = 0; words[i][j]!='\0'; j++) {
            words[i][j] = tolower(words[i][j]);
        }
    }
    char target[50];
    printf("\nEnter A target word : ");
    scanf("%49s", target);

    for(int i = 0; target[i]!='\0';i++) {
        target[i] = tolower(target[i]);
    }
    int total = 0;
    int highestVowelIndex = -1;
    int highestVowel = -1;

    for(int i = 0; i < n; i++) {
        int vowelC=0;
        int flag = 1;
         if(strlen(words[i])!=strlen(target)) {
                flag = 0;
            } else if(strcmp(words[i],target)==0) {
                flag = 0;
            }else { 
                for(int j = 0; target[j]!='\0'; j++) {
          
                int a = countFreq(target,target[j],0);
                int b = countFreq(words[i],target[j],0);
                if(a!=b) {
                    flag=0;
                    break;
                }
            }
        }
       
        if(flag==1) {

            for(int k = 0; target[k]!= '\0'; k++) {
                if(target[k]=='a' || target[k]=='e' || target[k]=='i' || target[k] == 'o' || target[k]== 'u') {
                    vowelC++;
                }
            }
            if(vowelC>highestVowel) {
                highestVowel = vowelC;
                highestVowelIndex = i;
            }
            printf("\n%s - Vowels: %d", words[i],vowelC);
            total++;
        }
    }            
    
    printf("\nValid Anagrams Count : %d", total);
    if(highestVowelIndex!=-1) {
        printf("\nHighest Vowel Anagram : %s", words[highestVowelIndex]);
    }

    return 0;
}