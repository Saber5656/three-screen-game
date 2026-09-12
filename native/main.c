/* Target build, wiiu-curl linking and hardware execution NOT verified in cloud. */
#include "screens.h"
#include "protocol.h"
#include "config.h"
#include <curl/curl.h>
#include <string.h>
static char response[512];static size_t response_len;
static size_t receive(char *data,size_t size,size_t n,void *user){
 (void)user;if(size!=0 && n>(sizeof(response)-1-response_len)/size)return 0;
 size_t bytes=size*n;memcpy(response+response_len,data,bytes);response_len+=bytes;response[response_len]=0;return bytes;
}
static int exchange(CURL *curl,const char *json,LabState *state){
 char url[200];if(snprintf(url,sizeof(url),"%s/api/native",LAB_SERVER)>=(int)sizeof(url))return 0;
 response_len=0;response[0]=0;curl_easy_setopt(curl,CURLOPT_URL,url);
 if(json){curl_easy_setopt(curl,CURLOPT_POSTFIELDS,json);curl_easy_setopt(curl,CURLOPT_POSTFIELDSIZE,(long)strlen(json));}
 else{curl_easy_setopt(curl,CURLOPT_POSTFIELDS,NULL);curl_easy_setopt(curl,CURLOPT_HTTPGET,1L);}
 CURLcode r=curl_easy_perform(curl);long code=0;curl_easy_getinfo(curl,CURLINFO_RESPONSE_CODE,&code);
 return r==CURLE_OK&&code==200&&parse_state(response,state);
}
int main(void){
 if(strstr(LAB_GAMEPAD_TOKEN,"REPLACE_"))return 2;
 WHBProcInit();if(!screens_init()){WHBProcShutdown();return 1;}
 if(curl_global_init(CURL_GLOBAL_DEFAULT)!=CURLE_OK){screens_finish();WHBProcShutdown();return 3;}
 CURL *curl=curl_easy_init();if(!curl){curl_global_cleanup();screens_finish();WHBProcShutdown();return 4;}
 char auth[160];snprintf(auth,sizeof(auth),"Authorization: Bearer %s",LAB_GAMEPAD_TOKEN);
 struct curl_slist *headers=NULL;headers=curl_slist_append(headers,auth);headers=curl_slist_append(headers,"Content-Type: application/json");
 curl_easy_setopt(curl,CURLOPT_HTTPHEADER,headers);curl_easy_setopt(curl,CURLOPT_WRITEFUNCTION,receive);
 curl_easy_setopt(curl,CURLOPT_CONNECTTIMEOUT_MS,250L);curl_easy_setopt(curl,CURLOPT_TIMEOUT_MS,400L);
 curl_easy_setopt(curl,CURLOPT_NOSIGNAL,1L);curl_easy_setopt(curl,CURLOPT_FOLLOWLOCATION,0L);
 LabState state={0};int online=0,tick=0,was_touch=0;
 while(WHBProcIsRunning()){
  if(!ProcUIInForeground()){OSSleepTicks(OSMillisecondsToTicks(20));continue;}
  VPADStatus s={0};VPADReadError e=VPAD_READ_SUCCESS;char command[160]={0};
  if(VPADRead(VPAD_CHAN_0,&s,1,&e)>0 && e==VPAD_READ_SUCCESS){
   if(s.trigger&VPAD_BUTTON_PLUS)break;
   VPADTouchData t={0};VPADGetTPCalibratedPointEx(VPAD_CHAN_0,VPAD_TP_854X480,&t,&s.tpNormal);
   if(online && t.touched && t.validity==VPAD_VALID && !was_touch){int col=(int)t.x*4/854;if(col>3)col=3;snprintf(command,sizeof(command),"{\"action\":\"choose\",\"value\":%d,\"seq\":%llu}",col,state.seq);}
   if(online&&(s.trigger&VPAD_BUTTON_A))snprintf(command,sizeof(command),"{\"action\":\"confirm\",\"seq\":%llu}",state.seq);
   was_touch=t.touched!=0;
  }else if(e==VPAD_READ_INVALID_CONTROLLER)was_touch=0;
  /* Polling MVP: bounded synchronous request. Profile before moving to worker thread. */
  if(command[0]||tick++%20==0)online=exchange(curl,command[0]?command:NULL,&state);
  OSScreenClearBufferEx(SCREEN_TV,0x14243C00);OSScreenClearBufferEx(SCREEN_DRC,0x25463A00);
  OSScreenPutFontEx(SCREEN_TV,2,1,"SHARED WORLD / NO SECRET CLUES");
  for(int row=0;row<4;row++)for(int col=0;col<4;col++)rect(SCREEN_TV,350+col*130,100+row*130,120,120,col==state.col&&row==state.row?0xCBAE7000:0x29465F00);
  char label[100];snprintf(label,sizeof(label),online?"YOUR SECRET: COLUMN %d":"OFFLINE - CHECK SERVER/TOKEN",state.clue+1);
  OSScreenPutFontEx(SCREEN_DRC,1,2,label);OSScreenPutFontEx(SCREEN_DRC,1,3,"Tap a column. A: confirm. PLUS: exit.");
  for(int col=0;col<4;col++)rect(SCREEN_DRC,col*213,170,200,160,col==state.col?0xCBAE7000:0x29465F00);
  snprintf(label,sizeof(label),"Round %d / phase %d / pad %d phone %d",state.round,state.phase,state.gp,state.phone);
  OSScreenPutFontEx(SCREEN_DRC,1,13,label);present();OSSleepTicks(OSMillisecondsToTicks(16));
 }
 curl_slist_free_all(headers);curl_easy_cleanup(curl);curl_global_cleanup();screens_finish();WHBProcShutdown();return 0;
}
