# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Marcel und Moritz Blum
from pathlib import Path
from collections import defaultdict
path=Path(__file__).parent
dlls=defaultdict(list)
h=[]
for line in (path/'apis.txt').read_text().splitlines():
    dll,ret,name,args=line.split('|')
    h.append(f'extern {ret} (*{name})({args});')
    dlls[dll].append(name)
a=['.section .iat,"aw",@progbits','.balign 8']
for dll,names in dlls.items():
    for name in names:
        a += [f'.globl {name}',f'{name}:','.quad 0']
    a += ['.quad 0']
(path/'api_gen.h').write_text('\n'.join(h)+'\n')
(path/'iat.s').write_text('\n'.join(a)+'\n')
