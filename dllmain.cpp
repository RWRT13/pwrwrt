// dllmain.cpp : Определяет точку входа для приложения DLL.
#include "pch.h"
#include <ctime>
#include <vector>
#include <iostream>
#include <fstream>
#include <cstdio>
#include <windows.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/timeb.h>
#include <string.h>
#include <tchar.h>
//---------------------------------------------------------------------------------------------------------------------
#include "config.h"
//---------------------------------------------------------------------------------------------------------------------
static int tick = 0;
static int face_render = 0;
static bool pw_logs = false;
static bool pw_logs_memory = false;
static int fail_text = 0;
static int fail_rdata = 0;
int pw_void = false;
int pw_radius = false;
int off_attack = false;
int off_freez = false;
int off_face = false;
int off_weapon = false;
int off_name = false;
int off_fly = false;
float names_render[1] = { 20.0f };
float models_render[1] = { 60.0f };
//---------------------------------------------------------------------------------------------------------------------
#include "macro_lib.h"
#include "struct_lib.h"
#include "pw/config.h"
#include "pw/types.h"
#include "pw/protocol.h"
#include "main/asm.hpp"
#include "main/memory.hpp"
#include "main/crypt.hpp"
#include "main/player.hpp"
#include "main/interfaces.hpp"
#include "main/color_name.hpp"
#include "main/anticheat.hpp"
#include "main/main.hpp"
//---------------------------------------------------------------------------------------------------------------------







//---------------------------------------------------------------------------
//--Thread
//---------------------------------------------------------------------------
DWORD __stdcall pw_thread(LPVOID thparam) //таймер
{
    while (true)
    {
        Sleep(50); //  50 milisecond delay
        memrpc.HeartBeat();
        interfaces.HeartBeat();
        anticheat.heartbeat();
        //protocol.HeartBeat();
        //skill.HeartBeat();
        face_render = 0;
    }
    return 0;
}
//---------------------------------------------------------------------------
int __stdcall pw_thread_create()
{
    LPVOID lpParameter = NULL;
    DWORD ThreadId = 0;
    CreateThread(0, 0, pw_thread, lpParameter, 0, &ThreadId);
    return 0;
}
//---------------------------------------------------------------------------
//--Start Programm
//---------------------------------------------------------------------------
int __stdcall pw_start_process()
{
    srand(time(NULL));
    hwidkey.init();
    memrpc.Init();
    anticheat.init();
    //element.Init();
    interfaces.Init();
    //skill.Init();
    //protocol.Init();
    //button.Init();
    face_render = 0;
    return 0;
}
//---------------------------------------------------------------------------
//--exe patch & entry point
//---------------------------------------------------------------------------
void vm_text()
{
    if (pw_logs) sev_log("vm_text -- START! \n");
    DWORD dwOldProtect;
    if (!VirtualProtect((LPVOID)SECTION_TEXT_BEGIN, SECTION_TEXT_SIZE, PAGE_EXECUTE_READWRITE, &dwOldProtect))
    {
        char Src[256];
        sprintf_s(Src, "VirtualProtect - Error Code: %d\n", GetLastError());
        sev_log(Src);
    }
    text_patch();
    if (!VirtualProtect((LPVOID)SECTION_TEXT_BEGIN, SECTION_TEXT_SIZE, dwOldProtect, NULL))
    {
        char Src[256];
        sprintf_s(Src, "VirtualProtect - Error Code: %d\n", GetLastError());
        sev_log(Src);
    }
    if (pw_logs) sev_log("vm_text -- OK! \n");
}
//---------------------------------------------------------------------------
void vm_rdata()
{
    if (pw_logs) sev_log("vm_rdata -- START! \n");
    DWORD dwOldProtect;
    if (!VirtualProtect((LPVOID)SECTION_RDATA_BEGIN, SECTION_RDATA_SIZE, PAGE_EXECUTE_READWRITE, &dwOldProtect))
    {
        char Src[256];
        sprintf_s(Src, "VirtualProtect - Error Code: %d\n", GetLastError());
        sev_log(Src);
    }
    rdata_patch();
    if (!VirtualProtect((LPVOID)SECTION_RDATA_BEGIN, SECTION_RDATA_SIZE, dwOldProtect, NULL))
    {
        char Src[256];
        sprintf_s(Src, "VirtualProtect - Error Code: %d\n", GetLastError());
        sev_log(Src);
    }
    if (pw_logs) sev_log("vm_rdata -- OK! \n");
}
//---------------------------------------------------------------------------
BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    {
        vm_text();
        vm_rdata();
        pw_thread_create();
        pw_start_process();
        break;
    }
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}
//---------------------------------------------------------------------------
__declspec(dllexport) void Inject()
{
    LoadLibrary(L"client_lib.dll");
}
//---------------------------------------------------------------------------



