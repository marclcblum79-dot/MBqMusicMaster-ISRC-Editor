/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#include "win.h"
#include "payload.h"
#define IDC_INSTALL 201
#define IDC_DESKTOP 202
#define IDC_CLOSE 203
static const wchar_t appname[]=L"MBqMusicMaster ISRC Editor";
static const wchar_t regpath[]=L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\MBqMusicMaster.ISRCEditor";
static const wchar_t shortcutname[]=L"MBqMusicMaster ISRC Editor.lnk";
static wchar_t dir[MAXP],exe[MAXP],uninstaller[MAXP],startlink[MAXP],desktoplink[MAXP],self[MAXP];
static HWND install,desktop,pathctl;
static wchar_t statusmsg[200]=L"Startmenü und Deinstallation werden eingerichtet.";
static void setup_status(const wchar_t*t){wcopy(statusmsg,t,200);repaint();}
static int installed,pathsok;
static int same(const wchar_t*a,const wchar_t*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
static int combine(wchar_t*d,const wchar_t*a,const wchar_t*b){wcopy(d,a,MAXP);return wappend(d,b,MAXP);}
static int get_paths(void){
 wchar_t local[MAXP];DWORD n=GetEnvironmentVariableW(L"LOCALAPPDATA",local,MAXP);
 if(!n||n>=MAXP-100)return 0;
 wappend(local,L"\\Programs",MAXP);
 if(!combine(dir,local,L"\\MBqMusicMaster ISRC Editor")||!combine(exe,dir,L"\\MBqMusicMaster_ISRC_Editor.exe")||!combine(uninstaller,dir,L"\\Uninstall.exe"))return 0;
 wchar_t start[MAXP],desk[MAXP];if(SHGetFolderPathW(0,2|0x8000,0,0,start)!=0)return 0;
 if(SHGetFolderPathW(0,0x10|0x8000,0,0,desk)==0){combine(desktoplink,desk,L"\\");wappend(desktoplink,shortcutname,MAXP);}
 if(!combine(startlink,start,L"\\")||!wappend(startlink,shortcutname,MAXP))return 0;
 return GetModuleFileNameW(0,self,MAXP)>0;
}
static int make_dir(const wchar_t*p){return CreateDirectoryW(p,0)||((GetFileAttributesW(p)&0x10)!=0&&GetFileAttributesW(p)!=0xFFFFFFFF);}
static int make_dirs(void){wchar_t parent[MAXP];wcopy(parent,dir,MAXP);for(size_t n=wlen(parent);n;n--)if(parent[n-1]==L'\\'){parent[n-1]=0;break;}return make_dir(parent)&&make_dir(dir);}
static const GUID clsid={0x00021401,0,0,{0xc0,0,0,0,0,0,0,0x46}}, ilink={0x000214f9,0,0,{0xc0,0,0,0,0,0,0,0x46}}, ipersist={0x0000010b,0,0,{0xc0,0,0,0,0,0,0,0x46}};
typedef int32_t (*SetStringFn)(void*,const wchar_t*);
typedef int32_t (*QueryFn)(void*,const GUID*,void**);
typedef int32_t (*SaveFn)(void*,const wchar_t*,BOOL);
typedef uint32_t (*ReleaseFn)(void*);
static int shortcut(const wchar_t*path){
 if(!*path)return 0;int32_t co=CoInitializeEx(0,2);if(co<0)return 0;void*link=0;
 int ok=0;
 if(CoCreateInstance(&clsid,0,1,&ilink,&link)>=0&&link){
  void**vt=*(void***)link;
  if(((SetStringFn)vt[20])(link,exe)>=0&&((SetStringFn)vt[9])(link,dir)>=0&&((SetStringFn)vt[7])(link,L"MBqMusicMaster ISRC Editor 1.1.1")>=0){
   void*persist=0;if(((QueryFn)vt[0])(link,&ipersist,&persist)>=0&&persist){void**pv=*(void***)persist;ok=((SaveFn)pv[6])(persist,path,1)>=0;((ReleaseFn)pv[2])(persist);}
  }
  ((ReleaseFn)vt[2])(link);
 }
 CoUninitialize();return ok;
}
static int regstr(HANDLE key,const wchar_t*n,const wchar_t*v){return RegSetValueExW(key,n,0,1,(const BYTE*)v,(DWORD)((wlen(v)+1)*2))==0;}
static int register_uninstall(void){
 HANDLE k;DWORD disposition;HANDLE hkcu=(HANDLE)(intptr_t)(int32_t)0x80000001;
 if(RegCreateKeyExW(hkcu,regpath,0,0,0,0x20006,0,&k,&disposition)!=0)return 0;
 wchar_t cmd[MAXP]=L"\"";wappend(cmd,uninstaller,MAXP);wappend(cmd,L"\" --uninstall",MAXP);
 DWORD one=1,sz=(sizeof(payload)+1023)/1024;
 int ok=regstr(k,L"DisplayName",appname)&&regstr(k,L"DisplayVersion",L"1.1.1")&&regstr(k,L"Publisher",L"Marcel und Moritz Blum")&&regstr(k,L"InstallLocation",dir)&&regstr(k,L"DisplayIcon",exe)&&regstr(k,L"UninstallString",cmd)
 &&RegSetValueExW(k,L"NoModify",0,4,(const BYTE*)&one,4)==0&&RegSetValueExW(k,L"NoRepair",0,4,(const BYTE*)&one,4)==0&&RegSetValueExW(k,L"EstimatedSize",0,4,(const BYTE*)&sz,4)==0;
 RegCloseKey(k);return ok;
}
static int put_payload(void){
 wchar_t tmp[MAXP];if(wlen(dir)>=248||!GetTempFileNameW(dir,L"MBQ",0,tmp))return 0;
 HANDLE f=CreateFileW(tmp,GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);
 if(f==INVALID_HANDLE){DeleteFileW(tmp);return 0;}
 int ok=write_all(f,payload,sizeof(payload))&&FlushFileBuffers(f);CloseHandle(f);
 if(!ok||!MoveFileExW(tmp,exe,1|8)){DeleteFileW(tmp);return 0;}return 1;
}
static int put_uninstaller(void){
 if(same(self,uninstaller))return 1;
 wchar_t tmp[MAXP];if(!GetTempFileNameW(dir,L"MBU",0,tmp))return 0;
 if(!CopyFileW(self,tmp,0)||!MoveFileExW(tmp,uninstaller,1|8)){DeleteFileW(tmp);return 0;}return 1;
}
static void do_install(void){
 if(installed){if((intptr_t)ShellExecuteW(window,L"open",exe,0,dir,1)<=32)error(L"Der Editor konnte nicht gestartet werden.");else DestroyWindow(window);return;}
 if(!pathsok){error(L"Installationspfad konnte nicht ermittelt werden.");return;}
 if(GetFileAttributesW(exe)!=0xFFFFFFFF&&MessageBoxW(window,L"Eine Installation wurde gefunden. Version 1.1.1 installieren bzw. aktualisieren?",L"Installation aktualisieren",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;
 EnableWindow(install,0);setup_status(L"Dateien werden installiert …");UpdateWindow(window);
 if(!make_dirs()||!put_payload()||!put_uninstaller()){
  setup_status(L"Installation nicht abgeschlossen.");EnableWindow(install,1);error(L"Die Programmdateien konnten nicht geschrieben werden. Schließe gegebenenfalls den Editor und versuche es erneut.");return;
 }
 int linkok=shortcut(startlink),regok=register_uninstall();int ok=linkok&&regok;
 if(SendMessageW(desktop,0xF0,0,0)==1)ok=shortcut(desktoplink)&&ok;
 if(!ok){setup_status(L"Editor installiert; Verknüpfung oder Registrierung unvollständig.");MessageBoxW(window,L"Die Programmdatei wurde installiert, aber mindestens eine Verknüpfung oder der Deinstallationseintrag konnte nicht erstellt werden.",L"Installation unvollständig",MB_ICONINFORMATION);}
 else setup_status(L"Installation abgeschlossen. Der Editor ist bereit.");
 installed=1;SetWindowTextW(install,L"Editor starten");EnableWindow(install,1);EnableWindow(desktop,0);
}
static void setup_paint(HWND h){
 PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);RECT r;GetClientRect(h,&r);FillRect(dc,&r,offwhite);
 draw_header(dc,560,L"MBqMusicMaster ISRC Editor",L"Windows Setup  ·  Version 1.1.1");
 round_box(dc,(RECT){16,72,544,221},C_CARD,C_BORDER,14);
 draw_label(dc,L"Installationsordner",(RECT){29,82,530,105},fontbold,C_INK,0);
 round_box(dc,(RECT){29,110,531,144},C_CARD,C_BORDER,10);
 draw_label(dc,L"Installation für dieses Windows-Benutzerkonto.",(RECT){29,150,531,170},fontsmall,C_MUTED,0);
 draw_label(dc,statusmsg,(RECT){17,228,544,249},fontsmall,installed?C_SUCCESS:C_MUTED,0x8000);
 draw_footer(dc,560,304);EndPaint(h,&ps);
}
static LRESULT proc(HWND h,UINT m,WPARAM w,LPARAM l){
 switch(m){
 case 0x8001:
  pathctl=ctrl(L"EDIT",pathsok?dir:L"Pfad nicht verfügbar",ES_AUTOHSCROLL|0x800,0,39,116,480,22,0,fontsmall);
  desktop=ctrl(L"BUTTON",L"Desktop-Verknüpfung erstellen",WS_TABSTOP|3,0,29,181,483,29,IDC_DESKTOP,font);
  SendMessageW(desktop,0xF1,1,0);if(!*desktoplink)EnableWindow(desktop,0);
  install=action_button(L"Installieren",16,259,178,36,IDC_INSTALL);
  action_button(L"Schließen",366,259,178,36,IDC_CLOSE);
  if(!pathsok)EnableWindow(install,0);return 0;
 case WM_PAINT:setup_paint(h);return 0;
 case WM_DRAWITEM:{const DRAWITEMSTRUCT*d=(const DRAWITEMSTRUCT*)l;draw_button(d,d->CtlID==IDC_INSTALL?BTN_PRIMARY:BTN_SECONDARY);return 1;}
 case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:if((HWND)l==pathctl){SetTextColor((HDC)w,C_INK);SetBkColor((HDC)w,C_CARD);return (LRESULT)white;}break;
 case 0x135:if((HWND)l==desktop){SetTextColor((HDC)w,C_INK);SetBkColor((HDC)w,C_CARD);return (LRESULT)white;}break;
 case WM_COMMAND:if((uint16_t)w==IDC_INSTALL)do_install();else if((uint16_t)w==IDC_CLOSE)DestroyWindow(h);return 0;
 }
 return base_proc(h,m,w,l);
}
static int erase(const wchar_t*p){return !*p||GetFileAttributesW(p)==0xffffffff||DeleteFileW(p);}
static void remove_app(void){
 if(!pathsok){error(L"Installationspfad nicht gefunden.");return;}
 if(MessageBoxW(0,L"MBqMusicMaster ISRC Editor entfernen?\nDeine WAV-Dateien bleiben unverändert.",L"Deinstallation",MB_YESNO|MB_ICONQUESTION)!=IDYES)return;
 int ok=erase(exe);
 if(!ok){error(L"Der Editor konnte nicht entfernt werden. Schließe ihn bitte und starte die Deinstallation erneut.");return;}
 int rem=0;
 for(int i=0;i<20&&!rem;i++){rem=erase(uninstaller);if(!rem)Sleep(100);}
 int rest=erase(startlink)&&erase(desktoplink);
 HANDLE hkcu=(HANDLE)(intptr_t)(int32_t)0x80000001;
 int32_t rr=RegDeleteKeyW(hkcu,regpath);rest=rest&&(rr==0||rr==2);
 RemoveDirectoryW(dir);
 if(rem&&rest)MessageBoxW(0,L"MBqMusicMaster ISRC Editor wurde entfernt.",L"Deinstallation",MB_ICONINFORMATION);
 else error(L"Das Programm wurde entfernt, aber einige Installationsreste konnten nicht gelöscht werden.");
}
static void start_remove(void){
 wchar_t temp[MAXP],name[MAXP];DWORD n=GetTempPathW(MAXP,temp);
 if(!n||n>=248||!GetTempFileNameW(temp,L"MBQ",0,name)){error(L"Temporärer Ordner nicht verfügbar.");return;}
 DeleteFileW(name);
 if(!wappend(name,L".exe",MAXP)||!CopyFileW(self,name,1)){error(L"Deinstallation konnte nicht vorbereitet werden.");return;}
 if((intptr_t)ShellExecuteW(0,L"open",name,L"--remove",temp,1)<=32){DeleteFileW(name);error(L"Deinstallation konnte nicht gestartet werden.");}
}
void entry(void){
 pathsok=get_paths();
 const wchar_t*p=GetCommandLineW();if(*p==L'"'){p++;while(*p&&*p!=L'"')p++;if(*p)p++;}else while(*p&&*p!=L' '&&*p!=L'\t')p++;
 while(*p==L' '||*p==L'\t')p++;
 if(same(p,L"--uninstall"))start_remove();
 else if(same(p,L"--remove"))remove_app();
 else run_window(proc,L"MBqMusicMaster ISRC Editor — Setup",560,326);
 ExitProcess(0);
}
