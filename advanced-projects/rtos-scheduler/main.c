#include <assert.h>
#include <stdbool.h>
typedef struct{bool ready;unsigned priority;} Task;
int select_task(Task *t,int n){int best=-1;for(int i=0;i<n;i++)if(t[i].ready&&(best<0||t[i].priority<t[best].priority))best=i;return best;}
int main(void){Task t[]={{true,2},{true,1}};assert(select_task(t,2)==1);t[1].ready=false;assert(select_task(t,2)==0);}
