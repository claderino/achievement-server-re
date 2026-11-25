import re, sys
p = r"D:\service\AchievementDaemon\data\AchievementRegisterData.xml"
data = open(p, encoding="utf-8", errors="replace").read()
pats = sys.argv[1:]
for m in re.finditer(r"<record[^>]*>", data):
    tag = m.group(0)
    if any(pat in tag for pat in pats):
        print(tag[:300])
