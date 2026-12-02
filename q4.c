#include <stdio.h>
#include <stdlib.h>
typedef struct {char deviceName[30],deviceType;float powerRating;int isOn,level;float hoursUsed;} Device;
void toggleDevice(Device*d){d->isOn=!d->isOn;d->level=d->isOn?3:0;}
void setLevel(Device*d,int n){if(n<0||n>5)puts("Invalid level (0-5).");else if(!d->isOn)puts("Turn the device ON first.");else d->level=n;}
float calculatePowerUsage(Device*d,float hours){return d->isOn?d->powerRating*hours*(d->level/5.0f):0;}
void updateHours(Device*d,float h){if(d->isOn&&h>0)d->hoursUsed+=h;}
void printDeviceStatus(Device*d){printf("%s [%s] : %s (Level %d) : %.1fW : %.1f hrs\n",d->deviceName,d->deviceType=='L'?"Light":d->deviceType=='F'?"Fan":"AC",d->isOn?"ON":"OFF",d->level,d->powerRating,d->hoursUsed);}
void masterOff(Device*d,int n){Device*p;for(p=d;p<d+n;p++){p->isOn=0;p->level=0;}}
int main(void){int n,i,on=0,best=0;float total=0,cost;Device*d;printf("Number of devices: ");scanf("%d",&n);if(n<=0)return 0;d=malloc((size_t)n*sizeof(*d));if(!d){puts("Memory allocation failed.");return 1;}
 for(i=0;i<n;i++){printf("Device name: ");scanf(" %29[^\n]",d[i].deviceName);printf("Type L/F/C: ");scanf(" %c",&d[i].deviceType);printf("Power rating (W): ");scanf("%f",&d[i].powerRating);printf("State (1 ON, 0 OFF): ");scanf("%d",&d[i].isOn);printf("Level (0-5): ");scanf("%d",&d[i].level);printf("Hours used: ");scanf("%f",&d[i].hoursUsed);if(!d[i].isOn)d[i].level=0;}
 for(i=0;i<n;i++){Device*ptr=&d[i];float usage=calculatePowerUsage(ptr,ptr->hoursUsed);total+=usage;if(ptr->isOn)on++;if(usage>calculatePowerUsage(&d[best],d[best].hoursUsed))best=i;}
 printf("Devices ON: %d\n",on);printf("Highest power consumer: %s\n",d[best].deviceName);printf("Total energy estimate: %.3f kWh\n",total/1000.0f);cost=(total/1000.0f)*15.0f;printf("Daily energy cost: Rs. %.2f\n",cost);
 for(i=0;i<n;i++){printDeviceStatus(&d[i]);if(d[i].hoursUsed>8)printf("WARNING: %s used more than 8 hours.\n",d[i].deviceName);}
 {int choice,idx,level;float h;do{printf("\n1 Toggle  2 Set level  3 Add operating hours  4 Master OFF  0 Finish: ");scanf("%d",&choice);if(choice>=1&&choice<=3){printf("Device index (1-%d): ",n);scanf("%d",&idx);if(idx<1||idx>n)continue;idx--;if(choice==1)toggleDevice(&d[idx]);else if(choice==2){printf("New level: ");scanf("%d",&level);setLevel(&d[idx],level);}else{printf("Additional hours: ");scanf("%f",&h);updateHours(&d[idx],h);}}else if(choice==4)masterOff(d,n);}while(choice!=0);}
 free(d);return 0;}
