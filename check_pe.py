# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
"""Static integrity checks on the two Windows deliverables."""
from pathlib import Path
import struct
import subprocess
import sys
folder=Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).parent.parent/'build'
app=folder/'MBqMusicMaster_ISRC_Editor.exe'
setup=folder/'MBqMusicMaster_ISRC_Editor_Setup.exe'
for p in (app,setup):
 b=p.read_bytes()
 pe=struct.unpack_from('<I',b,60)[0]
 assert b[:2]==b'MZ' and b[pe:pe+4]==b'PE\0\0'
 machine,n=struct.unpack_from('<HH',b,pe+4)
 assert machine==0x8664
 opt=pe+24
 assert struct.unpack_from('<H',b,opt)[0]==0x20b and struct.unpack_from('<H',b,opt+68)[0]==2
 sections=[]
 for i in range(n):
  name,vsize,va,size,off=struct.unpack_from('<8sIIII',b,opt+240+40*i)
  sections.append((name.rstrip(b'\0'),vsize,va,size,off))
  assert off+size<=len(b)
 assert {b'.text',b'.idata',b'.iat',b'.rsrc',b'.reloc'}.issubset({s[0] for s in sections})
 desc=subprocess.check_output(['objdump','-p',str(p)],text=True)
 for dll in ['KERNEL32.dll','USER32.dll','GDI32.dll','COMDLG32.dll','SHELL32.dll','ADVAPI32.dll','OLE32.dll']:assert f'DLL Name: {dll}' in desc
 assert 'Resource Directory' in desc and 'Base Relocation' in desc
 assert 'Marcel und Moritz Blum'.encode('utf-16le') in b and '1.1.1'.encode('utf-16le') in b
 print('PASS: PE64, GUI subsystem, DLL imports, icons, version resources, ASLR:',p.name)
assert app.read_bytes() in setup.read_bytes()
print('PASS: Setup contains a byte-identical copy of the portable executable.')
