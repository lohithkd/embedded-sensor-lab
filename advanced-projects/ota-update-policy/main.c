#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
bool allow(uint32_t old,uint32_t next,bool verified,bool target){return verified&&target&&next>old;}
int main(void){assert(allow(1,2,true,true));assert(!allow(2,1,true,true));assert(!allow(1,2,false,true));}
