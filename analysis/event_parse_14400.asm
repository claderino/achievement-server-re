; (unnamed)  sub_14400  module=ParseAchievementEvent.cpp  (ends before sub_154E0)
  14400   push     rbp                                           
  14402   mov      rbp, rsp                                      
  14405   sub      rsp, 0x30                                     
  14409   mov      dword ptr [rbp - 0x20], 0x19                  
  14410   mov      byte ptr [rbp - 0xe], 1                       
  14414   mov      eax, 0x3e9                                    
  14419   mov      word ptr [rbp - 0x10], ax                     
  1441D   mov      rax, qword ptr [rbp - 0x20]                   
  14421   mov      dword ptr [rbp - 0x20], 1                     
  14428   mov      qword ptr [rip + 0xb25a9], rax                   ; data_000C69D8 = 25
  1442F   mov      rax, qword ptr [rbp - 0x10]                   
  14433   mov      byte ptr [rbp - 0xe], 1                       
  14437   mov      qword ptr [rip + 0xb25aa], rax                   ; data_000C69E8 = 33620969
  1443E   lea      rax, [rip + 0x4a74b]                             ; rdata_0005EB90
  14445   lea      rcx, [rip + 0x4a424]                             ; rdata_0005E870
  1444C   mov      qword ptr [rbp - 0x30], rax                   
  14450   lea      rax, [rip + 0x902a9]                             ; data_000A4700
  14457   lea      rdx, [rip + 0x900c2]                             ; data_000A4520
  1445E   mov      qword ptr [rbp - 0x28], rax                   
  14462   lea      rax, [rip + 0x767b7]                             ; L"EVENT_KILLNPC"
  14469   lea      r8, [rip + 0x76788]                              ; L"EVENT_KILLBOSSNPC"
  14470   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14474   mov      qword ptr [rbp - 0x18], rax                   
  14478   mov      eax, 0x3ea                                    
  1447D   mov      qword ptr [rip + 0xb2544], rcx                   ; data_000C69C8
  14484   movaps   xmmword ptr [rip + 0xb2565], xmm0                ; data_000C69F0
  1448B   movups   xmm1, xmmword ptr [rbp - 0x20]                
  1448F   mov      word ptr [rbp - 0x10], ax                     
  14493   mov      dword ptr [rbp - 0x20], 0xa                   
  1449A   mov      eax, 0x3eb                                    
  1449F   movaps   xmmword ptr [rip + 0xb255a], xmm1                ; data_000C6A00 = 1
  144A6   movsd    xmm0, qword ptr [rbp - 0x10]                  
  144AB   mov      word ptr [rbp - 0x10], ax                     
  144AF   mov      rax, qword ptr [rbp - 0x20]                   
  144B3   mov      byte ptr [rbp - 0xe], 1                       
  144B7   movsd    qword ptr [rip + 0xb2551], xmm0                  ; data_000C6A10 = 33620970
  144BF   mov      qword ptr [rip + 0xb2562], rax                   ; data_000C6A28 = 10
  144C6   mov      rax, qword ptr [rbp - 0x10]                   
  144CA   mov      dword ptr [rbp - 0x20], 0x24                  
  144D1   mov      qword ptr [rip + 0xb2560], rax                   ; data_000C6A38 = 33620971
  144D8   mov      byte ptr [rbp - 0xe], 1                       
  144DC   lea      rax, [rip + 0x4a80d]                             ; rdata_0005ECF0
  144E3   mov      qword ptr [rbp - 0x30], rax                   
  144E7   lea      rax, [rip + 0x905d2]                             ; data_000A4AC0
  144EE   mov      qword ptr [rip + 0xb24db], rdx                   ; data_000C69D0
  144F5   mov      qword ptr [rbp - 0x28], rax                   
  144F9   lea      rax, [rip + 0x76760]                             ; L"EVENT_EQUIPITEM"
  14500   mov      qword ptr [rip + 0xb24d9], r8                    ; data_000C69E0
  14507   movups   xmm0, xmmword ptr [rbp - 0x30]                
  1450B   mov      qword ptr [rbp - 0x18], rax                   
  1450F   mov      eax, 0x3ec                                    
  14514   lea      rcx, [rip + 0x4a695]                             ; rdata_0005EBB0
  1451B   movaps   xmmword ptr [rip + 0xb251e], xmm0                ; data_000C6A40
  14522   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14526   mov      word ptr [rbp - 0x10], ax                     
  1452A   mov      eax, 0x3ed                                    
  1452F   mov      dword ptr [rbp - 0x20], 1                     
  14536   movaps   xmmword ptr [rip + 0xb2513], xmm1                ; data_000C6A50 = 36
  1453D   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14542   mov      word ptr [rbp - 0x10], ax                     
  14546   mov      rax, qword ptr [rbp - 0x20]                   
  1454A   lea      rdx, [rip + 0x9038f]                             ; data_000A48E0
  14551   movsd    qword ptr [rip + 0xb2507], xmm0                  ; data_000C6A60 = 33620972
  14559   mov      qword ptr [rip + 0xb2518], rax                   ; data_000C6A78 = 1
  14560   lea      r8, [rip + 0x766d9]                              ; L"EVENT_KILLPC"
  14567   mov      byte ptr [rbp - 0xe], 1                       
  1456B   mov      rax, qword ptr [rbp - 0x10]                   
  1456F   mov      qword ptr [rip + 0xb24a2], rcx                   ; data_000C6A18
  14576   mov      qword ptr [rip + 0xb24a3], rdx                   ; data_000C6A20
  1457D   mov      qword ptr [rip + 0xb2504], rax                   ; data_000C6A88 = 33620973
  14584   lea      rax, [rip + 0x4ac05]                             ; rdata_0005F190
  1458B   mov      qword ptr [rip + 0xb249e], r8                    ; data_000C6A30
  14592   mov      qword ptr [rbp - 0x30], rax                   
  14596   lea      rax, [rip + 0x908e3]                             ; data_000A4E80
  1459D   lea      rcx, [rip + 0x4abcc]                             ; rdata_0005F170
  145A4   mov      qword ptr [rbp - 0x28], rax                   
  145A8   lea      rdx, [rip + 0x906f1]                             ; data_000A4CA0
  145AF   lea      r8, [rip + 0x766ca]                              ; L"EVENT_USEGROCERY"
  145B6   lea      rax, [rip + 0x766eb]                             ; L"EVENT_EXPANDINVENTORY"
  145BD   mov      qword ptr [rip + 0xb24a4], rcx                   ; data_000C6A68
  145C4   mov      dword ptr [rbp - 0x20], 3                     
  145CB   mov      qword ptr [rip + 0xb249e], rdx                   ; data_000C6A70
  145D2   mov      qword ptr [rip + 0xb24a7], r8                    ; data_000C6A80
  145D9   mov      qword ptr [rbp - 0x18], rax                   
  145DD   movups   xmm1, xmmword ptr [rbp - 0x20]                
  145E1   movups   xmm0, xmmword ptr [rbp - 0x30]                
  145E5   mov      byte ptr [rbp - 0xe], 1                       
  145E9   mov      dword ptr [rbp - 0x20], 1                     
  145F0   mov      eax, 0x3ee                                    
  145F5   lea      rcx, [rip + 0x4abf4]                             ; rdata_0005F1F0
  145FC   mov      word ptr [rbp - 0x10], ax                     
  14600   mov      eax, 0x3ef                                    
  14605   lea      rdx, [rip + 0x90a54]                             ; data_000A5060
  1460C   movaps   xmmword ptr [rip + 0xb247d], xmm0                ; data_000C6A90
  14613   movaps   xmmword ptr [rip + 0xb2486], xmm1                ; data_000C6AA0 = 3
  1461A   movsd    xmm0, qword ptr [rbp - 0x10]                  
  1461F   mov      word ptr [rbp - 0x10], ax                     
  14623   mov      rax, qword ptr [rbp - 0x20]                   
  14627   mov      byte ptr [rbp - 0xe], 1                       
  1462B   movsd    qword ptr [rip + 0xb247d], xmm0                  ; data_000C6AB0 = 33620974
  14633   mov      qword ptr [rip + 0xb248e], rax                   ; data_000C6AC8 = 1
  1463A   mov      rax, qword ptr [rbp - 0x10]                   
  1463E   mov      dword ptr [rbp - 0x20], 2                     
  14645   mov      qword ptr [rip + 0xb248c], rax                   ; data_000C6AD8 = 33620975
  1464C   mov      byte ptr [rbp - 0xe], 1                       
  14650   lea      rax, [rip + 0x4abb9]                             ; rdata_0005F210
  14657   mov      qword ptr [rbp - 0x30], rax                   
  1465B   lea      rax, [rip + 0x90bde]                             ; data_000A5240
  14662   lea      r8, [rip + 0x7666f]                              ; L"EVENT_QUESTACQUIRE"
  14669   mov      qword ptr [rbp - 0x28], rax                   
  1466D   lea      rax, [rip + 0x7668c]                             ; L"EVENT_QUESTPROGRESS"
  14674   mov      qword ptr [rip + 0xb243d], rcx                   ; data_000C6AB8
  1467B   movups   xmm0, xmmword ptr [rbp - 0x30]                
  1467F   mov      qword ptr [rbp - 0x18], rax                   
  14683   mov      eax, 0x3f0                                    
  14688   mov      qword ptr [rip + 0xb2431], rdx                   ; data_000C6AC0
  1468F   movaps   xmmword ptr [rip + 0xb244a], xmm0                ; data_000C6AE0
  14696   movups   xmm1, xmmword ptr [rbp - 0x20]                
  1469A   mov      word ptr [rbp - 0x10], ax                     
  1469E   mov      dword ptr [rbp - 0x20], 1                     
  146A5   mov      eax, 0x3f1                                    
  146AA   movaps   xmmword ptr [rip + 0xb243f], xmm1                ; data_000C6AF0 = 2
  146B1   movsd    xmm0, qword ptr [rbp - 0x10]                  
  146B6   mov      word ptr [rbp - 0x10], ax                     
  146BA   mov      rax, qword ptr [rbp - 0x20]                   
  146BE   mov      byte ptr [rbp - 0xe], 1                       
  146C2   movsd    qword ptr [rip + 0xb2436], xmm0                  ; data_000C6B00 = 33620976
  146CA   mov      qword ptr [rip + 0xb2447], rax                   ; data_000C6B18 = 1
  146D1   mov      rax, qword ptr [rbp - 0x10]                   
  146D5   mov      dword ptr [rbp - 0x20], 1                     
  146DC   mov      qword ptr [rip + 0xb2445], rax                   ; data_000C6B28 = 33620977
  146E3   lea      rax, [rip + 0x4ab86]                             ; rdata_0005F270
  146EA   mov      qword ptr [rip + 0xb23df], r8                    ; data_000C6AD0
  146F1   mov      qword ptr [rbp - 0x30], rax                   
  146F5   lea      rax, [rip + 0x90f04]                             ; data_000A5600
  146FC   lea      rcx, [rip + 0x4ab4d]                             ; rdata_0005F250
  14703   mov      qword ptr [rbp - 0x28], rax                   
  14707   lea      rax, [rip + 0x76642]                             ; L"EVENT_QUESTDISPOSE"
  1470E   lea      rdx, [rip + 0x90d0b]                             ; data_000A5420
  14715   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14719   mov      qword ptr [rbp - 0x18], rax                   
  1471D   mov      eax, 0x3f2                                    
  14722   lea      r8, [rip + 0x765ff]                              ; L"EVENT_QUESTCOMPLETE"
  14729   movaps   xmmword ptr [rip + 0xb2400], xmm0                ; data_000C6B30
  14730   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14734   mov      word ptr [rbp - 0x10], ax                     
  14738   mov      eax, 0x3f3                                    
  1473D   mov      byte ptr [rbp - 0xe], 1                       
  14741   movaps   xmmword ptr [rip + 0xb23f8], xmm1                ; data_000C6B40 = 1
  14748   movsd    xmm0, qword ptr [rbp - 0x10]                  
  1474D   mov      dword ptr [rbp - 0x20], 6                     
  14754   mov      word ptr [rbp - 0x10], ax                     
  14758   mov      rax, qword ptr [rbp - 0x20]                   
  1475C   movsd    qword ptr [rip + 0xb23ec], xmm0                  ; data_000C6B50 = 33620978
  14764   mov      qword ptr [rip + 0xb239d], rcx                   ; data_000C6B08
  1476B   mov      qword ptr [rip + 0xb239e], rdx                   ; data_000C6B10
  14772   mov      qword ptr [rip + 0xb23a7], r8                    ; data_000C6B20
  14779   lea      rcx, [rip + 0x4ab10]                             ; rdata_0005F290
  14780   lea      rdx, [rip + 0x91059]                             ; data_000A57E0
  14787   lea      r8, [rip + 0x765ea]                              ; L"EVENT_USESKILLTONPC"
  1478E   mov      qword ptr [rip + 0xb23d3], rax                   ; data_000C6B68 = 6
  14795   mov      byte ptr [rbp - 0xe], 1                       
  14799   mov      qword ptr [rip + 0xb23b8], rcx                   ; data_000C6B58
  147A0   mov      qword ptr [rip + 0xb23b9], rdx                   ; data_000C6B60
  147A7   mov      qword ptr [rip + 0xb23c2], r8                    ; data_000C6B70
  147AE   mov      rax, qword ptr [rbp - 0x10]                   
  147B2   mov      dword ptr [rbp - 0x20], 0xd                   
  147B9   mov      byte ptr [rbp - 0xe], 1                       
  147BD   mov      qword ptr [rip + 0xb23b4], rax                   ; data_000C6B78 = 33620979
  147C4   lea      rax, [rip + 0x4ab85]                             ; rdata_0005F350
  147CB   lea      rcx, [rip + 0x4ad1e]                             ; rdata_0005F4F0
  147D2   mov      qword ptr [rbp - 0x30], rax                   
  147D6   lea      rax, [rip + 0x911e3]                             ; data_000A59C0
  147DD   lea      rdx, [rip + 0x913bc]                             ; data_000A5BA0
  147E4   mov      qword ptr [rbp - 0x28], rax                   
  147E8   lea      rax, [rip + 0x765b1]                             ; L"EVENT_DEFENDNPCSKILL"
  147EF   lea      r8, [rip + 0x765da]                              ; L"EVENT_INCREMENTREGISTERFROMCLIENT"
  147F6   movups   xmm0, xmmword ptr [rbp - 0x30]                
  147FA   mov      qword ptr [rbp - 0x18], rax                   
  147FE   mov      eax, 0x3f4                                    
  14803   mov      qword ptr [rip + 0xb239e], rcx                   ; data_000C6BA8
  1480A   movaps   xmmword ptr [rip + 0xb236f], xmm0                ; data_000C6B80
  14811   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14815   mov      word ptr [rbp - 0x10], ax                     
  14819   mov      dword ptr [rbp - 0x20], 2                     
  14820   mov      eax, 0x3f5                                    
  14825   movaps   xmmword ptr [rip + 0xb2364], xmm1                ; data_000C6B90 = 13
  1482C   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14831   mov      word ptr [rbp - 0x10], ax                     
  14835   mov      rax, qword ptr [rbp - 0x20]                   
  14839   mov      byte ptr [rbp - 0xe], 1                       
  1483D   movsd    qword ptr [rip + 0xb235b], xmm0                  ; data_000C6BA0 = 33620980
  14845   mov      qword ptr [rip + 0xb236c], rax                   ; data_000C6BB8 = 2
  1484C   mov      rax, qword ptr [rbp - 0x10]                   
  14850   mov      dword ptr [rbp - 0x20], 2                     
  14857   mov      qword ptr [rip + 0xb236a], rax                   ; data_000C6BC8 = 33620981
  1485E   mov      byte ptr [rbp - 0xe], 1                       
  14862   lea      rax, [rip + 0x4acc7]                             ; rdata_0005F530
  14869   mov      qword ptr [rbp - 0x30], rax                   
  1486D   lea      rax, [rip + 0x9150c]                             ; data_000A5D80
  14874   mov      qword ptr [rip + 0xb2335], rdx                   ; data_000C6BB0
  1487B   mov      qword ptr [rbp - 0x28], rax                   
  1487F   lea      rax, [rip + 0x7659a]                             ; L"EVENT_COMPLETEREQUESTFROMCLIENT"
  14886   lea      rcx, [rip + 0x4ace3]                             ; rdata_0005F570
  1488D   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14891   mov      qword ptr [rbp - 0x18], rax                   
  14895   mov      eax, 0x3f6                                    
  1489A   lea      rdx, [rip + 0x916bf]                             ; data_000A5F60
  148A1   movaps   xmmword ptr [rip + 0xb2328], xmm0                ; data_000C6BD0
  148A8   movups   xmm1, xmmword ptr [rbp - 0x20]                
  148AC   mov      word ptr [rbp - 0x10], ax                     
  148B0   mov      dword ptr [rbp - 0x20], 4                     
  148B7   mov      eax, 0x3f7                                    
  148BC   movaps   xmmword ptr [rip + 0xb231d], xmm1                ; data_000C6BE0 = 2
  148C3   movsd    xmm0, qword ptr [rbp - 0x10]                  
  148C8   mov      word ptr [rbp - 0x10], ax                     
  148CC   mov      rax, qword ptr [rbp - 0x20]                   
  148D0   mov      byte ptr [rbp - 0xe], 1                       
  148D4   movsd    qword ptr [rip + 0xb2314], xmm0                  ; data_000C6BF0 = 33620982
  148DC   mov      qword ptr [rip + 0xb2325], rax                   ; data_000C6C08 = 4
  148E3   mov      rax, qword ptr [rbp - 0x10]                   
  148E7   mov      dword ptr [rbp - 0x20], 1                     
  148EE   mov      qword ptr [rip + 0xb2323], rax                   ; data_000C6C18 = 33620983
  148F5   lea      rax, [rip + 0x4acf4]                             ; rdata_0005F5F0
  148FC   mov      qword ptr [rip + 0xb22bd], r8                    ; data_000C6BC0
  14903   mov      qword ptr [rbp - 0x30], rax                   
  14907   lea      rax, [rip + 0x91832]                             ; data_000A6140
  1490E   mov      byte ptr [rbp - 0xe], 1                       
  14912   mov      qword ptr [rbp - 0x28], rax                   
  14916   lea      rax, [rip + 0x76563]                             ; L"EVENT_PCEXHAUSTION"
  1491D   lea      r8, [rip + 0x7653c]                              ; L"EVENT_PCLEVELUP"
  14924   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14928   mov      qword ptr [rbp - 0x18], rax                   
  1492C   mov      eax, 0x3f8                                    
  14931   mov      qword ptr [rip + 0xb22c0], rcx                   ; data_000C6BF8
  14938   movaps   xmmword ptr [rip + 0xb22e1], xmm0                ; data_000C6C20
  1493F   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14943   mov      word ptr [rbp - 0x10], ax                     
  14947   mov      qword ptr [rip + 0xb22b2], rdx                   ; data_000C6C00
  1494E   mov      qword ptr [rip + 0xb22bb], r8                    ; data_000C6C10
  14955   movaps   xmmword ptr [rip + 0xb22d4], xmm1                ; data_000C6C30 = 1
  1495C   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14961   movsd    qword ptr [rip + 0xb22d7], xmm0                  ; data_000C6C40 = 33620984
  14969   lea      rcx, [rip + 0x4aca0]                             ; rdata_0005F610
  14970   lea      rdx, [rip + 0x919a9]                             ; data_000A6320
  14977   mov      dword ptr [rbp - 0x20], 2                     
  1497E   mov      byte ptr [rbp - 0xe], 1                       
  14982   mov      eax, 0x3f9                                    
  14987   mov      qword ptr [rip + 0xb22ba], rcx                   ; data_000C6C48
  1498E   mov      word ptr [rbp - 0x10], ax                     
  14992   mov      rax, qword ptr [rbp - 0x20]                   
  14996   mov      dword ptr [rbp - 0x20], 6                     
  1499D   mov      qword ptr [rip + 0xb22b4], rax                   ; data_000C6C58 = 2
  149A4   mov      rax, qword ptr [rbp - 0x10]                   
  149A8   mov      byte ptr [rbp - 0xe], 1                       
  149AC   mov      qword ptr [rip + 0xb22b5], rax                   ; data_000C6C68 = 33620985
  149B3   mov      eax, 0x3fb                                    
  149B8   mov      qword ptr [rip + 0xb2291], rdx                   ; data_000C6C50
  149BF   mov      word ptr [rbp - 0x10], ax                     
  149C3   mov      rax, qword ptr [rbp - 0x20]                   
  149C7   mov      dword ptr [rbp - 0x20], 0x17                  
  149CE   mov      qword ptr [rip + 0xb22d3], rax                   ; data_000C6CA8 = 6
  149D5   mov      rax, qword ptr [rbp - 0x10]                   
  149D9   mov      byte ptr [rbp - 0xe], 1                       
  149DD   mov      qword ptr [rip + 0xb22d4], rax                   ; data_000C6CB8 = 33620987
  149E4   lea      rax, [rip + 0x4ad25]                             ; rdata_0005F710
  149EB   lea      r8, [rip + 0x764b6]                              ; L"EVENT_PCDEAD"
  149F2   mov      qword ptr [rbp - 0x30], rax                   
  149F6   lea      rax, [rip + 0x91ce3]                             ; data_000A66E0
  149FD   mov      qword ptr [rip + 0xb225c], r8                    ; data_000C6C60
  14A04   mov      qword ptr [rbp - 0x28], rax                   
  14A08   lea      rax, [rip + 0x764f1]                             ; L"EVENT_DETACHPOSTATTACHMENT"
  14A0F   lea      rcx, [rip + 0x4ac3a]                             ; rdata_0005F650
  14A16   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14A1A   mov      qword ptr [rbp - 0x18], rax                   
  14A1E   mov      eax, 0x3fc                                    
  14A23   lea      rdx, [rip + 0x91ad6]                             ; data_000A6500
  14A2A   movaps   xmmword ptr [rip + 0xb228f], xmm0                ; data_000C6CC0
  14A31   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14A35   mov      word ptr [rbp - 0x10], ax                     
  14A39   mov      dword ptr [rbp - 0x20], 1                     
  14A40   mov      eax, 0x3fd                                    
  14A45   movaps   xmmword ptr [rip + 0xb2284], xmm1                ; data_000C6CD0 = 23
  14A4C   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14A51   mov      word ptr [rbp - 0x10], ax                     
  14A55   mov      rax, qword ptr [rbp - 0x20]                   
  14A59   mov      byte ptr [rbp - 0xe], 1                       
  14A5D   movsd    qword ptr [rip + 0xb227b], xmm0                  ; data_000C6CE0 = 33620988
  14A65   mov      qword ptr [rip + 0xb228c], rax                   ; data_000C6CF8 = 1
  14A6C   mov      rax, qword ptr [rbp - 0x10]                   
  14A70   mov      dword ptr [rbp - 0x20], 2                     
  14A77   mov      qword ptr [rip + 0xb228a], rax                   ; data_000C6D08 = 33620989
  14A7E   lea      rax, [rip + 0x4af8b]                             ; rdata_0005FA10
  14A85   lea      r8, [rip + 0x7643c]                              ; L"EVENT_EXCHANGEFACTIONSCORE"
  14A8C   mov      qword ptr [rbp - 0x30], rax                   
  14A90   lea      rax, [rip + 0x92009]                             ; data_000A6AA0
  14A97   mov      qword ptr [rip + 0xb21fa], rcx                   ; data_000C6C98
  14A9E   mov      qword ptr [rbp - 0x28], rax                   
  14AA2   lea      rax, [rip + 0x764af]                             ; L"EVENT_MANIPULATEENV2"
  14AA9   mov      qword ptr [rip + 0xb21f0], rdx                   ; data_000C6CA0
  14AB0   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14AB4   mov      qword ptr [rbp - 0x18], rax                   
  14AB8   mov      eax, 0x3fe                                    
  14ABD   lea      rcx, [rip + 0x4af2c]                             ; rdata_0005F9F0
  14AC4   movaps   xmmword ptr [rip + 0xb2245], xmm0                ; data_000C6D10
  14ACB   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14ACF   mov      word ptr [rbp - 0x10], ax                     
  14AD3   lea      rdx, [rip + 0x91de6]                             ; data_000A68C0
  14ADA   mov      qword ptr [rip + 0xb21cf], r8                    ; data_000C6CB0
  14AE1   movaps   xmmword ptr [rip + 0xb2238], xmm1                ; data_000C6D20 = 2
  14AE8   lea      r8, [rip + 0x76449]                              ; L"EVENT_TELEPORT"
  14AEF   mov      byte ptr [rbp - 0xe], 1                       
  14AF3   mov      eax, 0x3ff                                    
  14AF8   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14AFD   mov      qword ptr [rip + 0xb21e4], rcx                   ; data_000C6CE8
  14B04   mov      qword ptr [rip + 0xb21e5], rdx                   ; data_000C6CF0
  14B0B   lea      rcx, [rip + 0x4af3e]                             ; rdata_0005FA50
  14B12   movsd    qword ptr [rip + 0xb2216], xmm0                  ; data_000C6D30 = 33620990
  14B1A   lea      rdx, [rip + 0x9215f]                             ; data_000A6C80
  14B21   mov      qword ptr [rip + 0xb21d8], r8                    ; data_000C6D00
  14B28   mov      dword ptr [rbp - 0x20], 4                     
  14B2F   mov      word ptr [rbp - 0x10], ax                     
  14B33   mov      rax, qword ptr [rbp - 0x20]                   
  14B37   lea      r8, [rip + 0x7644a]                              ; L"EVENT_DUELRESULT"
  14B3E   mov      byte ptr [rbp - 0xe], 1                       
  14B42   mov      qword ptr [rip + 0xb21ef], rcx                   ; data_000C6D38
  14B49   mov      qword ptr [rip + 0xb21f0], rdx                   ; data_000C6D40
  14B50   mov      qword ptr [rip + 0xb21f1], rax                   ; data_000C6D48 = 4
  14B57   mov      rax, qword ptr [rbp - 0x10]                   
  14B5B   mov      dword ptr [rbp - 0x20], 2                     
  14B62   mov      qword ptr [rip + 0xb21ef], rax                   ; data_000C6D58 = 33620991
  14B69   mov      byte ptr [rbp - 0xe], 1                       
  14B6D   lea      rax, [rip + 0x4af5c]                             ; rdata_0005FAD0
  14B74   mov      qword ptr [rbp - 0x30], rax                   
  14B78   lea      rax, [rip + 0x922e1]                             ; data_000A6E60
  14B7F   mov      qword ptr [rip + 0xb21ca], r8                    ; data_000C6D50
  14B86   mov      qword ptr [rbp - 0x28], rax                   
  14B8A   lea      rax, [rip + 0x7641f]                             ; L"EVENT_HELPRESTORATION"
  14B91   lea      rcx, [rip + 0x4af78]                             ; rdata_0005FB10
  14B98   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14B9C   mov      qword ptr [rbp - 0x18], rax                   
  14BA0   mov      eax, 0x400                                    
  14BA5   lea      rdx, [rip + 0x92494]                             ; data_000A7040
  14BAC   movaps   xmmword ptr [rip + 0xb21ad], xmm0                ; data_000C6D60
  14BB3   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14BB7   mov      word ptr [rbp - 0x10], ax                     
  14BBB   mov      dword ptr [rbp - 0x20], 2                     
  14BC2   mov      eax, 0x401                                    
  14BC7   movaps   xmmword ptr [rip + 0xb21a2], xmm1                ; data_000C6D70 = 2
  14BCE   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14BD3   mov      word ptr [rbp - 0x10], ax                     
  14BD7   mov      rax, qword ptr [rbp - 0x20]                   
  14BDB   mov      byte ptr [rbp - 0xe], 1                       
  14BDF   movsd    qword ptr [rip + 0xb2199], xmm0                  ; data_000C6D80 = 33620992
  14BE7   mov      qword ptr [rip + 0xb21aa], rax                   ; data_000C6D98 = 2
  14BEE   mov      rax, qword ptr [rbp - 0x10]                   
  14BF2   mov      dword ptr [rbp - 0x20], 2                     
  14BF9   mov      qword ptr [rip + 0xb21a8], rax                   ; data_000C6DA8 = 33620993
  14C00   mov      byte ptr [rbp - 0xe], 1                       
  14C04   lea      rax, [rip + 0x4af45]                             ; rdata_0005FB50
  14C0B   mov      qword ptr [rbp - 0x30], rax                   
  14C0F   lea      rax, [rip + 0x9260a]                             ; data_000A7220
  14C16   lea      r8, [rip + 0x763c3]                              ; L"EVENT_HELPRESURRECT"
  14C1D   mov      qword ptr [rbp - 0x28], rax                   
  14C21   lea      rax, [rip + 0x763e0]                             ; L"EVENT_GETCONTRIBUTIONSCORE"
  14C28   mov      qword ptr [rip + 0xb2159], rcx                   ; data_000C6D88
  14C2F   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14C33   mov      qword ptr [rbp - 0x18], rax                   
  14C37   mov      eax, 0x402                                    
  14C3C   lea      rcx, [rip + 0x4af4d]                             ; rdata_0005FB90
  14C43   movaps   xmmword ptr [rip + 0xb2166], xmm0                ; data_000C6DB0
  14C4A   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14C4E   mov      word ptr [rbp - 0x10], ax                     
  14C52   mov      dword ptr [rbp - 0x20], 2                     
  14C59   mov      eax, 0x403                                    
  14C5E   movaps   xmmword ptr [rip + 0xb215b], xmm1                ; data_000C6DC0 = 2
  14C65   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14C6A   mov      word ptr [rbp - 0x10], ax                     
  14C6E   mov      rax, qword ptr [rbp - 0x20]                   
  14C72   mov      byte ptr [rbp - 0xe], 1                       
  14C76   movsd    qword ptr [rip + 0xb2152], xmm0                  ; data_000C6DD0 = 33620994
  14C7E   mov      qword ptr [rip + 0xb2163], rax                   ; data_000C6DE8 = 2
  14C85   mov      rax, qword ptr [rbp - 0x10]                   
  14C89   mov      dword ptr [rbp - 0x20], 2                     
  14C90   mov      qword ptr [rip + 0xb2161], rax                   ; data_000C6DF8 = 33620995
  14C97   lea      rax, [rip + 0x4af32]                             ; rdata_0005FBD0
  14C9E   mov      qword ptr [rip + 0xb20eb], rdx                   ; data_000C6D90
  14CA5   mov      qword ptr [rbp - 0x30], rax                   
  14CA9   lea      rax, [rip + 0x92930]                             ; data_000A75E0
  14CB0   mov      qword ptr [rip + 0xb20e9], r8                    ; data_000C6DA0
  14CB7   mov      qword ptr [rbp - 0x28], rax                   
  14CBB   lea      rax, [rip + 0x763be]                             ; L"EVENT_PARTYBATTLERESULT"
  14CC2   mov      byte ptr [rbp - 0xe], 1                       
  14CC6   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14CCA   mov      qword ptr [rbp - 0x18], rax                   
  14CCE   mov      eax, 0x404                                    
  14CD3   lea      rdx, [rip + 0x92726]                             ; data_000A7400
  14CDA   movaps   xmmword ptr [rip + 0xb211f], xmm0                ; data_000C6E00
  14CE1   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14CE5   mov      word ptr [rbp - 0x10], ax                     
  14CE9   lea      r8, [rip + 0x76350]                              ; L"EVENT_GIVEFACTIONSCORETOREFINER"
  14CF0   mov      qword ptr [rip + 0xb20e1], rcx                   ; data_000C6DD8
  14CF7   movaps   xmmword ptr [rip + 0xb2112], xmm1                ; data_000C6E10 = 2
  14CFE   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14D03   movsd    qword ptr [rip + 0xb2115], xmm0                  ; data_000C6E20 = 33620996
  14D0B   mov      qword ptr [rip + 0xb20ce], rdx                   ; data_000C6DE0
  14D12   lea      rcx, [rip + 0x4aef7]                             ; rdata_0005FC10
  14D19   mov      qword ptr [rip + 0xb20d0], r8                    ; data_000C6DF0
  14D20   mov      dword ptr [rbp - 0x20], 1                     
  14D27   mov      byte ptr [rbp - 0xe], 1                       
  14D2B   mov      eax, 0x405                                    
  14D30   mov      word ptr [rbp - 0x10], ax                     
  14D34   mov      rax, qword ptr [rbp - 0x20]                   
  14D38   mov      dword ptr [rbp - 0x20], 1                     
  14D3F   mov      qword ptr [rip + 0xb20f2], rax                   ; data_000C6E38 = 1
  14D46   mov      rax, qword ptr [rbp - 0x10]                   
  14D4A   mov      byte ptr [rbp - 0xe], 1                       
  14D4E   mov      qword ptr [rip + 0xb20f3], rax                   ; data_000C6E48 = 33620997
  14D55   lea      rax, [rip + 0x4aed4]                             ; rdata_0005FC30
  14D5C   lea      rdx, [rip + 0x92a5d]                             ; data_000A77C0
  14D63   mov      qword ptr [rbp - 0x30], rax                   
  14D67   lea      rax, [rip + 0x92c32]                             ; data_000A79A0
  14D6E   lea      r8, [rip + 0x7633b]                              ; L"EVENT_DUELBOTCHALLENGEATTRACTIONRESULT"
  14D75   mov      qword ptr [rbp - 0x28], rax                   
  14D79   lea      rax, [rip + 0x76380]                             ; L"EVENT_GETFIELDPLAYPOINT"
  14D80   mov      qword ptr [rip + 0xb20a1], rcx                   ; data_000C6E28
  14D87   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14D8B   mov      qword ptr [rbp - 0x18], rax                   
  14D8F   mov      eax, 0x406                                    
  14D94   mov      qword ptr [rip + 0xb2095], rdx                   ; data_000C6E30
  14D9B   movaps   xmmword ptr [rip + 0xb20ae], xmm0                ; data_000C6E50
  14DA2   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14DA6   mov      word ptr [rbp - 0x10], ax                     
  14DAA   mov      dword ptr [rbp - 0x20], 1                     
  14DB1   mov      eax, 0x407                                    
  14DB6   movaps   xmmword ptr [rip + 0xb20a3], xmm1                ; data_000C6E60 = 1
  14DBD   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14DC2   mov      word ptr [rbp - 0x10], ax                     
  14DC6   mov      rax, qword ptr [rbp - 0x20]                   
  14DCA   mov      byte ptr [rbp - 0xe], 1                       
  14DCE   movsd    qword ptr [rip + 0xb209a], xmm0                  ; data_000C6E70 = 33620998
  14DD6   mov      qword ptr [rip + 0xb20ab], rax                   ; data_000C6E88 = 1
  14DDD   mov      rax, qword ptr [rbp - 0x10]                   
  14DE1   mov      dword ptr [rbp - 0x20], 6                     
  14DE8   mov      qword ptr [rip + 0xb20a9], rax                   ; data_000C6E98 = 33620999
  14DEF   mov      byte ptr [rbp - 0xe], 1                       
  14DF3   lea      rax, [rip + 0x4ae76]                             ; rdata_0005FC70
  14DFA   mov      qword ptr [rbp - 0x30], rax                   
  14DFE   lea      rax, [rip + 0x92f5b]                             ; data_000A7D60
  14E05   mov      qword ptr [rip + 0xb2034], r8                    ; data_000C6E40
  14E0C   mov      qword ptr [rbp - 0x28], rax                   
  14E10   lea      rax, [rip + 0x76361]                             ; L"EVENT_GROWTHITEM"
  14E17   lea      rcx, [rip + 0x4ae32]                             ; rdata_0005FC50
  14E1E   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14E22   mov      qword ptr [rbp - 0x18], rax                   
  14E26   mov      eax, 0x44c                                    
  14E2B   lea      rdx, [rip + 0x92d4e]                             ; data_000A7B80
  14E32   movaps   xmmword ptr [rip + 0xb2b07], xmm0                ; data_000C7940
  14E39   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14E3D   mov      word ptr [rbp - 0x10], ax                     
  14E41   mov      eax, 0x44d                                    
  14E46   mov      dword ptr [rbp - 0x20], 6                     
  14E4D   movaps   xmmword ptr [rip + 0xb2afc], xmm1                ; data_000C7950 = 6
  14E54   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14E59   mov      word ptr [rbp - 0x10], ax                     
  14E5D   mov      rax, qword ptr [rbp - 0x20]                   
  14E61   lea      r8, [rip + 0x762c8]                              ; L"EVENT_SKILLTRANINGSUBJECTCOMPLETE"
  14E68   movsd    qword ptr [rip + 0xb2af0], xmm0                  ; data_000C7960 = 33621068
  14E70   mov      qword ptr [rip + 0xb2b01], rax                   ; data_000C7978 = 6
  14E77   mov      byte ptr [rbp - 0xe], 1                       
  14E7B   mov      rax, qword ptr [rbp - 0x10]                   
  14E7F   mov      qword ptr [rip + 0xb2b02], rax                   ; data_000C7988 = 33621069
  14E86   lea      rax, [rip + 0x4af63]                             ; rdata_0005FDF0
  14E8D   mov      qword ptr [rip + 0xb1fe4], rcx                   ; data_000C6E78
  14E94   mov      qword ptr [rbp - 0x30], rax                   
  14E98   lea      rax, [rip + 0x93281]                             ; data_000A8120
  14E9F   mov      qword ptr [rip + 0xb1fda], rdx                   ; data_000C6E80
  14EA6   mov      qword ptr [rbp - 0x28], rax                   
  14EAA   lea      rax, [rip + 0x76317]                             ; L"EVENT_ATTACHEQUIPGEMPIECE"
  14EB1   mov      qword ptr [rip + 0xb1fd8], r8                    ; data_000C6E90
  14EB8   lea      rcx, [rip + 0x4ae71]                             ; rdata_0005FD30
  14EBF   lea      rdx, [rip + 0x9307a]                             ; data_000A7F40
  14EC6   lea      r8, [rip + 0x762d3]                              ; L"EVENT_AWAKENINGITEM"
  14ECD   mov      qword ptr [rbp - 0x18], rax                   
  14ED1   mov      dword ptr [rbp - 0x20], 5                     
  14ED8   mov      eax, 0x44e                                    
  14EDD   mov      qword ptr [rip + 0xb2a84], rcx                   ; data_000C7968
  14EE4   mov      qword ptr [rip + 0xb2a85], rdx                   ; data_000C7970
  14EEB   mov      qword ptr [rip + 0xb2a8e], r8                    ; data_000C7980
  14EF2   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14EF6   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14EFA   mov      word ptr [rbp - 0x10], ax                     
  14EFE   mov      byte ptr [rbp - 0xe], 1                       
  14F02   mov      dword ptr [rbp - 0x20], 0x15                  
  14F09   mov      eax, 0x44f                                    
  14F0E   lea      rcx, [rip + 0x4af7b]                             ; rdata_0005FE90
  14F15   lea      rdx, [rip + 0x933e4]                             ; data_000A8300
  14F1C   lea      r8, [rip + 0x762dd]                              ; L"EVENT_DECOMPOSEITEM"
  14F23   movaps   xmmword ptr [rip + 0xb2a66], xmm0                ; data_000C7990
  14F2A   movaps   xmmword ptr [rip + 0xb2a6f], xmm1                ; data_000C79A0 = 5
  14F31   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14F36   movsd    qword ptr [rip + 0xb2a72], xmm0                  ; data_000C79B0 = 33621070
  14F3E   mov      word ptr [rbp - 0x10], ax                     
  14F42   mov      rax, qword ptr [rbp - 0x20]                   
  14F46   mov      byte ptr [rbp - 0xe], 1                       
  14F4A   mov      qword ptr [rip + 0xb2a77], rax                   ; data_000C79C8 = 21
  14F51   mov      rax, qword ptr [rbp - 0x10]                   
  14F55   mov      dword ptr [rbp - 0x20], 2                     
  14F5C   mov      qword ptr [rip + 0xb2a75], rax                   ; data_000C79D8 = 33621071
  14F63   mov      byte ptr [rbp - 0xe], 1                       
  14F67   lea      rax, [rip + 0x4b1c2]                             ; rdata_00060130
  14F6E   mov      qword ptr [rbp - 0x30], rax                   
  14F72   lea      rax, [rip + 0x93567]                             ; data_000A84E0
  14F79   mov      qword ptr [rip + 0xb2a38], rcx                   ; data_000C79B8
  14F80   mov      qword ptr [rbp - 0x28], rax                   
  14F84   lea      rax, [rip + 0x7629d]                             ; L"EVENT_ATTACHGEMTOWEAPON"
  14F8B   mov      qword ptr [rip + 0xb2a2e], rdx                   ; data_000C79C0
  14F92   movups   xmm0, xmmword ptr [rbp - 0x30]                
  14F96   mov      qword ptr [rbp - 0x18], rax                   
  14F9A   mov      eax, 0x450                                    
  14F9F   mov      qword ptr [rip + 0xb2a2a], r8                    ; data_000C79D0
  14FA6   movaps   xmmword ptr [rip + 0xb2a33], xmm0                ; data_000C79E0
  14FAD   movups   xmm1, xmmword ptr [rbp - 0x20]                
  14FB1   mov      word ptr [rbp - 0x10], ax                     
  14FB5   mov      dword ptr [rbp - 0x20], 0x16                  
  14FBC   mov      eax, 0x451                                    
  14FC1   movaps   xmmword ptr [rip + 0xb2a28], xmm1                ; data_000C79F0 = 2
  14FC8   movsd    xmm0, qword ptr [rbp - 0x10]                  
  14FCD   mov      word ptr [rbp - 0x10], ax                     
  14FD1   mov      rax, qword ptr [rbp - 0x20]                   
  14FD5   mov      byte ptr [rbp - 0xe], 1                       
  14FD9   movsd    qword ptr [rip + 0xb2a1f], xmm0                  ; data_000C7A00 = 33621072
  14FE1   mov      qword ptr [rip + 0xb2a30], rax                   ; data_000C7A18 = 22
  14FE8   mov      rax, qword ptr [rbp - 0x10]                   
  14FEC   mov      dword ptr [rbp - 0x20], 1                     
  14FF3   mov      qword ptr [rip + 0xb2a2e], rax                   ; data_000C7A28 = 33621073
  14FFA   mov      byte ptr [rbp - 0xe], 1                       
  14FFE   lea      rax, [rip + 0x4b42b]                             ; rdata_00060430
  15005   mov      qword ptr [rbp - 0x30], rax                   
  15009   lea      rax, [rip + 0x93890]                             ; data_000A88A0
  15010   lea      rcx, [rip + 0x4b159]                             ; rdata_00060170
  15017   mov      qword ptr [rbp - 0x28], rax                   
  1501B   lea      rax, [rip + 0x7625e]                             ; L"EVENT_ZERODURABILITY"
  15022   lea      rdx, [rip + 0x93697]                             ; data_000A86C0
  15029   movups   xmm0, xmmword ptr [rbp - 0x30]                
  1502D   mov      qword ptr [rbp - 0x18], rax                   
  15031   mov      eax, 0x452                                    
  15036   lea      r8, [rip + 0x7621b]                              ; L"EVENT_TRANSFORMITEM"
  1503D   movaps   xmmword ptr [rip + 0xb29ec], xmm0                ; data_000C7A30
  15044   movups   xmm1, xmmword ptr [rbp - 0x20]                
  15048   mov      word ptr [rbp - 0x10], ax                     
  1504C   mov      eax, 0x453                                    
  15051   mov      dword ptr [rbp - 0x20], 3                     
  15058   movaps   xmmword ptr [rip + 0xb29e1], xmm1                ; data_000C7A40 = 1
  1505F   movsd    xmm0, qword ptr [rbp - 0x10]                  
  15064   mov      word ptr [rbp - 0x10], ax                     
  15068   mov      rax, qword ptr [rbp - 0x20]                   
  1506C   mov      qword ptr [rip + 0xb2995], rcx                   ; data_000C7A08
  15073   movsd    qword ptr [rip + 0xb29d5], xmm0                  ; data_000C7A50 = 33621074
  1507B   mov      qword ptr [rip + 0xb298e], rdx                   ; data_000C7A10
  15082   mov      qword ptr [rip + 0xb2997], r8                    ; data_000C7A20
  15089   lea      rcx, [rip + 0x4b3c0]                             ; rdata_00060450
  15090   lea      rdx, [rip + 0x939e9]                             ; data_000A8A80
  15097   lea      r8, [rip + 0x76212]                              ; L"EVENT_REPAIRITEM"
  1509E   mov      qword ptr [rip + 0xb29c3], rax                   ; data_000C7A68 = 3
  150A5   mov      byte ptr [rbp - 0xe], 1                       
  150A9   mov      rax, qword ptr [rbp - 0x10]                   
  150AD   mov      qword ptr [rip + 0xb29a4], rcx                   ; data_000C7A58
  150B4   mov      qword ptr [rip + 0xb29a5], rdx                   ; data_000C7A60
  150BB   mov      qword ptr [rip + 0xb29ae], r8                    ; data_000C7A70
  150C2   mov      qword ptr [rip + 0xb29af], rax                   ; data_000C7A78 = 33621075
  150C9   mov      dword ptr [rbp - 0x20], 5                     
  150D0   mov      byte ptr [rbp - 0xe], 1                       
  150D4   lea      rax, [rip + 0x4b3d5]                             ; rdata_000604B0
  150DB   lea      rcx, [rip + 0x4b46e]                             ; rdata_00060550
  150E2   lea      rdx, [rip + 0x93d57]                             ; data_000A8E40
  150E9   mov      qword ptr [rbp - 0x30], rax                   
  150ED   lea      rax, [rip + 0x93b6c]                             ; data_000A8C60
  150F4   lea      r8, [rip + 0x76215]                              ; L"EVENT_PCLOGIN"
  150FB   mov      qword ptr [rbp - 0x28], rax                   
  150FF   lea      rax, [rip + 0x761d2]                             ; L"EVENT_COMPLETETAKEREWARD"
  15106   mov      qword ptr [rip + 0xb95bb], rcx                   ; data_000CE6C8
  1510D   movups   xmm0, xmmword ptr [rbp - 0x30]                
  15111   mov      qword ptr [rbp - 0x18], rax                   
  15115   mov      eax, 0x454                                    
  1511A   mov      qword ptr [rip + 0xb95af], rdx                   ; data_000CE6D0
  15121   movaps   xmmword ptr [rip + 0xb2958], xmm0                ; data_000C7A80
  15128   movups   xmm1, xmmword ptr [rbp - 0x20]                
  1512C   mov      word ptr [rbp - 0x10], ax                     
  15130   mov      dword ptr [rbp - 0x20], 0xf                   
  15137   mov      eax, 0x709                                    
  1513C   movaps   xmmword ptr [rip + 0xb294d], xmm1                ; data_000C7A90 = 5
  15143   movsd    xmm0, qword ptr [rbp - 0x10]                  
  15148   mov      word ptr [rbp - 0x10], ax                     
  1514C   mov      rax, qword ptr [rbp - 0x20]                   
  15150   mov      byte ptr [rbp - 0xe], 0                       
  15154   movsd    qword ptr [rip + 0xb2944], xmm0                  ; data_000C7AA0 = 33621076
  1515C   mov      qword ptr [rip + 0xb9575], rax                   ; data_000CE6D8 = 15
  15163   mov      rax, qword ptr [rbp - 0x10]                   
  15167   mov      dword ptr [rbp - 0x20], 2                     
  1516E   mov      qword ptr [rip + 0xb9573], rax                   ; data_000CE6E8 = 33556233
  15175   mov      byte ptr [rbp - 0xe], 0                       
  15179   lea      rax, [rip + 0x4b5b0]                             ; rdata_00060730
  15180   mov      qword ptr [rbp - 0x30], rax                   
  15184   lea      rax, [rip + 0x93e95]                             ; data_000A9020
  1518B   mov      qword ptr [rip + 0xb954e], r8                    ; data_000CE6E0
  15192   mov      qword ptr [rbp - 0x28], rax                   
  15196   lea      rax, [rip + 0x76193]                             ; L"EVENT_PCLOGOUT"
  1519D   lea      rcx, [rip + 0x4b5cc]                             ; rdata_00060770
  151A4   movups   xmm0, xmmword ptr [rbp - 0x30]                
  151A8   mov      qword ptr [rbp - 0x18], rax                   
  151AC   mov      eax, 0x70a                                    
  151B1   lea      rdx, [rip + 0x94048]                             ; data_000A9200
  151B8   movaps   xmmword ptr [rip + 0xb9531], xmm0                ; data_000CE6F0
  151BF   movups   xmm1, xmmword ptr [rbp - 0x20]                
  151C3   mov      word ptr [rbp - 0x10], ax                     
  151C7   mov      dword ptr [rbp - 0x20], 1                     
  151CE   mov      eax, 0x70b                                    
  151D3   movaps   xmmword ptr [rip + 0xb9526], xmm1                ; data_000CE700 = 2
  151DA   movsd    xmm0, qword ptr [rbp - 0x10]                  
  151DF   mov      word ptr [rbp - 0x10], ax                     
  151E3   mov      rax, qword ptr [rbp - 0x20]                   
  151E7   mov      byte ptr [rbp - 0xe], 0                       
  151EB   movsd    qword ptr [rip + 0xb951d], xmm0                  ; data_000CE710 = 33556234
  151F3   mov      qword ptr [rip + 0xb952e], rax                   ; data_000CE728 = 1
  151FA   mov      rax, qword ptr [rbp - 0x10]                   
  151FE   mov      dword ptr [rbp - 0x20], 2                     
  15205   mov      qword ptr [rip + 0xb952c], rax                   ; data_000CE738 = 33556235
  1520C   lea      rax, [rip + 0x4b57d]                             ; rdata_00060790
  15213   lea      r8, [rip + 0x76136]                              ; L"EVENT_CLUSTERCONNECTED"
  1521A   mov      qword ptr [rbp - 0x30], rax                   
  1521E   lea      rax, [rip + 0x941bb]                             ; data_000A93E0
  15225   mov      byte ptr [rbp - 0xe], 0                       
  15229   mov      qword ptr [rbp - 0x28], rax                   
  1522D   lea      rax, [rip + 0x7614c]                             ; L"EVENT_CLUSTERDISCONNECTED"
  15234   mov      qword ptr [rip + 0xb94dd], rcx                   ; data_000CE718
  1523B   movups   xmm0, xmmword ptr [rbp - 0x30]                
  1523F   mov      qword ptr [rbp - 0x18], rax                   
  15243   mov      eax, 0x70c                                    
  15248   mov      qword ptr [rip + 0xb94d1], rdx                   ; data_000CE720
  1524F   movaps   xmmword ptr [rip + 0xb94ea], xmm0                ; data_000CE740
  15256   movups   xmm1, xmmword ptr [rbp - 0x20]                
  1525A   mov      word ptr [rbp - 0x10], ax                     
  1525E   mov      qword ptr [rip + 0xb94cb], r8                    ; data_000CE730
  15265   lea      rcx, [rip + 0x4b564]                             ; rdata_000607D0
  1526C   movaps   xmmword ptr [rip + 0xb94dd], xmm1                ; data_000CE750 = 2
  15273   movsd    xmm0, qword ptr [rbp - 0x10]                  
  15278   movsd    qword ptr [rip + 0xb94e0], xmm0                  ; data_000CE760 = 33556236
  15280   lea      rdx, [rip + 0x94339]                             ; data_000A95C0
  15287   mov      dword ptr [rbp - 0x20], 1                     
  1528E   lea      r8, [rip + 0x76123]                              ; L"EVENT_DAEMONSTART"
  15295   mov      byte ptr [rbp - 0xe], 0                       
  15299   mov      eax, 0x70d                                    
  1529E   mov      qword ptr [rip + 0xb94c3], rcx                   ; data_000CE768
  152A5   mov      word ptr [rbp - 0x10], ax                     
  152A9   mov      rax, qword ptr [rbp - 0x20]                   
  152AD   mov      dword ptr [rbp - 0x20], 1                     
  152B4   mov      qword ptr [rip + 0xb94bd], rax                   ; data_000CE778 = 1
  152BB   mov      rax, qword ptr [rbp - 0x10]                   
  152BF   mov      byte ptr [rbp - 0xe], 0                       
  152C3   mov      qword ptr [rip + 0xb94be], rax                   ; data_000CE788 = 33556237
  152CA   lea      rax, [rip + 0x4b51f]                             ; rdata_000607F0
  152D1   mov      qword ptr [rip + 0xb9498], rdx                   ; data_000CE770
  152D8   mov      qword ptr [rbp - 0x30], rax                   
  152DC   lea      rax, [rip + 0x944bd]                             ; data_000A97A0
  152E3   mov      qword ptr [rip + 0xb9496], r8                    ; data_000CE780
  152EA   mov      qword ptr [rbp - 0x28], rax                   
  152EE   lea      rax, [rip + 0x760eb]                             ; L"EVENT_DAEMONSTOP"
  152F5   lea      rcx, [rip + 0x4b514]                             ; rdata_00060810
  152FC   movups   xmm0, xmmword ptr [rbp - 0x30]                
  15300   mov      qword ptr [rbp - 0x18], rax                   
  15304   mov      eax, 0x70e                                    
  15309   lea      rdx, [rip + 0x94670]                             ; data_000A9980
  15310   movaps   xmmword ptr [rip + 0xb9479], xmm0                ; data_000CE790
  15317   movups   xmm1, xmmword ptr [rbp - 0x20]                
  1531B   mov      word ptr [rbp - 0x10], ax                     
  1531F   mov      dword ptr [rbp - 0x20], 1                     
  15326   mov      eax, 0x70f                                    
  1532B   movaps   xmmword ptr [rip + 0xb946e], xmm1                ; data_000CE7A0 = 1
  15332   movsd    xmm0, qword ptr [rbp - 0x10]                  
  15337   mov      word ptr [rbp - 0x10], ax                     
  1533B   mov      rax, qword ptr [rbp - 0x20]                   
  1533F   mov      byte ptr [rbp - 0xe], 0                       
  15343   movsd    qword ptr [rip + 0xb9465], xmm0                  ; data_000CE7B0 = 33556238
  1534B   mov      qword ptr [rip + 0xb9476], rax                   ; data_000CE7C8 = 1
  15352   mov      rax, qword ptr [rbp - 0x10]                   
  15356   mov      dword ptr [rbp - 0x20], 2                     
  1535D   mov      qword ptr [rip + 0xb9474], rax                   ; data_000CE7D8 = 33556239
  15364   mov      byte ptr [rbp - 0xe], 1                       
  15368   mov      eax, 0x76d                                    
  1536D   mov      word ptr [rbp - 0x10], ax                     
  15371   mov      rax, qword ptr [rbp - 0x20]                   
  15375   mov      dword ptr [rbp - 0x20], 2                     
  1537C   mov      qword ptr [rip + 0xba2f5], rax                   ; data_000CF678 = 2
  15383   mov      rax, qword ptr [rbp - 0x10]                   
  15387   lea      r8, [rip + 0x7607a]                              ; L"EVENT_PCISLOGINED"
  1538E   mov      qword ptr [rip + 0xba2f3], rax                   ; data_000CF688 = 33621869
  15395   lea      rax, [rip + 0x4b4d4]                             ; rdata_00060870
  1539C   mov      qword ptr [rip + 0xb9415], rcx                   ; data_000CE7B8
  153A3   mov      qword ptr [rbp - 0x30], rax                   
  153A7   lea      rax, [rip + 0x94992]                             ; data_000A9D40
  153AE   mov      qword ptr [rip + 0xb940b], rdx                   ; data_000CE7C0
  153B5   mov      qword ptr [rbp - 0x28], rax                   
  153B9   lea      rax, [rip + 0x760b0]                             ; L"EVENT_DEBUGCOMMANDSETREGISTER"
  153C0   lea      rcx, [rip + 0x4b469]                             ; rdata_00060830
  153C7   movups   xmm0, xmmword ptr [rbp - 0x30]                
  153CB   mov      qword ptr [rbp - 0x18], rax                   
  153CF   mov      eax, 0x76e                                    
  153D4   lea      rdx, [rip + 0x94785]                             ; data_000A9B60
  153DB   movaps   xmmword ptr [rip + 0xba2ae], xmm0                ; data_000CF690
  153E2   movups   xmm1, xmmword ptr [rbp - 0x20]                
  153E6   mov      word ptr [rbp - 0x10], ax                     
  153EA   mov      eax, 0x76f                                    
  153EF   mov      byte ptr [rbp - 0xe], 1                       
  153F3   movaps   xmmword ptr [rip + 0xba2a6], xmm1                ; data_000CF6A0 = 2
  153FA   movsd    xmm0, qword ptr [rbp - 0x10]                  
  153FF   mov      qword ptr [rip + 0xb93ca], r8                    ; data_000CE7D0
  15406   lea      r8, [rip + 0x76023]                              ; L"EVENT_DEBUGCOMMANDADDREGISTER"
  1540D   mov      dword ptr [rbp - 0x20], 1                     
  15414   movsd    qword ptr [rip + 0xba294], xmm0                  ; data_000CF6B0 = 33621870
  1541C   mov      word ptr [rbp - 0x10], ax                     
  15420   mov      rax, qword ptr [rbp - 0x20]                   
  15424   mov      qword ptr [rip + 0xba23d], rcx                   ; data_000CF668
  1542B   mov      qword ptr [rip + 0xba23e], rdx                   ; data_000CF670
  15432   lea      rcx, [rip + 0x4b477]                             ; rdata_000608B0
  15439   lea      rdx, [rip + 0x94ae0]                             ; data_000A9F20
  15440   mov      qword ptr [rip + 0xba239], r8                    ; data_000CF680
  15447   mov      qword ptr [rip + 0xba27a], rax                   ; data_000CF6C8 = 1
  1544E   mov      byte ptr [rbp - 0xe], 1                       
  15452   lea      r8, [rip + 0x76057]                              ; L"EVENT_DEBUGCOMMANDDELETEACHIEVEMENT"
  15459   mov      qword ptr [rip + 0xba258], rcx                   ; data_000CF6B8
  15460   mov      qword ptr [rip + 0xba259], rdx                   ; data_000CF6C0
  15467   mov      rax, qword ptr [rbp - 0x10]                   
  1546B   mov      dword ptr [rbp - 0x20], 1                     
  15472   mov      byte ptr [rbp - 0xe], 1                       
  15476   mov      qword ptr [rip + 0xba25b], rax                   ; data_000CF6D8 = 33621871
  1547D   lea      rax, [rip + 0x4b44c]                             ; rdata_000608D0
  15484   mov      qword ptr [rip + 0xba245], r8                    ; data_000CF6D0
  1548B   mov      qword ptr [rbp - 0x30], rax                   
  1548F   lea      rax, [rip + 0x94c6a]                             ; data_000AA100
  15496   mov      qword ptr [rbp - 0x28], rax                   
  1549A   lea      rax, [rip + 0x76057]                             ; L"EVENT_DEBUGCOMMANDDELETEALL"
  154A1   mov      qword ptr [rbp - 0x18], rax                   
  154A5   mov      eax, 0x770                                    
  154AA   movups   xmm0, xmmword ptr [rbp - 0x30]                
  154AE   movups   xmm1, xmmword ptr [rbp - 0x20]                
  154B2   mov      word ptr [rbp - 0x10], ax                     
  154B6   movaps   xmmword ptr [rip + 0xba223], xmm0                ; data_000CF6E0
  154BD   movsd    xmm0, qword ptr [rbp - 0x10]                  
  154C2   movaps   xmmword ptr [rip + 0xba227], xmm1                ; data_000CF6F0 = 1
  154C9   movsd    qword ptr [rip + 0xba22f], xmm0                  ; data_000CF700 = 33621872
  154D1   add      rsp, 0x30                                     
  154D5   pop      rbp                                           
  154D6   ret                                                    
