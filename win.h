/* SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Marcel und Moritz Blum
 */
#ifndef MBQ_WIN_H
#define MBQ_WIN_H
#include <stdint.h>
#include <stddef.h>
#include <string.h>
typedef void *HANDLE,*HWND,*HDC;
typedef uint32_t DWORD,UINT;
typedef uint16_t ATOM;
typedef unsigned char BYTE;
typedef int BOOL;
typedef intptr_t LRESULT,LPARAM;
typedef uintptr_t WPARAM;
typedef struct {int32_t left,top,right,bottom;} RECT;
typedef struct {int32_t x,y;} POINT;
typedef struct {HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD time;POINT pt;DWORD lPrivate;} MSG;
typedef struct {HDC hdc;BOOL fErase;RECT rcPaint;BOOL fRestore,fIncUpdate;BYTE rgbReserved[32];} PAINTSTRUCT;
typedef LRESULT (*WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct {UINT cbSize,style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HANDLE hInstance,hIcon,hCursor,hbrBackground;const wchar_t *lpszMenuName,*lpszClassName;HANDLE hIconSm;} WNDCLASSEXW;
typedef struct {DWORD lStructSize;HWND hwndOwner;HANDLE hInstance;const wchar_t *lpstrFilter;wchar_t *lpstrCustomFilter;DWORD nMaxCustFilter,nFilterIndex;wchar_t*lpstrFile;DWORD nMaxFile;wchar_t*lpstrFileTitle;DWORD nMaxFileTitle;const wchar_t*lpstrInitialDir,*lpstrTitle;DWORD Flags;uint16_t nFileOffset,nFileExtension;const wchar_t*lpstrDefExt;LPARAM lCustData;void*lpfnHook;const wchar_t*lpTemplateName;void*pvReserved;DWORD dwReserved,FlagsEx;} OPENFILENAMEW;
typedef struct {UINT CtlType,CtlID,itemID,itemAction,itemState;HWND hwndItem;HDC hDC;RECT rcItem;uintptr_t itemData;} DRAWITEMSTRUCT;
typedef struct {uint32_t Data1;uint16_t Data2,Data3;unsigned char Data4[8];} GUID;
#include "api_gen.h"
#define WS_VISIBLE 0x10000000u
#define WS_CHILD 0x40000000u
#define WS_TABSTOP 0x00010000u
#define WS_CAPTION 0x00C00000u
#define WS_SYSMENU 0x00080000u
#define WS_MINIMIZEBOX 0x00020000u
#define WS_BORDER 0x00800000u
#define WS_EX_CLIENTEDGE 0x200
#define ES_AUTOHSCROLL 0x80
#define SS_LEFT 0
#define SS_NOPREFIX 0x80
#define BS_PUSHBUTTON 0
#define BS_OWNERDRAW 0xB
#define WS_CLIPCHILDREN 0x02000000u
#define WM_DESTROY 2
#define WM_PAINT 15
#define WM_ERASEBKGND 20
#define WM_DRAWITEM 0x2B
#define WM_CLOSE 16
#define WM_COMMAND 0x111
#define WM_CTLCOLORSTATIC 0x138
#define WM_CTLCOLOREDIT 0x133
#define WM_SETFONT 0x30
#define WM_SETICON 0x80
#define WM_DROPFILES 0x233
#define EN_CHANGE 0x300
#define EM_SETLIMITTEXT 0xC5
#define MB_ICONERROR 0x10
#define MB_ICONINFORMATION 0x40
#define MB_YESNO 4
#define MB_ICONQUESTION 0x20
#define IDYES 6
#define RGB(r,g,b) ((DWORD)((r)|((g)<<8)|((b)<<16)))
#define INVALID_HANDLE ((HANDLE)(intptr_t)-1)
#define GENERIC_READ 0x80000000u
#define GENERIC_WRITE 0x40000000u
#define FILE_SHARE_READ 1
#define OPEN_EXISTING 3
#define CREATE_ALWAYS 2
#define FILE_ATTRIBUTE_NORMAL 0x80
#define MAXP 1024
size_t wlen(const wchar_t*);
void wcopy(wchar_t*,const wchar_t*,size_t);
int wappend(wchar_t*,const wchar_t*,size_t);
void asciiwide(wchar_t*,const char*,size_t);
void wideascii(char*,const wchar_t*,size_t);
int wcontains(const wchar_t*,const wchar_t*);
void wnumber(wchar_t*,uint64_t);
int wappendnum(wchar_t*,uint64_t,size_t);
extern HANDLE inst,font,fontsmall,fontbold,fonttitle,fontmono,fonttiny,white,navy,offwhite,icon;
#define C_BG RGB(243,246,249)
#define C_CARD RGB(255,255,255)
#define C_INK RGB(25,41,57)
#define C_MUTED RGB(86,106,124)
#define C_BORDER RGB(215,225,232)
#define C_NAVY RGB(13,28,47)
#define C_ACCENT RGB(0,115,106)
#define C_ACCENTLIGHT RGB(230,247,244)
#define C_SUCCESS RGB(0,110,91)
#define C_WARN RGB(170,87,10)
#define C_ERROR RGB(177,50,59)
#define BTN_PRIMARY 1
#define BTN_SECONDARY 2
#define BTN_OPEN 3
#define BTN_DARK 4
#define BTN_QUIET 5
void fill_color(HDC,RECT,DWORD);
void round_box(HDC,RECT,DWORD,DWORD,int);
void draw_label(HDC,const wchar_t*,RECT,HANDLE,DWORD,UINT);
void draw_header(HDC,int,const wchar_t*,const wchar_t*);
void draw_footer(HDC,int,int);
void draw_button(const DRAWITEMSTRUCT*,int);
HWND action_button(const wchar_t*,int,int,int,int,int);
void repaint(void);
extern HWND window;
HWND ctrl(const wchar_t*,const wchar_t*,DWORD,DWORD,int,int,int,int,int,HANDLE);
void init_ui(void);
void paint_base(HWND,const wchar_t*,const wchar_t*);
LRESULT base_proc(HWND,UINT,WPARAM,LPARAM);
void run_window(WNDPROC,const wchar_t*,int,int);
void error(const wchar_t*);
int write_all(HANDLE,const void*,DWORD);
int read_at(void*,uint64_t,void*,uint32_t);
int write_to(void*,const void*,uint32_t);
#endif
