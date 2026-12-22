# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
from pathlib import Path
import ctypes as C, subprocess, tempfile, struct, hashlib, wave, io, xml.etree.ElementTree as ET
root=Path(__file__).parent
tmp=tempfile.TemporaryDirectory()
libpath=Path(tmp.name)/'wav.so'
subprocess.run(['gcc','-fPIC','-shared','-Wall','-Wextra','-Wno-misleading-indentation','-O2',str(root/'wav.c'),'-o',str(libpath)],check=True)
lib=C.CDLL(str(libpath))
Read=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_uint64,C.c_void_p,C.c_uint32)
Write=C.CFUNCTYPE(C.c_int,C.c_void_p,C.c_void_p,C.c_uint32)
class Wave(C.Structure):
 _fields_=[('ctx',C.c_void_p),('read',Read),('size',C.c_uint64),('axoff',C.c_uint64),('axnext',C.c_uint64),('data',C.c_uint64),('axlen',C.c_uint32),('rate',C.c_uint32),('samples',C.c_uint32),('channels',C.c_uint16),('bits',C.c_uint16),('format',C.c_uint16),('old_code',C.c_char*64),('has_code',C.c_int),('xml_from',C.c_uint32),('xml_to',C.c_uint32),('insert_at',C.c_uint32),('has_ax',C.c_int),('writable',C.c_int)]
lib.wave_read.argtypes=[C.POINTER(Wave),C.c_void_p,Read,C.c_uint64,C.c_void_p]
lib.wave_write.argtypes=[C.POINTER(Wave),C.c_void_p,C.c_char_p,Write,C.c_void_p,C.c_void_p,C.c_uint32]
def chunk(id,b):return id+struct.pack('<I',len(b))+b+(b'\0' if len(b)%2 else b'')
def riff(*chunks):return b'RIFF'+struct.pack('<I',4+sum(map(len,chunks)))+b'WAVE'+b''.join(chunks)
pcm=bytes(range(256))*64
fmt=chunk(b'fmt ',struct.pack('<HHIIHH',1,2,48000,192000,4,16))
data=chunk(b'data',pcm)
junk=chunk(b'JUNK',b'abc')
lst=chunk(b'LIST',b'INFO'+chunk(b'INAM',b'test track\0'))
normal=riff(fmt,junk,data,lst)
def parse(b):
 w=Wave();xml=C.create_string_buffer(1024*1024)
 @Read
 def read(ctx,off,d,n):
  if off+n>len(b):return 0
  C.memmove(d,b[off:off+n],n);return 1
 ok=lib.wave_read(C.byref(w),None,read,len(b),xml)
 return ok,w,xml,read
def modify(b,code):
 ok,w,xml,read=parse(b)
 assert ok and w.writable,(ok,w.writable,w.old_code)
 out=bytearray()
 @Write
 def write(ctx,p,n):out.extend(C.string_at(p,n));return 1
 buf=C.create_string_buffer(177)
 assert lib.wave_write(C.byref(w),xml,code,write,None,buf,len(buf))
 return bytes(out)
def sections(b):
 pos=12;out=[]
 while pos<len(b):
  n=struct.unpack_from('<I',b,pos+4)[0]
  out.append((b[pos:pos+4],b[pos+8:pos+8+n]))
  pos+=8+n+(n%2)
 assert pos==len(b) and struct.unpack_from('<I',b,4)[0]+8==len(b)
 return out
def good(b,code):
 ok,w,xml,r=parse(b);assert ok and w.has_code and w.writable and w.old_code==code
 assert w.rate==48000 and w.bits==16 and w.channels==2
 assert [(k,v) for k,v in sections(b) if k!=b'axml']==sections(normal)
 a=dict(sections(b))[b'axml'];root=ET.fromstring(a.rstrip(b'\0'))
 assert root.find('.//{http://purl.org/dc/elements/1.1/}identifier').text=='ISRC:'+code.decode()
 with wave.open(io.BytesIO(b),'rb') as f:assert hashlib.sha256(f.readframes(f.getnframes())).digest()==hashlib.sha256(pcm).digest()
# New metadata and update, preserving original chunks and audio.
first=modify(normal,b'de-abc-26-12345');good(first,b'DEABC2612345')
second=modify(first,b'GBXYZ9912345');good(second,b'GBXYZ9912345')
print('PASS: new ISRC, normalization, update, re-read; audio and all other chunks byte-identical.')
xml=dict(sections(first))[b'axml']
ext=xml.replace(b'</ebucore:coreMetadata>',b'<ebucore:title>Other metadata</ebucore:title></ebucore:coreMetadata>')
ex=riff(fmt,junk,data,lst,chunk(b'axml',ext))
out=modify(ex,b'FR1232500001');good(out,b'FR1232500001')
assert dict(sections(out))[b'axml']==ext.replace(b'DEABC2612345',b'FR1232500001')
print('PASS: existing aXML metadata preserved, only code changed.')

# Legacy authoring software often includes a space at the beginning of the DC URI.
legacy=xml.replace(b'xmlns:dc="http:',b'xmlns:dc=" http:')
legacy=legacy.replace(b'formatLabel="ISRC"',b'typeLabel="GUID" formatLabel="ISRC"')+b"\0"
legacy_wav=riff(fmt,junk,data,lst,chunk(b'axml',legacy))
ok,w,*_=parse(legacy_wav)
assert ok and w.writable and w.has_code and w.old_code==b'DEABC2612345'
legacy_out=modify(legacy_wav,b'NLABC2600001')
assert dict(sections(legacy_out))[b'axml']==legacy.replace(b'DEABC2612345',b'NLABC2600001')
assert [(k,v) for k,v in sections(legacy_out) if k!=b'axml']==sections(normal)
print('PASS: legacy namespace whitespace recognized; existing XML and audio preserved.')
# No ISRC in existing canonical EBU XML.
import re
empty=re.sub(rb'<ebucore:identifier.*?</ebucore:identifier>',b'',ext)
out=modify(riff(fmt,junk,data,lst,chunk(b'axml',empty)),b'DEABC2612345');good(out,b'DEABC2612345')
assert b'Other metadata' in dict(sections(out))[b'axml']
print('PASS: adds ISRC to existing EBUCore document without losing other metadata.')
# Reject unknown, malformed or duplicate XML and malformed RIFF.
for malformed in [b'<other/>',xml.replace(b'</ebucore:ebuCoreMain>',b'</broken>'),xml.replace(b'</ebucore:coreMetadata>',b'<dc:identifier>ISRC:GBXYZ9912345</dc:identifier></ebucore:coreMetadata>'),xml.replace(b'ISRC:DEABC2612345',b'OTHER')]:
 ok,w,*_=parse(riff(fmt,data,chunk(b'axml',malformed)));assert ok and not w.writable
for malformed in [normal[:-1],b'NOTWAVE',riff(fmt,data,chunk(b'axml',xml),chunk(b'axml',xml))]:
 assert not parse(malformed)[0]
v=C.create_string_buffer(13)
for invalid in [b'ABC',b'DEABC26ABCDE',b'D1ABC2612345',b'DEABC26123456',b'DEABC26123#5']:
 assert not lib.normalize(invalid,v)
print('PASS: invalid codes, malformed WAV, duplicate/unknown XML safely rejected.')
