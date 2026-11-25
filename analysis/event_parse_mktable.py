#!/usr/bin/env python3
"""Scratch (event_parse): generate Markdown event-id/class/field table.
Reads event_parse_desc.txt + rtti_classes.txt; writes event_parse_table.md.
"""
import os
import re

HERE = os.path.dirname(os.path.abspath(__file__))

# ---- RTTI: event classes -> vtable, slot4, creators ----
rtti = {}
cur = None
for ln in open(os.path.join(HERE, 'rtti_classes.txt'), encoding='utf-8', errors='replace'):
    if ln.startswith('class '):
        m = re.match(r'class (\S+) : AchievementEvent', ln)
        if m:
            cur = {'name': m.group(1), 'vt': None, 'slot4': None, 'creators': []}
            rtti[cur['name']] = cur
        else:
            cur = None
        continue
    if cur is None:
        continue
    m = re.match(r'\s+vtable ([0-9A-F]+)', ln)
    if m:
        cur['vt'] = m.group(1)
        continue
    m = re.match(r'\s+slot\s+4 \(.*?\) (\S+)', ln)
    if m:
        cur['slot4'] = m.group(1)
        continue
    m = re.match(r'\s+set by\s+(\S+)', ln)
    if m:
        cur['creators'].append(m.group(1))

by_vt = {c['vt']: c for c in rtti.values() if c['vt']}

EVENT_CLASS = {
 1001:'AchievementKillBossNpcEvent', 1002:'AchievementKillNpcEvent', 1003:'AchievementKillPcEvent',
 1004:'AchievementEquipItemEvent', 1005:'AchievementUseGroceryEvent', 1006:'AchievementExpandInventoryEvent',
 1007:'AchievementQuestAcquireEvent', 1008:'AchievementQuestProgressEvent', 1009:'AchievementQuestCompleteEvent',
 1010:'AchievementQuestDisposeEvent', 1011:'AchievementUseSkillToNpcEvent', 1012:'AchievementDefendNpcSkillEvent',
 1013:'AchievementIncrementRegisterFromClientEvent', 1014:'AchievementCompleteRequestFromClientEvent',
 1015:'AchievementPcLevelUpEvent', 1016:'AchievementPcExhaustionEvent', 1017:'AchievementPcDeadEvent',
 1019:'AchievementExchangeFactionScoreEvent', 1020:'AchievementDetachPostAttachmentEvent',
 1021:'AchievementTeleportEvent', 1022:'AchievementManipulateEnv2Event', 1023:'AchievementDuelResultEvent',
 1024:'AchievementHelpRestorationEvent', 1025:'AchievementHelpResurrectEvent',
 1026:'AchievementGetContributionScoreEvent', 1027:'AchievementGiveFactionScoreToRefinerEvent',
 1028:'AchievementPartyBattleResultEvent', 1029:'AchievementDuelBotChallengeAttractionResultEvent',
 1030:'AchievementGetFieldPlayPointEvent', 1031:'AchievementSkillTraningSubjectCompleteEvent',
 1100:'AchievementGrowthItemEvent', 1101:'AchievementAwakeningItemEvent', 1102:'AchievementAttachEquipGemPieceEvent',
 1103:'AchievementDecomposeItemEvent', 1104:'AchievementAttachGemToWeaponEvent', 1105:'AchievementTransformItemEvent',
 1106:'AchievementZeroDurabilityEvent', 1107:'AchievementRepairItemEvent', 1108:'AchievementCompleteTakeRewardEvent',
 1801:'AchievementPcLoginEvent', 1802:'AchievementPcLogoutEvent', 1803:'AchievementClusterConnectedEvent',
 1804:'AchievementClusterDisconnectedEvent', 1805:'AchievementDaemonStartEvent', 1806:'AchievementDaemonStopEvent',
 1807:'AchievementPcIsLoginedEvent', 1901:'AchievementDebugCommandAddRegisterEvent',
 1902:'AchievementDebugCommandSetRegisterEvent', 1903:'AchievementDebugCommandDeleteAchievementEvent',
 1904:'AchievementDebugCommandDeleteAllEvent',
}

# ---- descriptor dump ----
desc = {}
cur = None
for ln in open(os.path.join(HERE, 'event_parse_desc.txt'), encoding='utf-8-sig', errors='replace'):
    m = re.match(r'== id (\d+): n=(\d+).*name@([0-9A-F]+)=\'([^\']*)\'', ln)
    if m:
        cur = {'id': int(m.group(1)), 'n': int(m.group(2)), 'evname': m.group(4), 'fields': []}
        desc[cur['id']] = cur
        continue
    m = re.match(r'\s+\[\s*(\d+)\] (\S+)\s+t=(\d+)\(([^)]*)\)\s+A=(0x[0-9a-f]+)\s+obj=\+(0x[0-9a-f]+)\s+obj2=\+(0x[0-9a-f]+)\s+wsize=(\d+)\s+B=(\d+)\s+wire~\+(0x[0-9a-f]+)', ln)
    if m and cur is not None:
        cur['fields'].append(m.groups())

# ---- allocation sizes from event_parse_scan_out.txt, in id order ----
# the scan is in switch order = ascending id for 1001..1031,1100..1108 then specials
alloc = []
for ln in open(os.path.join(HERE, 'event_parse_scan_out.txt'), encoding='utf-8-sig', errors='replace'):
    m = re.match(r'([0-9A-F]+) line=(0x[0-9a-f]+) size=(0x[0-9a-f]+) vt=00077B58\(sub_06580\)/000([0-9A-F]{5})', ln)
    if m:
        alloc.append((int(m.group(3), 16), m.group(4)))
# map vtable -> (size, line)
sz_by_vt = {}
for i, (size, vt) in enumerate(alloc):
    sz_by_vt[vt] = size

out = []
out.append('| id | EVENT_* name | achievement class | vtable | sizeof | creator RVA | slot-4 handler RVA | #fields | wire bytes |')
out.append('|---:|---|---|---|---:|---|---|---:|---:|')
for eid in sorted(desc):
    d = desc[eid]
    # find class by EVENT_ name: heuristic mapping via known list
    c = rtti.get(EVENT_CLASS.get(eid, ''))
    if c:
        vt = c['vt']
        sz = sz_by_vt.get(vt)
        creators = ', '.join(c['creators'][:3])
        h = c['slot4'] or ''
    else:
        vt = sz = creators = h = ''
    wb = sum(int(f[7]) for f in d['fields'])
    out.append('| %d | %s | %s | %s | %s | %s | %s | %d | %d |' % (
        eid, d['evname'], c['name'] if c else '?', vt or '?',
        ('0x%x' % sz) if sz else '?', creators, h, d['n'], wb))

out.append('')
out.append('## Field tables')
for eid in sorted(desc):
    d = desc[eid]
    out.append('')
    out.append('### id %d - %s (%d fields)' % (eid, d['evname'], d['n']))
    out.append('| # | wire field name | type | wire size | wire offset | object offset | A | B |')
    out.append('|---:|---|---|---:|---:|---:|---:|---:|')
    w = 0
    for f in d['fields']:
        idx, name, tnum, tname, a, obj, obj2, wsize, b, woff = f
        out.append('| %s | %s | %s | %d | %s | %s (+%s for length) | %s | %s |' % (
            idx, name, tname, int(wsize), woff, obj, obj2, a, b))
        w += int(wsize)

open(os.path.join(HERE, 'event_parse_table.md'), 'w', encoding='utf-8').write('\n'.join(out) + '\n')
print('wrote event_parse_table.md, %d ids, %d lines' % (len(desc), len(out)))
