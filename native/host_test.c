#include "protocol.h"
#include <assert.h>
int main(void){LabState s={0};assert(parse_state("V1 1 0 0 0 0 0 2 0\n",&s));assert(s.clue==2);assert(!parse_state("V1 1 0 0 0 0 0 9 0",&s));assert(!parse_state("V1 1 0",&s));assert(!parse_state("V1 1 0 0 0 0 0 2 0 garbage",&s));puts("PASS: native protocol parsing and bounds");return 0;}
