#include <stdint.h>
#include <assert.h>
#include <math.h>
typedef struct{double wh,last;uint32_t stamp;int ready;} Meter;
void sample(Meter *m,double w,uint32_t ms){if(!isfinite(w))return;if(m->ready && ms-m->stamp<=10000)m->wh+=(m->last+w)*0.5*(ms-m->stamp)/3600000.0;m->last=w;m->stamp=ms;m->ready=1;}
int main(void){Meter m={0};sample(&m,360,0);sample(&m,360,1000);assert(fabs(m.wh-0.1)<1e-9);}
