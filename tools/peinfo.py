"""Fingerprint a PE: build timestamp, linker, Rich header (compiler build), version info, DRM markers.
Usage: python tools/peinfo.py <exe> [...]"""
import hashlib, sys, datetime, pefile

DRM = {b'SecuROM': 'SecuROM', b'.securom': 'SecuROM', b'drvmgt.dll': 'SafeDisc', b'secdrv': 'SafeDisc',
       b'BoG_ *90.0&!!  Yy>': 'SafeDisc', b'stxt774': 'SafeDisc', b'.stxt': 'SafeDisc',
       b'StarForce': 'StarForce', b'protect.dll': 'StarForce', b'.tages': 'TAGES', b'CMS16': 'SecuROM',
       b'CD-Check': 'CD check?', b'Please insert': 'CD check?', b'GetDriveTypeA': 'CD check? (GetDriveType)',
       b'GetVolumeInformationA': 'CD check? (GetVolumeInformation)'}

def info(path):
    data = open(path, 'rb').read()
    pe = pefile.PE(data=data)
    fh, oh = pe.FILE_HEADER, pe.OPTIONAL_HEADER
    print(f'== {path}\n size {len(data)}  md5 {hashlib.md5(data).hexdigest()}')
    print(f' timestamp {datetime.datetime.utcfromtimestamp(fh.TimeDateStamp)} UTC  linker {oh.MajorLinkerVersion}.{oh.MinorLinkerVersion}'
          f'  EP {oh.AddressOfEntryPoint:#x}  imagebase {oh.ImageBase:#x}')
    for s in pe.sections:
        print(f'  {s.Name.rstrip(b"\0").decode(errors="replace"):8} va {s.VirtualAddress:#08x} vsz {s.Misc_VirtualSize:#08x} raw {s.SizeOfRawData:#08x} ent {s.get_entropy():.2f}')
    rich = pe.parse_rich_header()
    if rich:  # comp.id = (prodid << 16) | build
        ids = rich['values']
        for cid, cnt in zip(ids[::2], ids[1::2]):
            print(f'  rich prod {cid >> 16:3} build {cid & 0xffff:5} x{cnt}')
    for fi in getattr(pe, 'FileInfo', []) or []:
        for e in fi:
            for st in getattr(e, 'StringTable', []):
                for k, v in st.entries.items():
                    print(f'  ver {k.decode()}: {v.decode(errors="replace")}')
    if hasattr(pe, 'DIRECTORY_ENTRY_IMPORT'):
        print('  imports:', ', '.join(i.dll.decode() for i in pe.DIRECTORY_ENTRY_IMPORT))
    print('  markers:', sorted({v for k, v in DRM.items() if k in data}) or 'none')

for p in sys.argv[1:]:
    info(p)
