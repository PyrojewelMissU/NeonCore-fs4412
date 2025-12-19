#include "exynos_4412.h"

void pwm_init(int cnt,int cmp)
{
    //gpio复用pwm模式
    GPD0.CON |= 0X2;

    //设置定时器计时一次的耗时，将输入的100MHZ时钟进行分频即可
    //低8位清空，因为低8位控制定时器0，1的一级分频
    PWM.TCFG0 &= ~(0xff << 0);
    //设置一级分频的值，分频是除法，不能除0
    PWM.TCFG0 |= 199;

    //二级分频不是取任意值，是只有5种定死的分频系数
    PWM.TCFG1 &= ~(0xf << 0);
    PWM.TCFG1 |= 0x1;

    //填充计数器和比较器的值
    PWM.TCNTB0 = cnt;
    PWM.TCMPB0 = cmp;

    //手动更新一次计数器和比较器的值，再关闭手动更新
    //因为PWM开始工作时，计数器和比较器内没有值，需要手动加载一次
    PWM.TCON |= (0X1 << 1);
    PWM.TCON &= ~(0X1 << 1);

    //第一次加载了计数器和比较器的值后，之后的计数器，比较器的值沿用第一次的就行
    //开启自动更新，每个周期结束后自动加载计数器和比较器的值
    PWM.TCON |= (0X1 << 3);
}

void pwm_start()
{
    //开启pwm输出
    PWM.TCON |= (0X1 << 0);
}

void pwm_stop()
{
    //关闭pwm输出
    PWM.TCON &= ~(0X1 << 0);
}
