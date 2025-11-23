//---------------------------------------------------------------------------
//--------------------------------INTERFACES---------------------------------
//---------------------------------------------------------------------------


class INTERFACES
{
private:
    int render_counter;
    int instance_timer;
    int heartbeat_timer;
public:
    int table_property[NEW_PROPERTY_COUNT];
    int table_resistance[MAGIC_CLASS];
    void* GetInterfaces() { return GetInGameUIMan(); }
    void* Search(void* base, const char* srt) { return SearchLabel(base, srt); }
    void Set(void* dialog, const void* srt) { SetLabel(dialog, srt); }
    void SetCounter (int value) { render_counter = value; }
    int  GetInsTimer() { return instance_timer; }
    void SetInsTimer(int value) { instance_timer = value; }
    
    void Init()
    {
            render_counter  = 0;
            instance_timer  = 0;
            heartbeat_timer = 0;
    }

    const void* IntStr(int d)
    {
        if(!d) return L"0";
        wchar_t Str[40];
        swprintf_s(Str, L"%d"  ,d);
        return Str;
    }
    const void* FloatStr(float f)
    {
        if(!f) return L"0.00";
        wchar_t Str[40];
        swprintf_s(Str, L"%.2f",f);
        return Str;
    }

    int IntPatchDlg(const char* Win_Dlg, const char* LabValue, int v)
    {
        void* pIntf = NULL;
        void* dialog = NULL;
        void* label = NULL;
        pIntf = GetInGameUIMan();
        if (!pIntf) return 0;
        dialog = GetDialog(pIntf, Win_Dlg);
        if (!dialog) return 0;
        label = Search(dialog,LabValue);
        if(!label) return 0;
        Set(label,IntStr(v));
        return 1;
    }

    int FloatPatchDlg(const char* Win_Dlg, const char* LabValue, float v)
    {
        void* pIntf = NULL;
        void* dialog = NULL;
        void* label = NULL;
        pIntf = GetInGameUIMan();
        if (!pIntf) return 0;
        dialog = GetDialog(pIntf, Win_Dlg);
        if (!dialog) return 0;
        label = Search(dialog, LabValue);
        if (!label) return 0;
        Set(label, FloatStr(v));
        return 1;
    }

    void HeartBeat()
    {

        if(!pImp.GetData())return;

        heartbeat_timer++;
        if( !(heartbeat_timer % 20) ) //1 seconds
        {
                if(instance_timer > REFRESH_INS_TIMER)
                        instance_timer = REFRESH_INS_TIMER;
                if(instance_timer < 0)
                        instance_timer = 0;

                if(instance_timer > 0)
                        instance_timer--;
                IntPatchDlg("Win_Map","asm_instimer",instance_timer);
        }
        
        FloatPatchDlg("Win_HpmpOtherB","asm_TxtCoord",pImp.GetTidDistance());
        FloatPatchDlg("Win_HpOtherB","asm_TxtCoord", pImp.GetTidDistance());
        
    }

    int NpcShopDialog()
    {
        void* pIntf = NULL;
        void* dialog = NULL;
        pIntf = GetInGameUIMan();
        if (!pIntf) return 0;
        dialog = GetDialog(pIntf, "Win_Shop");
        if (!dialog) return 0;
        NpcListUpdate(dialog,1);
        ShowDialog(dialog);
        return 1;
    }

    int ShowDlg(const char* Str)
    {
        void* pIntf = NULL;
        void* dialog = NULL;
        pIntf = GetInGameUIMan();
        if (!pIntf) return 0;
        dialog = GetDialog(pIntf, Str);
        if(!dialog) return 0;
        ShowDialog(dialog);
        return 1;
    }

    void Set136Resistance()
    {
        int i;
        char dest[0x40];
        for (i = 0; i < MAGIC_CLASS; i++)
        {
            sprintf_s(dest, "Lab_Resist%d", i);
            IntPatchDlg("Win_Character", dest, table_resistance[i]);
        }
    }

    void SetSelfProperty()
    {
        int i;
        char dest[0x40];
        for (i = 0; i < NEW_PROPERTY_COUNT; i++)
        {
            sprintf_s(dest, "Lab_Value%d", i);
            IntPatchDlg("Win_Character", dest, table_property[i]);
        }
    }

    int SetPlayerTargetHP(int hp, int max_hp)
    {
        void* pIntf = NULL;
        void* dialog = NULL;
        void* label = NULL;
        pIntf = GetInGameUIMan();
        if (!pIntf) return 0;
        dialog = GetDialog(pIntf, "Win_HpmpOtherB");
        if (!dialog) return 0;
        label = Search(dialog, "Txt_HP");
        if (!label) return 0;
        wchar_t str_hp[40];
        swprintf_s(str_hp, L"%d/%d", hp, max_hp);
        Set(label, str_hp);
        return 1;
    }

    int DialogOwner(const char *Str) { return ShowDlg( (Str+4) ); }
};
//---------------------------------------------------------------------------
static INTERFACES interfaces;
int __stdcall HpSetIntf(int hp, int hp_max)
{
   return interfaces.SetPlayerTargetHP(hp, hp_max);
}