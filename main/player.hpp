//---------------------------------------------------------------------------
//-----------------------------PLAYER_VAR_DATA-------------------------------
//---------------------------------------------------------------------------
class PLAYER_VAR_DATA
{
private:
	#define GET_CHAR_VAR(v)      *(char*)&GetPlayerVar()[v];
	#define GET_SHORT_VAR(v)     *(short*)&GetPlayerVar()[v];
	#define GET_INT_VAR(v)       *(int*)&GetPlayerVar()[v];
	#define GET_VOID_VAR(v)      *(void**)&GetPlayerVar()[v];
	#define GET_A3DVECTOR_VAR(v) (PW_A3DVECTOR*)&GetPlayerVar()[v];
public:
    void *GetData()       { return GetPlayerVar();        }
    bool CheckPlayer()    { return ( GetPlayerVar() );    }
    int GetPlayerId()     { return GET_INT_VAR(0x4B8);    }
    PW_A3DVECTOR* GetPos(){	return GET_A3DVECTOR_VAR(60); }
    char GetGender()      { return GET_CHAR_VAR(2104);    }
    int GetForce()        { return GET_INT_VAR(2016);     }
    int GetTargetId()     { return GET_INT_VAR(0x5A4);    }
    int GetLevel()        { return GET_INT_VAR(1228);     }
    void* GetInventory()  { return GET_VOID_VAR(5048);    }
    void* GetEquip()      { return GET_VOID_VAR(5052);    }

    PW_A3DVECTOR* GetTidPos()
    {
        char * m_pSelectedGFX = (char*)GET_VOID_VAR(0x15C8);
        if(m_pSelectedGFX)
        return (PW_A3DVECTOR*)&m_pSelectedGFX[384];
        return GetPos();
    }

    float GetTidDistance()
    {
        float res = 0.0f;
        PW_A3DVECTOR* rid = GetPos();
        PW_A3DVECTOR* tid = GetTidPos();
        if(!rid || !tid)
        return res;
        res  =  ((tid->x - rid->x) * (tid->x - rid->x)) +
                ((tid->y - rid->y) * (tid->y - rid->y)) +
                ((tid->z - rid->z) * (tid->z - rid->z)) ;
        return  (res / 20.0f);
    }

    int NpcPrepare(int it)
    {
        void* role = GetData();
        if (!role) return 0;
        PrepareNPCService(role, it);
        return 1;
    }

};
//---------------------------------------------------------------------------
static PLAYER_VAR_DATA pImp;
//---------------------------------------------------------------------------
