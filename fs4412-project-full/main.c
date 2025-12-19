/*
 * 赛博朋克控制台 - 主程序
 * 集成指令解析、LED控制、音乐播放、传感器读取等功能
 */

// 外部函数声明
extern void led_init(int num);
extern void led_on(int num);
extern void led_off(int num);
extern void delay_time(int time);
extern void uart_init(void);
extern char uart_recv(void);          // uart.c中的接收函数
extern void uart_send(char ch);       // uart.c中的发送字符函数
extern void uart_puts(char *str);     // uart.c中的发送字符串函数
extern void command_init(void);
extern void command_receive(char ch);

// 全局变量
static int led_flow_mode = 0;
static int system_running = 1;

int main(void)
{
    int i;

    // 初始化所有LED
    for (i = 0; i < 4; i++) {
        led_init(i);
        led_off(i);
    }

    // 初始化UART
    uart_init();

    // 初始化指令解析模块
    command_init();

    // 发送启动信息
    uart_puts("[INFO]System: Cyber Control Panel v1.0\n");
    uart_puts("[INFO]CPU: Exynos4412\n");
    uart_puts("[INFO]Status: Ready\n");

    // 启动指示：LED快速闪烁3次
    for (i = 0; i < 3; i++) {
        led_on(0);
        led_on(1);
        led_on(2);
        led_on(3);
        delay_time(10);
        led_off(0);
        led_off(1);
        led_off(2);
        led_off(3);
        delay_time(10);
    }

    // 主循环
    while (system_running) {
        // 检查串口接收
        char received_char = uart_recv();
        if (received_char != 0) {
            // 调试：回显接收到的字符
            uart_send(received_char);
            command_receive(received_char);
        }

        // 如果流水灯模式开启
        if (led_flow_mode) {
            for (i = 0; i < 4; i++) {
                led_on(i);
                delay_time(20);
                led_off(i);
            }
        }

        // 简单延时，避免CPU占用过高
        delay_time(5);
    }

    return 0;
}
