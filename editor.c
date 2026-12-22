/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#include "win.h"
#include "wav.h"
#define IDC_OPEN 101
#define IDC_CODE 102
#define IDC_SAVE 103
#define IDC_COPY 104
#define IDC_ABOUT 105
#define IDC_DETAILS 106
#define IDC_RESET 107
#define WIDTH 560
#define HEIGHT 350
static HWND code,save,copy,detailsbtn,resetbtn,openbtn;
static wchar_t source[MAXP],statusmsg[200],filemeta[180];
static unsigned char xml[XML_MAX],buffer[256*1024];
static Wave wav;
static int loaded,statuskind,validcode;
static const wchar_t*basename(const wchar_t*p){const wchar_t*b=p;while(*p){if(*p==L'\\'||*p==L'/')b=p+1;p++;}return b;}
static void message(const wchar_t*t,int kind){statuskind=kind;wcopy(statusmsg,t,200);repaint();}
static int get_code(char out[13]){
 wchar_t w[64];char raw[64];GetWindowTextW(code,w,64);wideascii(raw,w,64);return normalize(raw,out);
}
static void validate(void){
 char value[13];validcode=get_code(value);int can=loaded&&wav.writable&&validcode;
 EnableWindow(save,can);EnableWindow(copy,can);
 if(!loaded){message(L"Öffne eine WAV-Datei.",0);return;}
 if(!wav.writable){message(L"aXML geschützt · über Details als XML exportierbar",3);return;}
 if(validcode){message(L"Gültiger ISRC · Bereit zum Speichern",1);return;}
 wchar_t v[64];GetWindowTextW(code,v,64);
 message(*v?L"Ungültiges ISRC-Format · Beispiel DE-ABC-26-12345":L"Zugewiesenen ISRC eingeben (12 Zeichen).",*v?2:0);
}
static void make_meta(void){
 wcopy(filemeta,L"WAV",180);
 wappend(filemeta,L"   ·   ",180);wappendnum(filemeta,wav.rate,180);
 wappend(filemeta,L" Hz   ·   ",180);
 if(wav.channels==1)wappend(filemeta,L"Mono",180);
 else if(wav.channels==2)wappend(filemeta,L"Stereo",180);
 else {wappendnum(filemeta,wav.channels,180);wappend(filemeta,L" Kanäle",180);}
 wappend(filemeta,L"   ·   ",180);wappendnum(filemeta,wav.bits,180);wappend(filemeta,L" Bit",180);
}
static int open_wave(const wchar_t*p,Wave*w,HANDLE *handle){
 HANDLE f=CreateFileW(p,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,0);
 if(f==INVALID_HANDLE)return 0;int64_t size;
 if(!GetFileSizeEx(f,&size)||size<0||!wave_read(w,f,read_at,(uint64_t)size,xml)){CloseHandle(f);return 0;}*handle=f;return 1;
}
static void inspect(const wchar_t*p){
 HANDLE f;Wave next;
 if(!open_wave(p,&next,&f)){error(L"Die Datei konnte nicht gelesen werden. Unterstützt werden gültige RIFF-WAV/BWF-Dateien bis 4 GiB mit höchstens einem aXML-Chunk.");return;}
 CloseHandle(f);
 wav=next;wcopy(source,p,MAXP);loaded=1;make_meta();
 wchar_t v[64]=L"";if(wav.has_code)asciiwide(v,wav.old_code,64);
 SendMessageW(code,0xCF,!wav.writable,0);
 EnableWindow(detailsbtn,1);EnableWindow(resetbtn,1);
 SetWindowTextW(code,v);validate();
 if(wav.writable)SetFocus(code);
}
static const wchar_t filters[]=L"WAV / Broadcast WAV (*.wav)\0*.wav\0Alle Dateien (*.*)\0*.*\0\0";
static int may_discard(void){
 if(!loaded||!wav.writable)return 1;
 wchar_t wide[64];char raw[64],now[13],old[13];GetWindowTextW(code,wide,64);wideascii(raw,wide,64);
 if(wav.has_code&&normalize(raw,now)&&normalize(wav.old_code,old)&&!memcmp(now,old,12))return 1;
 if(!wav.has_code&&!*raw)return 1;
 if(wav.has_code&&strlen(raw)==strlen(wav.old_code)&&!memcmp(raw,wav.old_code,strlen(raw)))return 1;
 return MessageBoxW(window,L"Du hast ungespeicherte Änderungen am ISRC. Änderungen verwerfen?",L"Ungespeicherte Änderungen",MB_YESNO|MB_ICONQUESTION)==IDYES;
}
static void reset_editor(void){
 if(!loaded||!may_discard())return;
 loaded=0;validcode=0;source[0]=0;filemeta[0]=0;
 memset(&wav,0,sizeof(wav));
 SendMessageW(code,0xCF,1,0);SetWindowTextW(code,L"");
 EnableWindow(detailsbtn,0);EnableWindow(resetbtn,0);
 validate();SetFocus(openbtn);
}
static void choose_file(void){
 wchar_t p[MAXP]=L"";OPENFILENAMEW of={0};of.lStructSize=sizeof(of);of.hwndOwner=window;of.lpstrFilter=filters;of.nFilterIndex=1;of.lpstrFile=p;of.nMaxFile=MAXP;of.lpstrTitle=L"WAV-Datei öffnen";of.Flags=0x800|0x1000|0x4|0x80000;
 if(GetOpenFileNameW(&of)&&may_discard())inspect(p);
}
static int write_file(const wchar_t*dest,const char*value){
 HANDLE in;Wave current;if(!open_wave(source,&current,&in)){error(L"Die Quelldatei ist nicht mehr lesbar.");return 0;}
 if(!current.writable){CloseHandle(in);error(L"Der aXML-Inhalt ist unbekannt. Die Datei wurde nicht geändert.");return 0;}
 wchar_t full[MAXP],dir[MAXP],temp[MAXP],*base=0;DWORD n=GetFullPathNameW(dest,MAXP,full,&base);
 if(!n||n>=MAXP||!base){CloseHandle(in);error(L"Ungültiger Zielpfad.");return 0;}
 wcopy(dir,full,MAXP);dir[base-full]=0;
 if(wlen(dir)>=248||!GetTempFileNameW(dir,L"MBQ",0,temp)){CloseHandle(in);error(L"Im Zielordner kann keine temporäre Datei erstellt werden.");return 0;}
 HANDLE out=CreateFileW(temp,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
 if(out==INVALID_HANDLE){CloseHandle(in);DeleteFileW(temp);error(L"Temporäre Datei konnte nicht geöffnet werden.");return 0;}
 message(L"Metadaten werden gespeichert …",0);UpdateWindow(window);
 int ok=wave_write(&current,xml,value,write_to,out,buffer,sizeof(buffer));
 if(ok)ok=FlushFileBuffers(out);
 CloseHandle(out);CloseHandle(in);
 if(ok){
   Wave check;HANDLE ck;if(!open_wave(temp,&check,&ck))ok=0;else{char c[13];ok=check.has_code&&normalize(check.old_code,c)&&!memcmp(c,value,12)&&check.data==current.data&&check.bits==current.bits&&check.rate==current.rate&&check.channels==current.channels;CloseHandle(ck);}
 }
 if(!ok||!MoveFileExW(temp,full,1|8)){DeleteFileW(temp);error(L"Speichern fehlgeschlagen. Die Zieldatei wurde nicht ersetzt.");validate();return 0;}
 return 1;
}
static void store(int as_copy){
 char value[13];if(!loaded||!get_code(value)||!wav.writable)return;
 wchar_t target[MAXP];wcopy(target,source,MAXP);
 if(as_copy){
   wchar_t *dot=0;for(wchar_t*p=target;*p;p++){if(*p==L'\\'||*p==L'/')dot=0;else if(*p==L'.')dot=p;}if(dot)*dot=0;
   if(!wappend(target,L"_ISRC.wav",MAXP)){error(L"Dateiname zu lang.");return;}
   OPENFILENAMEW of={0};of.lStructSize=sizeof(of);of.hwndOwner=window;of.lpstrFilter=filters;of.lpstrFile=target;of.nMaxFile=MAXP;of.lpstrTitle=L"WAV-Datei mit ISRC speichern";of.lpstrDefExt=L"wav";of.Flags=2|4|0x800|0x80000;
   if(!GetSaveFileNameW(&of))return;
 }else if(MessageBoxW(window,L"ISRC direkt in die Originaldatei schreiben?\n\nDie Audiodaten bleiben unverändert. Für eine separate Version verwende „Speichern unter“.",L"Originaldatei aktualisieren",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;
 if(write_file(target,value)){inspect(target);message(L"Gespeichert und geprüft · ISRC in aXML eingebettet",1);}
}
static int xml_extension(const wchar_t*p){
 size_t n=wlen(p);if(n<4)return 0;p+=n-4;
 return p[0]==L'.'&&(p[1]==L'x'||p[1]==L'X')&&(p[2]==L'm'||p[2]==L'M')&&(p[3]==L'l'||p[3]==L'L');
}
static void export_xml(void){
 HANDLE f;Wave current;if(!open_wave(source,&current,&f)){error(L"Die Quelldatei konnte nicht erneut gelesen werden.");return;}CloseHandle(f);
 if(!current.has_ax){error(L"Diese Datei enthält keinen aXML-Chunk.");return;}
 wchar_t p[MAXP];wcopy(p,source,MAXP);
 wchar_t*dot=0;for(wchar_t*q=p;*q;q++){if(*q==L'\\'||*q==L'/')dot=0;else if(*q==L'.')dot=q;}if(dot)*dot=0;
 if(!wappend(p,L"_axml.xml",MAXP))return;
 const wchar_t xf[]=L"XML-Datei (*.xml)\0*.xml\0\0";
 OPENFILENAMEW of={0};of.lStructSize=sizeof(of);of.hwndOwner=window;of.lpstrFilter=xf;of.lpstrFile=p;of.nMaxFile=MAXP;of.lpstrDefExt=L"xml";of.lpstrTitle=L"Originalen aXML-Chunk exportieren";of.Flags=4|0x800|0x80000;
 if(!GetSaveFileNameW(&of))return;
 if(!xml_extension(p)){error(L"Bitte ein Ziel mit der Dateiendung .xml wählen.");return;}
 HANDLE out=CreateFileW(p,GENERIC_WRITE,0,0,1,FILE_ATTRIBUTE_NORMAL,0);
 if(out==INVALID_HANDLE){error(L"XML-Datei konnte nicht angelegt werden. Wähle bitte einen neuen, noch nicht vorhandenen Dateinamen.");return;}
 int ok=write_all(out,xml,current.axlen)&&FlushFileBuffers(out);CloseHandle(out);
 if(ok)MessageBoxW(window,L"Der aXML-Chunk wurde unverändert exportiert. Die WAV-Datei wurde nicht verändert.",L"XML exportiert",MB_ICONINFORMATION);
 else error(L"XML-Export fehlgeschlagen.");
}
static void file_details(void){
 if(!loaded)return;
 wchar_t t[1600]=L"Datei:\n";wappend(t,source,1600);wappend(t,L"\n\n",1600);wappend(t,filemeta,1600);
 wappend(t,L"\nAudiodaten: ",1600);wappendnum(t,wav.data,1600);wappend(t,L" Bytes",1600);
 if(wav.has_ax){
  wappend(t,L"\n\naXML: ",1600);wappendnum(t,wav.axlen,1600);wappend(t,L" Bytes",1600);
  wappend(t,wav.writable?L" · les- und bearbeitbar":L" · geschützt (unbekannte XML-Struktur)",1600);
  if(wav.has_code){wchar_t c[64];asciiwide(c,wav.old_code,64);wappend(t,L"\nVorhandener ISRC: ",1600);wappend(t,c,1600);}
  wappend(t,L"\n\nMöchtest du den Original-aXML-Chunk als XML-Datei exportieren? Die WAV-Datei bleibt unverändert.",1600);
  if(MessageBoxW(window,t,L"Dateidetails",MB_YESNO|MB_ICONINFORMATION)==IDYES)export_xml();
 }else {wappend(t,L"\n\nKein aXML-Chunk vorhanden. Beim Speichern wird er neu angelegt.",1600);MessageBoxW(window,t,L"Dateidetails",MB_ICONINFORMATION);}
}
static void paint(HWND h){
 PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);RECT r;GetClientRect(h,&r);FillRect(dc,&r,offwhite);
 draw_header(dc,WIDTH,L"MBqMusicMaster ISRC Editor",L"WAV / BWF  ·  EBU Tech 3352");
 round_box(dc,(RECT){16,72,544,158},C_CARD,C_BORDER,14);
 draw_label(dc,L"Audiodatei",(RECT){29,79,398,99},fontsmall,C_MUTED,0);
 draw_label(dc,loaded?basename(source):L"Keine Datei ausgewählt",(RECT){29,100,402,122},fontbold,C_INK,0x8000);
 draw_label(dc,loaded?filemeta:L"WAV hier ablegen oder öffnen",(RECT){29,126,403,146},fontsmall,C_MUTED,0x8000);
 round_box(dc,(RECT){16,168,544,281},C_CARD,C_BORDER,14);
 draw_label(dc,L"ISRC",(RECT){29,176,77,196},fontbold,C_INK,0);
 draw_label(dc,L"International Standard Recording Code",(RECT){76,176,527,196},fontsmall,C_MUTED,0);
 DWORD edge=GetFocus()==code?C_ACCENT:statuskind==2?C_ERROR:statuskind==1?RGB(130,192,181):C_BORDER;
 round_box(dc,(RECT){29,202,531,243},C_CARD,edge,10);
 DWORD tone=statuskind==1?C_SUCCESS:statuskind==2?C_ERROR:statuskind==3?C_WARN:C_MUTED;
 round_box(dc,(RECT){30,256,38,264},tone,tone,8);
 draw_label(dc,statusmsg,(RECT){45,249,532,272},fontsmall,tone,0x8000);
 draw_footer(dc,WIDTH,331);
 EndPaint(h,&ps);
}
static LRESULT proc(HWND h,UINT m,WPARAM w,LPARAM l){
 switch(m){
 case 0x8001:
  openbtn=action_button(L"WAV öffnen",414,101,116,36,IDC_OPEN);
  code=ctrl(L"EDIT",L"",WS_TABSTOP|ES_AUTOHSCROLL|0x800,0,40,208,479,28,IDC_CODE,fontmono);
  SendMessageW(code,EM_SETLIMITTEXT,40,0);
  SendMessageW(code,0x1501,0,(LPARAM)L"z. B. DE-ABC-26-12345");
  copy=action_button(L"Speichern unter …",16,291,158,36,IDC_COPY);
  save=action_button(L"Original speichern",182,291,158,36,IDC_SAVE);
  detailsbtn=action_button(L"Details",348,291,100,36,IDC_DETAILS);
  resetbtn=action_button(L"Reset",456,291,88,36,IDC_RESET);
  action_button(L"Info",491,17,53,30,IDC_ABOUT);
  EnableWindow(detailsbtn,0);EnableWindow(resetbtn,0);DragAcceptFiles(h,1);validate();return 0;
 case WM_PAINT:paint(h);return 0;
 case WM_CLOSE:if(may_discard())DestroyWindow(h);return 0;
 case WM_DRAWITEM:
  {const DRAWITEMSTRUCT*d=(const DRAWITEMSTRUCT*)l;
   int style=d->CtlID==IDC_COPY?BTN_PRIMARY:d->CtlID==IDC_OPEN?BTN_OPEN:d->CtlID==IDC_ABOUT?BTN_DARK:(d->CtlID==IDC_DETAILS||d->CtlID==IDC_RESET)?BTN_QUIET:BTN_SECONDARY;
   draw_button(d,style);return 1;}
 case WM_COMMAND:
  switch((unsigned short)w){
   case IDC_OPEN:choose_file();break;
   case IDC_CODE:if(code&&save&&copy&&((w>>16)==EN_CHANGE))validate();else if((w>>16)==0x100||(w>>16)==0x200)repaint();break;
   case IDC_SAVE:store(0);break; case IDC_COPY:store(1);break;
   case IDC_DETAILS:file_details();break;
   case IDC_RESET:reset_editor();break;
   case IDC_ABOUT:MessageBoxW(h,L"MBqMusicMaster ISRC Editor\nVersion 1.1.1 · Windows 64-Bit\n\nErstellt von Marcel und Moritz Blum\n\nWAV / BWF · ISRC-Metadaten nach EBU Tech 3352.\nPrüft das Format, vergibt jedoch keine neuen ISRCs.\nKeine Audio-Neukodierung.",L"Über MBqMusicMaster",MB_ICONINFORMATION);break;
  }return 0;
 case WM_DROPFILES:{wchar_t p[MAXP];HANDLE drop=(HANDLE)w;UINT count=DragQueryFileW(drop,0xFFFFFFFF,0,0);if(count==1&&DragQueryFileW(drop,0,p,MAXP)<MAXP-1){if(may_discard())inspect(p);}else error(L"Bitte jeweils eine WAV-Datei ablegen.");DragFinish(drop);return 0;}
 case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:
  if((HWND)l==code){SetTextColor((HDC)w,C_INK);SetBkColor((HDC)w,C_CARD);return (LRESULT)white;}break;
 }
 return base_proc(h,m,w,l);
}
void entry(void){run_window(proc,L"MBqMusicMaster ISRC Editor — 1.1.1",WIDTH,HEIGHT);ExitProcess(0);}
