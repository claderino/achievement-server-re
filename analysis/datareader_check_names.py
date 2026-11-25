import json
j=json.load(open('functions.json',encoding='utf-8'))
n=json.load(open('names_datareader.json',encoding='utf-8'))
mods={'DataReader.cpp','DataReaderImpl.cpp','ElReaderImpl.cpp','AliasImpl.cpp','QuestTableImpl.cpp','BinaryDataFile.cpp','AutoKeyTable.cpp','AssociativeTable.cpp'}
missing=[]
for f in j['funcs']:
    if f['module'] in mods and f"{f['begin']:05X}" not in n:
        missing.append((f["module"],f"{f['begin']:05X}"))
print('missing',len(missing),missing)
