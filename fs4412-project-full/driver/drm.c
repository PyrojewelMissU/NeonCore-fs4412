		// 629,314,//Do 1
		// 561,281,//Re 2
		// 500,250,//Mi 3
		// 473,236,//Fa 4
		// 421,210,//SO 5
		// 375,188,//La 6
		// 334,167,//Si 7

//Do
void pwm_Do()
{
	pwm_init(629,314);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
//Re
void pwm_Re()
{
	pwm_init(561,281);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
//Mi
void pwm_Mi()
{
	pwm_init(500,250);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
//Fa
void pwm_Fa()
{
	pwm_init(473,236);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
//So
void pwm_So()
{
	pwm_init(421,210);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
//La
void pwm_La()
{
	pwm_init(375,188);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
//Si
void pwm_Si()
{
	pwm_init(334,167);
	pwm_start();
	delay_time(50);
	pwm_stop();
}
