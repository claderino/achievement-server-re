import json
j=json.load(open('functions.json',encoding='utf-8'))
fs={f['begin']:f for f in j['funcs']}
def owner(r):
    f=fs.get(r)
    return f['module'] if f else '?'
print('Direct calls into Crypto.cpp from other modules:')
for f in j['funcs']:
    if f['module']=='Crypto.cpp': continue
    for c in f['calls']:
        if owner(c)=='Crypto.cpp': print(f"{f['begin']:05X} {f['module']} -> {c:05X} {fs[c].get('name')}")
print('Direct calls into datareader modules from application/framework:')
mods={'DataReader.cpp','DataReaderImpl.cpp','ElReaderImpl.cpp','AliasImpl.cpp','QuestTableImpl.cpp','BinaryDataFile.cpp','AutoKeyTable.cpp','AssociativeTable.cpp'}
for f in j['funcs']:
    if f['module'] in mods: continue
    for c in f['calls']:
        if owner(c) in mods: print(f"{f['begin']:05X} {f['module']} -> {c:05X} {owner(c)} {fs[c].get('name')}")
print('Direct calls from datareader modules into Crypto.cpp:')
for f in j['funcs']:
    if f['module'] not in mods: continue
    for c in f['calls']:
        if owner(c)=='Crypto.cpp': print(f"{f['begin']:05X} {f['module']} -> {c:05X}")
