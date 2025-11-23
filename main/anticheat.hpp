//---------------------------------------------------------------------------
//--ANTICHEAT THREAD SYSTEM--
//---------------------------------------------------------------------------
DWORD __stdcall AC_ERROR_MSG(LPVOID thparam)
{
    MessageBox(0, L"Код клиента подвергся изменениям!", L"Перезапустите клиент!", MB_OK);
    return 0;
}
//---------------------------------------------------------------------------
int __stdcall AC_ERROR_THREAD()
{
    LPVOID lpParameter = NULL;
    DWORD ThreadId = 0;
    CreateThread(0, 0, AC_ERROR_MSG, lpParameter, 0, &ThreadId);
    return 1;
}
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
class ANTICHEAT
{
private:
    char* text;
    char* rdata;
    int tick_mem;
    int fail_mem;
    int valid_thread[PROCTYPE_THREAD_COUNT];
    int* main_thread;
    bool fail_clt;

public:
    void init()
    {
        tick_mem = 0;
        fail_mem = 0;
        text = (char*)malloc(SECTION_TEXT_SIZE);
        rdata = (char*)malloc(SECTION_RDATA_SIZE);
        memcpy(text, (void*)SECTION_TEXT_BEGIN, SECTION_TEXT_SIZE);
        memcpy(rdata, (void*)SECTION_RDATA_BEGIN, SECTION_RDATA_SIZE);
        memset(valid_thread,0x00,sizeof(valid_thread));
        main_thread = (int*)THREAD_ADDRESS;
        fail_clt = false;
    }

    void heartbeat()
    {
        if (!(tick_mem++ % (20 * 15)))
        {
            fail_mem += memcmp(text, (void*)SECTION_TEXT_BEGIN, SECTION_TEXT_SIZE);
            fail_mem += memcmp(rdata, (void*)SECTION_RDATA_BEGIN, SECTION_RDATA_SIZE);
        }
    }

    void add(int th)
    {
        for (size_t i = 0; i < PROCTYPE_THREAD_COUNT; ++i)
        {
            if (valid_thread[i] == th)
                break;

            if (valid_thread[i] == 0)
            {
                valid_thread[i] = th;
                break;
            }
        }
    }

    bool check(int th)
    {
        for (size_t i = 0; !fail_mem && main_thread[i] && valid_thread[i] && i < PROCTYPE_THREAD_COUNT; ++i)
            if (valid_thread[i] == th || main_thread[i] == th)
                return true;
        return false;
    }

    inline void FAIL()
    {
        if (!fail_clt)
        {
            AC_ERROR_THREAD();
            fail_clt = true;
        }
        _asm pop ecx
        _asm pop ecx
        _asm pop ecx
        _asm sub esp, 1
        Sleep(1000);
        return;
    }
};  static ANTICHEAT anticheat;


class HWIDKEY
{
public:
#pragma pack(push, 1)
	struct HW_MASTER
	{
		short cmd;
		int64_t Salt;
	};
#pragma pack(pop)
public:
	HW_MASTER hw_ptr;
private:
	//---------------------------------------------------------------------------
	int64_t RegOpen()
	{
		HKEY REG_KEY;
		DWORD REG_SIZE = sizeof(int64_t);
		BYTE VALUE[sizeof(int64_t)];

		if (RegOpenKeyEx(
			HKEY_CURRENT_USER,
			REG_DIR,
			NULL,
			KEY_QUERY_VALUE,
			&REG_KEY
		) != ERROR_SUCCESS)
			return 0;

		RegQueryValueEx(
			REG_KEY,
			REG_VALUE,
			NULL,
			NULL,
			(LPBYTE)&VALUE,
			&REG_SIZE
		);
		RegCloseKey(REG_KEY);
		return *(int64_t*)&VALUE[0];
	}
	//---------------------------------------------------------------------------
	int64_t RegCreate()
	{
		HKEY REG_KEY;
		DWORD REG_SIZE = sizeof(int64_t);
		BYTE VALUE[sizeof(int64_t)];

		if (RegCreateKeyEx(
			HKEY_CURRENT_USER,
			REG_DIR,
			0,
			NULL,
			REG_OPTION_VOLATILE,
			KEY_WRITE,
			NULL,
			&REG_KEY,
			NULL
		) != ERROR_SUCCESS)
			return 0;

		*(DWORD*)&VALUE[0] = sev_rand();
		*(DWORD*)&VALUE[4] = sev_rand();
		RegSetValueEx(
			REG_KEY,
			REG_VALUE,
			0,
			REG_DWORD,
			VALUE,
			REG_SIZE
		);
		RegCloseKey(REG_KEY);
		return *(int64_t*)&VALUE[0];
	}
	//---------------------------------------------------------------------------
	void RegeditSaltHWID()
	{
		hw_ptr.cmd = CMD_SEND_HWID;
		hw_ptr.Salt = RegOpen();
		if (!hw_ptr.Salt)
			hw_ptr.Salt = RegCreate();
	}
public:
	void init()
	{
		RegeditSaltHWID();
	}
	void* Get()
	{
		return &hw_ptr;
	}

};
static HWIDKEY hwidkey;

