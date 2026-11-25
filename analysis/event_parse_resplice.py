import os
here = os.path.dirname(os.path.abspath(__file__))
rp = os.path.join(here, 'REPORT_event_parse.md')
tp = os.path.join(here, 'event_parse_table.md')
report = open(rp, encoding='utf-8').read()
table = open(tp, encoding='utf-8').read().strip()
start = report.index('| id | EVENT_* name |')
end_marker = '\nEvents 1803-1807'
end = report.index(end_marker)
report = report[:start] + table + report[end:]
open(rp, 'w', encoding='utf-8').write(report)
print('respliced, bytes', len(report))
