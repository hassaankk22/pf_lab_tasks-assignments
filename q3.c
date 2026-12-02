#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define N 3
typedef struct {char name[30];char classType;int health,attack,defense,speed;float powerScore;} Character;
static int sameName(const char*a,const char*b){int i=0;while(a[i]&&b[i]){if(tolower((unsigned char)a[i])!=tolower((unsigned char)b[i]))return 0;i++;}return a[i]==b[i];}
void printRoster(Character *arr,int n){int i;puts("\nNAME\t\tCLASS\tHP\tATK\tDEF\tSPD\tPOWER");for(i=0;i<n;i++)printf("%-16s %c\t%d\t%d\t%d\t%d\t%.2f\n",arr[i].name,arr[i].classType,arr[i].health,arr[i].attack,arr[i].defense,arr[i].speed,arr[i].powerScore);}
void printCharacterCard(Character *c){printf("\n===== CHARACTER CARD =====\n%s [%s]\nHP: %d | ATK: %d | DEF: %d | SPD: %d\nPOWER SCORE: %.2f\n===========================\n",c->name,c->classType=='W'?"Warrior":c->classType=='M'?"Mage":"Archer",c->health,c->attack,c->defense,c->speed,c->powerScore);}
int main(void){Character a[N];int i,j,best=0,w=0,m=0,ar=0;for(i=0;i<N;i++){
    do{printf("Character %d name: ",i+1);scanf(" %29[^\n]",a[i].name);for(j=0;j<i;j++)if(sameName(a[i].name,a[j].name))break;if(j<i)puts("Duplicate name; enter another.");}while(j<i);
    do{printf("Class W/M/A: ");scanf(" %c",&a[i].classType);a[i].classType=(char)toupper((unsigned char)a[i].classType);}while(a[i].classType!='W'&&a[i].classType!='M'&&a[i].classType!='A');
    printf("Health (100-1000): ");scanf("%d",&a[i].health);while(a[i].health<100||a[i].health>1000){printf("Re-enter health: ");scanf("%d",&a[i].health);}
    printf("Attack (10-100): ");scanf("%d",&a[i].attack);while(a[i].attack<10||a[i].attack>100){printf("Re-enter attack: ");scanf("%d",&a[i].attack);}
    printf("Defense (10-100): ");scanf("%d",&a[i].defense);while(a[i].defense<10||a[i].defense>100){printf("Re-enter defense: ");scanf("%d",&a[i].defense);}
    printf("Speed (10-100): ");scanf("%d",&a[i].speed);while(a[i].speed<10||a[i].speed>100){printf("Re-enter speed: ");scanf("%d",&a[i].speed);}
    a[i].powerScore=a[i].health*.3f+a[i].attack*.3f+a[i].defense*.2f+a[i].speed*.2f;if(a[i].powerScore>a[best].powerScore||i==0)best=i;
    }
    {int k=0;while(k<N){if(a[k].powerScore>a[best].powerScore)best=k;k++;}}
    printf("Highest power: %s (%.2f)\n",a[best].name,a[best].powerScore);for(i=0;i<N;i++){if(a[i].classType=='W')w++;else if(a[i].classType=='M')m++;else ar++;}printf("Warriors: %d, Mages: %d, Archers: %d\n",w,m,ar);
    for(i=0;i<N;i++){if(a[i].powerScore>700&&a[i].attack>80)printf("WARNING: %s is overpowered.\n",a[i].name);}
    printRoster(a,N);printCharacterCard(&a[best]);return 0;}
