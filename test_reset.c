/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
/* A host-side test of the actual editor reset handler. It stubs the Windows
 * controls so cancel/confirm and the in-memory state can be checked on Linux.
 * It does not claim to test the Windows GUI implementation. */
#include <assert.h>
#include "editor.c"
static wchar_t control_text[64];
static int answer=IDYES,prompts,code_readonly,copy_enabled,save_enabled,reset_enabled,details_enabled,open_focused;
HWND window;
size_t wlen(const wchar_t*s){size_t n=0;while(s[n])n++;return n;}
void wcopy(wchar_t*d,const wchar_t*s,size_t n){size_t i=0;if(!n)return;while(i+1<n&&s[i]){d[i]=s[i];i++;}d[i]=0;}
void wideascii(char*d,const wchar_t*s,size_t n){size_t i=0;while(i+1<n&&s[i]){d[i]=(char)s[i];i++;}d[i]=0;}
void repaint(void){}
static int text_get(HWND h,wchar_t*d,int n){(void)h;wcopy(d,control_text,n);return (int)wlen(d);}
static BOOL text_set(HWND h,const wchar_t*t){(void)h;wcopy(control_text,t,64);return 1;}
static BOOL enable(HWND h,BOOL on){if(h==copy)copy_enabled=on;if(h==save)save_enabled=on;if(h==resetbtn)reset_enabled=on;if(h==detailsbtn)details_enabled=on;return 1;}
static LRESULT send(HWND h,UINT m,WPARAM w,LPARAM l){(void)h;(void)l;if(m==0xCF)code_readonly=(int)w;return 0;}
static HWND focus(HWND h){open_focused=(h==openbtn);return h;}
static int ask(HWND h,const wchar_t*a,const wchar_t*b,UINT flags){(void)h;(void)a;(void)b;(void)flags;prompts++;return answer;}
int (*GetWindowTextW)(HWND,wchar_t*,int)=text_get;
BOOL (*SetWindowTextW)(HWND,const wchar_t*)=text_set;
BOOL (*EnableWindow)(HWND,BOOL)=enable;
LRESULT (*SendMessageW)(HWND,UINT,WPARAM,LPARAM)=send;
HWND (*SetFocus)(HWND)=focus;
int (*MessageBoxW)(HWND,const wchar_t*,const wchar_t*,UINT)=ask;
static void populate(void){
 code=(HWND)1;copy=(HWND)2;save=(HWND)3;detailsbtn=(HWND)4;resetbtn=(HWND)5;openbtn=(HWND)6;
 loaded=1;validcode=1;wav.writable=1;wav.has_code=1;
 memcpy(wav.old_code,"DEABC2612345",13);
 wcopy(source,L"C:\\Music\\Master.wav",MAXP);wcopy(filemeta,L"WAV",180);
 wcopy(control_text,L"DEABC2612345",64);
}
int main(void){
 populate();reset_editor();
 assert(!loaded&&!source[0]&&!filemeta[0]&&!control_text[0]&&!wav.has_code);
 assert(code_readonly&&!copy_enabled&&!save_enabled&&!reset_enabled&&!details_enabled&&open_focused&&!prompts);
 populate();wcopy(control_text,L"DEABC2699999",64);answer=7;reset_editor();
 assert(loaded&&source[0]&&control_text[0]&&prompts==1);
 answer=IDYES;reset_editor();
 assert(!loaded&&!source[0]&&!control_text[0]&&prompts==2);
 return 0;
}
