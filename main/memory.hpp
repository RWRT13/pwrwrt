//---------------------------------------------------------------------------------------------------------------------------
//--Memory protector & antidebugger
//---------------------------------------------------------------------------------------------------------------------------
class MEMORYPROC
{
private:
	int tick;
	int fail_text;
	int fail_rdata;
	//--saliry defence--// char section_text[SECTION_TEXT_SIZE];
	//--saliry defence--// char section_rdata[SECTION_RDATA_SIZE];
public:
	void Init()
	{
		tick = 0;
		fail_text = 0;
		fail_rdata = 0;
		//--saliry defence--// setup_copymem(section_text, (void*)SECTION_TEXT_BEGIN, SECTION_TEXT_SIZE);
		//--saliry defence--// setup_copymem(section_rdata, (void*)SECTION_RDATA_BEGIN, SECTION_RDATA_SIZE);
	}

	void HeartBeat()
	{
		tick++;
		if (!(tick % (20 * CHECK_MEMORY_TIMER)))
		{
			//--saliry defence--// fail_text += memcmp(section_text, (void*)SECTION_TEXT_BEGIN, SECTION_TEXT_SIZE);
			//--saliry defence--// fail_rdata += memcmp(section_rdata, (void*)SECTION_RDATA_BEGIN, SECTION_RDATA_SIZE);
		}
	}

	int IsFail()
	{
		return fail_text + fail_rdata;
	}

};
static MEMORYPROC memrpc;