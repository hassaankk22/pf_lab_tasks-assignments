#include <stdio.h>
#include <string.h>
#include <ctype.h>

typedef struct { char street[40],city[30],postalCode[10]; } Address;
typedef struct { int hour,minute,second; } TimeStamp;
typedef struct { int orderID; char customerName[30]; Address address; TimeStamp orderTime,deliveryTime; char pizzaSize; float price; } PizzaOrder;
static void readOrder(PizzaOrder *o) {
    printf("Order ID: "); scanf("%d",&o->orderID); printf("Customer name: "); scanf(" %29[^\n]",o->customerName);
    printf("Street: "); scanf(" %39[^\n]",o->address.street); printf("City: "); scanf(" %29[^\n]",o->address.city); printf("Postal code: "); scanf(" %9s",o->address.postalCode);
    printf("Order time (hour minute second): "); scanf("%d%d%d",&o->orderTime.hour,&o->orderTime.minute,&o->orderTime.second);
    printf("Pizza size (S/M/L): "); scanf(" %c",&o->pizzaSize); printf("Price: "); scanf("%f",&o->price); o->deliveryTime=o->orderTime;
}
static int seconds(TimeStamp t){return t.hour*3600+t.minute*60+t.second;}
void swapOrders(PizzaOrder *a,PizzaOrder *b){PizzaOrder temp=*a;*a=*b;*b=temp;}
void printComparison(PizzaOrder *a,PizzaOrder *b){
    printf("\n%-20s | %-25s | %-25s\n","Field","Order A","Order B");
    printf("%-20s | %-25d | %-25d\n","Order ID",a->orderID,b->orderID);
    printf("%-20s | %-25s | %-25s\n","Customer",a->customerName,b->customerName);
    printf("%-20s | %-25s | %-25s\n","City",a->address.city,b->address.city);
    printf("%-20s | %-25s | %-25s\n","Street",a->address.street,b->address.street);
    printf("%-20s | %-25.2f | %-25.2f\n","Price",a->price,b->price);
}
static int validPostal(const char *s){int i=0;if(!s[0])return 0;while(s[i]){if(!isdigit((unsigned char)s[i]))return 0;i++;}return 1;}
static int cmpCity(const char *a,const char *b){int i=0;while(a[i]&&b[i]){int x=tolower((unsigned char)a[i]),y=tolower((unsigned char)b[i]);if(x!=y)return x-y;i++;}return (unsigned char)a[i]-(unsigned char)b[i];}
int main(void){PizzaOrder a,b;int i,mins;readOrder(&a);readOrder(&b);
    for(i=0;a.address.city[i]&&b.address.city[i];i++){int x=tolower((unsigned char)a.address.city[i]),y=tolower((unsigned char)b.address.city[i]);if(x!=y)break;}
    {int c=cmpCity(a.address.city,b.address.city);if(c<0)printf("%s comes first alphabetically.\n",a.address.city);else if(c>0)printf("%s comes first alphabetically.\n",b.address.city);else puts("Both cities are the same.");}
    printf("Postal code order A: %s\n",validPostal(a.address.postalCode)?"Valid":"Invalid");printf("Postal code order B: %s\n",validPostal(b.address.postalCode)?"Valid":"Invalid");
    if(seconds(a.orderTime)<seconds(b.orderTime))puts("Order A was placed earlier.");else if(seconds(b.orderTime)<seconds(a.orderTime))puts("Order B was placed earlier.");else puts("Both orders have the same time.");
    printf("Before swap: %s / %s\n",a.customerName,b.customerName);swapOrders(&a,&b);printf("After swap: %s / %s\n",a.customerName,b.customerName);
    do{printf("Minutes to add to both orders (1-120): ");scanf("%d",&mins);}while(mins<1||mins>120);
    {PizzaOrder *p[2]={&a,&b};for(i=0;i<2;i++){int total=p[i]->orderTime.hour*60+p[i]->orderTime.minute+mins;p[i]->deliveryTime=p[i]->orderTime;p[i]->deliveryTime.hour=(total/60)%24;p[i]->deliveryTime.minute=total%60;if(total/60>=24)puts("Next day delivery");}}
    printComparison(&a,&b);if(a.price>b.price)printf("Order %d costs Rs. %.2f more.\n",a.orderID,a.price-b.price);else if(b.price>a.price)printf("Order %d costs Rs. %.2f more.\n",b.orderID,b.price-a.price);else puts("Both orders have equal prices.");return 0;}
