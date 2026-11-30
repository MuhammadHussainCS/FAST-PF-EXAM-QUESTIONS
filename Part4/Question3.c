#include <stdio.h>
#include<string.h>
struct Ticket{
    int ticket_no;
    int class_type;
    float base_fare;
};
struct Baggage{
    int no_of_bags;
    int total_weight;
};
struct Passenger{
    char passenger_name[70];
    struct Ticket t;
    struct Baggage b;
};

int main() {
    int n;
    do {
        printf("\nEnter No of passenger : ");
        scanf("%d", &n);
    } while(n<=0 || n>20);
    struct Passenger p[n];
    float additional_bR = 0;
    int count = 0;
    int index = -1;
    int excessC = 0;
    int highestAdditionalW;
    for(int i = 0; i < n; i++) {
        printf("\nEnter Details For Passenger %d: ", i+1);
        char name[100];
        getchar();
        printf("\nEnter Name : ");
        fgets(name,sizeof(name),stdin);
        name[strcspn(name,"\n")] = '\0';
        strcpy(p[i].passenger_name,name);
        printf("\nEnter Ticket No : ");
        scanf("%d", &p[i].t.ticket_no);
        do {
            printf("\nEnter Class Type : (1=ECONOMY/2=BUSINESS/3=FIRSTCLASS) : ");
            scanf("%d", &p[i].t.class_type);
        } while(p[i].t.class_type<1 || p[i].t.class_type>3);
        int allowed_weight = 0;
        switch (p[i].t.class_type) 
        {
        case 1:
            allowed_weight = 20;
            break;
        case 2:
            allowed_weight = 30;
            break;
        case 3:
            allowed_weight = 40;
            break;
        }
        
        printf("\nEnter Base Fare : ");
        scanf("%f", &p[i].t.base_fare);
        printf("\nEnter The no of Bags : ");
        scanf("%d", &p[i].b.no_of_bags);

        printf("\nEnter Total Weight : ");
        scanf("%d", &p[i].b.total_weight);

        printf("\n=====BOARDIG DETAILS FOR PASSENGER %d======", i+1);
        printf("\nTicket No : %d", p[i].t.ticket_no);
        printf("\nBagge Weight : %d", p[i].b.total_weight);
        if(p[i].b.total_weight>allowed_weight) {
            float excess_charges = (p[i].b.total_weight-allowed_weight)*1500;
            printf("\nExcess Charges (additional baggage charge): %.2f", excess_charges);
            float payable = p[i].t.base_fare + excess_charges;
            printf("\nFinal Payable Amount : %.2f", payable);
            additional_bR += excess_charges;

            if(count == 0) {
                highestAdditionalW = p[i].b.total_weight-allowed_weight;
                index = i;
                count++;
            }   

            if(p[i].b.total_weight-allowed_weight>highestAdditionalW) {
                    highestAdditionalW = p[i].b.total_weight - allowed_weight;
                    index = i;
            }
            excessC++;
        } else {
            printf("\nExcess Cahrge : 0.00");
            printf("\nFinal Payble Ticket Amount : %.2f", p[i].t.base_fare);
        }
    }
    if(excessC==0) {
        printf("\nNo Excess Baggage");
    } else {
        printf("\nPassenger %d with highest additional Baggage Weight %d", index+1,highestAdditionalW);
        printf("\nAirline Total Additional Baggage Revenue : %.2f", additional_bR);
    }
    return 0;
}