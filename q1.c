#include <stdio.h>
#include <string.h>

typedef struct { char customerName[30]; int cardNumber, cupsBought; float totalSpent; } LoyaltyCard;
void printCard(LoyaltyCard c) {
    printf("\n============================\n  BREW HAVEN LOYALTY CARD\n============================\nName : %s\nCard # : %d\nCups : %d\nSpent : Rs. %.2f\n============================\n", c.customerName,c.cardNumber,c.cupsBought,c.totalSpent);
}
void addCups(LoyaltyCard *c,int cups,float pricePerCup) { c->cupsBought+=cups; c->totalSpent+=cups*pricePerCup; }
static void readCard(LoyaltyCard *c) {
    printf("Customer name: "); scanf(" %29[^\n]",c->customerName);
    printf("Card number: "); scanf("%d",&c->cardNumber);
    printf("Cups bought: "); scanf("%d",&c->cupsBought);
    printf("Total spent (Rs.): "); scanf("%f",&c->totalSpent);
}
static const char *tier(int cups) {
    switch(cups/10) { case 0: return "Bronze"; case 1: case 2: return cups<25?"Silver":"Gold"; case 3: case 4: return "Gold"; default: return "Platinum"; }
}
int main(void) {
    LoyaltyCard a,b; int extra; float price;
    puts("Enter first card:"); readCard(&a); puts("\nEnter second card:"); readCard(&b);
    if(a.cupsBought>b.cupsBought) printf("%s bought more cups.\n",a.customerName);
    else if(b.cupsBought>a.cupsBought) printf("%s bought more cups.\n",b.customerName); else puts("Both customers bought the same number of cups.");
    printCard(a); printCard(b);
    printf("Average spent per cup: %s = Rs. %.2f, %s = Rs. %.2f\n",a.customerName,a.cupsBought?a.totalSpent/a.cupsBought:0,b.customerName,b.cupsBought?b.totalSpent/b.cupsBought:0);
    printf("Tiers: %s = %s, %s = %s\n",a.customerName,tier(a.cupsBought),b.customerName,tier(b.cupsBought));
    printf("Additional cups for %s and price per cup: ",a.customerName); scanf("%d %f",&extra,&price); addCups(&a,extra,price);
    printf("Additional cups for %s and price per cup: ",b.customerName); scanf("%d %f",&extra,&price); addCups(&b,extra,price);
    /* Award one free cup for every complete ten paid/purchased cups; loop until no further bonus is due. */
    { int bonus=a.cupsBought/10; while(bonus>0){a.cupsBought+=bonus; bonus=a.cupsBought/10-(a.cupsBought-bonus)/10; if(bonus<=0)break;} }
    { int bonus=b.cupsBought/10; while(bonus>0){int old=b.cupsBought;b.cupsBought+=bonus;bonus=b.cupsBought/10-old/10;if(bonus<=0)break;} }
    puts("\nCards after bonus update:"); printCard(a); printCard(b);
    return 0;
}
