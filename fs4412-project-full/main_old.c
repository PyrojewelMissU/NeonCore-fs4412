// 经典流水灯程序
extern void led_init(int num);
extern void led_on(int num);
extern void led_off(int num);
extern void delay_time(int time);

int main(void)
{
    int i;
    
    // 初始化4个LED
    for(i = 0; i < 4; i++) {
        led_init(i);
    }
    
    // 无限循环：流水灯
    while(1) {
        for(i = 0; i < 4; i++) {
            led_on(i);          // 点亮当前LED
            delay_time(20);     // 延时
            led_off(i);         // 熄灭当前LED
        }
    }
    
    return 0;
}