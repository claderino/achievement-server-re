; (unnamed)  sub_127F0  module=ParseAchievementEvent.cpp  (ends before sub_14400)
  127F0   push     r12                                           
  127F2   push     r15                                           
  127F4   sub      rsp, 0x98                                     
  127FB   mov      rdx, qword ptr [rcx + 8]                      
  127FF   movzx    eax, word ptr [rdx]                           
  12802   lea      r12, [rdx + 2]                                
  12806   sub      ax, 2                                         
  1280A   movzx    ecx, ax                                       
  1280D   lea      r15, [r12 + rcx]                              
  12811   cmp      ecx, 0x26                                     
  12814   jae      0x1283f                                       
  12816   lea      r9, [rip + 0x77fe3]                              ; L"[achievement-parse], packet decompose failed"
  1281D   lea      rdx, [rip + 0x7803c]                             ; L"ParseAchievementEvent.cpp"
  12824   mov      r8d, 0x1e                                     
  1282A   xor      ecx, ecx                                      
  1282C   call     0x1cee0                                          ; LogWrite
  12831   xor      eax, eax                                      
  12833   add      rsp, 0x98                                     
  1283A   pop      r15                                           
  1283C   pop      r12                                           
  1283E   ret                                                    
  1283F   mov      rax, qword ptr [r12 + 0xa]                    
  12844   mov      qword ptr [rsp + 0x88], rbp                   
  1284C   mov      rbp, qword ptr [r12 + 2]                      
  12851   mov      qword ptr [rsp + 0x48], rax                   
  12856   mov      rax, qword ptr [r12 + 0x1a]                   
  1285B   mov      qword ptr [rsp + 0x80], rsi                   
  12863   movzx    esi, word ptr [r12 + 0x22]                    
  12869   mov      qword ptr [rsp + 0x50], rax                   
  1286E   movzx    eax, word ptr [r12 + 0x24]                    
  12874   mov      qword ptr [rsp + 0x70], r13                   
  12879   mov      qword ptr [rsp + 0x68], r14                   
  1287E   mov      r14, qword ptr [r12 + 0x12]                   
  12883   mov      word ptr [rsp + 0xb0], ax                     
  1288B   mov      eax, 0x770                                    
  12890   add      r12, 0x26                                     
  12894   mov      qword ptr [rsp + 0xc8], rbp                   
  1289C   mov      qword ptr [rsp + 0x40], r14                   
  128A1   cmp      si, ax                                        
  128A4   ja       0x142a9                                       
  128AA   movsx    rax, si                                       
  128AE   lea      rdx, [rip - 0x128b5]                             ; rva_00000000(??)
  128B5   lea      rcx, [rax + rax*4]                            
  128B9   lea      r13, [rdx + rcx*8 + 0xbcd60]                  
  128C1   test     r13, r13                                      
  128C4   je       0x142a9                                       
  128CA   movsx    ecx, si                                       
  128CD   mov      qword ptr [rsp + 0x90], rbx                   
  128D5   mov      qword ptr [rsp + 0x78], rdi                   
  128DA   mov      dword ptr [rsp + 0xb8], ecx                   
  128E1   cmp      ecx, 0x709                                    
  128E7   jg       0x13da2                                       
  128ED   je       0x13d11                                       
  128F3   sub      ecx, 0x3e9                                    
  128F9   cmp      ecx, 0x6b                                     
  128FC   ja       0x14086                                       
  12902   movsxd   rax, ecx                                      
  12905   movzx    eax, byte ptr [rdx + rax + 0x14374]           
  1290D   mov      ecx, dword ptr [rdx + rax*4 + 0x142dc]        
  12914   add      rcx, rdx                                      
  12917   jmp      rcx                                           
  12919   mov      rcx, qword ptr [rip + 0xa4b08]                   ; data_000B7428 = 50399360
  12920   lea      r8, [rip + 0x77f39]                              ; L"ParseAchievementEvent.cpp"
  12927   mov      r9d, 0x34                                     
  1292D   mov      rax, qword ptr [rcx]                          
  12930   mov      edx, 0xf0                                     
  12935   call     qword ptr [rax + 0x18]                        
  12938   xor      edi, edi                                      
  1293A   mov      rbx, rax                                      
  1293D   test     rax, rax                                      
  12940   je       0x1407e                                       
  12946   mov      dword ptr [rax + 0xc], 1                      
  1294D   mov      dword ptr [rax + 8], 0xa                      
  12954   mov      qword ptr [rax + 0x10], rdi                   
  12958   mov      qword ptr [rbx + 0x18], rdi                   
  1295C   mov      qword ptr [rbx + 0x28], rdi                   
  12960   mov      qword ptr [rbx + 0x30], rdi                   
  12964   mov      dword ptr [rbx + 0x38], edi                   
  12967   mov      qword ptr [rbx + 0x40], rdi                   
  1296B   lea      rax, [rip + 0x651e6]                             ; rdata_00077B58 -> sub_06580
  12972   mov      qword ptr [rbx], rax                          
  12975   mov      qword ptr [rbx + 0x48], rdi                   
  12979   mov      qword ptr [rbx + 0x50], rdi                   
  1297D   mov      qword ptr [rbx + 0x58], rdi                   
  12981   mov      qword ptr [rbx + 0x60], rdi                   
  12985   lock inc qword ptr [rip + 0xa4e33]                        ; data_000B77C0
  1298D   lock inc qword ptr [rip + 0xa4e6b]                        ; data_000B7800 = 18
  12995   lea      rax, [rip + 0x78b9c]                             ; rdata_0008B538 -> sub_06580
  1299C   mov      qword ptr [rbx], rax                          
  1299F   jmp      0x14081                                       
  129A4   mov      rcx, qword ptr [rip + 0xa4a7d]                   ; data_000B7428 = 50399360
  129AB   mov      r9d, 0x35                                     
  129B1   lea      r8, [rip + 0x77ea8]                              ; L"ParseAchievementEvent.cpp"
  129B8   mov      rax, qword ptr [rcx]                          
  129BB   lea      edx, [r9 + 0x3b]                              
  129BF   call     qword ptr [rax + 0x18]                        
  129C2   xor      edi, edi                                      
  129C4   mov      rbx, rax                                      
  129C7   test     rax, rax                                      
  129CA   je       0x1407e                                       
  129D0   mov      dword ptr [rax + 0xc], 1                      
  129D7   mov      dword ptr [rax + 8], 0xa                      
  129DE   mov      qword ptr [rax + 0x10], rdi                   
  129E2   mov      qword ptr [rbx + 0x18], rdi                   
  129E6   mov      qword ptr [rbx + 0x28], rdi                   
  129EA   mov      qword ptr [rbx + 0x30], rdi                   
  129EE   mov      dword ptr [rbx + 0x38], edi                   
  129F1   mov      qword ptr [rbx + 0x40], rdi                   
  129F5   lea      rax, [rip + 0x6515c]                             ; rdata_00077B58 -> sub_06580
  129FC   mov      qword ptr [rbx], rax                          
  129FF   mov      qword ptr [rbx + 0x48], rdi                   
  12A03   mov      qword ptr [rbx + 0x50], rdi                   
  12A07   mov      qword ptr [rbx + 0x58], rdi                   
  12A0B   mov      qword ptr [rbx + 0x60], rdi                   
  12A0F   lock inc qword ptr [rip + 0xa4da9]                        ; data_000B77C0
  12A17   lock inc qword ptr [rip + 0xa4de1]                        ; data_000B7800 = 18
  12A1F   lea      rax, [rip + 0x78b42]                             ; rdata_0008B568 -> sub_06580
  12A26   mov      qword ptr [rbx], rax                          
  12A29   jmp      0x14081                                       
  12A2E   mov      rcx, qword ptr [rip + 0xa49f3]                   ; data_000B7428 = 50399360
  12A35   mov      r9d, 0x36                                     
  12A3B   lea      r8, [rip + 0x77e1e]                              ; L"ParseAchievementEvent.cpp"
  12A42   mov      rax, qword ptr [rcx]                          
  12A45   lea      edx, [r9 + 0x5a]                              
  12A49   call     qword ptr [rax + 0x18]                        
  12A4C   xor      edi, edi                                      
  12A4E   mov      rbx, rax                                      
  12A51   test     rax, rax                                      
  12A54   je       0x1407e                                       
  12A5A   mov      dword ptr [rax + 0xc], 1                      
  12A61   mov      dword ptr [rax + 8], 0xa                      
  12A68   mov      qword ptr [rax + 0x10], rdi                   
  12A6C   mov      qword ptr [rbx + 0x18], rdi                   
  12A70   mov      qword ptr [rbx + 0x28], rdi                   
  12A74   mov      qword ptr [rbx + 0x30], rdi                   
  12A78   mov      dword ptr [rbx + 0x38], edi                   
  12A7B   mov      qword ptr [rbx + 0x40], rdi                   
  12A7F   lea      rax, [rip + 0x650d2]                             ; rdata_00077B58 -> sub_06580
  12A86   mov      qword ptr [rbx], rax                          
  12A89   mov      qword ptr [rbx + 0x48], rdi                   
  12A8D   mov      qword ptr [rbx + 0x50], rdi                   
  12A91   mov      qword ptr [rbx + 0x58], rdi                   
  12A95   mov      qword ptr [rbx + 0x60], rdi                   
  12A99   lock inc qword ptr [rip + 0xa4d1f]                        ; data_000B77C0
  12AA1   lock inc qword ptr [rip + 0xa4d57]                        ; data_000B7800 = 18
  12AA9   lea      rax, [rip + 0x78ae8]                             ; rdata_0008B598 -> sub_06580
  12AB0   mov      qword ptr [rbx], rax                          
  12AB3   jmp      0x14081                                       
  12AB8   mov      rcx, qword ptr [rip + 0xa4969]                   ; data_000B7428 = 50399360
  12ABF   lea      r8, [rip + 0x77d9a]                              ; L"ParseAchievementEvent.cpp"
  12AC6   mov      r9d, 0x37                                     
  12ACC   mov      rax, qword ptr [rcx]                          
  12ACF   mov      edx, 0x188                                    
  12AD4   call     qword ptr [rax + 0x18]                        
  12AD7   xor      edi, edi                                      
  12AD9   mov      rbx, rax                                      
  12ADC   test     rax, rax                                      
  12ADF   je       0x1407e                                       
  12AE5   mov      dword ptr [rax + 0xc], 1                      
  12AEC   mov      dword ptr [rax + 8], 0xa                      
  12AF3   mov      qword ptr [rax + 0x10], rdi                   
  12AF7   mov      qword ptr [rbx + 0x18], rdi                   
  12AFB   mov      qword ptr [rbx + 0x28], rdi                   
  12AFF   mov      qword ptr [rbx + 0x30], rdi                   
  12B03   mov      dword ptr [rbx + 0x38], edi                   
  12B06   mov      qword ptr [rbx + 0x40], rdi                   
  12B0A   lea      rax, [rip + 0x65047]                             ; rdata_00077B58 -> sub_06580
  12B11   mov      qword ptr [rbx], rax                          
  12B14   mov      qword ptr [rbx + 0x48], rdi                   
  12B18   mov      qword ptr [rbx + 0x50], rdi                   
  12B1C   mov      qword ptr [rbx + 0x58], rdi                   
  12B20   mov      qword ptr [rbx + 0x60], rdi                   
  12B24   lock inc qword ptr [rip + 0xa4c94]                        ; data_000B77C0
  12B2C   lock inc qword ptr [rip + 0xa4ccc]                        ; data_000B7800 = 18
  12B34   lea      rax, [rip + 0x78a8d]                             ; rdata_0008B5C8 -> sub_06580
  12B3B   mov      qword ptr [rbx], rax                          
  12B3E   jmp      0x14081                                       
  12B43   mov      rcx, qword ptr [rip + 0xa48de]                   ; data_000B7428 = 50399360
  12B4A   mov      r9d, 0x38                                     
  12B50   lea      r8, [rip + 0x77d09]                              ; L"ParseAchievementEvent.cpp"
  12B57   mov      rax, qword ptr [rcx]                          
  12B5A   lea      edx, [r9 + 0x38]                              
  12B5E   call     qword ptr [rax + 0x18]                        
  12B61   xor      edi, edi                                      
  12B63   mov      rbx, rax                                      
  12B66   test     rax, rax                                      
  12B69   je       0x1407e                                       
  12B6F   mov      dword ptr [rax + 0xc], 1                      
  12B76   mov      dword ptr [rax + 8], 0xa                      
  12B7D   mov      qword ptr [rax + 0x10], rdi                   
  12B81   mov      qword ptr [rbx + 0x18], rdi                   
  12B85   mov      qword ptr [rbx + 0x28], rdi                   
  12B89   mov      qword ptr [rbx + 0x30], rdi                   
  12B8D   mov      dword ptr [rbx + 0x38], edi                   
  12B90   mov      qword ptr [rbx + 0x40], rdi                   
  12B94   lea      rax, [rip + 0x64fbd]                             ; rdata_00077B58 -> sub_06580
  12B9B   mov      qword ptr [rbx], rax                          
  12B9E   mov      qword ptr [rbx + 0x48], rdi                   
  12BA2   mov      qword ptr [rbx + 0x50], rdi                   
  12BA6   mov      qword ptr [rbx + 0x58], rdi                   
  12BAA   mov      qword ptr [rbx + 0x60], rdi                   
  12BAE   lock inc qword ptr [rip + 0xa4c0a]                        ; data_000B77C0
  12BB6   lock inc qword ptr [rip + 0xa4c42]                        ; data_000B7800 = 18
  12BBE   lea      rax, [rip + 0x78a33]                             ; rdata_0008B5F8 -> sub_06580
  12BC5   mov      qword ptr [rbx], rax                          
  12BC8   jmp      0x14081                                       
  12BCD   mov      rcx, qword ptr [rip + 0xa4854]                   ; data_000B7428 = 50399360
  12BD4   mov      r9d, 0x39                                     
  12BDA   lea      r8, [rip + 0x77c7f]                              ; L"ParseAchievementEvent.cpp"
  12BE1   mov      rax, qword ptr [rcx]                          
  12BE4   lea      edx, [r9 + 0x37]                              
  12BE8   call     qword ptr [rax + 0x18]                        
  12BEB   xor      edi, edi                                      
  12BED   mov      rbx, rax                                      
  12BF0   test     rax, rax                                      
  12BF3   je       0x1407e                                       
  12BF9   mov      dword ptr [rax + 0xc], 1                      
  12C00   mov      dword ptr [rax + 8], 0xa                      
  12C07   mov      qword ptr [rax + 0x10], rdi                   
  12C0B   mov      qword ptr [rbx + 0x18], rdi                   
  12C0F   mov      qword ptr [rbx + 0x28], rdi                   
  12C13   mov      qword ptr [rbx + 0x30], rdi                   
  12C17   mov      dword ptr [rbx + 0x38], edi                   
  12C1A   mov      qword ptr [rbx + 0x40], rdi                   
  12C1E   lea      rax, [rip + 0x64f33]                             ; rdata_00077B58 -> sub_06580
  12C25   mov      qword ptr [rbx], rax                          
  12C28   mov      qword ptr [rbx + 0x48], rdi                   
  12C2C   mov      qword ptr [rbx + 0x50], rdi                   
  12C30   mov      qword ptr [rbx + 0x58], rdi                   
  12C34   mov      qword ptr [rbx + 0x60], rdi                   
  12C38   lock inc qword ptr [rip + 0xa4b80]                        ; data_000B77C0
  12C40   lock inc qword ptr [rip + 0xa4bb8]                        ; data_000B7800 = 18
  12C48   lea      rax, [rip + 0x789d9]                             ; rdata_0008B628 -> sub_06580
  12C4F   mov      qword ptr [rbx], rax                          
  12C52   jmp      0x14081                                       
  12C57   mov      rcx, qword ptr [rip + 0xa47ca]                   ; data_000B7428 = 50399360
  12C5E   mov      r9d, 0x3a                                     
  12C64   lea      r8, [rip + 0x77bf5]                              ; L"ParseAchievementEvent.cpp"
  12C6B   mov      rax, qword ptr [rcx]                          
  12C6E   lea      edx, [r9 + 0x36]                              
  12C72   call     qword ptr [rax + 0x18]                        
  12C75   xor      edi, edi                                      
  12C77   mov      rbx, rax                                      
  12C7A   test     rax, rax                                      
  12C7D   je       0x1407e                                       
  12C83   mov      dword ptr [rax + 0xc], 1                      
  12C8A   mov      dword ptr [rax + 8], 0xa                      
  12C91   mov      qword ptr [rax + 0x10], rdi                   
  12C95   mov      qword ptr [rbx + 0x18], rdi                   
  12C99   mov      qword ptr [rbx + 0x28], rdi                   
  12C9D   mov      qword ptr [rbx + 0x30], rdi                   
  12CA1   mov      dword ptr [rbx + 0x38], edi                   
  12CA4   mov      qword ptr [rbx + 0x40], rdi                   
  12CA8   lea      rax, [rip + 0x64ea9]                             ; rdata_00077B58 -> sub_06580
  12CAF   mov      qword ptr [rbx], rax                          
  12CB2   mov      qword ptr [rbx + 0x48], rdi                   
  12CB6   mov      qword ptr [rbx + 0x50], rdi                   
  12CBA   mov      qword ptr [rbx + 0x58], rdi                   
  12CBE   mov      qword ptr [rbx + 0x60], rdi                   
  12CC2   lock inc qword ptr [rip + 0xa4af6]                        ; data_000B77C0
  12CCA   lock inc qword ptr [rip + 0xa4b2e]                        ; data_000B7800 = 18
  12CD2   lea      rax, [rip + 0x7897f]                             ; rdata_0008B658 -> sub_06580
  12CD9   mov      qword ptr [rbx], rax                          
  12CDC   jmp      0x14081                                       
  12CE1   mov      rcx, qword ptr [rip + 0xa4740]                   ; data_000B7428 = 50399360
  12CE8   mov      r9d, 0x3b                                     
  12CEE   lea      r8, [rip + 0x77b6b]                              ; L"ParseAchievementEvent.cpp"
  12CF5   mov      rax, qword ptr [rcx]                          
  12CF8   lea      edx, [r9 + 0x35]                              
  12CFC   call     qword ptr [rax + 0x18]                        
  12CFF   xor      edi, edi                                      
  12D01   mov      rbx, rax                                      
  12D04   test     rax, rax                                      
  12D07   je       0x1407e                                       
  12D0D   mov      dword ptr [rax + 0xc], 1                      
  12D14   mov      dword ptr [rax + 8], 0xa                      
  12D1B   mov      qword ptr [rax + 0x10], rdi                   
  12D1F   mov      qword ptr [rbx + 0x18], rdi                   
  12D23   mov      qword ptr [rbx + 0x28], rdi                   
  12D27   mov      qword ptr [rbx + 0x30], rdi                   
  12D2B   mov      dword ptr [rbx + 0x38], edi                   
  12D2E   mov      qword ptr [rbx + 0x40], rdi                   
  12D32   lea      rax, [rip + 0x64e1f]                             ; rdata_00077B58 -> sub_06580
  12D39   mov      qword ptr [rbx], rax                          
  12D3C   mov      qword ptr [rbx + 0x48], rdi                   
  12D40   mov      qword ptr [rbx + 0x50], rdi                   
  12D44   mov      qword ptr [rbx + 0x58], rdi                   
  12D48   mov      qword ptr [rbx + 0x60], rdi                   
  12D4C   lock inc qword ptr [rip + 0xa4a6c]                        ; data_000B77C0
  12D54   lock inc qword ptr [rip + 0xa4aa4]                        ; data_000B7800 = 18
  12D5C   lea      rax, [rip + 0x78925]                             ; rdata_0008B688 -> sub_06580
  12D63   mov      qword ptr [rbx], rax                          
  12D66   jmp      0x14081                                       
  12D6B   mov      rcx, qword ptr [rip + 0xa46b6]                   ; data_000B7428 = 50399360
  12D72   mov      r9d, 0x3c                                     
  12D78   lea      r8, [rip + 0x77ae1]                              ; L"ParseAchievementEvent.cpp"
  12D7F   mov      rax, qword ptr [rcx]                          
  12D82   lea      edx, [r9 + 0x34]                              
  12D86   call     qword ptr [rax + 0x18]                        
  12D89   xor      edi, edi                                      
  12D8B   mov      rbx, rax                                      
  12D8E   test     rax, rax                                      
  12D91   je       0x1407e                                       
  12D97   mov      dword ptr [rax + 0xc], 1                      
  12D9E   mov      dword ptr [rax + 8], 0xa                      
  12DA5   mov      qword ptr [rax + 0x10], rdi                   
  12DA9   mov      qword ptr [rbx + 0x18], rdi                   
  12DAD   mov      qword ptr [rbx + 0x28], rdi                   
  12DB1   mov      qword ptr [rbx + 0x30], rdi                   
  12DB5   mov      dword ptr [rbx + 0x38], edi                   
  12DB8   mov      qword ptr [rbx + 0x40], rdi                   
  12DBC   lea      rax, [rip + 0x64d95]                             ; rdata_00077B58 -> sub_06580
  12DC3   mov      qword ptr [rbx], rax                          
  12DC6   mov      qword ptr [rbx + 0x48], rdi                   
  12DCA   mov      qword ptr [rbx + 0x50], rdi                   
  12DCE   mov      qword ptr [rbx + 0x58], rdi                   
  12DD2   mov      qword ptr [rbx + 0x60], rdi                   
  12DD6   lock inc qword ptr [rip + 0xa49e2]                        ; data_000B77C0
  12DDE   lock inc qword ptr [rip + 0xa4a1a]                        ; data_000B7800 = 18
  12DE6   lea      rax, [rip + 0x788cb]                             ; rdata_0008B6B8 -> sub_06580
  12DED   mov      qword ptr [rbx], rax                          
  12DF0   jmp      0x14081                                       
  12DF5   mov      rcx, qword ptr [rip + 0xa462c]                   ; data_000B7428 = 50399360
  12DFC   mov      r9d, 0x3d                                     
  12E02   lea      r8, [rip + 0x77a57]                              ; L"ParseAchievementEvent.cpp"
  12E09   mov      rax, qword ptr [rcx]                          
  12E0C   lea      edx, [r9 + 0x33]                              
  12E10   call     qword ptr [rax + 0x18]                        
  12E13   xor      edi, edi                                      
  12E15   mov      rbx, rax                                      
  12E18   test     rax, rax                                      
  12E1B   je       0x1407e                                       
  12E21   mov      dword ptr [rax + 0xc], 1                      
  12E28   mov      dword ptr [rax + 8], 0xa                      
  12E2F   mov      qword ptr [rax + 0x10], rdi                   
  12E33   mov      qword ptr [rbx + 0x18], rdi                   
  12E37   mov      qword ptr [rbx + 0x28], rdi                   
  12E3B   mov      qword ptr [rbx + 0x30], rdi                   
  12E3F   mov      dword ptr [rbx + 0x38], edi                   
  12E42   mov      qword ptr [rbx + 0x40], rdi                   
  12E46   lea      rax, [rip + 0x64d0b]                             ; rdata_00077B58 -> sub_06580
  12E4D   mov      qword ptr [rbx], rax                          
  12E50   mov      qword ptr [rbx + 0x48], rdi                   
  12E54   mov      qword ptr [rbx + 0x50], rdi                   
  12E58   mov      qword ptr [rbx + 0x58], rdi                   
  12E5C   mov      qword ptr [rbx + 0x60], rdi                   
  12E60   lock inc qword ptr [rip + 0xa4958]                        ; data_000B77C0
  12E68   lock inc qword ptr [rip + 0xa4990]                        ; data_000B7800 = 18
  12E70   lea      rax, [rip + 0x78871]                             ; rdata_0008B6E8 -> sub_06580
  12E77   mov      qword ptr [rbx], rax                          
  12E7A   jmp      0x14081                                       
  12E7F   mov      rcx, qword ptr [rip + 0xa45a2]                   ; data_000B7428 = 50399360
  12E86   mov      r9d, 0x3e                                     
  12E8C   lea      r8, [rip + 0x779cd]                              ; L"ParseAchievementEvent.cpp"
  12E93   mov      rax, qword ptr [rcx]                          
  12E96   lea      edx, [r9 + 0x52]                              
  12E9A   call     qword ptr [rax + 0x18]                        
  12E9D   xor      edi, edi                                      
  12E9F   mov      rbx, rax                                      
  12EA2   test     rax, rax                                      
  12EA5   je       0x1407e                                       
  12EAB   mov      dword ptr [rax + 0xc], 1                      
  12EB2   mov      dword ptr [rax + 8], 0xa                      
  12EB9   mov      qword ptr [rax + 0x10], rdi                   
  12EBD   mov      qword ptr [rbx + 0x18], rdi                   
  12EC1   mov      qword ptr [rbx + 0x28], rdi                   
  12EC5   mov      qword ptr [rbx + 0x30], rdi                   
  12EC9   mov      dword ptr [rbx + 0x38], edi                   
  12ECC   mov      qword ptr [rbx + 0x40], rdi                   
  12ED0   lea      rax, [rip + 0x64c81]                             ; rdata_00077B58 -> sub_06580
  12ED7   mov      qword ptr [rbx], rax                          
  12EDA   mov      qword ptr [rbx + 0x48], rdi                   
  12EDE   mov      qword ptr [rbx + 0x50], rdi                   
  12EE2   mov      qword ptr [rbx + 0x58], rdi                   
  12EE6   mov      qword ptr [rbx + 0x60], rdi                   
  12EEA   lock inc qword ptr [rip + 0xa48ce]                        ; data_000B77C0
  12EF2   lock inc qword ptr [rip + 0xa4906]                        ; data_000B7800 = 18
  12EFA   lea      rax, [rip + 0x78817]                             ; rdata_0008B718 -> sub_06580
  12F01   mov      qword ptr [rbx], rax                          
  12F04   jmp      0x14081                                       
  12F09   mov      rcx, qword ptr [rip + 0xa4518]                   ; data_000B7428 = 50399360
  12F10   lea      r8, [rip + 0x77949]                              ; L"ParseAchievementEvent.cpp"
  12F17   mov      r9d, 0x3f                                     
  12F1D   mov      rax, qword ptr [rcx]                          
  12F20   mov      edx, 0xd0                                     
  12F25   call     qword ptr [rax + 0x18]                        
  12F28   xor      edi, edi                                      
  12F2A   mov      rbx, rax                                      
  12F2D   test     rax, rax                                      
  12F30   je       0x1407e                                       
  12F36   mov      dword ptr [rax + 0xc], 1                      
  12F3D   mov      dword ptr [rax + 8], 0xa                      
  12F44   mov      qword ptr [rax + 0x10], rdi                   
  12F48   mov      qword ptr [rbx + 0x18], rdi                   
  12F4C   mov      qword ptr [rbx + 0x28], rdi                   
  12F50   mov      qword ptr [rbx + 0x30], rdi                   
  12F54   mov      dword ptr [rbx + 0x38], edi                   
  12F57   mov      qword ptr [rbx + 0x40], rdi                   
  12F5B   lea      rax, [rip + 0x64bf6]                             ; rdata_00077B58 -> sub_06580
  12F62   mov      qword ptr [rbx], rax                          
  12F65   mov      qword ptr [rbx + 0x48], rdi                   
  12F69   mov      qword ptr [rbx + 0x50], rdi                   
  12F6D   mov      qword ptr [rbx + 0x58], rdi                   
  12F71   mov      qword ptr [rbx + 0x60], rdi                   
  12F75   lock inc qword ptr [rip + 0xa4843]                        ; data_000B77C0
  12F7D   lock inc qword ptr [rip + 0xa487b]                        ; data_000B7800 = 18
  12F85   lea      rax, [rip + 0x787bc]                             ; rdata_0008B748 -> sub_06580
  12F8C   mov      qword ptr [rbx], rax                          
  12F8F   jmp      0x14081                                       
  12F94   mov      rcx, qword ptr [rip + 0xa448d]                   ; data_000B7428 = 50399360
  12F9B   mov      r9d, 0x40                                     
  12FA1   lea      r8, [rip + 0x778b8]                              ; L"ParseAchievementEvent.cpp"
  12FA8   mov      rax, qword ptr [rcx]                          
  12FAB   lea      edx, [r9 + 0x30]                              
  12FAF   call     qword ptr [rax + 0x18]                        
  12FB2   xor      edi, edi                                      
  12FB4   mov      rbx, rax                                      
  12FB7   test     rax, rax                                      
  12FBA   je       0x1407e                                       
  12FC0   mov      dword ptr [rax + 0xc], 1                      
  12FC7   mov      dword ptr [rax + 8], 0xa                      
  12FCE   mov      qword ptr [rax + 0x10], rdi                   
  12FD2   mov      qword ptr [rbx + 0x18], rdi                   
  12FD6   mov      qword ptr [rbx + 0x28], rdi                   
  12FDA   mov      qword ptr [rbx + 0x30], rdi                   
  12FDE   mov      dword ptr [rbx + 0x38], edi                   
  12FE1   mov      qword ptr [rbx + 0x40], rdi                   
  12FE5   lea      rax, [rip + 0x64b6c]                             ; rdata_00077B58 -> sub_06580
  12FEC   mov      qword ptr [rbx], rax                          
  12FEF   mov      qword ptr [rbx + 0x48], rdi                   
  12FF3   mov      qword ptr [rbx + 0x50], rdi                   
  12FF7   mov      qword ptr [rbx + 0x58], rdi                   
  12FFB   mov      qword ptr [rbx + 0x60], rdi                   
  12FFF   lock inc qword ptr [rip + 0xa47b9]                        ; data_000B77C0
  13007   lock inc qword ptr [rip + 0xa47f1]                        ; data_000B7800 = 18
  1300F   lea      rax, [rip + 0x787c2]                             ; rdata_0008B7D8 -> sub_06580
  13016   mov      qword ptr [rbx], rax                          
  13019   jmp      0x14081                                       
  1301E   mov      rcx, qword ptr [rip + 0xa4403]                   ; data_000B7428 = 50399360
  13025   mov      r9d, 0x41                                     
  1302B   lea      r8, [rip + 0x7782e]                              ; L"ParseAchievementEvent.cpp"
  13032   mov      rax, qword ptr [rcx]                          
  13035   lea      edx, [r9 + 0x2f]                              
  13039   call     qword ptr [rax + 0x18]                        
  1303C   xor      edi, edi                                      
  1303E   mov      rbx, rax                                      
  13041   test     rax, rax                                      
  13044   je       0x1407e                                       
  1304A   mov      dword ptr [rax + 0xc], 1                      
  13051   mov      dword ptr [rax + 8], 0xa                      
  13058   mov      qword ptr [rax + 0x10], rdi                   
  1305C   mov      qword ptr [rbx + 0x18], rdi                   
  13060   mov      qword ptr [rbx + 0x28], rdi                   
  13064   mov      qword ptr [rbx + 0x30], rdi                   
  13068   mov      dword ptr [rbx + 0x38], edi                   
  1306B   mov      qword ptr [rbx + 0x40], rdi                   
  1306F   lea      rax, [rip + 0x64ae2]                             ; rdata_00077B58 -> sub_06580
  13076   mov      qword ptr [rbx], rax                          
  13079   mov      qword ptr [rbx + 0x48], rdi                   
  1307D   mov      qword ptr [rbx + 0x50], rdi                   
  13081   mov      qword ptr [rbx + 0x58], rdi                   
  13085   mov      qword ptr [rbx + 0x60], rdi                   
  13089   lock inc qword ptr [rip + 0xa472f]                        ; data_000B77C0
  13091   lock inc qword ptr [rip + 0xa4767]                        ; data_000B7800 = 18
  13099   lea      rax, [rip + 0x78768]                             ; rdata_0008B808 -> sub_06580
  130A0   mov      qword ptr [rbx], rax                          
  130A3   jmp      0x14081                                       
  130A8   mov      rcx, qword ptr [rip + 0xa4379]                   ; data_000B7428 = 50399360
  130AF   mov      r9d, 0x42                                     
  130B5   lea      r8, [rip + 0x777a4]                              ; L"ParseAchievementEvent.cpp"
  130BC   mov      rax, qword ptr [rcx]                          
  130BF   lea      edx, [r9 + 0x2e]                              
  130C3   call     qword ptr [rax + 0x18]                        
  130C6   xor      edi, edi                                      
  130C8   mov      rbx, rax                                      
  130CB   test     rax, rax                                      
  130CE   je       0x1407e                                       
  130D4   mov      dword ptr [rax + 0xc], 1                      
  130DB   mov      dword ptr [rax + 8], 0xa                      
  130E2   mov      qword ptr [rax + 0x10], rdi                   
  130E6   mov      qword ptr [rbx + 0x18], rdi                   
  130EA   mov      qword ptr [rbx + 0x28], rdi                   
  130EE   mov      qword ptr [rbx + 0x30], rdi                   
  130F2   mov      dword ptr [rbx + 0x38], edi                   
  130F5   mov      qword ptr [rbx + 0x40], rdi                   
  130F9   lea      rax, [rip + 0x64a58]                             ; rdata_00077B58 -> sub_06580
  13100   mov      qword ptr [rbx], rax                          
  13103   mov      qword ptr [rbx + 0x48], rdi                   
  13107   mov      qword ptr [rbx + 0x50], rdi                   
  1310B   mov      qword ptr [rbx + 0x58], rdi                   
  1310F   mov      qword ptr [rbx + 0x60], rdi                   
  13113   lock inc qword ptr [rip + 0xa46a5]                        ; data_000B77C0
  1311B   lock inc qword ptr [rip + 0xa46dd]                        ; data_000B7800 = 18
  13123   lea      rax, [rip + 0x7870e]                             ; rdata_0008B838 -> sub_06580
  1312A   mov      qword ptr [rbx], rax                          
  1312D   jmp      0x14081                                       
  13132   mov      rcx, qword ptr [rip + 0xa42ef]                   ; data_000B7428 = 50399360
  13139   mov      r9d, 0x43                                     
  1313F   lea      r8, [rip + 0x7771a]                              ; L"ParseAchievementEvent.cpp"
  13146   mov      rax, qword ptr [rcx]                          
  13149   lea      edx, [r9 + 0x45]                              
  1314D   call     qword ptr [rax + 0x18]                        
  13150   xor      edi, edi                                      
  13152   mov      rbx, rax                                      
  13155   test     rax, rax                                      
  13158   je       0x1407e                                       
  1315E   mov      dword ptr [rax + 0xc], 1                      
  13165   mov      dword ptr [rax + 8], 0xa                      
  1316C   mov      qword ptr [rax + 0x10], rdi                   
  13170   mov      qword ptr [rbx + 0x18], rdi                   
  13174   mov      qword ptr [rbx + 0x28], rdi                   
  13178   mov      qword ptr [rbx + 0x30], rdi                   
  1317C   mov      dword ptr [rbx + 0x38], edi                   
  1317F   mov      qword ptr [rbx + 0x40], rdi                   
  13183   lea      rax, [rip + 0x649ce]                             ; rdata_00077B58 -> sub_06580
  1318A   mov      qword ptr [rbx], rax                          
  1318D   mov      qword ptr [rbx + 0x48], rdi                   
  13191   mov      qword ptr [rbx + 0x50], rdi                   
  13195   mov      qword ptr [rbx + 0x58], rdi                   
  13199   mov      qword ptr [rbx + 0x60], rdi                   
  1319D   lock inc qword ptr [rip + 0xa461b]                        ; data_000B77C0
  131A5   lock inc qword ptr [rip + 0xa4653]                        ; data_000B7800 = 18
  131AD   lea      rax, [rip + 0x786b4]                             ; rdata_0008B868 -> sub_06580
  131B4   mov      qword ptr [rbx], rax                          
  131B7   jmp      0x14081                                       
  131BC   mov      rcx, qword ptr [rip + 0xa4265]                   ; data_000B7428 = 50399360
  131C3   lea      r8, [rip + 0x77696]                              ; L"ParseAchievementEvent.cpp"
  131CA   mov      r9d, 0x44                                     
  131D0   mov      rax, qword ptr [rcx]                          
  131D3   mov      edx, 0xf8                                     
  131D8   call     qword ptr [rax + 0x18]                        
  131DB   xor      edi, edi                                      
  131DD   mov      rbx, rax                                      
  131E0   test     rax, rax                                      
  131E3   je       0x1407e                                       
  131E9   mov      dword ptr [rax + 0xc], 1                      
  131F0   mov      dword ptr [rax + 8], 0xa                      
  131F7   mov      qword ptr [rax + 0x10], rdi                   
  131FB   mov      qword ptr [rbx + 0x18], rdi                   
  131FF   mov      qword ptr [rbx + 0x28], rdi                   
  13203   mov      qword ptr [rbx + 0x30], rdi                   
  13207   mov      dword ptr [rbx + 0x38], edi                   
  1320A   mov      qword ptr [rbx + 0x40], rdi                   
  1320E   lea      rax, [rip + 0x64943]                             ; rdata_00077B58 -> sub_06580
  13215   mov      qword ptr [rbx], rax                          
  13218   mov      qword ptr [rbx + 0x48], rdi                   
  1321C   mov      qword ptr [rbx + 0x50], rdi                   
  13220   mov      qword ptr [rbx + 0x58], rdi                   
  13224   mov      qword ptr [rbx + 0x60], rdi                   
  13228   lock inc qword ptr [rip + 0xa4590]                        ; data_000B77C0
  13230   lock inc qword ptr [rip + 0xa45c8]                        ; data_000B7800 = 18
  13238   lea      rax, [rip + 0x78659]                             ; rdata_0008B898 -> sub_06580
  1323F   mov      qword ptr [rbx], rax                          
  13242   jmp      0x14081                                       
  13247   mov      rcx, qword ptr [rip + 0xa41da]                   ; data_000B7428 = 50399360
  1324E   mov      r9d, 0x45                                     
  13254   lea      r8, [rip + 0x77605]                              ; L"ParseAchievementEvent.cpp"
  1325B   mov      rax, qword ptr [rcx]                          
  1325E   lea      edx, [r9 + 0x2b]                              
  13262   call     qword ptr [rax + 0x18]                        
  13265   xor      edi, edi                                      
  13267   mov      rbx, rax                                      
  1326A   test     rax, rax                                      
  1326D   je       0x1407e                                       
  13273   mov      dword ptr [rax + 0xc], 1                      
  1327A   mov      dword ptr [rax + 8], 0xa                      
  13281   mov      qword ptr [rax + 0x10], rdi                   
  13285   mov      qword ptr [rbx + 0x18], rdi                   
  13289   mov      qword ptr [rbx + 0x28], rdi                   
  1328D   mov      qword ptr [rbx + 0x30], rdi                   
  13291   mov      dword ptr [rbx + 0x38], edi                   
  13294   mov      qword ptr [rbx + 0x40], rdi                   
  13298   lea      rax, [rip + 0x648b9]                             ; rdata_00077B58 -> sub_06580
  1329F   mov      qword ptr [rbx], rax                          
  132A2   mov      qword ptr [rbx + 0x48], rdi                   
  132A6   mov      qword ptr [rbx + 0x50], rdi                   
  132AA   mov      qword ptr [rbx + 0x58], rdi                   
  132AE   mov      qword ptr [rbx + 0x60], rdi                   
  132B2   lock inc qword ptr [rip + 0xa4506]                        ; data_000B77C0
  132BA   lock inc qword ptr [rip + 0xa453e]                        ; data_000B7800 = 18
  132C2   lea      rax, [rip + 0x785ff]                             ; rdata_0008B8C8 -> sub_06580
  132C9   mov      qword ptr [rbx], rax                          
  132CC   jmp      0x14081                                       
  132D1   mov      rcx, qword ptr [rip + 0xa4150]                   ; data_000B7428 = 50399360
  132D8   mov      r9d, 0x46                                     
  132DE   lea      r8, [rip + 0x7757b]                              ; L"ParseAchievementEvent.cpp"
  132E5   mov      rax, qword ptr [rcx]                          
  132E8   lea      edx, [r9 + 0x32]                              
  132EC   call     qword ptr [rax + 0x18]                        
  132EF   xor      edi, edi                                      
  132F1   mov      rbx, rax                                      
  132F4   test     rax, rax                                      
  132F7   je       0x1407e                                       
  132FD   mov      dword ptr [rax + 0xc], 1                      
  13304   mov      dword ptr [rax + 8], 0xa                      
  1330B   mov      qword ptr [rax + 0x10], rdi                   
  1330F   mov      qword ptr [rbx + 0x18], rdi                   
  13313   mov      qword ptr [rbx + 0x28], rdi                   
  13317   mov      qword ptr [rbx + 0x30], rdi                   
  1331B   mov      dword ptr [rbx + 0x38], edi                   
  1331E   mov      qword ptr [rbx + 0x40], rdi                   
  13322   lea      rax, [rip + 0x6482f]                             ; rdata_00077B58 -> sub_06580
  13329   mov      qword ptr [rbx], rax                          
  1332C   mov      qword ptr [rbx + 0x48], rdi                   
  13330   mov      qword ptr [rbx + 0x50], rdi                   
  13334   mov      qword ptr [rbx + 0x58], rdi                   
  13338   mov      qword ptr [rbx + 0x60], rdi                   
  1333C   lock inc qword ptr [rip + 0xa447c]                        ; data_000B77C0
  13344   lock inc qword ptr [rip + 0xa44b4]                        ; data_000B7800 = 18
  1334C   lea      rax, [rip + 0x785a5]                             ; rdata_0008B8F8 -> sub_06580
  13353   mov      qword ptr [rbx], rax                          
  13356   jmp      0x14081                                       
  1335B   mov      rcx, qword ptr [rip + 0xa40c6]                   ; data_000B7428 = 50399360
  13362   mov      r9d, 0x47                                     
  13368   lea      r8, [rip + 0x774f1]                              ; L"ParseAchievementEvent.cpp"
  1336F   mov      rax, qword ptr [rcx]                          
  13372   lea      edx, [r9 + 0x29]                              
  13376   call     qword ptr [rax + 0x18]                        
  13379   xor      edi, edi                                      
  1337B   mov      rbx, rax                                      
  1337E   test     rax, rax                                      
  13381   je       0x1407e                                       
  13387   mov      dword ptr [rax + 0xc], 1                      
  1338E   mov      dword ptr [rax + 8], 0xa                      
  13395   mov      qword ptr [rax + 0x10], rdi                   
  13399   mov      qword ptr [rbx + 0x18], rdi                   
  1339D   mov      qword ptr [rbx + 0x28], rdi                   
  133A1   mov      qword ptr [rbx + 0x30], rdi                   
  133A5   mov      dword ptr [rbx + 0x38], edi                   
  133A8   mov      qword ptr [rbx + 0x40], rdi                   
  133AC   lea      rax, [rip + 0x647a5]                             ; rdata_00077B58 -> sub_06580
  133B3   mov      qword ptr [rbx], rax                          
  133B6   mov      qword ptr [rbx + 0x48], rdi                   
  133BA   mov      qword ptr [rbx + 0x50], rdi                   
  133BE   mov      qword ptr [rbx + 0x58], rdi                   
  133C2   mov      qword ptr [rbx + 0x60], rdi                   
  133C6   lock inc qword ptr [rip + 0xa43f2]                        ; data_000B77C0
  133CE   lock inc qword ptr [rip + 0xa442a]                        ; data_000B7800 = 18
  133D6   lea      rax, [rip + 0x7854b]                             ; rdata_0008B928 -> sub_06580
  133DD   mov      qword ptr [rbx], rax                          
  133E0   jmp      0x14081                                       
  133E5   mov      rcx, qword ptr [rip + 0xa403c]                   ; data_000B7428 = 50399360
  133EC   mov      r9d, 0x48                                     
  133F2   lea      r8, [rip + 0x77467]                              ; L"ParseAchievementEvent.cpp"
  133F9   mov      rax, qword ptr [rcx]                          
  133FC   lea      edx, [r9 + 0x30]                              
  13400   call     qword ptr [rax + 0x18]                        
  13403   xor      edi, edi                                      
  13405   mov      rbx, rax                                      
  13408   test     rax, rax                                      
  1340B   je       0x1407e                                       
  13411   mov      dword ptr [rax + 0xc], 1                      
  13418   mov      dword ptr [rax + 8], 0xa                      
  1341F   mov      qword ptr [rax + 0x10], rdi                   
  13423   mov      qword ptr [rbx + 0x18], rdi                   
  13427   mov      qword ptr [rbx + 0x28], rdi                   
  1342B   mov      qword ptr [rbx + 0x30], rdi                   
  1342F   mov      dword ptr [rbx + 0x38], edi                   
  13432   mov      qword ptr [rbx + 0x40], rdi                   
  13436   lea      rax, [rip + 0x6471b]                             ; rdata_00077B58 -> sub_06580
  1343D   mov      qword ptr [rbx], rax                          
  13440   mov      qword ptr [rbx + 0x48], rdi                   
  13444   mov      qword ptr [rbx + 0x50], rdi                   
  13448   mov      qword ptr [rbx + 0x58], rdi                   
  1344C   mov      qword ptr [rbx + 0x60], rdi                   
  13450   lock inc qword ptr [rip + 0xa4368]                        ; data_000B77C0
  13458   lock inc qword ptr [rip + 0xa43a0]                        ; data_000B7800 = 18
  13460   lea      rax, [rip + 0x784f1]                             ; rdata_0008B958 -> sub_06580
  13467   mov      qword ptr [rbx], rax                          
  1346A   jmp      0x14081                                       
  1346F   mov      rcx, qword ptr [rip + 0xa3fb2]                   ; data_000B7428 = 50399360
  13476   mov      r9d, 0x49                                     
  1347C   lea      r8, [rip + 0x773dd]                              ; L"ParseAchievementEvent.cpp"
  13483   mov      rax, qword ptr [rcx]                          
  13486   lea      edx, [r9 + 0x2f]                              
  1348A   call     qword ptr [rax + 0x18]                        
  1348D   xor      edi, edi                                      
  1348F   mov      rbx, rax                                      
  13492   test     rax, rax                                      
  13495   je       0x1407e                                       
  1349B   mov      dword ptr [rax + 0xc], 1                      
  134A2   mov      dword ptr [rax + 8], 0xa                      
  134A9   mov      qword ptr [rax + 0x10], rdi                   
  134AD   mov      qword ptr [rbx + 0x18], rdi                   
  134B1   mov      qword ptr [rbx + 0x28], rdi                   
  134B5   mov      qword ptr [rbx + 0x30], rdi                   
  134B9   mov      dword ptr [rbx + 0x38], edi                   
  134BC   mov      qword ptr [rbx + 0x40], rdi                   
  134C0   lea      rax, [rip + 0x64691]                             ; rdata_00077B58 -> sub_06580
  134C7   mov      qword ptr [rbx], rax                          
  134CA   mov      qword ptr [rbx + 0x48], rdi                   
  134CE   mov      qword ptr [rbx + 0x50], rdi                   
  134D2   mov      qword ptr [rbx + 0x58], rdi                   
  134D6   mov      qword ptr [rbx + 0x60], rdi                   
  134DA   lock inc qword ptr [rip + 0xa42de]                        ; data_000B77C0
  134E2   lock inc qword ptr [rip + 0xa4316]                        ; data_000B7800 = 18
  134EA   lea      rax, [rip + 0x78497]                             ; rdata_0008B988 -> sub_06580
  134F1   mov      qword ptr [rbx], rax                          
  134F4   jmp      0x14081                                       
  134F9   mov      rcx, qword ptr [rip + 0xa3f28]                   ; data_000B7428 = 50399360
  13500   mov      r9d, 0x4a                                     
  13506   lea      r8, [rip + 0x77353]                              ; L"ParseAchievementEvent.cpp"
  1350D   mov      rax, qword ptr [rcx]                          
  13510   lea      edx, [r9 + 0x2e]                              
  13514   call     qword ptr [rax + 0x18]                        
  13517   xor      edi, edi                                      
  13519   mov      rbx, rax                                      
  1351C   test     rax, rax                                      
  1351F   je       0x1407e                                       
  13525   mov      dword ptr [rax + 0xc], 1                      
  1352C   mov      dword ptr [rax + 8], 0xa                      
  13533   mov      qword ptr [rax + 0x10], rdi                   
  13537   mov      qword ptr [rbx + 0x18], rdi                   
  1353B   mov      qword ptr [rbx + 0x28], rdi                   
  1353F   mov      qword ptr [rbx + 0x30], rdi                   
  13543   mov      dword ptr [rbx + 0x38], edi                   
  13546   mov      qword ptr [rbx + 0x40], rdi                   
  1354A   lea      rax, [rip + 0x64607]                             ; rdata_00077B58 -> sub_06580
  13551   mov      qword ptr [rbx], rax                          
  13554   mov      qword ptr [rbx + 0x48], rdi                   
  13558   mov      qword ptr [rbx + 0x50], rdi                   
  1355C   mov      qword ptr [rbx + 0x58], rdi                   
  13560   mov      qword ptr [rbx + 0x60], rdi                   
  13564   lock inc qword ptr [rip + 0xa4254]                        ; data_000B77C0
  1356C   lock inc qword ptr [rip + 0xa428c]                        ; data_000B7800 = 18
  13574   lea      rax, [rip + 0x7843d]                             ; rdata_0008B9B8 -> sub_06580
  1357B   mov      qword ptr [rbx], rax                          
  1357E   jmp      0x14081                                       
  13583   mov      rcx, qword ptr [rip + 0xa3e9e]                   ; data_000B7428 = 50399360
  1358A   mov      r9d, 0x4b                                     
  13590   lea      r8, [rip + 0x772c9]                              ; L"ParseAchievementEvent.cpp"
  13597   mov      rax, qword ptr [rcx]                          
  1359A   lea      edx, [r9 + 0x2d]                              
  1359E   call     qword ptr [rax + 0x18]                        
  135A1   xor      edi, edi                                      
  135A3   mov      rbx, rax                                      
  135A6   test     rax, rax                                      
  135A9   je       0x1407e                                       
  135AF   mov      dword ptr [rax + 0xc], 1                      
  135B6   mov      dword ptr [rax + 8], 0xa                      
  135BD   mov      qword ptr [rax + 0x10], rdi                   
  135C1   mov      qword ptr [rbx + 0x18], rdi                   
  135C5   mov      qword ptr [rbx + 0x28], rdi                   
  135C9   mov      qword ptr [rbx + 0x30], rdi                   
  135CD   mov      dword ptr [rbx + 0x38], edi                   
  135D0   mov      qword ptr [rbx + 0x40], rdi                   
  135D4   lea      rax, [rip + 0x6457d]                             ; rdata_00077B58 -> sub_06580
  135DB   mov      qword ptr [rbx], rax                          
  135DE   mov      qword ptr [rbx + 0x48], rdi                   
  135E2   mov      qword ptr [rbx + 0x50], rdi                   
  135E6   mov      qword ptr [rbx + 0x58], rdi                   
  135EA   mov      qword ptr [rbx + 0x60], rdi                   
  135EE   lock inc qword ptr [rip + 0xa41ca]                        ; data_000B77C0
  135F6   lock inc qword ptr [rip + 0xa4202]                        ; data_000B7800 = 18
  135FE   lea      rax, [rip + 0x783e3]                             ; rdata_0008B9E8 -> sub_06580
  13605   mov      qword ptr [rbx], rax                          
  13608   jmp      0x14081                                       
  1360D   mov      rcx, qword ptr [rip + 0xa3e14]                   ; data_000B7428 = 50399360
  13614   mov      r9d, 0x4c                                     
  1361A   lea      r8, [rip + 0x7723f]                              ; L"ParseAchievementEvent.cpp"
  13621   mov      rax, qword ptr [rcx]                          
  13624   lea      edx, [r9 + 0x24]                              
  13628   call     qword ptr [rax + 0x18]                        
  1362B   xor      edi, edi                                      
  1362D   mov      rbx, rax                                      
  13630   test     rax, rax                                      
  13633   je       0x1407e                                       
  13639   mov      dword ptr [rax + 0xc], 1                      
  13640   mov      dword ptr [rax + 8], 0xa                      
  13647   mov      qword ptr [rax + 0x10], rdi                   
  1364B   mov      qword ptr [rbx + 0x18], rdi                   
  1364F   mov      qword ptr [rbx + 0x28], rdi                   
  13653   mov      qword ptr [rbx + 0x30], rdi                   
  13657   mov      dword ptr [rbx + 0x38], edi                   
  1365A   mov      qword ptr [rbx + 0x40], rdi                   
  1365E   lea      rax, [rip + 0x644f3]                             ; rdata_00077B58 -> sub_06580
  13665   mov      qword ptr [rbx], rax                          
  13668   mov      qword ptr [rbx + 0x48], rdi                   
  1366C   mov      qword ptr [rbx + 0x50], rdi                   
  13670   mov      qword ptr [rbx + 0x58], rdi                   
  13674   mov      qword ptr [rbx + 0x60], rdi                   
  13678   lock inc qword ptr [rip + 0xa4140]                        ; data_000B77C0
  13680   lock inc qword ptr [rip + 0xa4178]                        ; data_000B7800 = 18
  13688   lea      rax, [rip + 0x78389]                             ; rdata_0008BA18 -> sub_06580
  1368F   mov      qword ptr [rbx], rax                          
  13692   jmp      0x14081                                       
  13697   mov      rcx, qword ptr [rip + 0xa3d8a]                   ; data_000B7428 = 50399360
  1369E   mov      r9d, 0x4d                                     
  136A4   lea      r8, [rip + 0x771b5]                              ; L"ParseAchievementEvent.cpp"
  136AB   mov      rax, qword ptr [rcx]                          
  136AE   lea      edx, [r9 + 0x23]                              
  136B2   call     qword ptr [rax + 0x18]                        
  136B5   xor      edi, edi                                      
  136B7   mov      rbx, rax                                      
  136BA   test     rax, rax                                      
  136BD   je       0x1407e                                       
  136C3   mov      dword ptr [rax + 0xc], 1                      
  136CA   mov      dword ptr [rax + 8], 0xa                      
  136D1   mov      qword ptr [rax + 0x10], rdi                   
  136D5   mov      qword ptr [rbx + 0x18], rdi                   
  136D9   mov      qword ptr [rbx + 0x28], rdi                   
  136DD   mov      qword ptr [rbx + 0x30], rdi                   
  136E1   mov      dword ptr [rbx + 0x38], edi                   
  136E4   mov      qword ptr [rbx + 0x40], rdi                   
  136E8   lea      rax, [rip + 0x64469]                             ; rdata_00077B58 -> sub_06580
  136EF   mov      qword ptr [rbx], rax                          
  136F2   mov      qword ptr [rbx + 0x48], rdi                   
  136F6   mov      qword ptr [rbx + 0x50], rdi                   
  136FA   mov      qword ptr [rbx + 0x58], rdi                   
  136FE   mov      qword ptr [rbx + 0x60], rdi                   
  13702   lock inc qword ptr [rip + 0xa40b6]                        ; data_000B77C0
  1370A   lock inc qword ptr [rip + 0xa40ee]                        ; data_000B7800 = 18
  13712   lea      rax, [rip + 0x7832f]                             ; rdata_0008BA48 -> sub_06580
  13719   mov      qword ptr [rbx], rax                          
  1371C   jmp      0x14081                                       
  13721   mov      rcx, qword ptr [rip + 0xa3d00]                   ; data_000B7428 = 50399360
  13728   mov      r9d, 0x4e                                     
  1372E   lea      r8, [rip + 0x7712b]                              ; L"ParseAchievementEvent.cpp"
  13735   mov      rax, qword ptr [rcx]                          
  13738   lea      edx, [r9 + 0x22]                              
  1373C   call     qword ptr [rax + 0x18]                        
  1373F   xor      edi, edi                                      
  13741   mov      rbx, rax                                      
  13744   test     rax, rax                                      
  13747   je       0x1407e                                       
  1374D   mov      dword ptr [rax + 0xc], 1                      
  13754   mov      dword ptr [rax + 8], 0xa                      
  1375B   mov      qword ptr [rax + 0x10], rdi                   
  1375F   mov      qword ptr [rbx + 0x18], rdi                   
  13763   mov      qword ptr [rbx + 0x28], rdi                   
  13767   mov      qword ptr [rbx + 0x30], rdi                   
  1376B   mov      dword ptr [rbx + 0x38], edi                   
  1376E   mov      qword ptr [rbx + 0x40], rdi                   
  13772   lea      rax, [rip + 0x643df]                             ; rdata_00077B58 -> sub_06580
  13779   mov      qword ptr [rbx], rax                          
  1377C   mov      qword ptr [rbx + 0x48], rdi                   
  13780   mov      qword ptr [rbx + 0x50], rdi                   
  13784   mov      qword ptr [rbx + 0x58], rdi                   
  13788   mov      qword ptr [rbx + 0x60], rdi                   
  1378C   lock inc qword ptr [rip + 0xa402c]                        ; data_000B77C0
  13794   lock inc qword ptr [rip + 0xa4064]                        ; data_000B7800 = 18
  1379C   lea      rax, [rip + 0x782d5]                             ; rdata_0008BA78 -> sub_06580
  137A3   mov      qword ptr [rbx], rax                          
  137A6   jmp      0x14081                                       
  137AB   mov      rcx, qword ptr [rip + 0xa3c76]                   ; data_000B7428 = 50399360
  137B2   mov      r9d, 0x4f                                     
  137B8   lea      r8, [rip + 0x770a1]                              ; L"ParseAchievementEvent.cpp"
  137BF   mov      rax, qword ptr [rcx]                          
  137C2   lea      edx, [r9 + 0x21]                              
  137C6   call     qword ptr [rax + 0x18]                        
  137C9   xor      edi, edi                                      
  137CB   mov      rbx, rax                                      
  137CE   test     rax, rax                                      
  137D1   je       0x1407e                                       
  137D7   mov      dword ptr [rax + 0xc], 1                      
  137DE   mov      dword ptr [rax + 8], 0xa                      
  137E5   mov      qword ptr [rax + 0x10], rdi                   
  137E9   mov      qword ptr [rbx + 0x18], rdi                   
  137ED   mov      qword ptr [rbx + 0x28], rdi                   
  137F1   mov      qword ptr [rbx + 0x30], rdi                   
  137F5   mov      dword ptr [rbx + 0x38], edi                   
  137F8   mov      qword ptr [rbx + 0x40], rdi                   
  137FC   lea      rax, [rip + 0x64355]                             ; rdata_00077B58 -> sub_06580
  13803   mov      qword ptr [rbx], rax                          
  13806   mov      qword ptr [rbx + 0x48], rdi                   
  1380A   mov      qword ptr [rbx + 0x50], rdi                   
  1380E   mov      qword ptr [rbx + 0x58], rdi                   
  13812   mov      qword ptr [rbx + 0x60], rdi                   
  13816   lock inc qword ptr [rip + 0xa3fa2]                        ; data_000B77C0
  1381E   lock inc qword ptr [rip + 0xa3fda]                        ; data_000B7800 = 18
  13826   lea      rax, [rip + 0x7827b]                             ; rdata_0008BAA8 -> sub_06580
  1382D   mov      qword ptr [rbx], rax                          
  13830   jmp      0x14081                                       
  13835   mov      rcx, qword ptr [rip + 0xa3bec]                   ; data_000B7428 = 50399360
  1383C   mov      r9d, 0x50                                     
  13842   lea      r8, [rip + 0x77017]                              ; L"ParseAchievementEvent.cpp"
  13849   mov      rax, qword ptr [rcx]                          
  1384C   lea      edx, [r9 + 0x48]                              
  13850   call     qword ptr [rax + 0x18]                        
  13853   xor      edi, edi                                      
  13855   mov      rbx, rax                                      
  13858   test     rax, rax                                      
  1385B   je       0x1407e                                       
  13861   mov      dword ptr [rax + 0xc], 1                      
  13868   mov      dword ptr [rax + 8], 0xa                      
  1386F   mov      qword ptr [rax + 0x10], rdi                   
  13873   mov      qword ptr [rbx + 0x18], rdi                   
  13877   mov      qword ptr [rbx + 0x28], rdi                   
  1387B   mov      qword ptr [rbx + 0x30], rdi                   
  1387F   mov      dword ptr [rbx + 0x38], edi                   
  13882   mov      qword ptr [rbx + 0x40], rdi                   
  13886   lea      rax, [rip + 0x642cb]                             ; rdata_00077B58 -> sub_06580
  1388D   mov      qword ptr [rbx], rax                          
  13890   mov      qword ptr [rbx + 0x48], rdi                   
  13894   mov      qword ptr [rbx + 0x50], rdi                   
  13898   mov      qword ptr [rbx + 0x58], rdi                   
  1389C   mov      qword ptr [rbx + 0x60], rdi                   
  138A0   lock inc qword ptr [rip + 0xa3f18]                        ; data_000B77C0
  138A8   lock inc qword ptr [rip + 0xa3f50]                        ; data_000B7800 = 18
  138B0   lea      rax, [rip + 0x78221]                             ; rdata_0008BAD8 -> sub_06580
  138B7   mov      qword ptr [rbx], rax                          
  138BA   jmp      0x14081                                       
  138BF   mov      rcx, qword ptr [rip + 0xa3b62]                   ; data_000B7428 = 50399360
  138C6   mov      r9d, 0x51                                     
  138CC   lea      r8, [rip + 0x76f8d]                              ; L"ParseAchievementEvent.cpp"
  138D3   mov      rax, qword ptr [rcx]                          
  138D6   lea      edx, [r9 + 0x47]                              
  138DA   call     qword ptr [rax + 0x18]                        
  138DD   xor      edi, edi                                      
  138DF   mov      rbx, rax                                      
  138E2   test     rax, rax                                      
  138E5   je       0x1407e                                       
  138EB   mov      dword ptr [rax + 0xc], 1                      
  138F2   mov      dword ptr [rax + 8], 0xa                      
  138F9   mov      qword ptr [rax + 0x10], rdi                   
  138FD   mov      qword ptr [rbx + 0x18], rdi                   
  13901   mov      qword ptr [rbx + 0x28], rdi                   
  13905   mov      qword ptr [rbx + 0x30], rdi                   
  13909   mov      dword ptr [rbx + 0x38], edi                   
  1390C   mov      qword ptr [rbx + 0x40], rdi                   
  13910   lea      rax, [rip + 0x64241]                             ; rdata_00077B58 -> sub_06580
  13917   mov      qword ptr [rbx], rax                          
  1391A   mov      qword ptr [rbx + 0x48], rdi                   
  1391E   mov      qword ptr [rbx + 0x50], rdi                   
  13922   mov      qword ptr [rbx + 0x58], rdi                   
  13926   mov      qword ptr [rbx + 0x60], rdi                   
  1392A   lock inc qword ptr [rip + 0xa3e8e]                        ; data_000B77C0
  13932   lock inc qword ptr [rip + 0xa3ec6]                        ; data_000B7800 = 18
  1393A   lea      rax, [rip + 0x781c7]                             ; rdata_0008BB08 -> sub_06580
  13941   mov      qword ptr [rbx], rax                          
  13944   jmp      0x14081                                       
  13949   mov      rcx, qword ptr [rip + 0xa3ad8]                   ; data_000B7428 = 50399360
  13950   mov      r9d, 0x52                                     
  13956   lea      r8, [rip + 0x76f03]                              ; L"ParseAchievementEvent.cpp"
  1395D   mov      rax, qword ptr [rcx]                          
  13960   lea      edx, [r9 + 0x2e]                              
  13964   call     qword ptr [rax + 0x18]                        
  13967   xor      edi, edi                                      
  13969   mov      rbx, rax                                      
  1396C   test     rax, rax                                      
  1396F   je       0x1407e                                       
  13975   mov      dword ptr [rax + 0xc], 1                      
  1397C   mov      dword ptr [rax + 8], 0xa                      
  13983   mov      qword ptr [rax + 0x10], rdi                   
  13987   mov      qword ptr [rbx + 0x18], rdi                   
  1398B   mov      qword ptr [rbx + 0x28], rdi                   
  1398F   mov      qword ptr [rbx + 0x30], rdi                   
  13993   mov      dword ptr [rbx + 0x38], edi                   
  13996   mov      qword ptr [rbx + 0x40], rdi                   
  1399A   lea      rax, [rip + 0x641b7]                             ; rdata_00077B58 -> sub_06580
  139A1   mov      qword ptr [rbx], rax                          
  139A4   mov      qword ptr [rbx + 0x48], rdi                   
  139A8   mov      qword ptr [rbx + 0x50], rdi                   
  139AC   mov      qword ptr [rbx + 0x58], rdi                   
  139B0   mov      qword ptr [rbx + 0x60], rdi                   
  139B4   lock inc qword ptr [rip + 0xa3e04]                        ; data_000B77C0
  139BC   lock inc qword ptr [rip + 0xa3e3c]                        ; data_000B7800 = 18
  139C4   lea      rax, [rip + 0x7816d]                             ; rdata_0008BB38 -> sub_06580
  139CB   mov      qword ptr [rbx], rax                          
  139CE   jmp      0x14081                                       
  139D3   mov      rcx, qword ptr [rip + 0xa3a4e]                   ; data_000B7428 = 50399360
  139DA   lea      r8, [rip + 0x76e7f]                              ; L"ParseAchievementEvent.cpp"
  139E1   mov      r9d, 0x53                                     
  139E7   mov      rax, qword ptr [rcx]                          
  139EA   mov      edx, 0xd8                                     
  139EF   call     qword ptr [rax + 0x18]                        
  139F2   xor      edi, edi                                      
  139F4   mov      rbx, rax                                      
  139F7   test     rax, rax                                      
  139FA   je       0x1407e                                       
  13A00   mov      dword ptr [rax + 0xc], 1                      
  13A07   mov      dword ptr [rax + 8], 0xa                      
  13A0E   mov      qword ptr [rax + 0x10], rdi                   
  13A12   mov      qword ptr [rbx + 0x18], rdi                   
  13A16   mov      qword ptr [rbx + 0x28], rdi                   
  13A1A   mov      qword ptr [rbx + 0x30], rdi                   
  13A1E   mov      dword ptr [rbx + 0x38], edi                   
  13A21   mov      qword ptr [rbx + 0x40], rdi                   
  13A25   lea      rax, [rip + 0x6412c]                             ; rdata_00077B58 -> sub_06580
  13A2C   mov      qword ptr [rbx], rax                          
  13A2F   mov      qword ptr [rbx + 0x48], rdi                   
  13A33   mov      qword ptr [rbx + 0x50], rdi                   
  13A37   mov      qword ptr [rbx + 0x58], rdi                   
  13A3B   mov      qword ptr [rbx + 0x60], rdi                   
  13A3F   lock inc qword ptr [rip + 0xa3d79]                        ; data_000B77C0
  13A47   lock inc qword ptr [rip + 0xa3db1]                        ; data_000B7800 = 18
  13A4F   lea      rax, [rip + 0x78112]                             ; rdata_0008BB68 -> sub_06580
  13A56   mov      qword ptr [rbx], rax                          
  13A59   jmp      0x14081                                       
  13A5E   mov      rcx, qword ptr [rip + 0xa39c3]                   ; data_000B7428 = 50399360
  13A65   mov      r9d, 0x54                                     
  13A6B   lea      r8, [rip + 0x76dee]                              ; L"ParseAchievementEvent.cpp"
  13A72   mov      rax, qword ptr [rcx]                          
  13A75   lea      edx, [r9 + 0x24]                              
  13A79   call     qword ptr [rax + 0x18]                        
  13A7C   xor      edi, edi                                      
  13A7E   mov      rbx, rax                                      
  13A81   test     rax, rax                                      
  13A84   je       0x1407e                                       
  13A8A   mov      dword ptr [rax + 0xc], 1                      
  13A91   mov      dword ptr [rax + 8], 0xa                      
  13A98   mov      qword ptr [rax + 0x10], rdi                   
  13A9C   mov      qword ptr [rbx + 0x18], rdi                   
  13AA0   mov      qword ptr [rbx + 0x28], rdi                   
  13AA4   mov      qword ptr [rbx + 0x30], rdi                   
  13AA8   mov      dword ptr [rbx + 0x38], edi                   
  13AAB   mov      qword ptr [rbx + 0x40], rdi                   
  13AAF   lea      rax, [rip + 0x640a2]                             ; rdata_00077B58 -> sub_06580
  13AB6   mov      qword ptr [rbx], rax                          
  13AB9   mov      qword ptr [rbx + 0x48], rdi                   
  13ABD   mov      qword ptr [rbx + 0x50], rdi                   
  13AC1   mov      qword ptr [rbx + 0x58], rdi                   
  13AC5   mov      qword ptr [rbx + 0x60], rdi                   
  13AC9   lock inc qword ptr [rip + 0xa3cef]                        ; data_000B77C0
  13AD1   lock inc qword ptr [rip + 0xa3d27]                        ; data_000B7800 = 18
  13AD9   lea      rax, [rip + 0x780b8]                             ; rdata_0008BB98 -> sub_06580
  13AE0   mov      qword ptr [rbx], rax                          
  13AE3   jmp      0x14081                                       
  13AE8   mov      rcx, qword ptr [rip + 0xa3939]                   ; data_000B7428 = 50399360
  13AEF   lea      r8, [rip + 0x76d6a]                              ; L"ParseAchievementEvent.cpp"
  13AF6   mov      r9d, 0x55                                     
  13AFC   mov      rax, qword ptr [rcx]                          
  13AFF   mov      edx, 0xe0                                     
  13B04   call     qword ptr [rax + 0x18]                        
  13B07   xor      edi, edi                                      
  13B09   mov      rbx, rax                                      
  13B0C   test     rax, rax                                      
  13B0F   je       0x1407e                                       
  13B15   mov      dword ptr [rax + 0xc], 1                      
  13B1C   mov      dword ptr [rax + 8], 0xa                      
  13B23   mov      qword ptr [rax + 0x10], rdi                   
  13B27   mov      qword ptr [rbx + 0x18], rdi                   
  13B2B   mov      qword ptr [rbx + 0x28], rdi                   
  13B2F   mov      qword ptr [rbx + 0x30], rdi                   
  13B33   mov      dword ptr [rbx + 0x38], edi                   
  13B36   mov      qword ptr [rbx + 0x40], rdi                   
  13B3A   lea      rax, [rip + 0x64017]                             ; rdata_00077B58 -> sub_06580
  13B41   mov      qword ptr [rbx], rax                          
  13B44   mov      qword ptr [rbx + 0x48], rdi                   
  13B48   mov      qword ptr [rbx + 0x50], rdi                   
  13B4C   mov      qword ptr [rbx + 0x58], rdi                   
  13B50   mov      qword ptr [rbx + 0x60], rdi                   
  13B54   lock inc qword ptr [rip + 0xa3c64]                        ; data_000B77C0
  13B5C   lock inc qword ptr [rip + 0xa3c9c]                        ; data_000B7800 = 18
  13B64   lea      rax, [rip + 0x7805d]                             ; rdata_0008BBC8 -> sub_06580
  13B6B   mov      qword ptr [rbx], rax                          
  13B6E   jmp      0x14081                                       
  13B73   mov      rcx, qword ptr [rip + 0xa38ae]                   ; data_000B7428 = 50399360
  13B7A   mov      r9d, 0x56                                     
  13B80   lea      r8, [rip + 0x76cd9]                              ; L"ParseAchievementEvent.cpp"
  13B87   mov      rax, qword ptr [rcx]                          
  13B8A   lea      edx, [r9 + 0x1a]                              
  13B8E   call     qword ptr [rax + 0x18]                        
  13B91   xor      edi, edi                                      
  13B93   mov      rbx, rax                                      
  13B96   test     rax, rax                                      
  13B99   je       0x1407e                                       
  13B9F   mov      dword ptr [rax + 0xc], 1                      
  13BA6   mov      dword ptr [rax + 8], 0xa                      
  13BAD   mov      qword ptr [rax + 0x10], rdi                   
  13BB1   mov      qword ptr [rbx + 0x18], rdi                   
  13BB5   mov      qword ptr [rbx + 0x28], rdi                   
  13BB9   mov      qword ptr [rbx + 0x30], rdi                   
  13BBD   mov      dword ptr [rbx + 0x38], edi                   
  13BC0   mov      qword ptr [rbx + 0x40], rdi                   
  13BC4   lea      rax, [rip + 0x63f8d]                             ; rdata_00077B58 -> sub_06580
  13BCB   mov      qword ptr [rbx], rax                          
  13BCE   mov      qword ptr [rbx + 0x48], rdi                   
  13BD2   mov      qword ptr [rbx + 0x50], rdi                   
  13BD6   mov      qword ptr [rbx + 0x58], rdi                   
  13BDA   mov      qword ptr [rbx + 0x60], rdi                   
  13BDE   lock inc qword ptr [rip + 0xa3bda]                        ; data_000B77C0
  13BE6   lock inc qword ptr [rip + 0xa3c12]                        ; data_000B7800 = 18
  13BEE   lea      rax, [rip + 0x78003]                             ; rdata_0008BBF8 -> sub_06580
  13BF5   mov      qword ptr [rbx], rax                          
  13BF8   jmp      0x14081                                       
  13BFD   mov      rcx, qword ptr [rip + 0xa3824]                   ; data_000B7428 = 50399360
  13C04   mov      r9d, 0x57                                     
  13C0A   lea      r8, [rip + 0x76c4f]                              ; L"ParseAchievementEvent.cpp"
  13C11   mov      rax, qword ptr [rcx]                          
  13C14   lea      edx, [r9 + 0x21]                              
  13C18   call     qword ptr [rax + 0x18]                        
  13C1B   xor      edi, edi                                      
  13C1D   mov      rbx, rax                                      
  13C20   test     rax, rax                                      
  13C23   je       0x1407e                                       
  13C29   mov      dword ptr [rax + 0xc], 1                      
  13C30   mov      dword ptr [rax + 8], 0xa                      
  13C37   mov      qword ptr [rax + 0x10], rdi                   
  13C3B   mov      qword ptr [rbx + 0x18], rdi                   
  13C3F   mov      qword ptr [rbx + 0x28], rdi                   
  13C43   mov      qword ptr [rbx + 0x30], rdi                   
  13C47   mov      dword ptr [rbx + 0x38], edi                   
  13C4A   mov      qword ptr [rbx + 0x40], rdi                   
  13C4E   lea      rax, [rip + 0x63f03]                             ; rdata_00077B58 -> sub_06580
  13C55   mov      qword ptr [rbx], rax                          
  13C58   mov      qword ptr [rbx + 0x48], rdi                   
  13C5C   mov      qword ptr [rbx + 0x50], rdi                   
  13C60   mov      qword ptr [rbx + 0x58], rdi                   
  13C64   mov      qword ptr [rbx + 0x60], rdi                   
  13C68   lock inc qword ptr [rip + 0xa3b50]                        ; data_000B77C0
  13C70   lock inc qword ptr [rip + 0xa3b88]                        ; data_000B7800 = 18
  13C78   lea      rax, [rip + 0x77fa9]                             ; rdata_0008BC28 -> sub_06580
  13C7F   mov      qword ptr [rbx], rax                          
  13C82   jmp      0x14081                                       
  13C87   mov      rcx, qword ptr [rip + 0xa379a]                   ; data_000B7428 = 50399360
  13C8E   mov      r9d, 0x58                                     
  13C94   lea      r8, [rip + 0x76bc5]                              ; L"ParseAchievementEvent.cpp"
  13C9B   mov      rax, qword ptr [rcx]                          
  13C9E   lea      edx, [r9 + 0x28]                              
  13CA2   call     qword ptr [rax + 0x18]                        
  13CA5   xor      edi, edi                                      
  13CA7   mov      rbx, rax                                      
  13CAA   test     rax, rax                                      
  13CAD   je       0x1407e                                       
  13CB3   mov      dword ptr [rax + 0xc], 1                      
  13CBA   mov      dword ptr [rax + 8], 0xa                      
  13CC1   mov      qword ptr [rax + 0x10], rdi                   
  13CC5   mov      qword ptr [rbx + 0x18], rdi                   
  13CC9   mov      qword ptr [rbx + 0x28], rdi                   
  13CCD   mov      qword ptr [rbx + 0x30], rdi                   
  13CD1   mov      dword ptr [rbx + 0x38], edi                   
  13CD4   mov      qword ptr [rbx + 0x40], rdi                   
  13CD8   lea      rax, [rip + 0x63e79]                             ; rdata_00077B58 -> sub_06580
  13CDF   mov      qword ptr [rbx], rax                          
  13CE2   mov      qword ptr [rbx + 0x48], rdi                   
  13CE6   mov      qword ptr [rbx + 0x50], rdi                   
  13CEA   mov      qword ptr [rbx + 0x58], rdi                   
  13CEE   mov      qword ptr [rbx + 0x60], rdi                   
  13CF2   lock inc qword ptr [rip + 0xa3ac6]                        ; data_000B77C0
  13CFA   lock inc qword ptr [rip + 0xa3afe]                        ; data_000B7800 = 18
  13D02   lea      rax, [rip + 0x77f4f]                             ; rdata_0008BC58 -> sub_06580
  13D09   mov      qword ptr [rbx], rax                          
  13D0C   jmp      0x14081                                       
  13D11   mov      rcx, qword ptr [rip + 0xa3710]                   ; data_000B7428 = 50399360
  13D18   mov      r9d, 0x59                                     
  13D1E   lea      r8, [rip + 0x76b3b]                              ; L"ParseAchievementEvent.cpp"
  13D25   mov      rax, qword ptr [rcx]                          
  13D28   lea      edx, [r9 + 0x3f]                              
  13D2C   call     qword ptr [rax + 0x18]                        
  13D2F   xor      edi, edi                                      
  13D31   mov      rbx, rax                                      
  13D34   test     rax, rax                                      
  13D37   je       0x1407e                                       
  13D3D   mov      dword ptr [rax + 0xc], 1                      
  13D44   mov      dword ptr [rax + 8], 0xa                      
  13D4B   mov      qword ptr [rax + 0x10], rdi                   
  13D4F   mov      qword ptr [rbx + 0x18], rdi                   
  13D53   mov      qword ptr [rbx + 0x28], rdi                   
  13D57   mov      qword ptr [rbx + 0x30], rdi                   
  13D5B   mov      dword ptr [rbx + 0x38], edi                   
  13D5E   mov      qword ptr [rbx + 0x40], rdi                   
  13D62   lea      rax, [rip + 0x63def]                             ; rdata_00077B58 -> sub_06580
  13D69   mov      qword ptr [rbx], rax                          
  13D6C   mov      qword ptr [rbx + 0x48], rdi                   
  13D70   mov      qword ptr [rbx + 0x50], rdi                   
  13D74   mov      qword ptr [rbx + 0x58], rdi                   
  13D78   mov      qword ptr [rbx + 0x60], rdi                   
  13D7C   lock inc qword ptr [rip + 0xa3a3c]                        ; data_000B77C0
  13D84   lock inc qword ptr [rip + 0xa3a74]                        ; data_000B7800 = 18
  13D8C   lea      rax, [rip + 0x77ef5]                             ; rdata_0008BC88 -> sub_154E0
  13D93   mov      qword ptr [rbx + 0x88], rdi                   
  13D9A   mov      qword ptr [rbx], rax                          
  13D9D   jmp      0x14081                                       
  13DA2   sub      ecx, 0x70a                                    
  13DA8   je       0x13ff7                                       
  13DAE   sub      ecx, 0x63                                     
  13DB1   je       0x13f6d                                       
  13DB7   dec      ecx                                           
  13DB9   je       0x13ee3                                       
  13DBF   dec      ecx                                           
  13DC1   je       0x13e59                                       
  13DC7   dec      ecx                                           
  13DC9   jne      0x14086                                       
  13DCF   mov      rcx, qword ptr [rip + 0xa3652]                   ; data_000B7428 = 50399360
  13DD6   mov      r9d, 0x5e                                     
  13DDC   lea      r8, [rip + 0x76a7d]                              ; L"ParseAchievementEvent.cpp"
  13DE3   mov      rax, qword ptr [rcx]                          
  13DE6   lea      edx, [r9 + 0x12]                              
  13DEA   call     qword ptr [rax + 0x18]                        
  13DED   xor      edi, edi                                      
  13DEF   mov      rbx, rax                                      
  13DF2   test     rax, rax                                      
  13DF5   je       0x1407e                                       
  13DFB   mov      dword ptr [rax + 0xc], 1                      
  13E02   mov      dword ptr [rax + 8], 0xa                      
  13E09   mov      qword ptr [rax + 0x10], rdi                   
  13E0D   mov      qword ptr [rbx + 0x18], rdi                   
  13E11   mov      qword ptr [rbx + 0x28], rdi                   
  13E15   mov      qword ptr [rbx + 0x30], rdi                   
  13E19   mov      dword ptr [rbx + 0x38], edi                   
  13E1C   mov      qword ptr [rbx + 0x40], rdi                   
  13E20   lea      rax, [rip + 0x63d31]                             ; rdata_00077B58 -> sub_06580
  13E27   mov      qword ptr [rbx], rax                          
  13E2A   mov      qword ptr [rbx + 0x48], rdi                   
  13E2E   mov      qword ptr [rbx + 0x50], rdi                   
  13E32   mov      qword ptr [rbx + 0x58], rdi                   
  13E36   mov      qword ptr [rbx + 0x60], rdi                   
  13E3A   lock inc qword ptr [rip + 0xa397e]                        ; data_000B77C0
  13E42   lock inc qword ptr [rip + 0xa39b6]                        ; data_000B7800 = 18
  13E4A   lea      rax, [rip + 0x78017]                             ; rdata_0008BE68 -> sub_06580
  13E51   mov      qword ptr [rbx], rax                          
  13E54   jmp      0x14081                                       
  13E59   mov      rcx, qword ptr [rip + 0xa35c8]                   ; data_000B7428 = 50399360
  13E60   mov      r9d, 0x5d                                     
  13E66   lea      r8, [rip + 0x769f3]                              ; L"ParseAchievementEvent.cpp"
  13E6D   mov      rax, qword ptr [rcx]                          
  13E70   lea      edx, [r9 + 0x13]                              
  13E74   call     qword ptr [rax + 0x18]                        
  13E77   xor      edi, edi                                      
  13E79   mov      rbx, rax                                      
  13E7C   test     rax, rax                                      
  13E7F   je       0x1407e                                       
  13E85   mov      dword ptr [rax + 0xc], 1                      
  13E8C   mov      dword ptr [rax + 8], 0xa                      
  13E93   mov      qword ptr [rax + 0x10], rdi                   
  13E97   mov      qword ptr [rbx + 0x18], rdi                   
  13E9B   mov      qword ptr [rbx + 0x28], rdi                   
  13E9F   mov      qword ptr [rbx + 0x30], rdi                   
  13EA3   mov      dword ptr [rbx + 0x38], edi                   
  13EA6   mov      qword ptr [rbx + 0x40], rdi                   
  13EAA   lea      rax, [rip + 0x63ca7]                             ; rdata_00077B58 -> sub_06580
  13EB1   mov      qword ptr [rbx], rax                          
  13EB4   mov      qword ptr [rbx + 0x48], rdi                   
  13EB8   mov      qword ptr [rbx + 0x50], rdi                   
  13EBC   mov      qword ptr [rbx + 0x58], rdi                   
  13EC0   mov      qword ptr [rbx + 0x60], rdi                   
  13EC4   lock inc qword ptr [rip + 0xa38f4]                        ; data_000B77C0
  13ECC   lock inc qword ptr [rip + 0xa392c]                        ; data_000B7800 = 18
  13ED4   lea      rax, [rip + 0x77f5d]                             ; rdata_0008BE38 -> sub_06580
  13EDB   mov      qword ptr [rbx], rax                          
  13EDE   jmp      0x14081                                       
  13EE3   mov      rcx, qword ptr [rip + 0xa353e]                   ; data_000B7428 = 50399360
  13EEA   mov      r9d, 0x5c                                     
  13EF0   lea      r8, [rip + 0x76969]                              ; L"ParseAchievementEvent.cpp"
  13EF7   mov      rax, qword ptr [rcx]                          
  13EFA   lea      edx, [r9 + 0x1c]                              
  13EFE   call     qword ptr [rax + 0x18]                        
  13F01   xor      edi, edi                                      
  13F03   mov      rbx, rax                                      
  13F06   test     rax, rax                                      
  13F09   je       0x1407e                                       
  13F0F   mov      dword ptr [rax + 0xc], 1                      
  13F16   mov      dword ptr [rax + 8], 0xa                      
  13F1D   mov      qword ptr [rax + 0x10], rdi                   
  13F21   mov      qword ptr [rbx + 0x18], rdi                   
  13F25   mov      qword ptr [rbx + 0x28], rdi                   
  13F29   mov      qword ptr [rbx + 0x30], rdi                   
  13F2D   mov      dword ptr [rbx + 0x38], edi                   
  13F30   mov      qword ptr [rbx + 0x40], rdi                   
  13F34   lea      rax, [rip + 0x63c1d]                             ; rdata_00077B58 -> sub_06580
  13F3B   mov      qword ptr [rbx], rax                          
  13F3E   mov      qword ptr [rbx + 0x48], rdi                   
  13F42   mov      qword ptr [rbx + 0x50], rdi                   
  13F46   mov      qword ptr [rbx + 0x58], rdi                   
  13F4A   mov      qword ptr [rbx + 0x60], rdi                   
  13F4E   lock inc qword ptr [rip + 0xa386a]                        ; data_000B77C0
  13F56   lock inc qword ptr [rip + 0xa38a2]                        ; data_000B7800 = 18
  13F5E   lea      rax, [rip + 0x77ea3]                             ; rdata_0008BE08 -> sub_06580
  13F65   mov      qword ptr [rbx], rax                          
  13F68   jmp      0x14081                                       
  13F6D   mov      rcx, qword ptr [rip + 0xa34b4]                   ; data_000B7428 = 50399360
  13F74   mov      r9d, 0x5b                                     
  13F7A   lea      r8, [rip + 0x768df]                              ; L"ParseAchievementEvent.cpp"
  13F81   mov      rax, qword ptr [rcx]                          
  13F84   lea      edx, [r9 + 0x1d]                              
  13F88   call     qword ptr [rax + 0x18]                        
  13F8B   xor      edi, edi                                      
  13F8D   mov      rbx, rax                                      
  13F90   test     rax, rax                                      
  13F93   je       0x1407e                                       
  13F99   mov      dword ptr [rax + 0xc], 1                      
  13FA0   mov      dword ptr [rax + 8], 0xa                      
  13FA7   mov      qword ptr [rax + 0x10], rdi                   
  13FAB   mov      qword ptr [rbx + 0x18], rdi                   
  13FAF   mov      qword ptr [rbx + 0x28], rdi                   
  13FB3   mov      qword ptr [rbx + 0x30], rdi                   
  13FB7   mov      dword ptr [rbx + 0x38], edi                   
  13FBA   mov      qword ptr [rbx + 0x40], rdi                   
  13FBE   lea      rax, [rip + 0x63b93]                             ; rdata_00077B58 -> sub_06580
  13FC5   mov      qword ptr [rbx], rax                          
  13FC8   mov      qword ptr [rbx + 0x48], rdi                   
  13FCC   mov      qword ptr [rbx + 0x50], rdi                   
  13FD0   mov      qword ptr [rbx + 0x58], rdi                   
  13FD4   mov      qword ptr [rbx + 0x60], rdi                   
  13FD8   lock inc qword ptr [rip + 0xa37e0]                        ; data_000B77C0
  13FE0   lock inc qword ptr [rip + 0xa3818]                        ; data_000B7800 = 18
  13FE8   lea      rax, [rip + 0x77de9]                             ; rdata_0008BDD8 -> sub_06580
  13FEF   mov      qword ptr [rbx], rax                          
  13FF2   jmp      0x14081                                       
  13FF7   mov      rcx, qword ptr [rip + 0xa342a]                   ; data_000B7428 = 50399360
  13FFE   mov      r9d, 0x5a                                     
  14004   lea      r8, [rip + 0x76855]                              ; L"ParseAchievementEvent.cpp"
  1400B   mov      rax, qword ptr [rcx]                          
  1400E   lea      edx, [r9 + 0x26]                              
  14012   call     qword ptr [rax + 0x18]                        
  14015   xor      edi, edi                                      
  14017   mov      rbx, rax                                      
  1401A   test     rax, rax                                      
  1401D   je       0x1407e                                       
  1401F   mov      dword ptr [rax + 0xc], 1                      
  14026   mov      dword ptr [rax + 8], 0xa                      
  1402D   mov      qword ptr [rax + 0x10], rdi                   
  14031   mov      qword ptr [rbx + 0x18], rdi                   
  14035   mov      qword ptr [rbx + 0x28], rdi                   
  14039   mov      qword ptr [rbx + 0x30], rdi                   
  1403D   mov      dword ptr [rbx + 0x38], edi                   
  14040   mov      qword ptr [rbx + 0x40], rdi                   
  14044   lea      rax, [rip + 0x63b0d]                             ; rdata_00077B58 -> sub_06580
  1404B   mov      qword ptr [rbx], rax                          
  1404E   mov      qword ptr [rbx + 0x48], rdi                   
  14052   mov      qword ptr [rbx + 0x50], rdi                   
  14056   mov      qword ptr [rbx + 0x58], rdi                   
  1405A   mov      qword ptr [rbx + 0x60], rdi                   
  1405E   lock inc qword ptr [rip + 0xa375a]                        ; data_000B77C0
  14066   lock inc qword ptr [rip + 0xa3792]                        ; data_000B7800 = 18
  1406E   lea      rax, [rip + 0x77c43]                             ; rdata_0008BCB8 -> sub_15580
  14075   mov      qword ptr [rbx + 0x70], rdi                   
  14079   mov      qword ptr [rbx], rax                          
  1407C   jmp      0x14081                                       
  1407E   mov      rbx, rdi                                      
  14081   test     rbx, rbx                                      
  14084   jne      0x140a2                                       
  14086   mov      qword ptr [rsp + 0x30], rbp                   
  1408B   lea      r9, [rip + 0x7680e]                              ; L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d"
  14092   mov      r8d, 0x63                                     
  14098   mov      qword ptr [rsp + 0x28], r14                   
  1409D   jmp      0x14289                                       
  140A2   mov      rax, qword ptr [rsp + 0x48]                   
  140A7   mov      qword ptr [rbx + 0x18], rbp                   
  140AB   mov      qword ptr [rbx + 0x28], r14                   
  140AF   mov      qword ptr [rbx + 0x20], rax                   
  140B3   mov      rax, qword ptr [rsp + 0x50]                   
  140B8   mov      word ptr [rbx + 0x38], si                     
  140BC   mov      qword ptr [rbx + 0x30], rax                   
  140C0   movzx    eax, word ptr [rsp + 0xb0]                    
  140C8   mov      qword ptr [rbx + 0x40], r13                   
  140CC   mov      word ptr [rbx + 0x3a], ax                     
  140D0   movsxd   r14, dword ptr [r13 + 0x10]                   
  140D4   mov      rsi, qword ptr [r13]                          
  140D8   mov      rbp, rdi                                      
  140DB   test     r14, r14                                      
  140DE   jle      0x141d2                                       
  140E4   add      rsi, 0x18                                     
  140E8   nop      dword ptr [rax + rax]                         
  140F0   movsxd   rax, dword ptr [rsi]                          
  140F3   movsxd   r10, dword ptr [rsi - 8]                      
  140F7   add      rax, r12                                      
  140FA   add      r10, rbx                                      
  140FD   cmp      r15, rax                                      
  14100   jb       0x14250                                       
  14106   movsxd   rax, dword ptr [rsi - 0x10]                   
  1410A   cmp      eax, 5                                        
  1410D   ja       0x141c2                                       
  14113   lea      rdx, [rip - 0x1411a]                             ; rva_00000000(??)
  1411A   mov      ecx, dword ptr [rdx + rax*4 + 0x143e0]        
  14121   add      rcx, rdx                                      
  14124   jmp      rcx                                           
  14126   movsx    edx, word ptr [r12]                           
  1412B   add      r12, 2                                        
  1412F   mov      dword ptr [rsp + 0xc0], edi                   
  14136   lea      eax, [rdx + rdx]                              
  14139   movsxd   r13, eax                                      
  1413C   add      r13, r12                                      
  1413F   cmp      r15, r13                                      
  14142   jb       0x1422c                                       
  14148   lea      r9, [rsp + 0xc0]                              
  14150   mov      r8, r10                                       
  14153   mov      rcx, r12                                      
  14156   call     0x65f0                                           ; sub_065F0
  1415B   test     al, al                                        
  1415D   je       0x14208                                       
  14163   movsxd   rcx, dword ptr [rsi - 4]                      
  14167   movzx    eax, word ptr [rsp + 0xc0]                    
  1416F   mov      r12, r13                                      
  14172   mov      word ptr [rcx + rbx], ax                      
  14176   jmp      0x141c2                                       
  14178   movzx    eax, byte ptr [r12]                           
  1417D   inc      r12                                           
  14180   mov      byte ptr [r10], al                            
  14183   jmp      0x141c2                                       
  14185   movzx    eax, word ptr [r12]                           
  1418A   add      r12, 2                                        
  1418E   mov      word ptr [r10], ax                            
  14192   jmp      0x141c2                                       
  14194   mov      eax, dword ptr [r12]                          
  14198   add      r12, 4                                        
  1419C   mov      dword ptr [r10], eax                          
  1419F   jmp      0x141c2                                       
  141A1   mov      rax, qword ptr [r12]                          
  141A5   add      r12, 8                                        
  141A9   mov      qword ptr [r10], rax                          
  141AC   jmp      0x141c2                                       
  141AE   mov      rax, qword ptr [r12]                          
  141B2   add      r12, 0x10                                     
  141B6   mov      qword ptr [r10], rax                          
  141B9   mov      rax, qword ptr [r12 - 8]                      
  141BE   mov      qword ptr [r10 + 8], rax                      
  141C2   inc      rbp                                           
  141C5   add      rsi, 0x20                                     
  141C9   cmp      rbp, r14                                      
  141CC   jl       0x140f0                                       
  141D2   mov      rax, rbx                                      
  141D5   mov      rdi, qword ptr [rsp + 0x78]                   
  141DA   mov      rbx, qword ptr [rsp + 0x90]                   
  141E2   mov      rsi, qword ptr [rsp + 0x80]                   
  141EA   mov      rbp, qword ptr [rsp + 0x88]                   
  141F2   mov      r13, qword ptr [rsp + 0x70]                   
  141F7   mov      r14, qword ptr [rsp + 0x68]                   
  141FC   add      rsp, 0x98                                     
  14203   pop      r15                                           
  14205   pop      r12                                           
  14207   ret                                                    
  14208   lea      rdx, [rip + 0x76651]                             ; L"ParseAchievementEvent.cpp"
  1420F   mov      r8d, 0x8e                                     
  14215   mov      rcx, rbx                                      
  14218   call     0x14c0                                           ; RefCnt_Release
  1421D   lea      r9, [rip + 0x768fc]                              ; L"[achievement-parse], create event failed; string allocation failed, event-id:%d, pcdbid:%I64x, time:%I64d"
  14224   mov      r8d, 0x8f                                     
  1422A   jmp      0x14272                                       
  1422C   lea      rdx, [rip + 0x7662d]                             ; L"ParseAchievementEvent.cpp"
  14233   mov      r8d, 0x88                                     
  14239   mov      rcx, rbx                                      
  1423C   call     0x14c0                                           ; RefCnt_Release
  14241   lea      r9, [rip + 0x767f8]                              ; L"[achievement-parse], create event failed; decompose string failed, event-id:%d, pcdbid:%I64x, time:%I64d"
  14248   mov      r8d, 0x89                                     
  1424E   jmp      0x14272                                       
  14250   lea      rdx, [rip + 0x76609]                             ; L"ParseAchievementEvent.cpp"
  14257   mov      r8d, 0x77                                     
  1425D   mov      rcx, rbx                                      
  14260   call     0x14c0                                           ; RefCnt_Release
  14265   lea      r9, [rip + 0x76704]                              ; L"[achievement-parse], create event failed; decompose failed, event-id:%d, pcdbid:%I64x, time:%I64d"
  1426C   mov      r8d, 0x78                                     
  14272   mov      r11, qword ptr [rsp + 0xc8]                   
  1427A   mov      rax, qword ptr [rsp + 0x40]                   
  1427F   mov      qword ptr [rsp + 0x30], r11                   
  14284   mov      qword ptr [rsp + 0x28], rax                   
  14289   mov      eax, dword ptr [rsp + 0xb8]                   
  14290   lea      rdx, [rip + 0x765c9]                             ; L"ParseAchievementEvent.cpp"
  14297   xor      ecx, ecx                                      
  14299   mov      dword ptr [rsp + 0x20], eax                   
  1429D   call     0x1cee0                                          ; LogWrite
  142A2   xor      eax, eax                                      
  142A4   jmp      0x141d5                                       
  142A9   movsx    eax, si                                       
  142AC   mov      qword ptr [rsp + 0x30], rbp                   
  142B1   lea      r9, [rip + 0x765e8]                              ; L"[achievement-parse], create event failed; invalid event id, event-id:%d, pcdbid:%I64x, time:%I64d"
  142B8   lea      rdx, [rip + 0x765a1]                             ; L"ParseAchievementEvent.cpp"
  142BF   mov      r8d, 0x2d                                     
  142C5   xor      ecx, ecx                                      
  142C7   mov      qword ptr [rsp + 0x28], r14                   
  142CC   mov      dword ptr [rsp + 0x20], eax                   
  142D0   call     0x1cee0                                          ; LogWrite
  142D5   xor      eax, eax                                      
  142D7   jmp      0x141e2                                       
  142DC   dd 00012919, 000129A4, 00012A2E, 00012AB8, 00012B43, 00012BCD, 00012C57, 00012CE1, 00012D6B, 00012DF5, 00012E7F, 00012F09, 00012F94, 0001301E, 000130A8, 00013132
  14374   add      byte ptr [rcx], al                            
  14376   add      al, byte ptr [rbx]                            
  14378   add      al, 5                                         
  1437A   db 06
  1437B   db 07
  1437C   or       byte ptr [rcx], cl                            
  1437E   or       cl, byte ptr [rbx]                            
  14380   and      eax, 0xe0d0c25                                
  14385   and      eax, 0x1211100f                               
  1438A   adc      edx, dword ptr [rdx + 0x19181716]             
  14391   sbb      bl, byte ptr [rbx]                            
  14393   and      eax, 0x25252525                               
  14398   and      eax, 0x25252525                               
  1439D   and      eax, 0x25252525                               
  143A2   and      eax, 0x25252525                               
  143A7   and      eax, 0x25252525                               
  143AC   and      eax, 0x25252525                               
  143B1   and      eax, 0x25252525                               
  143B6   and      eax, 0x25252525                               
  143BB   and      eax, 0x25252525                               
  143C0   and      eax, 0x25252525                               
  143C5   and      eax, 0x25252525                               
  143CA   and      eax, 0x25252525                               
  143CF   and      eax, 0x25252525                               
  143D4   and      eax, 0x1d1c2525                               
  143D9   db 1E
  143DA   db 1F
  143DB   and      byte ptr [rcx], ah                            
  143DD   and      ah, byte ptr [rbx]                            
  143DF   and      al, 0x78                                      
  143E1   add      dword ptr [r8], eax                           
  143E4   dd 00014185, 00014194, 000141A1, 000141AE, 00014126
