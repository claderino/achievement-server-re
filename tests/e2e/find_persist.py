import re
p = r"D:\service\AchievementDaemon\data\AchievementRegisterData.xml"
data = open(p, encoding="utf-8", errors="replace").read()
# what do production Register rows' ids map to, and which have persistant=y at all?
ids_in_db = {257, 242, 174, 193, 14}
by_id = {}
for m in re.finditer(r"<record[^>]*>", data):
    tag = m.group(0)
    i = re.search(r'id="(\d+)"', tag)
    if i:
        by_id[int(i.group(1))] = tag
for i in sorted(ids_in_db):
    print(i, "->", by_id.get(i, "NOT FOUND")[:200])
print("--- persistant=y sample ---")
n = 0
for m in re.finditer(r"<record[^>]*>", data):
    tag = m.group(0)
    if 'persistant="y"' in tag:
        print(tag[:200])
        n += 1
        if n >= 5:
            break
