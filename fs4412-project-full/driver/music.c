// 声明外部函数
extern void pwm_init(int cnt, int cmp);
extern void pwm_start();
extern void pwm_stop();
extern void mdelay(int time);
extern int play_music();

// 封装beep接口（给play_tone用）
void beep_init(int cnt, int cmp)
{
    pwm_init(cnt, cmp);
}

void beep_start()
{
    pwm_start();
}

void beep_stop()
{
    pwm_stop();
}

int tone[][2]= {
	    0xff,0xff,//占位

	    /*低1-7*/
		629,314,//Do 1
		561,281,//Re 2
		500,250,//Mi 3
		473,236,//Fa 4
		421,210,//SO 5
		375,188,//La 6
		334,167,//Si 7

		/*中1-7*/
		315,158,//Do 8 1
		281,141,//Re 9 2
		250,125,//Mi a 3
		236,118,//Fa b 4
		210,105,//So c 5
		187, 94,//La d 6
		167, 84,//Si e 7

		/*高1-7*/
		158,79,
		141,70,
		125,63,
		118,59,
		105,52,
		94,47,
		84,42,
};

unsigned char zbjbxf[]={
		0x64,0xA3,0xC1,0xA2,0x62,0x84,0x61,0x81,0x61,
		0xA4,0xA1,0x91,0xA1,0x81,0x64,0xA3,0xC1,0xD2,
		0xD2,0xD2,0xA2,0xC4,0xA1,0xC1,0xA1,0xC1,0xD2,
		0xD2,0xD2,0xA2,0xC4,0xC2,0x62,0xC2,0x62,0xA2,
		0xA2,0x84,0x94,0x94,0x92,0x81,0x91,0xA2,0xC2,
		0xD4,0xE4,0xA4,0xE4,0xA2,0xE2,0xA2,0xE2,0xA2,
		0xA2,0x84,0x94,0x94,0x92,0x81,0x91,0xA2,0xC2,
		0xD8
};
//起风了
unsigned char zbjbxf1[] = {
    // 21212353
    0x94, 0x84, 0x94, 0x84, 0x94, 0xA4, 0xC4, 0xA4,
    0x04, // 休止符
    // 21212321L5
    0x94, 0x84, 0x94, 0x84, 0x94, 0xA4, 0x94, 0x84, 0x54,
    0x04, // 休止符
    // 21212353
    0x94, 0x84, 0x94, 0x84, 0x94, 0xA4, 0xC4, 0xA4,
    0x04, // 休止符
    // 23212
    0x94, 0xA4, 0x94, 0x84, 0x94,
    0x04, // 休止符
    // 21212353
    0x94, 0x84, 0x94, 0x84, 0x94, 0xA4, 0xC4, 0xA4,
    0x04, // 休止符
    // 2321L6
    0x94, 0xA4, 0x94, 0x84, 0x64
};

void mdelay(int time)
{
		int i;
		
		for(i = 0;i < 500 * time;i ++)
					;
					
		return;	
}

int play_tone(unsigned char index,unsigned char beat)
{
		beep_init(tone[index][0],tone[index][1]);
	  	beep_start();

		mdelay(beat * 500);
		beep_stop();
		mdelay(10);

	return  0;
}


int play_music()
{
	int i = 0;
	unsigned char index,beat;
	unsigned char *p = zbjbxf;

	for(i = 0;i < sizeof(zbjbxf)/sizeof(char);i ++)
	{
		//0x64
		index = p[i] >> 4;//音调在数组中的下标
		beat  = p[i] & 0xf;//响的时间
		play_tone(index,beat);//播放音调
	}

	return 0;
}
//起风了
int play_music1()
{
	int i = 0;
	unsigned char index,beat;
	unsigned char *p = zbjbxf1;

	for(i = 0;i < sizeof(zbjbxf1)/sizeof(char);i ++)
	{
		//0x64
		index = p[i] >> 4;//音调在数组中的下标
		beat  = p[i] & 0xf;//响的时间
		play_tone(index,beat);//播放音调
	}

	return 0;
}

