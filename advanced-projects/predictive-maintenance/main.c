#include <math.h>
#include <assert.h>
#include <stddef.h>
typedef struct {double rms,peak;} Features;
Features extract(const double *x,size_t n){Features f={0,0};if(!x||!n)return f;for(size_t i=0;i<n;i++){double a=fabs(x[i]);f.rms+=a*a;if(a>f.peak)f.peak=a;}f.rms=sqrt(f.rms/n);return f;}
int main(void){double x[]={-2,2,-2,2};Features f=extract(x,4);assert(fabs(f.rms-2)<1e-9);assert(f.peak==2);assert(extract(0,0).rms==0);return 0;}
