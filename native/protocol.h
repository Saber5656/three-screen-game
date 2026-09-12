#ifndef SABER_PROTOCOL_H
#define SABER_PROTOCOL_H
#include <stdio.h>
#include <ctype.h>
#include <string.h>
typedef struct {int round,phase,col,row,gp,phone,clue;unsigned long long seq;} LabState;
static int parse_state(const char *text,LabState *out){
 if(strncmp(text,"V1 ",3)!=0)return 0;
 const char *p=text+3;unsigned long long v[8]={0};
 const unsigned long long max[8]={2147483647ULL,2,3,3,1,1,3,9007199254740991ULL};
 for(int i=0;i<8;i++){
  while(*p && isspace((unsigned char)*p))p++;
  if(*p<'0'||*p>'9')return 0;
  while(*p>='0'&&*p<='9'){
   unsigned int digit=(unsigned int)(*p-'0');
   if(v[i]>max[i]/10 || (v[i]==max[i]/10 && digit>max[i]%10))return 0;
   v[i]=v[i]*10+digit;p++;
  }
  if(*p && !isspace((unsigned char)*p))return 0;
 }
 while(*p && isspace((unsigned char)*p))p++;
 if(*p||v[0]<1)return 0;
 LabState s={(int)v[0],(int)v[1],(int)v[2],(int)v[3],(int)v[4],(int)v[5],(int)v[6],v[7]};*out=s;return 1;
}
#endif
