#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
typedef enum {NORMAL, DERATED, SAFE} State;
typedef struct {uint32_t stamp; int temp; bool valid;} Frame;
State step(Frame f,uint32_t now){if(!f.valid || (uint32_t)(now-f.stamp)>100 || f.temp>=110)return SAFE; if(f.temp>=90)return DERATED; return NORMAL;}
int main(void){assert(step((Frame){10,70,true},20)==NORMAL);assert(step((Frame){10,95,true},20)==DERATED);assert(step((Frame){10,70,true},111)==SAFE);assert(step((Frame){10,110,true},20)==SAFE);assert(step((Frame){10,70,false},20)==SAFE);return 0;}
