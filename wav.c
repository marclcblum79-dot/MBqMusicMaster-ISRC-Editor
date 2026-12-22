/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#include "wav.h"
#include <string.h>
static uint32_t le32(const unsigned char*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static uint16_t le16(const unsigned char*p){return p[0]|p[1]<<8;}
static void put32(unsigned char*p,uint32_t x){p[0]=x;p[1]=x>>8;p[2]=x>>16;p[3]=x>>24;}
static int ws(char c){return c==' '||c=='\t'||c=='\r'||c=='\n';}
static char upper(char c){return c>='a'&&c<='z'?c-32:c;}
static int alpha(char c){return c>='A'&&c<='Z';}
static int digit(char c){return c>='0'&&c<='9';}
int normalize(const char*s,char out[13]){
 int n=0; for(;*s;s++){char c=upper(*s);if(ws(c)||c=='-')continue;if(n==12)return 0;out[n++]=c;}
 if(n!=12)return 0;out[12]=0;
 for(int i=0;i<12;i++){char c=out[i];if(i<2?!alpha(c):i<5?!(alpha(c)||digit(c)):!digit(c))return 0;}return 1;
}
static int starts(const unsigned char*x,uint32_t n,uint32_t i,const char*y){uint32_t z=(uint32_t)strlen(y);return i<=n&&z<=n-i&&!memcmp(x+i,y,z);}
static const char prefix[]="<ebucore:ebuCoreMain xmlns:ebucore=\"urn:ebu:metadata-schema:ebuCore_2012\" xmlns:dc=\"http://purl.org/dc/elements/1.1/\"><ebucore:coreMetadata>";
static const char item[]="<ebucore:identifier formatLabel=\"ISRC\"><dc:identifier>ISRC:";
static const char enditem[]="</dc:identifier></ebucore:identifier>";
static const char suffix[]="</ebucore:coreMetadata></ebucore:ebuCoreMain>";
/* Minimal, conservative XML scanner. It preserves the exact original bytes.
 * Unknown XML, prefixes, encodings, DTDs or conflicting identifiers are read-only. */
typedef struct{uint32_t at,n;int type;} XmlTag;
static int namechar(unsigned char c){return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c==':'||c=='_'||c=='-'||c=='.';}
static int eq(const unsigned char*x,uint32_t a,uint32_t b,const char*s){return (size_t)(b-a)==strlen(s)&&!memcmp(x+a,s,b-a);}
static int isrc_urn(const unsigned char*x,uint32_t n,uint32_t a){return starts(x,n,a,"ISRC:")||starts(x,n,a,"isrc:");}
static void xml_scan(Wave*w,const unsigned char*x){
 uint32_t n=w->axlen,i=0;XmlTag stack[64];int depth=0,root=0,dc=0,ebu=0,cores=0,matches=0,labels=0,unknown=0;
 w->writable=0;
 while(n&&x[n-1]==0)n--;
 if(n>=3&&x[0]==0xef&&x[1]==0xbb&&x[2]==0xbf)i=3;
 while(i<n){
  if(x[i]!='<'){
   uint32_t a=i;while(i<n&&x[i]!='<'){if(x[i]==0)return;i++;}
   uint32_t z=i;while(a<z&&ws(x[a]))a++;while(z>a&&ws(x[z-1]))z--;
   if(!depth&&a!=z)return;
   if(depth==4&&stack[0].type==1&&stack[1].type==2&&stack[2].type==3&&stack[3].type==4&&isrc_urn(x,z,a)){
    uint32_t t=a+5;while(t<z&&ws(x[t]))t++;
    if(t==z||z-t>=sizeof(w->old_code))return;
    if(!starts(x,n,i,"</dc:identifier"))return;
    matches++;w->xml_from=t;w->xml_to=z;memcpy(w->old_code,x+t,z-t);w->old_code[z-t]=0;
   }else for(uint32_t t=a;t<z;t++)if(isrc_urn(x,z,t))unknown=1;
   continue;
  }
  if(starts(x,n,i,"<!--")){i+=4;while(i<n&&!starts(x,n,i,"-->"))i++;if(i==n)return;i+=3;continue;}
  if(starts(x,n,i,"<?")){i+=2;while(i<n&&!starts(x,n,i,"?>"))i++;if(i==n)return;i+=2;continue;}
  if(starts(x,n,i,"<![CDATA[")){if(!depth)return;i+=9;while(i<n&&!starts(x,n,i,"]]>")){if(isrc_urn(x,n,i))unknown=1;i++;}if(i==n)return;i+=3;continue;}
  if(starts(x,n,i,"<!"))return;
  uint32_t mark=i++;int closing=0;if(i<n&&x[i]=='/'){closing=1;i++;}
  uint32_t a=i;while(i<n&&namechar(x[i]))i++;uint32_t b=i;
  if(a==b)return;
  if(closing){
   while(i<n&&ws(x[i]))i++;
   if(i==n||x[i++]!='>'||!depth)return;
   XmlTag top=stack[depth-1];
   if(top.n!=b-a||memcmp(x+top.at,x+a,b-a))return;
   if(depth==2&&top.type==2)w->insert_at=mark;
   depth--;continue;
  }
  int type=eq(x,a,b,"ebucore:ebuCoreMain")?1:eq(x,a,b,"ebucore:coreMetadata")?2:eq(x,a,b,"ebucore:identifier")?3:eq(x,a,b,"dc:identifier")?4:0;
  if(!depth){if(root++||type!=1)return;}
  if(depth==1&&type==2)cores++;
  int selfclosing=0;
  while(i<n){
   while(i<n&&ws(x[i]))i++;
   if(i<n&&x[i]=='>'){i++;break;}
   if(i+1<n&&x[i]=='/'&&x[i+1]=='>'){i+=2;selfclosing=1;break;}
   uint32_t ka=i;while(i<n&&namechar(x[i]))i++;uint32_t kb=i;
   while(i<n&&ws(x[i]))i++;
   if(ka==kb||i>=n||x[i++]!='=')return;
   while(i<n&&ws(x[i]))i++;
   if(i>=n||(x[i]!='\''&&x[i]!='"'))return;
   unsigned char q=x[i++];uint32_t va=i;
   while(i<n&&x[i]!=q){if(x[i]=='<'||x[i]==0)return;i++;}
   if(i==n)return;uint32_t vb=i++;
   if(depth==0){
    /* Several legacy EBUCore writers put a whitespace before the DC URI. */
    uint32_t ns_a=va,ns_b=vb;
    while(ns_a<ns_b&&ws(x[ns_a]))ns_a++;
    while(ns_b>ns_a&&ws(x[ns_b-1]))ns_b--;
    if(eq(x,ka,kb,"xmlns:dc")&&eq(x,ns_a,ns_b,"http://purl.org/dc/elements/1.1/"))dc=1;
    if(eq(x,ka,kb,"xmlns:ebucore")&&starts(x,ns_b,ns_a,"urn:ebu:metadata-schema:ebuCore_"))ebu=1;
   }
   if(eq(x,ka,kb,"formatLabel")&&(eq(x,va,vb,"ISRC")||eq(x,va,vb,"isrc")))labels++;
   for(uint32_t t=va;t<vb;t++)if(isrc_urn(x,vb,t))unknown=1;
  }
  if(i==n&&x[i-1]!='>')return;
  if(!selfclosing){if(depth==64)return;stack[depth++]=(XmlTag){a,b-a,type};}
 }
 if(depth||root!=1||cores!=1||!dc||!ebu||!w->insert_at)return;
 w->has_code=matches==1;w->writable=!unknown&&matches<=1&&labels<=matches;
}
int wave_read(Wave*w,void*ctx,ReadAt r,uint64_t size,unsigned char*xml){
 unsigned char h[24];memset(w,0,sizeof(*w));w->ctx=ctx;w->read=r;w->size=size;
 if(size<12||size>UINT32_MAX+8ULL||!r(ctx,0,h,12)||memcmp(h,"RIFF",4)||memcmp(h+8,"WAVE",4)||le32(h+4)+8ULL!=size)return 0;
 uint64_t off=12;int fmt=0,data=0;
 while(off<size){
  if(size-off<8||!r(ctx,off,h,8))return 0;
  uint32_t n=le32(h+4);uint64_t next=off+8ULL+n+(n&1);
  if(next>size)return 0;
  if(!memcmp(h,"fmt ",4)){if(fmt++||n<16||!r(ctx,off+8,h,16))return 0;w->format=le16(h);w->channels=le16(h+2);w->rate=le32(h+4);w->bits=le16(h+14);}
  else if(!memcmp(h,"data",4)){data++;w->data+=n;}
  else if(!memcmp(h,"axml",4)){if(w->has_ax||n>XML_MAX)return 0;w->has_ax=1;w->axoff=off;w->axnext=next;w->axlen=n;if(n&&!r(ctx,off+8,xml,n))return 0;}
  off=next;
 }
 if(!fmt||!data||!w->channels||!w->rate)return 0;
 if(w->has_ax)xml_scan(w,xml);else w->writable=1;
 return 1;
}
static int copy_range(Wave*w,uint64_t off,uint64_t end,Write write,void*ctx,unsigned char*buf,uint32_t cap){
 while(off<end){uint32_t n=end-off>cap?cap:(uint32_t)(end-off);if(!w->read(w->ctx,off,buf,n)||!write(ctx,buf,n))return 0;off+=n;}return 1;
}
static int wr(Write write,void*ctx,const char*s){return write(ctx,s,(uint32_t)strlen(s));}
int wave_write(Wave*w,const unsigned char*xml,const char*input,Write write,void*ctx,unsigned char*buf,uint32_t cap){
 char code[13];if(!normalize(input,code)||!w->writable||!cap)return 0;
 uint32_t n;if(!w->has_ax)n=strlen(prefix)+strlen(item)+12+strlen(enditem)+strlen(suffix);
 else if(w->has_code)n=w->axlen-(w->xml_to-w->xml_from)+12;
 else n=w->axlen+strlen(item)+12+strlen(enditem);
 uint64_t old=w->has_ax?w->axnext-w->axoff:0,newsize=w->size-old+8ULL+n+(n&1);
 if(newsize-8>UINT32_MAX)return 0;
 unsigned char h[12]={'R','I','F','F',0,0,0,0,'W','A','V','E'};put32(h+4,(uint32_t)(newsize-8));
 if(!write(ctx,h,12)||!copy_range(w,12,w->has_ax?w->axoff:w->size,write,ctx,buf,cap))return 0;
 memcpy(h,"axml",4);put32(h+4,n);if(!write(ctx,h,8))return 0;
 if(!w->has_ax){if(!wr(write,ctx,prefix)||!wr(write,ctx,item)||!write(ctx,code,12)||!wr(write,ctx,enditem)||!wr(write,ctx,suffix))return 0;}
 else if(w->has_code){if(!write(ctx,xml,w->xml_from)||!write(ctx,code,12)||!write(ctx,xml+w->xml_to,w->axlen-w->xml_to))return 0;}
 else {if(!write(ctx,xml,w->insert_at)||!wr(write,ctx,item)||!write(ctx,code,12)||!wr(write,ctx,enditem)||!write(ctx,xml+w->insert_at,w->axlen-w->insert_at))return 0;}
 h[0]=0;if((n&1)&&!write(ctx,h,1))return 0;
 return !w->has_ax||copy_range(w,w->axnext,w->size,write,ctx,buf,cap);
}
