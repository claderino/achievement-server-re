import os
here = os.path.dirname(os.path.abspath(__file__))
rp = os.path.join(here, 'REPORT_event_parse.md')
tp = os.path.join(here, 'event_parse_table.md')
report = open(rp, encoding='utf-8').read()
table = open(tp, encoding='utf-8').read().strip()
assert '<!--FIELD_TABLE-->' in report
report = report.replace('<!--FIELD_TABLE-->', table)
open(rp, 'w', encoding='utf-8').write(report)
print('report bytes', len(report))
