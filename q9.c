#include <stdio.h>
#include <stdlib.h>
typedef struct{int gateID,entries,exits,isOpen;}Gate;
static int byAttendance(const void*a,const void*b){const Gate*x=a,*y=b;return y->entries-x->entries;}
int main(void){Gate*g=NULL;int n=0,capacity,choice,i;printf("Venue maximum capacity: ");scanf("%d",&capacity);if(capacity<=0)return 1;printf("Initial number of gates: ");scanf("%d",&n);if(n<0)return 1;if(n){g=calloc((size_t)n,sizeof(*g));if(!g)return 1;for(i=0;i<n;i++){g[i].gateID=i+1;g[i].isOpen=1;}}
 do{int inside=0,total=0;for(i=0;i<n;i++){inside+=g[i].entries-g[i].exits;total+=g[i].entries;}printf("\nInside %d/%d\n1 Record entry 2 Record exit 3 Add gate 4 Close gate 5 Report 0 Exit: ",inside,capacity);scanf("%d",&choice);
 if(choice==1||choice==2){int id,count;printf("Gate ID: ");scanf("%d",&id);for(i=0;i<n&&g[i].gateID!=id;i++);if(i==n){puts("Gate not found.");continue;}if(choice==1){if(!g[i].isOpen){puts("Gate is closed.");continue;}printf("Number entering: ");scanf("%d",&count);if(count<0||inside+count>capacity){puts("Entry rejected: capacity limit would be exceeded.");continue;}g[i].entries+=count;}else{printf("Number exiting: ");scanf("%d",&count);if(count<0||count>inside||count>g[i].entries-g[i].exits){puts("Exit rejected: invalid exit count.");continue;}g[i].exits+=count;}}
 else if(choice==3){Gate*tmp=realloc(g,(size_t)(n+1)*sizeof(*g));if(!tmp){puts("Allocation failed.");continue;}g=tmp;g[n].gateID=n?g[n-1].gateID+1:1;g[n].entries=g[n].exits=0;g[n].isOpen=1;n++;}
 else if(choice==4){int id;printf("Gate ID to close: ");scanf("%d",&id);for(i=0;i<n&&g[i].gateID!=id;i++);if(i==n)puts("Gate not found.");else g[i].isOpen=0;}
 else if(choice==5){qsort(g,(size_t)n,sizeof(*g),byAttendance);inside=total=0;for(i=0;i<n;i++){inside+=g[i].entries-g[i].exits;total+=g[i].entries;}printf("Total entries: %d | Currently inside: %d\n",total,inside);if(inside>=capacity*.9)puts("WARNING: Venue has reached at least 90% capacity.");puts("Gate\tEntries\tExits\tShare\tStatus");for(i=0;i<n;i++){Gate*x=&g[i];printf("%d\t%d\t%d\t%.1f%%\t%s\n",x->gateID,x->entries,x->exits,total?100.0*x->entries/total:0,x->isOpen?"Open":"Closed");}}}
 while(choice!=0);free(g);return 0;}
