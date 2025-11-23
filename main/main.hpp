//---------------------------------------------------------------------------
//--OTHER & FUNCTIONS & PATCH & LOGS
//---------------------------------------------------------------------------
int __stdcall ret_1_sep12(int v1, int v2, int v3) { return 1; }
unsigned int* lvl_exp_tables = (unsigned int*)0x00E45950;
void send_c2scmd(short cmd) { SendGSPacket(&cmd, sizeof(short)); }
//---------------------------------------------------------------------------
void __cdecl normal_attack_hook(char byPVPMask)
{
    if (off_attack) return;
    return c2s_CmdNormalAttack(byPVPMask);
}
//---------------------------------------------------------------------------
int __cdecl get_player_lvl_exp(int player_lvl)
{
    if (player_lvl > PLAYER_MAX_LVL) player_lvl = PLAYER_MAX_LVL;
    return lvl_exp_tables[player_lvl];
}
//---------------------------------------------------------------------------
int __stdcall render_equip_hook(char* str)
{
    int res = render_equip(str, 1);
    if (!res && *(int*)str == 1701080909)
    {
        setup_int((str + 1), 1701147220);
        res = render_equip(str + 1, 1);
        setup_int((str + 1), 1818584175);
    }

    if (pw_logs && !res)
    {
        char Src[1024];
        sprintf_s(Src, "MODELS LOAD FAILED: models = %s \n", str);
        sev_log(Src);
    }

    return res;
}



//---------------------------------------------------------------------------
//ANTICHEAT
//---------------------------------------------------------------------------
int __stdcall lib_ACReport(int v)
{
    int res = GetCurrentThreadId();
    anticheat.add(res);
    return ACReport(v);
}
//---------------------------------------------------------------------------
int __stdcall lib_KeepAlive(int v)
{
    int res = GetCurrentThreadId();
    anticheat.add(res);
    return KeepAlive(v);
}
//---------------------------------------------------------------------------
//BUTTONS
//---------------------------------------------------------------------------
int Btn_c2scmd(const char* str)
{
    char Src[12];
    setup_fillmem(Src, 0x00, 12);
    setup_copymem(Src, str, 10);
    if (!strcmp(Src, "asm_c2scmd"))
    {
        short cmd = atoi(str + 11);
        send_c2scmd(cmd);
        return 1;
    }
    return 0;
}
//---------------------------------------------------------------------------
int __fastcall lib_ModelsRenderHead(char* ECX, void* EDX)
{
    return (!off_face && ECX[956]);
}
//---------------------------------------------------------------------------
int DistanceNpcShop(int it)
{
    if (!pImp.NpcPrepare(it))
        return 0;
    interfaces.NpcShopDialog();
    return 1;
}
//---------------------------------------------------------------------------
int InsRefreshCmd()
{
    if (interfaces.GetInsTimer())
        return 0;
    interfaces.SetInsTimer(REFRESH_INS_TIMER);
    send_c2scmd(CMD_INSTANCE_REFRESH);
    return 1;
}
//---------------------------------------------------------------------------
void  VoidPatch()
{
    if (pw_void)
        for (unsigned int i = 0; i <= 8; ++i)
            void_patch_hook(i, 19, 0.0f);
    else
        for (unsigned int i = 0; i <= 8; ++i)
            void_patch_hook(i, 19, 10.0f);
    pw_void ^= 1;
}
//---------------------------------------------------------------------------
void RadiusFixed()
{
    if (pw_radius)
    {
        names_render[0] = 20.0f;
        models_render[0] = 60.0f;
    }
    else
    {
        names_render[0] = 80.0f;
        models_render[0] = 120.0f;
    }
    pw_radius ^= 1;
    return;
}
//---------------------------------------------------------------------------
void ButtonComandHandler(char* str)
{
    if (Btn_c2scmd(str)) return;
    if (interfaces.DialogOwner(str)) { return; }

    //other
    if (!strcmp(str, "asm_autoattack")) { off_attack ^= 1; return; } //вкл/выкл автоатаку
    if (!strcmp(str, "asm_catoff")) { send_c2scmd(CMD_OFFLINE_CAT); return; } //кот офлайн
    if (!strcmp(str, "asm_bshop")) { interfaces.DialogOwner("asm_Win_BShop"); return; } //сисаукцион
    if (!strcmp(str, "asm_npcshop")) { DistanceNpcShop(ID_NPCSHOP); return; } //карманный магазин за юани
    if (!strcmp(str, "asm_instrefresh")) { InsRefreshCmd(); return; } //обновить локации 
    if (!strcmp(str, "asm_bank")) { GetRoleBank(); return; } //банк
    if (!strcmp(str, "asm_void")) { VoidPatch(); return; } //воид
    if (!strcmp(str, "asm_radius")) { RadiusFixed(); return; } //увеличить радиус обзора
    //inventory
    if (!strcmp(str, "asm_mail")) { interfaces.DialogOwner("asm_Win_MailList"); return; } //почта
    if (!strcmp(str, "asm_refine")) { interfaces.DialogOwner("asm_Win_EquipRefine");  return; } //заточка
    if (!strcmp(str, "asm_addenchase")) { interfaces.DialogOwner("asm_Win_EquipSlot");  return; } //сделать дырку 
    if (!strcmp(str, "asm_enchase")) { interfaces.DialogOwner("asm_Win_Enchase");  return; } //вплавить камень
    if (!strcmp(str, "asm_disenchase")) { interfaces.DialogOwner("asm_Win_Disenchase"); return; } //очистить камни
    if (!strcmp(str, "asm_money")) { send_c2scmd(CMD_MONEY); return; } //сконвертить юаньки в чек
    if (!strcmp(str, "asm_moneys")) { send_c2scmd(CMD_MONEYS); return; } //сконвертить все юани в чеки
    //pet_cell
    if (!strcmp(str, "asm_pethatch")) { interfaces.DialogOwner("asm_Win_PetHatch"); return; } //приручить пета
    if (!strcmp(str, "asm_petrec")) { interfaces.DialogOwner("asm_Win_PetRec"); return; } //восстановить пета
    if (!strcmp(str, "asm_petrename")) { interfaces.DialogOwner("asm_Win_PetRename"); return; } //сменить имя пету
    //configs
    if (!strcmp(str, "asm_offfreez")) { off_freez ^= 1; return; } //выключить фриз неактивного окна
    if (!strcmp(str, "asm_offweapon")) { off_weapon ^= 1; return; } //выключить стиль пухи
    if (!strcmp(str, "asm_offname")) { off_name ^= 1; return; } //выключить цв ники
    if (!strcmp(str, "asm_offface")) { off_face ^= 1; return; } //выключить причёски
    if (!strcmp(str, "asm_offfly")) { off_fly ^= 1; return; } //выключить полёты
    //autoswap
    return;
}
//---------------------------------------------------------------------------
void __fastcall lib_ClickButton(char* ECX, void* EDX, int n, char* str)
{
    if (pw_logs)
    {
        char Src[256];
        sprintf_s(Src, "BUTTON: cmd = %s \n", str);
        sev_log(Src);
    }

    if (*(int*)str == 1601008481) //if(*str == "asm_")
        ButtonComandHandler(str);
    return  ClickButton(ECX, EDX, n, str);
}

//---------------------------------------------------------------------------
//-- PACKETS & SEND & RECV
//---------------------------------------------------------------------------
int __stdcall Response(void* buf)
{
    RESPONSE* packet = (RESPONSE*)buf;
    return Cryptor::GetInstance()->Crypt(packet->identity.begin, packet->identity.len(), packet->response.begin);
}
//---------------------------------------------------------------------------
int SelfGetExtProperty(void* buff, int size)
{
    //136 interfaces resistance 
    S2C::CMD::self_get_property* sgp = (S2C::CMD::self_get_property*)buff;
    for (unsigned int i = 0; i < MAGIC_CLASS; ++i)
    interfaces.table_resistance[i] = sgp->prop.resistance[i];
    interfaces.Set136Resistance();

    //main table property
    int* pState = (int*)buff + (size / 4);
    for (unsigned int i = 0; i < NEW_PROPERTY_COUNT; ++i)
    interfaces.table_property[i] = pState[i];
    interfaces.SetSelfProperty();
    return -2;
}
//---------------------------------------------------------------------------
//--GLOBAL BACKETS FUNCTIONS
//---------------------------------------------------------------------------
int __stdcall lib_SendPacket(void* _this, int size)
{
    PACKET_DATA* it = (PACKET_DATA*)_this;

    if (pw_logs && it->type != 34)
    {
        char Src[128];
        sprintf_s(Src, "LOG_SEND: type = %d, %d \n", it->type, it->offt);
        sev_log(Src);
    }

    int th = GetCurrentThreadId();
    anticheat.add(th);
    if (anticheat.check(th) == false) 
        anticheat.FAIL();

    /*
    switch (it->type)
    {
    case CNET::RESPONSE:
        if (!Response(_this)) return 0;
        break;
    default:
        break;
    }
    */

    return SendPacket(_this, size);
}
//---------------------------------------------------------------------------
int _stdcall lib_RecvPacket(void* _this)
{
    PACKET_DATA* it = (PACKET_DATA*)_this;
    if (pw_logs && it->type != 34)
    {
        char Src[128];
        sprintf_s(Src, "LOG_RECV: type = %d, %d \n", it->type, it->offt);
        sev_log(Src);
    }
    return RecvPacket(_this);
}
//---------------------------------------------------------------------------
int _stdcall lib_SendGSPacket(char* packet, int size)
{
    short type = *(short*)&packet[0];
    if (pw_logs)
    {
        char Src[80];
        sprintf_s(Src, "LOG_SEND_GS: packet = %d, size = %d \n", type, size);
        sev_log(Src);
        if (type == CGAME::SEND::CAST_SKILL) sev_dump(packet, size, "CGAME::SEND::CAST_SKILL");
    }

    switch (type)
    {
    case 911:
        pw_logs ^= true;
        break;
    default:
        break;
    }

    return GameSendPacket(packet, size);
}
//---------------------------------------------------------------------------
int __stdcall lib_RecvGSPacketSize(int type, char* buf, int size)
{
    int res = RecvGSPacketSize(type, buf, size);

    if (pw_logs)
    {
        char Src[80];
        sprintf_s(Src, "LOG_RECV_GS: packet = %d, size = %d \n", type, size);
        sev_log(Src);
        if (type == CGAME::RECV::PLAYER_INFO_00) sev_dump(buf, size, "CGAME::RECV::PLAYER_INFO_00");
    }

    switch (type)
    {
    case CGAME::RECV::SELF_GET_EXT_PROPERTY:
        res = SelfGetExtProperty(buf, res);
        break;
    default:
        break;
    }
    return res;
}
//---------------------------------------------------------------------------
//--PLAYER EVENTS & FUNCTIONS
//---------------------------------------------------------------------------
int __stdcall lib_GetUIConfig()
{
    // игрок вошёл
    // ...
    SendGSPacket(hwidkey.Get(), sizeof(HWIDKEY::HW_MASTER));
    interfaces.Init();
    return GetUIConfig();
}
//---------------------------------------------------------------------------
int __stdcall lib_SetUIConfig(void* Src, size_t Size)
{
    // игрок вышел
    // ...
    return SetUIConfig(Src, Size);
}
//---------------------------------------------------------------------------
//--Patch & Hook 
//---------------------------------------------------------------------------

__declspec(naked) void Werefoolfs()
{
    __asm
    {
        mov     ebx, 7FFFFFFFh
        mov     esi, 1
        mov eax, 0x00733AA8
        jmp eax
    }
}

void text_patch()
{
    setup_farjmp(0x00461D17, 0x00461E2D); //удалить проверку на патчер
    setup_farjmp(0x00822D04, 0x00822D8D); //удалить проверку на версию
    setup_call(0x004A6115, lib_GetUIConfig); //игрок вошёл в мир
    setup_call(0x004565CF, lib_SetUIConfig); //игрок вышел с мира
    setup_farjmp(0x00819A40, lib_SendGSPacket); //отправка гс пакетов
    setup_call(0x00811F3B, lib_RecvGSPacketSize); //приёмник гс пакетов
    setup_farjmp(0x00816200, lib_SendPacket); //отправка обычных пакетов
    setup_call(0x0081716F, lib_RecvPacket);  //приёмник обычных пакетов
    setup_call(0x00A5E5D7, lib_ClickButton); // игрок нажал на кнопку

    //цветные ники
    setup_call(0x004E6173, lib_ColorName);
    setup_call(0x00628191, lib_ColorName);
    setup_farjmp(0x005044EB, lib_ColorName);
    setup_farjmp(0x006CB7E3, lib_ColorName);
    setup_uchar(0x00B0D75D, 0); // fix name white 

    //максимальное количество квестов
    setup_farjmp(0x006DA2C2, quest_coord_fixed);
    QUEST_PATCH(0x006CEFC2, QUEST_ADD, QUEST_DEF);
    QUEST_PATCH(0x006D02E5, QUEST_ADD, QUEST_DEF);
    QUEST_PATCH(0x006D7317, QUEST_ADD, QUEST_DEF);
    QUEST_PATCH(0x0094270F, QUEST_ADD, QUEST_DEF);
    QUEST_PATCH(0x00945BA1, QUEST_ADD, QUEST_DEF);
    QUEST_PATCH(0x00947B26, QUEST_ADD, QUEST_DEF);
    QUEST_PATCH(0x009CD0DE, QUEST_ADD, QUEST_DEF);
    setup_uchar(0x00945BB8, (QUEST_DEF + QUEST_ADD));
    setup_uchar(0x009426CA, (QUEST_DEF + QUEST_ADD));
    setup_uchar(0x00947A92, (QUEST_DEF + QUEST_ADD));
    setup_uchar(0x009CD0F1, (QUEST_DEF + QUEST_ADD));
    setup_uchar(0x009426F3, QUEST_DEF);
    setup_uchar(0x00947B0F, QUEST_DEF);
    setup_uchar(0x00945BCA, QUEST_ADD);

    //Аукцион время жизни лота
    //setup_uint(0x005729B7,(3600*80)); //80 часов
    //setup_call(0x005729DA, j_auction_time);

    //максимальное количество юаней
    setup_uint((IMAGEBASE + 0x0017268B), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00172692), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00172991), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x0017299D), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00172F1B), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00172F22), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00180CEC), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00180D08), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00181C3F), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00181E89), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00183A57), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x002042AD), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x002042D8), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x00220651), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x002348BE), MAX_MONEY);
    setup_uint((IMAGEBASE + 0x003D04D1), MAX_MONEY);
    setup_uint(0x005FAD4C, MAX_MONEY_AUCTION);

    //дистанция рендера
    setup_void((IMAGEBASE + 0x000090A7), names_render);
    setup_void((IMAGEBASE + 0x0000955B), names_render);
    setup_void((IMAGEBASE + 0x000C9647), names_render);
    setup_void((IMAGEBASE + 0x000CA123), names_render);
    setup_void((IMAGEBASE + 0x000D39F2), names_render);
    setup_void((IMAGEBASE + 0x000E6145), names_render);
    setup_void((IMAGEBASE + 0x000EB2BF), names_render);
    setup_void((IMAGEBASE + 0x00142D31), names_render);
    setup_void((IMAGEBASE + 0x00142EC6), names_render);
    setup_void((IMAGEBASE + 0x0015AB8E), names_render);
    setup_void((IMAGEBASE + 0x0015AD23), names_render);
    setup_void((IMAGEBASE + 0x003EDC8F), names_render);
    setup_void((IMAGEBASE + 0x003EDE24), names_render);
    setup_void((IMAGEBASE + 0x003F065D), names_render);
    setup_void((IMAGEBASE + 0x003F9A01), names_render);
    setup_void((IMAGEBASE + 0x004E7519), names_render);
    setup_void((IMAGEBASE + 0x004ED24D), names_render);
    setup_void((IMAGEBASE + 0x004FC8A9), names_render);
    setup_void((IMAGEBASE + 0x005384DF), names_render);
    setup_void((IMAGEBASE + 0x0053CE97), names_render);
    setup_void((IMAGEBASE + 0x0053D444), names_render);
    setup_void((IMAGEBASE + 0x0073076A), names_render);

    //смена интерфейсов
    setup_farjmp(0x0040FC14, set_ui_default);
    //setup_call(0x00410C92, 0x00AE36B0);
    //setup_call(0x00410C97, set_ui_theme);
    //setup_fillmem(0x00410C9C, 0x90, 5);
    setup_fillmem(0x00412422, 0x90, 8);

    setup_farjmp(0x004BA272, 0x004BA27D) //удаляем проверку на блок позиции нипа
    setup_farjmp(0x00461D17, 0x00461E2D); //Удаляем проверку на патчер
    setup_farjmp(0x00822D04, 0x00822D8D); //Удаляем проверку на версию
    setup_uchar(0x004090B0, 0xEB); //Удаляем ограниченный зум

    setup_uchar(0x00851082, PLAYER_MOVE_SIZE); //Размер пакета ходьбы
    setup_uchar(0x008510F9, PLAYER_MOVE_SIZE); //Размер пакета ходьбы
    setup_uchar(0x00851112, PLAYER_STOP_SIZE); //Размер пакета остановки
    setup_uchar(0x00851152, PLAYER_STOP_SIZE); //Размер пакета остановки

    DWORD_HOOK(0x0040C3E4, fly_speed_start);  //ускоренный полёт
    setup_farjmp(0x0044C1A0, ClientFreez); //кнопка заморозки окна
    //bool IsPosInAvailableMap(const A3DVECTOR3& vPos)
    //setup_void(0x00409B34,0x00409A5C); //удалить границы карты


    //Второй пак для моделек
    setup_call(0x0044D33E, render_equip_hook);
    setup_call(0x00B141C4, render_equip_hook);
    setup_call(0x00B142F4, render_equip_hook);

    //отключить автоатаку после использования скиллов
    setup_call(0x004D3E94, normal_attack_hook); // по мобам
    setup_call(0x004D40A4, normal_attack_hook); // по игрокам

    //фикс кривой опыта после 150 уровня
    setup_farjmp(0x004D9FE0, get_player_lvl_exp); //игроков

    //вырезать проверку на вип лвл
    setup_uchar(0x0055FC80, 0xEB);

    //выравнивание инвентаря по позиции
    const char* inv_pos = "Equip_01";
    setup_void(0x0057B190, inv_pos);

    //вырезать проверку на наличие итема
    setup_ushort(0x0059A680, 0x9090); //рупор
    setup_uchar(0x0059A788, 0xEB); //горн

    //макс количество символов
    setup_uchar(0x006008EB, 16); //в клановом титуле
    setup_uchar(0x00680F11, 16); //в названии клана

    //Отображение жс
    setup_uchar(0x006CBC8E, 0xEB);
    setup_farjmp(0x006CBCCD, jmp_hp_target); //жс игрока в таргете

    //убрать проверки на внешку персонажа
    setup_farjmp(0x0071A700, ret_1_sep12);

    //Количество рас
    setup_uchar(0x00733AC0, RACE_COUNT);
    setup_farjmp(0x00733AA1, Werefoolfs);
    setup_ushort(0x00733AA6, 0x9090);
    setup_uchar(0x00733F7D, RACE_COUNT);
    setup_uchar(0x007344FF, RACE_COUNT);
    setup_uchar(0x007345ED, RACE_COUNT);
    setup_uchar(0x007D144A, RACE_COUNT);

    //количество персонажей на одном аккаунте
    setup_uchar(0x0073B360, MAX_ROLES_CREATE); //CDlgSelect::OnTick()
    setup_uchar(0x0073CABD, MAX_ROLES_CREATE); //CDlgSelect::IsCannotCreate()
    setup_uchar(0x007CBD59, MAX_ROLES_CREATE); //

    //стили
    DWORD_HOOK(0x004E3DE1, lib_ModelsRenderHead); //отключить причёски
    setup_farjmp(0x004EFBF0, hook_cpuha); //отключить стиль пуху
    setup_farjmp(0x00478A16,hook_style1);  //стили мультигендерные м+ж
    setup_void(0x004B9B5C, hook_style2);   //стили мультигендерные м+ж
    DWORD_HOOK(0x0052980A, hook_style3);   //стили мультигендерные м+ж
    DWORD_HOOK(0x0052985B, hook_style4);   //стили мультигендерные м+ж
    setup_farjmp(0x005D7681, hook_style5); //стили мультигендерные м+ж
    setup_farjmp(0x0068CDE8, hook_style6); //стили мультигендерные м+ж

    //античит
    setup_void(0x0046224F, lib_ACReport);
    setup_void(0x0046226D, lib_KeepAlive);

    //отключение полётов
    setup_farjmp(0x004E190C, ClientOffFly);

    //вырезаем задержку скиллов
    setup_short(0x0080E0C4, 0x9090);
    setup_short(0x0080E124, 0x9090);


}
//---------------------------------------------------------------------------
void rdata_patch()
{

}