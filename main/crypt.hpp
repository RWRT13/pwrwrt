//------------------------------------------------------------------------------------------------------------------------
//--CRIPTOGRAFY (C) 2021 deadraky
//------------------------------------------------------------------------------------------------------------------------

class Cryptor
{
private:
	enum
	{
		KEY1 = 111,
		KEY2 = 13,
		KEY3 = 6661,
	};
	int  respouse_xidxx = 6661;
public:

	bool Filter (char * login, unsigned int len);
	bool Crypt  (void * login, unsigned int len, void * passwd);
	bool Uncrypt(void * login, unsigned int len, void * passwd);
	
	static Cryptor * GetInstance()
	{
		if (!instance)
		instance = new Cryptor();
		return instance;
	}
	static Cryptor * instance;
};
