import json
j=json.load(open('functions.json',encoding='utf-8'))
mods=['DataReader.cpp','DataReaderImpl.cpp','ElReaderImpl.cpp','AliasImpl.cpp','QuestTableImpl.cpp','BinaryDataFile.cpp','AutoKeyTable.cpp','AssociativeTable.cpp']
for m in mods:
    print(m, ' '.join(f"{f['begin']:05X}" for f in j['funcs'] if f['module']==m))
