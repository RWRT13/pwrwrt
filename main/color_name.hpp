//---------------------------------------------------------------------------
//--color_name 2021
//---------------------------------------------------------------------------
#define PW_COLOR(v) (BSWAP_INT(v) >> 8) | 0xff000000;
//---------------------------------------------------------------------------
int U1_svetofor()
{
	int a = game_tick() / 20 % 200;
	char r,g,b;
	if (a > 0   && a < 70  ) return  RGB(255, 0, 0);
	if (a > 100 && a < 170 ) return  RGB(0, 255, 0);
	return  RGB(255, 255, 0);
}
//---------------------------------------------------------------------------
int U1_infarkt()
{
	int a = game_tick() / 10 % 100;
	if (a < 50 && a % 10  ) return RGB(255-a, 0, 0);
	if (a > 50 && a < 60 ) return RGB(a, 0, 0);
	if (a > 60 && a < 70 ) return RGB(255, 0, 0);
	return  RGB(220, 0, 0);
}
//---------------------------------------------------------------------------
int U1_police()
{
	int a = game_tick() / 10 % 100;
	if (a > 0  && a < 40  && (a % 4) ) return  RGB(255, 0, 0);
	if (a > 50 && a < 80 && (a % 4) ) return  RGB(0, 0, 255);
	return (a % 2) ? RGB(255, 255, 255) : RGB(0, 0, 0);
}
//---------------------------------------------------------------------------
int U1_black()
{
	int a = game_tick() / 15 % 500;
	if (a < 250) return RGB(255-(a % 250),255-(a % 250),255-(a % 250));
	return RGB(5+(a % 250),5+(a % 250),5+(a % 250));
}
//---------------------------------------------------------------------------
int U1_Chamelion()
{
	int a = game_tick() / 10 % 1020;
	if (a < 255 && (a % 4) ) return RGB( 255,(a % 255),0 );
	if (a < 510 && (a % 4) ) return RGB( (a % 255),255,0 );
	if (a < 765 && (a % 4) ) return RGB( 0,(255 - a % 255),(a % 255) );
	if (a       && (a % 4) ) return RGB( (a % 255),0,(255 - a % 255) );
	return ( a % 2 ) ? RGB(250, 250, 250) : RGB(5, 5, 5);
}
//---------------------------------------------------------------------------
int U1_raduga()
{
int a = game_tick() / 10 % 1020;

int r,g,b;


if (a < 255)
	{
	g = a % 255;
	return RGB(255,g,0);
	}
else if (a < 510)
	{
	r = 255 - a % 255;
	return RGB(r,255,0);
	}
else if (a < 765)
	{
	g = 255 - a % 255;
	b = a % 255;
	return RGB(0,g,b);
	}
else
	{
	r = a % 255;
	b = 255 - a % 255;
	return RGB(r,0,b);
	}
}
//---------------------------------------------------------------------------
int U1_sweet()
{
int a = game_tick() / 40 % 10;

if (a < 7 )
	{
	return RGB(57,67,120);
	}
else if (a < 8 )
	{
	return RGB(255,255,255);
	}

else if (a < 9 )
	{
	return RGB(51,53,255);
	}
else
	{
	return RGB(255,255,255);
	}
}
//---------------------------------------------------------------------------
int U1_disko()
{
int tk = game_tick();
int a = tk / 200  % 3;
int r = tk % 200 + 50;
int g = tk % 255;
int b = tk % 180 + 70;

if (a = 1)
	{
	return RGB(r,g,b);
	}

else if (a = 2)
	{
	return RGB(b,r,g);
	}
else
	{
	return RGB(g,r,b);
	}
}
//---------------------------------------------------------------------------
int U1_fireice()
{
int a = game_tick() / 5 % 510;

int r,g,b;

if (a < 255)
	{
	r = a % 255;
	b = a % 255;
	return RGB(r,130,255-b);
	}
else
	{
	r = a % 255;
	b = a % 255;
	return RGB(255-r,130,b);
	}
}
//---------------------------------------------------------------------------
int U1_vio()
{
int a = game_tick() /2 % 500;

int r,g,b;

if (a < 250)
	{
	r = a % 250 /2;
	b = a % 250 /3;
	return RGB(125+r,10,167+b);
	}
else
	{
	r = a % 250 /2;
	b = a % 250 /3;
	return RGB(250-r,10,250-b);
	}
}
//---------------------------------------------------------------------------
int U1_nebo()
{
int a = game_tick() / 5 % 300;

int r,g,b;

if (a < 150)
	{
	r = a % 150 /3;
	g = a % 150;
	return RGB(50-r,150-g,255);
	}
else
	{
	r = a % 150 /3;
	g = a % 150;
	return RGB(r,g,255);
	}
}
//---------------------------------------------------------------------------
int U1_izumrud()
{
int a = game_tick() /5 % 530;

int r,g,b;

if (a < 255)
	{
	b = a % 255;

	return RGB(0,255,255-b);
	}
else if (a < 510)
	{
	b = a % 255;

	return RGB(0,255,b);
	}
else if (a < 518)
	{
	return RGB(255,255,255);
	}
else if (a < 524)
	{
	return RGB(0,255,0);
	}
else
	{
	return RGB(0,0,0);
	}
}
//---------------------------------------------------------------------------
int U1_puls_red()
{
int a = game_tick() / 15 % 500;

int r,g,b,c;

c = a % 10;

if (c < 8)
	{
	if (a < 250)
		{
		r = a % 250;
		return RGB(r,0,0);
		}
	else
		{
		r = a % 250;
		return RGB(250-r,0,0);
		}
   }
return RGB(255,0,0);
}
//---------------------------------------------------------------------------
int U2_red()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	g = a % 200;
	b = a % 200;
	return RGB(255, 200-g,200-b);
	}
else
	{
	g = a % 200;
	b = a % 200;
	return RGB(255, g,b);
	}

}
//---------------------------------------------------------------------------
int U2_beryza()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	r = a % 200;
	return RGB(200-r, 255,255);
	}
else
	{
	r = a % 200;
	return RGB(r, 255,255);
	}
}
//---------------------------------------------------------------------------
int U2_orange()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	g = a % 200 /2;
	b = a % 200;
	return RGB(255, 200-g,200-b);
	}
else
	{
	g = a % 200 /2;
	b = a % 200;
	return RGB(255, 100+g,b);
	}
}
//---------------------------------------------------------------------------
int U2_vio()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	r = a % 200 /2;
	g = a % 200;
	return RGB(200-r,200-g,255);
	}
else
	{
	r = a % 200 /2;
	g = a % 200;
	return RGB(100+r,g,255);
	}
}
//---------------------------------------------------------------------------
int U2_roz()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	g = a % 200;
	return RGB(255, 200-g,255);
	}
else
	{
	g = a % 200;
	return RGB(255, g,255);
	}
}
//---------------------------------------------------------------------------
int U2_sin()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	r = a % 200;
	g = a % 200;
	return RGB(200-r, 200-g,255);
	}
else
	{
	r = a % 200;
	g = a % 200;
	return RGB(r, g,255);
	}
}
//---------------------------------------------------------------------------
int U2_green()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	r = a % 200;
	b = a % 200;
	return RGB(200-r, 255, 200-b);
	}
else
	{
	r = a % 200;
	b = a % 200;
	return RGB(r, 255, b);
	}
}
//---------------------------------------------------------------------------
int U2_yellow()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	b = a % 200;
	return RGB(255, 255, 200-b);
	}
else
	{
	b = a % 200;
	return RGB(255, 255, b);
	}
}
//---------------------------------------------------------------------------
int U2_kislot()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	r = a % 200;
	return RGB(255-r, 255, 0);
	}
else
	{
	r = a % 200;
	return RGB(55+r, 255, 0);
	}
}
//---------------------------------------------------------------------------
int U2_cold()
{
int a = game_tick() / 10 % 400;
int r,g,b;

if (a < 200)
	{
	r = a % 200;
	return RGB(255-r, 0, 255);
	}
else
	{
	r = a % 200;
	return RGB(55+r, 0, 255);
	}
}
//---------------------------------------------------------------------------
int U2_puls_green()
{
int a = game_tick() / 15 % 500;
int r,g,b,c;
c = a % 10;

if (c < 8)
	{
	if (a < 250)
		{
		g = a % 250;
		return RGB(0,250-g,0);
		}
	else
		{
		g = a % 250;
		return RGB(0,g,0);
		}
	}
return RGB(0,255,0);
}
//---------------------------------------------------------------------------
int U2_puls_blue()
{
int a = game_tick() / 15 % 500;
int r,g,b,c;
c = a % 10;

if (c < 8)
	{
	if (a < 250)
		{
		b = a % 250;
		return RGB(0,0,250-b);
		}
	else
		{
		b = a % 250;
		return RGB(0,0,b);
		}
	}
return RGB(0,0,255);
}
//---------------------------------------------------------------------------
int U2_puls_black()
{
int a = game_tick() / 15 % 500;
int r,g,b,c;
c = a % 10;

if (c < 8)
	{
	if (a < 250)
		{
		r = a % 250;
		g = a % 250;
		b = a % 250;
		return RGB(250-r,250-g,250-b);
		}
	else
		{
		r = a % 250;
		g = a % 250;
		b = a % 250;
		return RGB(r,g,b);
		}
	}
return RGB(0,0,0);
}
//---------------------------------------------------------------------------
int U3_emocore()
{
int a = game_tick() / 15 % 500;
int r,g,b,c;
c = a % 10;

if (c & 4)
	{
	if (a < 200)
		{
		r = a % 50;
		b = a % 50;
		return RGB(200-r,0,200-b);
		}
	else
		{
		r = a % 50;
		b = a % 50;
		return RGB(r,0,b);
		}
	}
return RGB(255,0,255);
}
//---------------------------------------------------------------------------
int U3_puls_ellow()
{
int a = game_tick() / 15 % 500;
int r,g,b,c;
c = a % 10;

if (c < 8)
	{
	if (a < 250)
		{
		r = a % 250;
		b = a % 250;
		return RGB(250-r,250-b,0);
		}
	else
		{
		r = a % 250;
		b = a % 250;
		return RGB(r,b,0);
		}
	}
return RGB(255,255,0);
}
//---------------------------------------------------------------------------
int U4_puls_multi()
{
int a = game_tick() / 500 % 100;
if ( a < 30 && (a % 2) ) return  U2_puls_green();
if ( a < 60 && (a % 2) ) return  U2_puls_blue();
if ( a < 90 && (a % 2) ) return  U1_puls_red();
return U2_puls_black();
}
//---------------------------------------------------------------------------
//--color all init
//---------------------------------------------------------------------------
int get_color(int name_id)
{
switch (name_id)
 {
 case 1:  return U1_svetofor();   //мигающий светофор
 case 2:  return U1_infarkt();    //мигающий инфаркт
 case 3:  return U1_police();     //мигающий полиция
 case 4:  return U1_black();      //перелив черный
 case 5:  return U1_Chamelion();  //пульс хамелион
 case 6:  return U1_raduga();     //перелив радуга
 case 7:  return U1_sweet();      //мигающий молния
 case 8:  return U1_disko();      //мигающий дискотека
 case 9:  return U1_fireice();    //перелив лёд и пламя
 case 10: return U1_vio();        //перелив ультрафиолет
 case 11: return U1_nebo();       //перелив небо
 case 12: return U1_izumrud();    //перелив изумруд
 case 13: return U1_puls_red();   //пульс красный
 case 14: return U3_emocore();    //пульс розовый
 case 15: return U2_red();        //перелив красный
 case 16: return U2_beryza();     //перелив берюзовый
 case 17: return U2_orange();     //перелив оранж
 case 18: return U2_vio();        //перелив фил
 case 19: return U2_roz();        //перелив розовый
 case 20: return U2_sin();        //перелив синий
 case 21: return U2_green();      //перелив зелёный
 case 22: return U2_yellow();     //перелив желтый
 case 23: return U2_kislot();     //перелив кислотный
 case 24: return U2_cold();       //перелив холодный
 case 25: return U2_puls_green(); //пульс зелёный
 case 26: return U2_puls_blue();  //пульс синий
 case 27: return U2_puls_black(); //пульс черный
 case 28: return U3_puls_ellow(); //пульс желтый
 case 29: return U4_puls_multi(); //Мультипульсар
 case 32: return RGB(255,0,0);    //статичный красный
 case 33: return RGB(0,255,0);    //статичный зеленый
 case 34: return RGB(0,0,255);    //статичный синий
 case 35: return RGB(0,255,255);  //статичный голубой ник
 case 36: return RGB(255,255,0);  //статичный желтый ник
 case 37: return RGB(128,0,255);  //статичный фиол ник
 case 38: return RGB(255,128,0);  //статичный оранж ник
 case 39: return RGB(255,128,255);//статичный пурпурный ник
 case 40: return RGB(255,0,255);  //статичный розовый ник
 case 41: return RGB(0,128,255);  //статичный лазурный ник
 case 42: return RGB(128,128,128);//статичный серый ник
 case 43: return RGB(128,128,0);  //статичный хаки ник
 case 44: return RGB(200,0,0);    //статичный бордовый ник
 case 45: return RGB(5,5,5);      //статичный черный ник
 case 46: return RGB(180,180,225);//статичный серебристый ник
 case 47: return RGB(128,64,64);  //статичный коричневый ник
 case 48: return RGB(32,180,170); //статичный желтый ник
 default:
 return 0;
 }
}
//---------------------------------------------------------------------------
unsigned int _stdcall set_color_name(int item_id)
{
if  (item_id < COLOR_NAME_XID || item_id > (COLOR_NAME_XID+COLOR_NAME_COUNT) ) return 0;
return PW_COLOR(get_color((item_id-COLOR_NAME_XID)));
}
//---------------------------------------------------------------------------
int __fastcall lib_ColorName(char* ECX, void* EDX)
{
if (off_name)
return ColorName(ECX,EDX);
int res = 0; int item_id = 0;

if ( *(int*)ECX == ELSE_PLAYER )
item_id = get_int(ECX, (6 * COLOR_NAME_POS + ELSE_PLAYER_EQUIP) );

if ( *(int*)ECX == HOST_PLAYER ) {
void *inv = get_void(ECX,HOST_PLAYER_EQUIP);
if(inv) inv = get_void(inv,12);
if(inv) inv = get_void(inv,(COLOR_NAME_POS*4));
if(inv) item_id = get_int(inv,12); }

if(item_id) res = set_color_name(item_id);
if(res) return res;
return ColorName(ECX, EDX);
}
//---------------------------------------------------------------------------
















