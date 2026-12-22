/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#include "win.h"
void *memcpy(void*d,const void*s,size_t n){unsigned char *a=d;const unsigned char*b=s;while(n--)*a++=*b++;return d;}
void *memset(void*d,int v,size_t n){unsigned char*a=d;while(n--)*a++=(unsigned char)v;return d;}
int memcmp(const void*a,const void*b,size_t n){const unsigned char*x=a,*y=b;while(n--){if(*x!=*y)return *x-*y;x++;y++;}return 0;}
size_t strlen(const char*s){size_t n=0;while(s[n])n++;return n;}
size_t wlen(const wchar_t*s){size_t n=0;while(s[n])n++;return n;}
void wcopy(wchar_t*d,const wchar_t*s,size_t cap){size_t i=0;if(!cap)return;while(i+1<cap&&s[i]){d[i]=s[i];i++;}d[i]=0;}
int wappend(wchar_t*d,const wchar_t*s,size_t cap){size_t n=wlen(d),m=wlen(s);if(n+m>=cap)return 0;wcopy(d+n,s,cap-n);return 1;}
void asciiwide(wchar_t*d,const char*s,size_t cap){size_t i=0;while(i+1<cap&&s[i]){d[i]=(unsigned char)s[i];i++;}d[i]=0;}
void wideascii(char*d,const wchar_t*s,size_t cap){size_t i=0;while(i+1<cap&&s[i]){d[i]=s[i]<128?(char)s[i]:'?';i++;}d[i]=0;}
int wcontains(const wchar_t*s,const wchar_t*t){size_t n=wlen(t);for(;*s;s++){size_t i=0;while(i<n&&s[i]==t[i])i++;if(i==n)return 1;}return !n;}
void wnumber(wchar_t*d,uint64_t n){wchar_t a[24];int i=0,j=0;do{a[i++]=L'0'+n%10;n/=10;}while(n);while(i)d[j++]=a[--i];d[j]=0;}
int wappendnum(wchar_t*d,uint64_t n,size_t cap){wchar_t a[24];wnumber(a,n);return wappend(d,a,cap);}
HANDLE inst,font,fontsmall,fontbold,fonttitle,fontmono,fonttiny,white,navy,offwhite,icon;
HWND window;
static HANDLE makefont(int h,int weight,const wchar_t*family){return CreateFontW(-h,0,0,0,weight,0,0,0,1,0,0,5,0,family);}
void init_ui(void){inst=GetModuleHandleW(0);white=CreateSolidBrush(C_CARD);navy=CreateSolidBrush(C_NAVY);offwhite=CreateSolidBrush(C_BG);font=makefont(15,400,L"Segoe UI");fontsmall=makefont(13,400,L"Segoe UI");fontbold=makefont(15,600,L"Segoe UI");fonttitle=makefont(21,700,L"Segoe UI");fontmono=makefont(23,600,L"Consolas");fonttiny=makefont(12,400,L"Segoe UI");icon=LoadIconW(inst,(const wchar_t*)1);}
HWND ctrl(const wchar_t*cls,const wchar_t*t,DWORD style,DWORD ex,int x,int y,int w,int h,int id,HANDLE f){HWND c=CreateWindowExW(ex,cls,t,WS_CHILD|WS_VISIBLE|style,x,y,w,h,window,(HANDLE)(intptr_t)id,inst,0);if(c&&f)SendMessageW(c,WM_SETFONT,(WPARAM)f,1);return c;}
void fill_color(HDC dc,RECT r,DWORD color){HANDLE b=CreateSolidBrush(color);FillRect(dc,&r,b);DeleteObject(b);}
void round_box(HDC dc,RECT r,DWORD bg,DWORD border,int radius){
 HANDLE b=CreateSolidBrush(bg),p=CreatePen(0,1,border);
 HANDLE oldb=SelectObject(dc,b),oldp=SelectObject(dc,p);
 RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
 SelectObject(dc,oldp);SelectObject(dc,oldb);DeleteObject(p);DeleteObject(b);
}
void draw_label(HDC dc,const wchar_t*t,RECT r,HANDLE f,DWORD c,UINT flags){
 HANDLE old=SelectObject(dc,f);SetBkMode(dc,1);SetTextColor(dc,c);DrawTextW(dc,t,-1,&r,0x20|0x4|0x800|flags);SelectObject(dc,old);
}
void draw_header(HDC dc,int width,const wchar_t*title,const wchar_t*sub){
 fill_color(dc,(RECT){0,0,width,62},C_NAVY);
 DrawIconEx(dc,17,12,icon,39,39,0,0,3);
 draw_label(dc,title,(RECT){67,9,width-78,35},fonttitle,RGB(246,251,255),0x8000);
 draw_label(dc,sub,(RECT){68,35,width-70,55},fontsmall,RGB(162,199,210),0x8000);
}
void draw_footer(HDC dc,int width,int y){
 draw_label(dc,L"Erstellt von Marcel und Moritz Blum",(RECT){17,y,width-110,y+18},fonttiny,C_MUTED,0);
 draw_label(dc,L"Version 1.1.1",(RECT){width-112,y,width-17,y+18},fonttiny,C_MUTED,2);
}
void draw_button(const DRAWITEMSTRUCT*d,int style){
 RECT r=d->rcItem;DWORD back=style==BTN_DARK?C_NAVY:style==BTN_OPEN?C_CARD:C_BG;
 int disabled=(d->itemState&4)!=0,pressed=(d->itemState&1)!=0,hot=(d->itemState&0x40)!=0,focused=(d->itemState&0x10)!=0;
 DWORD bg=C_CARD,border=C_BORDER,fg=C_INK;
 if(style==BTN_PRIMARY){bg=pressed?RGB(0,85,78):hot?RGB(0,132,119):C_ACCENT;border=bg;fg=RGB(255,255,255);}
 else if(style==BTN_OPEN){bg=pressed?RGB(209,239,233):C_ACCENTLIGHT;border=RGB(196,230,224);fg=C_ACCENT;}
 else if(style==BTN_DARK){bg=pressed?RGB(34,53,75):RGB(27,44,65);border=RGB(53,76,97);fg=RGB(218,233,238);}
 else if(style==BTN_QUIET){bg=pressed?RGB(225,234,240):C_BG;border=RGB(219,228,235);fg=C_MUTED;}
 else if(pressed||hot){bg=RGB(237,245,245);border=RGB(162,204,198);}
 if(disabled){bg=RGB(231,237,241);border=bg;fg=RGB(139,153,164);}
 if(focused&&!disabled)border=style==BTN_DARK?RGB(103,201,187):RGB(0,147,133);
 fill_color(d->hDC,r,back);round_box(d->hDC,r,bg,border,10);
 wchar_t t[96];GetWindowTextW(d->hwndItem,t,96);draw_label(d->hDC,t,r,fontbold,fg,1);
 if(focused&&!disabled){RECT f={r.left+4,r.top+4,r.right-4,r.bottom-4};DrawFocusRect(d->hDC,&f);}
}
HWND action_button(const wchar_t*t,int x,int y,int w,int h,int id){return ctrl(L"BUTTON",t,WS_TABSTOP|BS_OWNERDRAW,0,x,y,w,h,id,fontbold);}
void repaint(void){if(window)InvalidateRect(window,0,0);}
void paint_base(HWND h,const wchar_t*title,const wchar_t*sub){
 PAINTSTRUCT ps;HDC dc=BeginPaint(h,&ps);RECT r;GetClientRect(h,&r);
 FillRect(dc,&r,offwhite);draw_header(dc,r.right,title,sub);EndPaint(h,&ps);
}
LRESULT base_proc(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){case WM_ERASEBKGND:return 1;case WM_CTLCOLORSTATIC:SetTextColor((HDC)w,C_MUTED);SetBkColor((HDC)w,C_BG);return (LRESULT)offwhite;case WM_DESTROY:PostQuitMessage(0);return 0;}return DefWindowProcW(h,m,w,l);}
void run_window(WNDPROC proc,const wchar_t*title,int width,int height){
 init_ui();WNDCLASSEXW cls={0};cls.cbSize=sizeof(cls);cls.lpfnWndProc=proc;cls.hInstance=inst;cls.hIcon=icon;cls.hIconSm=icon;cls.hCursor=LoadCursorW(0,(const wchar_t*)32512);cls.hbrBackground=white;cls.lpszClassName=L"MBqMusicMasterApp";if(!RegisterClassExW(&cls))ExitProcess(2);
 DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;RECT r={0,0,width,height};AdjustWindowRectEx(&r,style,0,0);int ww=r.right-r.left,hh=r.bottom-r.top;
 window=CreateWindowExW(0,cls.lpszClassName,title,style,(GetSystemMetrics(0)-ww)/2,(GetSystemMetrics(1)-hh)/2,ww,hh,0,0,inst,0);if(!window)ExitProcess(3);
 SendMessageW(window,0x8001,0,0);ShowWindow(window,5);UpdateWindow(window);MSG m;while(GetMessageW(&m,0,0,0)>0){if(!IsDialogMessageW(window,&m)){TranslateMessage(&m);DispatchMessageW(&m);}}
}
void error(const wchar_t*t){MessageBoxW(window,t,L"MBqMusicMaster",MB_ICONERROR);}
int write_all(HANDLE f,const void*p,DWORD n){DWORD got=0;return !n||(WriteFile(f,p,n,&got,0)&&got==n);}
int write_to(void*c,const void*p,uint32_t n){return write_all((HANDLE)c,p,n);}
int read_at(void*c,uint64_t off,void*p,uint32_t n){DWORD got=0;return SetFilePointerEx((HANDLE)c,(int64_t)off,0,0)&&(!n||(ReadFile((HANDLE)c,p,n,&got,0)&&got==n));}
