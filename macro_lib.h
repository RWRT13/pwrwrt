//---------------------------------------------------------------------------------------------------------------------------

typedef void* (*void_call_prototype)(...);
typedef int (*int_call_prototype)(...);
typedef float (*float_call_prototype)(...);
typedef double (*double_call_prototype)(...);
/*
#define void_func_call(address,...)((void_call_prototype)address)(__VA_ARGS__)
#define int_func_call(address,...)((int_call_prototype)address)(__VA_ARGS__)
#define float_func_call(address,...)((float_call_prototype)address)(__VA_ARGS__)
#define double_func_call(address,...)((double_call_prototype)address)(__VA_ARGS__)
*/
//---------------------------------------------------------------------------------------------------------------------------

#define setup_call(address,dest) ((int*)((unsigned int)address + 1))[0] = (int)((unsigned int)dest - (unsigned int)(address + 5)); \
								 ((char*)address)[0] = 0xE8;

#define setup_farjmp(address,dest) ((int*)((unsigned int)address + 1))[0] = (int)((unsigned int)dest - (unsigned int)(address + 5)); \
								 ((char*)address)[0] = 0xE9;


#define setup_char(address,value) *(char*)address = value;
#define setup_uchar(address,value) *(unsigned char*)address = value;
#define setup_short(address,value) *(short*)address = value;
#define setup_ushort(address,value) *(unsigned short*)address = value;
#define setup_int(address,value) *(int*)address = value;
#define setup_uint(address,value) *(unsigned int*)address = value;

#define setup_int64(address,value) *(int64_t*)address = value;
#define setup_uint64(address,value) *(uint64_t*)address = value;

#define setup_float(address,value) *(float*)address = value;
#define setup_double(address,value) *(double*)address = value;
#define setup_void(address,value) *(void**)address = (void*)value;
#define setup_fillmem(address,value,size) memset((void*)address,value,size);
#define setup_copymem(address,value,size) memcpy((void*)address,value,size);

#define pFloat(arg) (*(int*)&arg)

#define get_int(address,offset) ( *(int*)( &((char*)address)[offset] )  )
#define get_uint(address,offset) ( *(unsigned int*)( &((char*)address)[offset] )  )
#define get_char(address,offset) ( *(char*)( &((char*)address)[offset] )  )
#define get_uchar(address,offset) ( *(unsigned char*)( &((char*)address)[offset] )  )
#define get_short(address,offset) ( *(short*)( &((char*)address)[offset] )  )
#define get_ushort(address,offset) ( *(unsigned short*)( &((char*)address)[offset] )  )
#define get_float(address,offset) ( *(float*)( &((char*)address)[offset] )  )
#define get_double(address,offset) ( *(double*)( &((char*)address)[offset] )  )
#define get_void(address,offset) ( *(void**)( &((char*)address)[offset] )  )

//---------------------------------------------------------------------------------------------------------------------------

#ifndef PAGESIZE
#define PAGESIZE 4096
#endif

#define PROT_RWX (PROT_READ | PROT_WRITE | PROT_EXEC)
#define PROT_RW  (PROT_READ | PROT_WRITE)

#define DAY(v) (time & 604800) / 7

#define BYTE0(v) (v&0x000000FF)
#define BYTE1(v) ((v&0x0000FF00)>>8)
#define BYTE2(v) ((v&0x00FF0000)>>16)
#define BYTE3(v) ((v&0xFF000000)>>24)


#define PUSH_ECX _asm push ecx
#define POP_ECX  _asm pop  ecx

#define ASM_JMP(v) _asm  push v  \
                   _asm  ret    
                     

#define ASM_CALL(v) _asm  mov eax, v  \
                    _asm  jmp eax    


#define PACKET_CALL(v)	_asm  mov ecx, BASE_ADDRES  \
                        _asm  mov ecx, [ecx] \
                        _asm  mov ecx, [ecx+0x20]  \
                        _asm  mov eax, v  \
                       	_asm  jmp eax 

//---------------------------------------------------------------------------------------------------------------------------
__declspec(naked) int _stdcall 
BSWAP_INT(int res)
{
    _asm
    {
        mov eax, [esp + 4]
        bswap eax
        ret 4
    }
}
//---------------------------------------------------------------------------
__declspec(naked) int _stdcall 
BSWAP_SHORT(short res)
{
    _asm
    {
        mov eax, [esp + 4]
        bswap eax
        shr   eax, 16
        ret 4
    }
}
//---------------------------------------------------------------------------------------------------------------------------
inline void DWORD_HOOK(int pos,void* hook)
{
setup_uchar(pos++,0x90);
setup_call(pos,hook);
return;
}
//---------------------------------------------------------------------------------------------------------------------------
inline size_t sev_rand() { return (size_t)time(NULL) * rand() ^ GetTickCount() * (size_t)rand(); }
inline size_t game_tick() { return GetTickCount(); }
//---------------------------------------------------------------------------------------------------------------------------
//--files
//---------------------------------------------------------------------------------------------------------------------------
void sev_log(const char* Src)
{
    if (!pw_logs) return;
    unsigned int i;
    for (i = 0; Src[i] && i < 80; i++);
    if (!i) return;
    FILE* fp;
    errno_t err = fopen_s(&fp, "./elementclient.log", "a+");
    if (err) return;
    fwrite(Src, 1, i, fp);
    fclose(fp);
}
//---------------------------------------------------------------------------------------------------------------------------
int sev_dump(void* Src, size_t len, const char* name)
{
    if (!pw_logs) return 0;
    char fname[64];
    sprintf_s(fname, "./dump/%s", name);
    FILE* fp;
    errno_t err = fopen_s(&fp, fname, "wb");
    if (err) return 0;
    fwrite(Src, 1, len, fp);
    fclose(fp);
    return 1;
}
//---------------------------------------------------------------------------------------------------------------------------
inline void QUEST_PATCH(int pos, int add, int def)
{
    pos += 2;
    setup_uchar(pos, add);
    pos += 3;
    setup_uchar(pos, def);
    return;
}
//---------------------------------------------------------------------------------------------------------------------------



