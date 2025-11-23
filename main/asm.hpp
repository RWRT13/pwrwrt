//---------------------------------------------------------------------------
//--Assembler data
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall ACReport(int) { ASM_CALL(0x004629E0) }
__declspec(naked) int __stdcall KeepAlive(int) { ASM_CALL(0x00462960) }
__declspec(naked) int __stdcall  GetUIConfig() { PACKET_CALL(0x0081DDB0) }
__declspec(naked) int __stdcall  SetUIConfig(void*,int) { PACKET_CALL(0x0081D7C0) }
__declspec(naked) int __stdcall RecvGSPacketSize(int,void*,int) { ASM_CALL(0x0080FAB0) }
__declspec(naked) int __fastcall ColorName(char* ECX, void* EDX) { ASM_CALL(0x004ED3E0) }
__declspec(naked) void __fastcall ClickButton(char* ECX, void* EDX, int n, char *str) { ASM_CALL(0x00A5E610) }
__declspec(naked) void __cdecl c2s_CmdNormalAttack(char byPVPMask) { ASM_CALL(0x008511D0) }
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
RecvPacket(void* _this) 
{ 
    _asm
    {
        mov     ecx, BASE_ADDRES
        mov     ecx, [ecx]
        mov     ecx, [ecx + 20h]
        mov     eax, 0x00818FC0
        jmp     eax
    }
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
render_equip(char* str, int enable ) 
{ 
    _asm
    {
        mov     ecx, BASE_ADDRES
        mov     ecx, [ecx]
        mov     ecx, [ecx + 4]
        mov     ecx, [ecx + 88h]
        mov     eax, 0x00B2E6F0
        jmp     eax
    }
}
//---------------------------------------------------------------------------
__declspec(naked) int
j_auction_time()
{
    _asm
    {
    mov     eax, 10
    mul     edi
    mov     edi, eax
    mov     eax, 0x0057C6D0
    call    eax
    ret
    }
}
//---------------------------------------------------------------------------
__declspec(naked) char* __stdcall
GetPlayerVar()
{
_asm{
    mov     eax, BASE_ADDRES
    mov     eax, [eax]
    cmp     eax, IMAGEBASE
    jle     loc_fail
    mov     eax, [eax+1Ch]
    cmp     eax, IMAGEBASE
    jle     loc_fail
    mov     eax, [eax+34h]
    cmp     eax, IMAGEBASE
    jle     loc_fail
    ret
loc_fail:
    xor     eax, eax
    ret
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void* __stdcall
SearchLabel(void *,const char *)
{
_asm{
    push    ebp
    mov     ebp, esp
    push    ecx
    mov     ecx, [ebp+8]
    push    dword ptr [ebp+12]
    mov     eax, GET_INTERFACES
    call    eax
    pop     ecx
    pop     ebp
    ret 8
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void *
GetInGameUIMan()
{
_asm{
mov     ecx, BASE_ADDRES
mov     ecx, [ecx]
mov     ecx, [ecx+1Ch]
mov     ecx, [ecx+18h]
mov 	eax, 0x007E4510
call 	eax
ret }
}
//---------------------------------------------------------------------------
__declspec(naked) void * __stdcall
GetDialog(void *,const void *)
{
_asm{
    push    ebp
    mov     ebp, esp
    push    ecx
    mov     eax, [ebp+8]
    mov     ecx, [ebp+8]
    push    [ebp+12]
    mov     eax, [eax]
    mov     eax, [eax+38h]
    call    eax
    pop     ecx
    pop     ebp
    ret    8 }
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
SetLabel(void *, const void *)
{
_asm
    {
    push    ebp
    mov     ebp, esp
    push    dword ptr [ebp+12]
    mov     ecx, [ebp+8]
    mov     eax, [ecx]
    call    dword ptr [eax+48h]
    pop     ebp
    ret    8
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void __stdcall
PrepareNPCService(void*,int)
{
_asm
    {
    push    ebp
    mov     ebp, esp
    mov     ecx, [ebp+8]
    push    dword ptr[ebp + 12]
    mov     eax, 0x004BA260
    call    eax
    pop     ebp
    ret     8
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void __stdcall
NpcListUpdate(void *, int)
{
_asm
    {
    push    ebp
    mov     ebp, esp
    mov     ecx, [ebp + 8]
    push    dword ptr[ebp + 12]
    mov     eax, 0x006A9B10
    call    eax
    pop     ebp
    ret     8
    }
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
ShowDialog(void *DIALOG)
{
_asm{
    push    ebp
    mov     ebp, esp
    push    ecx
    mov     ecx, [ebp+8]
    mov     eax, [ebp+8]
    push    1
    push    0
    push    1
    mov     eax, [eax]
    call    dword ptr [eax+1Ch]
    pop     ecx
    pop     ebp
    ret     4
    }
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
SendGSPacket(void*,int)
{
_asm
        {
	push    ebp
	mov     ebp, esp
	push    ecx
    mov     ecx, BASE_ADDRES
    mov     ecx, [ecx]
	mov     ecx, [ecx+20h]
	push    dword ptr [ebp+0Ch]
	push    dword ptr [ebp+8]
	mov     eax, GAMEDATASEND
    call    eax
	pop     ecx
	pop     ebp
	ret     8
        }
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
GameSendPacket(void*, int)
{
    _asm mov     ecx, BASE_ADDRES
    _asm mov     ecx, [ecx]
    _asm mov     ecx, [ecx + 0x20]
    _asm push    0FFFFFFFFh
    _asm push    13089032
    _asm mov     eax, 0x00819A47
    _asm jmp     eax
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
SendPacket(void*,int)
{
   _asm mov     ecx, BASE_ADDRES
   _asm mov     ecx, [ecx]
   _asm mov     ecx, [ecx+0x20]
   _asm mov     eax, FS:[0x00]
   _asm push    0x00816206
   _asm ret
}
//---------------------------------------------------------------------------
__declspec(naked) int __stdcall
CheckTrueItem(int,int*)
{
_asm 
    {
    push    ecx
    mov     ecx, [esp+12]
    mov     eax, [esp+8]

loc_95E21B5:
    cmp     eax, [ecx]
    jz      loc_95E21C3
    cmp     dword ptr [ecx], 0
    jz      loc_95E21CA
    add     ecx, 4
    jmp     loc_95E21B5

loc_95E21C3:
    mov     eax, 1
    jmp     loc_95E21CC

loc_95E21CA:
    xor     eax, eax

loc_95E21CC:
    pop     ecx
    ret    8
    }
}
//---------------------------------------------------------------------------
__declspec(naked)void 
GetRoleBank()
{
    _asm
    {
        push    0x00E44054
        mov     eax, 0x00854690
        call    eax
        add     esp, 4
        ret     
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void __stdcall 
void_patch_hook(int, int, float)
{
    _asm
    {
        mov     ecx, 0x00E44C38
        mov     ecx, [ecx]
        mov     eax, 0x00AFC460
        jmp     eax
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void 
quest_coord_fixed()
{
    _asm
    {
        mov     eax, [edx + 3B9h]
        test    eax, eax
        jnz     loc_E8856D
        mov     eax, [edx + 3BDh]
        jmp     loc_6DA2C8
        loc_E8856D :
        cmp     dword ptr[eax], 0
        jnz     loc_E88597
        cmp     dword ptr[eax + 4], 0
        jnz     loc_E88597
        cmp     dword ptr[eax + 8], 0
        jnz     loc_E88597
        cmp     dword ptr[eax + 0Ch], 0
        jnz     loc_E88597
        cmp     dword ptr[eax + 10h], 0
        jnz     loc_E88597
        cmp     dword ptr[eax + 14h], 0
        jnz     loc_E88597
        xor eax, eax
        jmp     loc_6DA2C8
        loc_E88597 :
        mov     eax, [edx + 3BDh]
        loc_6DA2C8 :
        push 0x006DA2C8
        ret
    }
}
//---------------------------------------------------------------------------
__declspec(naked) void fly_speed_start()
{
    _asm
    {
        mov     ecx, [edi - 2572] //[ebx+40] default
        mov     eax, [ebx + 44]
        ret
    }
}
//---------------------------------------------------------------------------
void __declspec(naked)
set_ui_theme()
{
    _asm
    {
        push    1
        push    14375628
        push    14375636
        lea     ecx, [esp + 24]
        mov     eax, 0x00AEDCF0
        call    eax
        mov[esi + 0E4h], eax
        ret
    }
}
//---------------------------------------------------------------------------
void __declspec(naked)
set_ui_default()
{
    _asm mov[eax + 26h], bl
    _asm mov[eax + 27h], 1
    _asm mov     eax, 0x0040FC1A
    _asm jmp     eax
}
//---------------------------------------------------------------------------
void __declspec(naked)
set_ui_change()
{
    _asm mov     eax, [ebp + 0E4h]
    _asm mov     dword ptr[esp + 103], eax
    _asm mov     eax, 0x0041242A
    _asm jmp     eax
}
//---------------------------------------------------------------------------
 __declspec(naked) void
ClientFreez()
{
    _asm
    {
        jz      loc_E882C0
        mov     edx, 0x0044C1A6
        jmp     edx
        loc_E882C0 :
        mov eax, off_freez
            test    eax, eax
            jz      loc_44C244
            mov     edx, [esp + 232]
            test    edx, edx
            setnz   al
            mov     al, 1
            mov     edx, 0x0044C252
            jmp     edx
            loc_44C244 :
        mov     edx, 0x0044C244
            jmp     edx
    }
}
 int __stdcall HpSetIntf(int hp, int hp_max);
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 jmp_hp_target()
 {
     _asm
     {
         mov     eax, 0x00AB1630
         call    eax
         push    dword ptr[esp + 20]
         push    dword ptr[esp + 60]
         mov     ecx, ebp
         call    HpSetIntf
         mov     eax, 0x006CBCD2
         jmp     eax
     }
 }
 //---------------------------------------------------------------------------
 char __declspec(naked) 
 hook_cpuha()
 {
     _asm
     {
         mov eax, off_weapon
         test    eax, eax
         jz      loc_E88D46
         xor eax, eax
         ret     8
         loc_E88D46:
         mov     eax, [esp + 8]
         push    esi
         mov     esi, 0x004EFBF5
         jmp     esi
     }
 }
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 hook_style1()
 {
     _asm
     {
         mov     ecx, [esi + 388]
         cmp     ecx, 2
         jge     loc_478A24
         push    0x00478A1C
         ret
         loc_478A24 :
         push    0x00478A24
         ret
     }
 }
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 hook_style2()
 {
     _asm
     {
         cmp     dword ptr[edi + 192], 2
         jge     loc_478A24
         mov     edx, 0x004B9A69
         jmp     edx
         loc_478A24 :
         mov     edx, 0x004B9A7E
         jmp     edx
     }
 }
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 hook_style3()
 {
     _asm
     {
         cmp     dword ptr[esi + 192], 2
         jge     loc_E88370
         mov     eax, [esi + 192]
         ret
         loc_E88370 :
         mov     eax, [eax + 704h]
         ret
     }
 }
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 hook_style4()
 {
     _asm
     {
         cmp     dword ptr[esi + 192], 2
         jge     loc_E88370
         mov     ecx, [esi + 192]
         ret
         loc_E88370 :
         call    GetPlayerVar
         mov     ecx, [eax + 704h]
         ret
     }
 }
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 hook_style5()
 {
     _asm
     {
         cmp     dword ptr[esi + 192], 2
         jge     loc_5D769A
         call    GetPlayerVar
         mov     ecx, 0x005D7686
         jmp     ecx
         loc_5D769A :
         mov     eax, 0x005D769A
         jmp     eax
     }
 }
 //---------------------------------------------------------------------------
 void __declspec(naked) 
 hook_style6()
 {
     _asm
     {
         cmp     dword ptr[ebp + 388], 2
         jge     loc_68CE01
         call    GetPlayerVar
         mov     ecx, 0x0068CDED
         jmp     ecx
         loc_68CE01 :
         mov     ecx, 0x0068CE01
         jmp     ecx
     }
 }
 //---------------------------------------------------------------------------
 _declspec(naked) void ClientOffFly()
 {
     _asm
     {
         cmp ds : off_fly, 0
         jz loc_offflay
         mov eax, 0x004E1911
         jmp eax
         loc_offflay :
         mov edx, 0x004E1925
         jmp edx
     }
 }
