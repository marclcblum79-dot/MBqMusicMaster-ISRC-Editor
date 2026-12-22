# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
"""Build a native x64 PE from a freestanding GCC/MS-ABI executable, no external compiler dependencies."""
from pathlib import Path
import struct as s, subprocess, sys, io
from collections import defaultdict
from PIL import Image, ImageDraw
ROOT=Path(__file__).parent
BASE=0x140000000
ALIGN=0x1000
FILEALIGN=0x200
def align(x,a=4):return (x+a-1)&~(a-1)
def pack(fmt,*v):return s.pack('<'+fmt,*v)
def u16(x):return x.encode('utf-16le')+b'\0\0'
def pad(b,a=4):return b+b'\0'*(align(len(b),a)-len(b))
def elf_read(p):
 e=p.read_bytes()
 assert e[:6]==b'\x7fELF\x02\x01'
 entry=s.unpack_from('<Q',e,24)[0]-BASE
 shoff=s.unpack_from('<Q',e,40)[0]
 es,num,si=s.unpack_from('<HHH',e,58)
 sections=[s.unpack_from('<IIQQQQIIQQ',e,shoff+i*es) for i in range(num)]
 strsec=sections[si]; names=e[strsec[4]:strsec[4]+strsec[5]]
 result=[]
 for sh in sections:
  name=names[sh[0]:].split(b'\0',1)[0].decode()
  if name not in {'.text','.rdata','.data','.iat','.bss'}:continue
  result.append([name,sh[3]-BASE,sh[5],bytearray(e[sh[4]:sh[4]+sh[5]]) if sh[1]!=8 else bytearray(),{'.text':0x60000020,'.rdata':0x40000040,'.data':0xc0000040,'.iat':0xc0000040,'.bss':0xc0000080}[name]])
 syms={}
 for l in subprocess.check_output(['nm',str(p)],text=True).splitlines():
  a=l.split()
  if len(a)==3:syms[a[2]]=int(a[0],16)-BASE
 return entry,result,syms
def imports(secs,syms,rva):
 dlls=defaultdict(list)
 for row in (ROOT/'apis.txt').read_text().splitlines():
  dll,_,name,_=row.split('|');dlls[dll].append(name)
 b=bytearray(20*(len(dlls)+1))
 iat=next(t for t in secs if t[0]=='.iat')
 for ix,(dll,names) in enumerate(dlls.items()):
  nameoff=len(b);b.extend(dll.encode()+b'\0');b.extend(b'\0'*(align(len(b),8)-len(b)))
  iltoff=len(b);b.extend(b'\0'*8*(len(names)+1))
  first=syms[names[0]]
  for j,fn in enumerate(names):
   assert syms[fn]==first+j*8
   off=len(b);b.extend(pack('H',0)+fn.encode()+b'\0');b.extend(b'\0'*(align(len(b),2)-len(b)))
   s.pack_into('<Q',b,iltoff+8*j,rva+off);s.pack_into('<Q',iat[3],syms[fn]-iat[1],rva+off)
   s.pack_into('<IIIII',b,ix*20,rva+iltoff,0,0,rva+nameoff,first)
 return b, len(dlls)*20+20, iat[1],iat[2]
def icon_images():
 # High contrast original icon: petrol tile with a minimal white sound pulse.
 sizes=[16,24,32,48,64,128,256]
 S=768
 im=Image.new('RGBA',(S,S));d=ImageDraw.Draw(im)
 # Rounded silhouette and subtle light-to-dark teal surface.
 mask=Image.new('L',(S,S));ImageDraw.Draw(mask).rounded_rectangle((25,25,743,743),radius=166,fill=255)
 surface=Image.new('RGBA',(S,S));sd=ImageDraw.Draw(surface)
 for y in range(S):
  t=y/(S-1)
  sd.line((0,y,S,y),fill=(int(5+3*t),int(142-46*t),int(129-29*t),255))
 im.paste(surface,(0,0),mask)
 d=ImageDraw.Draw(im);d.rounded_rectangle((25,25,743,743),radius=166,outline=(92,211,194,255),width=10)
 pts=[(135,391),(217,391),(277,271),(347,496),(424,213),(494,448),(553,391),(632,391)]
 for wid,col in [(68,(13,95,91,255)),(36,(239,255,253,255))]:
  d.line(pts,fill=col,width=wid,joint='curve')
  for x,y in pts:d.ellipse((x-wid//2,y-wid//2,x+wid//2,y+wid//2),fill=col)
 # Accent at the terminating signal point.
 d.ellipse((604,362,660,418),fill=(177,255,220,255))
 ims=[]
 for z in sizes:
  q=im.resize((z,z),Image.Resampling.LANCZOS);buf=io.BytesIO();q.save(buf,format='PNG');ims.append((z,buf.getvalue()))
 im.resize((256,256),Image.Resampling.LANCZOS).save(ROOT/'MBqMusicMaster.ico',format='ICO',sizes=[(z,z) for z in sizes])
 return ims
def block(key,value=b'',children=b'',typ=0,vlen=None):
 k=u16(key);b=pad(pack('HHH',0,len(value) if vlen is None else vlen,typ)+k)+value
 if children:b=pad(b)+children
 return pack('H',len(b))+b[2:]
def vstext(k,v):return block(k,u16(v),typ=1,vlen=len(v)+1)
def children(*items):return b''.join(pad(x) for x in items)
def version(kind):
 title='MBqMusicMaster ISRC Editor'+(' Setup' if kind=='setup' else '')
 filename='MBqMusicMaster_ISRC_Editor'+('_Setup' if kind=='setup' else '')+'.exe'
 st=block('040704B0',children=children(*[vstext(k,v) for k,v in [
 ('CompanyName','Marcel und Moritz Blum'),('FileDescription',title),('FileVersion','1.1.1.0'),
 ('InternalName',filename),('LegalCopyright','© 2026 Marcel und Moritz Blum'),
 ('OriginalFilename',filename),('ProductName','MBqMusicMaster ISRC Editor'),('ProductVersion','1.1.1')]]),typ=1)
 si=block('StringFileInfo',children=st,typ=1)
 var=block('VarFileInfo',children=block('Translation',pack('HH',0x0407,1200)),typ=1)
 fi=pack('13I',0xFEEF04BD,0x10000,0x10001,0x10000,0x10001,0x10000,0x3f,0,0x40004,1,0,0,0)
 return block('VS_VERSION_INFO',fi,children(si,var))
def resource(rva,kind):
 images=icon_images()
 manifest=b'''<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
<assemblyIdentity version="1.1.1.0" processorArchitecture="amd64" name="MBqMusicMaster.ISRCEditor" type="win32"/>
<description>MBqMusicMaster ISRC Editor</description>
<dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency>
<trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo>
</assembly>'''
 grp=pack('HHH',0,1,len(images))
 for i,(z,x) in enumerate(images,1):grp+=pack('BBBBHHIH',z%256,z%256,0,0,1,32,len(x),i)
 tree={3:{i:{0x407:x} for i,(_,x) in enumerate(images,1)},14:{1:{0x407:grp}},16:{1:{0x407:version(kind)}},24:{1:{0x409:manifest}}}
 b=bytearray();leaves=[]
 def directory(t):
  loc=len(b);b.extend(pack('IIHHHH',0,0,0,0,0,len(t)));b.extend(b'\0'*8*len(t))
  for i,(key,value) in enumerate(sorted(t.items())):
   pos=loc+16+8*i
   if isinstance(value,dict):ptr=directory(value)|0x80000000
   else:
    ptr=len(b);b.extend(b'\0'*16);leaves.append((ptr,value))
   s.pack_into('<II',b,pos,key,ptr)
  return loc
 directory(tree)
 for loc,blob in leaves:
  off=align(len(b));b.extend(b'\0'*(off-len(b)));b.extend(blob);s.pack_into('<IIII',b,loc,rva+off,len(blob),0,0)
 return b
def relocations(secs):
 # The only absolute addresses generated by this build are GCC's GOT slots.
 text=next(x for x in secs if x[0]=='.text');ptrs=defaultdict(list)
 for sec in secs:
  if sec[0]!='.data':continue
  for off in range(0,len(sec[3])-7,8):
   v=s.unpack_from('<Q',sec[3],off)[0]
   if BASE+text[1]<=v<BASE+text[1]+text[2]:
    r=sec[1]+off;ptrs[r&~0xfff].append(0xA000|(r&0xfff))
 if not ptrs:ptrs[0x1000]=[0] # position-independent image
 result=b''
 for p,values in sorted(ptrs.items()):
  if len(values)%2:values.append(0)
  result+=pack('II',p,8+2*len(values))+pack('H'*len(values),*values)
 return bytearray(result)
def make(elf,out,kind):
 entry,secs,syms=elf_read(elf)
 nextaddr=lambda:align(max(a+n for _,a,n,_,_ in secs),ALIGN)
 impaddr=nextaddr();idata,isize,ia,isz=imports(secs,syms,impaddr)
 secs.append(['.idata',impaddr,len(idata),idata,0xc0000040])
 rsaddr=nextaddr();rs=resource(rsaddr,kind);secs.append(['.rsrc',rsaddr,len(rs),rs,0x40000040])
 reladdr=nextaddr();rels=relocations(secs);secs.append(['.reloc',reladdr,len(rels),rels,0x42000040])
 dos=bytearray(0x80);dos[:2]=b'MZ';s.pack_into('<I',dos,0x3c,0x80);dos[0x40:0x40+len(b'This program requires Windows.\r\n$')]=b'This program requires Windows.\r\n$'
 hdrsize=align(0x80+4+20+240+40*len(secs),FILEALIGN)
 code=sum(align(len(b),FILEALIGN) for _,_,_,b,c in secs if c&0x20)
 data=sum(align(len(b),FILEALIGN) for _,_,_,b,c in secs if c&0x40)
 bss=sum(n for _,_,n,b,c in secs if c&0x80)
 opt=pack('HBBIIIIIQIIHHHHHHIIIIHHQQQQII',0x20b,1,0,code,data,bss,entry,secs[0][1],BASE,ALIGN,FILEALIGN,6,0,1,0,6,0,0,nextaddr(),hdrsize,0,2,0x8160,0x400000,0x200000,0x100000,0x1000,0,16)
 dirs=[(0,0)]*16;dirs[1]=(impaddr,isize);dirs[2]=(rsaddr,len(rs));dirs[5]=(reladdr,len(rels));dirs[12]=(ia,isz)
 opt+=b''.join(pack('II',*x) for x in dirs);assert len(opt)==240
 header=bytes(dos)+b'PE\0\0'+pack('HHIIIHH',0x8664,len(secs),0,0,0,240,0x22)+opt
 raw=bytearray();pos=hdrsize
 for name,a,n,b,c in secs:
  z=align(len(b),FILEALIGN) if b else 0
  header+=pack('8sIIIIIIHHI',name.encode(),n,a,z,pos if z else 0,0,0,0,0,c)
  if z:raw+=pad(bytes(b),FILEALIGN);pos+=z
 result=pad(header,FILEALIGN)+raw;assert len(header)<=hdrsize and len(result)==pos
 out.write_bytes(result)
 print(f'{out}: {len(result):,} bytes, entry RVA {entry:#x}, {len(secs)} sections')
if __name__=='__main__':make(Path(sys.argv[1]),Path(sys.argv[2]),sys.argv[3])
