#include "pch.h"
#include "crypt.hpp"

Cryptor* Cryptor::instance = 0;

bool Cryptor::Filter(char * login, unsigned int len)
{
	for (unsigned int i = 0; i < len && i < 32; i++)
	{
		if( !(login[i] >= '0' && login[i] <= '9') &&
			!(login[i] >= 'A' && login[i] <= 'Z') &&
			!(login[i] >= 'a' && login[i] <= 'z') &&
			!(login[i] == '_' || login[i] == '=')  )
		return false;
	}
	return true;
}

bool Cryptor::Crypt(void* login, unsigned int len, void* passwd)
{
	if (!len) return false;
	unsigned int i, j, v, q;
	unsigned char* log = (unsigned char*)login;
	unsigned char* pwd = (unsigned char*)passwd;

	for (j = 13; j < len + 13; ++j)
	{
		for (i = 0; i < 4; ++i)
		{
			pwd[i] ^= 0x81;
		}
		v = 31 ^ j;
		v ^= len;
		q = KEY1 ^ j;
		for (i = 0; i < 16; ++i)
		{
			q ^= pwd[i];
			v ^= q;
			++v;
			++q;
		}
		for (i = 0; i < len; ++i)
		{
			log[i] ^= pwd[i % 16];
			v ^= pwd[i % 16];
			q ^= pwd[i % 16];
			log[i] ^= v;
			q ^= v;
			log[i] ^= q;
			--v;
			--q;
		}
		q = 61 ^ j;
		q ^= len;
		v = KEY2 ^ j;
		for (i = 0; i < len; ++i)
		{
			v ^= log[i];
			q ^= v;
			--q;
			--v;
		}
		for (i = 0; i < 16; ++i)
		{
			pwd[i] ^= log[i % len];
			v ^= log[i % len];
			q ^= log[i % len];
			pwd[i] ^= q;
			v ^= q;
			pwd[i] ^= v;
			++v;
			++q;
		}
		v = 51 ^ j;
		for (i = 0; i < len; ++i)
		{
			v += log[i];
			log[i] ^= 31;
			v += log[i];
		}
		v *= KEY3;
		*(unsigned int*)&pwd[0] ^= v ^ 0x2F8DD8E6;
		*(unsigned int*)&pwd[4] ^= v ^ 0x2374D869;
		*(unsigned int*)&pwd[8] ^= v ^ 0x3ABBB4B6;
		*(unsigned int*)&pwd[12] ^= v ^ 0x3E8AB09;
	}
	return true;
}

bool Cryptor::Uncrypt(void* login, unsigned int len, void* passwd)
{
	if (!len) return false;
	unsigned int i, j, v, q;
	unsigned char* log = (unsigned char*)login;
	unsigned char* pwd = (unsigned char*)passwd;

	for (j = len + 12; j >= 13; --j)
	{
		v = 51 ^ j;
		for (i = 0; i < len; ++i)
		{
			v += log[i];
			log[i] ^= 31;
			v += log[i];
		}
		v *= KEY3;
		*(unsigned int*)&pwd[0] ^= v ^ 0x2F8DD8E6;
		*(unsigned int*)&pwd[4] ^= v ^ 0x2374D869;
		*(unsigned int*)&pwd[8] ^= v ^ 0x3ABBB4B6;
		*(unsigned int*)&pwd[12] ^= v ^ 0x3E8AB09;
		q = 61 ^ j;
		q ^= len;
		//---
		v = KEY2 ^ j;
		for (i = 0; i < len; ++i)
		{
			v ^= log[i];
			q ^= v;
			--q;
			--v;
		}
		for (i = 0; i < 16; ++i)
		{
			pwd[i] ^= log[i % len];
			v ^= log[i % len];
			q ^= log[i % len];
			pwd[i] ^= q;
			v ^= q;
			pwd[i] ^= v;
			++v;
			++q;
		}
		v = 31 ^ j;
		v ^= len;
		q = KEY1 ^ j;
		for (i = 0; i < 16; ++i)
		{
			q ^= pwd[i];
			v ^= q;
			++v;
			++q;
		}
		for (i = 0; i < len; ++i)
		{
			log[i] ^= pwd[i % 16];
			v ^= pwd[i % 16];
			q ^= pwd[i % 16];
			log[i] ^= v;
			q ^= v;
			log[i] ^= q;
			--v;
			--q;
		}
		for (i = 0; i < 4; ++i)
		{
			pwd[i] ^= 0x81;
		}
	}
	return true;
}

