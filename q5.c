#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct{char*studentName;char rollNumber[15],seatNumber[12];int hallNumber;}Seat;
int isValidRoll(const char*r){int i,n=(int)strlen(r);if(n<6||n>12)return 0;for(i=0;r[i];i++)if(!isalnum((unsigned char)r[i]))return 0;return 1;}
static int equalCI(const char*a,const char*b){while(*a&&*b){if(tolower((unsigned char)*a)!=tolower((unsigned char)*b))return 0;a++;b++;}return *a==*b;}
static int cmpSeat(const void*a,const void*b){const unsigned char*x=(const unsigned char*)((const Seat*)a)->rollNumber,*y=(const unsigned char*)((const Seat*)b)->rollNumber;while(*x&&*y){int p=tolower(*x),q=tolower(*y);if(p!=q)return p-q;x++;y++;}return *x-*y;}
static void assignSeats(Seat*s,int n,int cap){int i;for(i=0;i<n;i++){s[i].hallNumber=i/cap+1;snprintf(s[i].seatNumber,sizeof s[i].seatNumber,"H%d-S%02d",s[i].hallNumber,i%cap+1);}}
static void show(Seat*s,int n){int i,last=0;for(i=0;i<n;i++){if(s[i].hallNumber!=last){last=s[i].hallNumber;printf("\nHall %d\n",last);}printf("%-20s %-12s %s\n",s[i].studentName,s[i].rollNumber,s[i].seatNumber);}}
int main(void){Seat*s=NULL;int n=0,cap,i,choice;printf("Hall capacity: ");if(scanf("%d",&cap)!=1||cap<1)return 1;do{char name[200],roll[100];printf("\n1 Add student 2 Remove by roll 3 Search 4 Display 0 Exit: ");scanf("%d",&choice);if(choice==1){printf("Student name: ");scanf(" %199[^\n]",name);printf("Roll number (6-12 alphanumeric): ");scanf(" %99s",roll);if(!isValidRoll(roll)){puts("Invalid roll number.");continue;}for(i=0;i<n;i++)if(equalCI(s[i].rollNumber,roll))break;if(i<n){puts("Duplicate roll number.");continue;}Seat*tmp=realloc(s,(size_t)(n+1)*sizeof(*s));if(!tmp){puts("Allocation failed.");continue;}s=tmp;s[n].studentName=malloc(strlen(name)+1);if(!s[n].studentName){puts("Name allocation failed.");continue;}strcpy(s[n].studentName,name);strcpy(s[n].rollNumber,roll);n++;qsort(s,(size_t)n,sizeof(*s),cmpSeat);assignSeats(s,n,cap);}
 else if(choice==2){printf("Roll to remove: ");scanf(" %99s",roll);for(i=0;i<n;i++)if(equalCI(s[i].rollNumber,roll))break;if(i==n)puts("Student not found.");else{free(s[i].studentName);for(;i<n-1;i++)s[i]=s[i+1];n--;if(n==0){free(s);s=NULL;}else{Seat*tmp=realloc(s,(size_t)n*sizeof(*s));if(tmp)s=tmp;}assignSeats(s,n,cap);puts("Student removed.");}}
 else if(choice==3){printf("Roll to search: ");scanf(" %99s",roll);for(i=0;i<n;i++)if(equalCI(s[i].rollNumber,roll))break;if(i==n)puts("Student not found.");else printf("%s has seat %s in Hall %d.\n",s[i].studentName,s[i].seatNumber,s[i].hallNumber);}
 else if(choice==4){if(n)show(s,n);else puts("No students registered.");}}
 while(choice!=0);for(i=0;i<n;i++)free(s[i].studentName);free(s);return 0;}
