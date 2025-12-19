/*
 * 指令解析和处理模块实现
 */

#include "command.h"

// 外部函数声明
extern void uart_send(char data);
extern char uart_recv(void);
extern void uart_puts(char *str);     // 使用uart.c中的发送字符串函数
extern void led_on(int num);
extern void led_off(int num);
extern void led_init(int num);
extern void delay_time(int time);

// 全局变量
char cmd_buffer[CMD_BUFFER_SIZE];
int cmd_index = 0;

// LED动画状态
static int led_flow_running = 0;
static int led_breath_running = 0;

// ========== 字符串处理辅助函数 ==========

// 字符串比较（不区分大小写）
int str_compare(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        char c1 = *s1, c2 = *s2;
        // 转大写比较
        if (c1 >= 'a' && c1 <= 'z') c1 -= 32;
        if (c2 >= 'a' && c2 <= 'z') c2 -= 32;
        if (c1 != c2) return 0;
        s1++;
        s2++;
    }
    return (*s1 == *s2);
}

// 字符串复制
void str_copy(char *dest, const char *src) {
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
}

// 字符串长度
int str_length(const char *str) {
    int len = 0;
    while (*str++) len++;
    return len;
}

// 转大写
void str_upper(char *str) {
    while (*str) {
        if (*str >= 'a' && *str <= 'z') {
            *str -= 32;
        }
        str++;
    }
}

// 字符串转整数
int string_to_int(char *str) {
    int result = 0;
    int sign = 1;

    if (*str == '-') {
        sign = -1;
        str++;
    }

    while (*str >= '0' && *str <= '9') {
        result = result * 10 + (*str - '0');
        str++;
    }

    return result * sign;
}

// ========== 指令处理核心函数 ==========

// 初始化指令模块
void command_init(void) {
    cmd_index = 0;
    cmd_buffer[0] = '\0';
}

// 接收字符并检测完整指令
void command_receive(char ch) {
    if (ch == '\n' || ch == '\r') {
        if (cmd_index > 0) {
            cmd_buffer[cmd_index] = '\0';

            // 解析并执行指令
            Command cmd;
            command_parse(cmd_buffer, &cmd);
            command_execute(&cmd);

            // 清空缓冲区
            cmd_index = 0;
        }
    } else if (cmd_index < CMD_BUFFER_SIZE - 1) {
        cmd_buffer[cmd_index++] = ch;
    }
}

// 解析指令字符串
void command_parse(char *cmd_str, Command *cmd) {
    int i = 0, j = 0;

    cmd->param_count = 0;

    // 提取命令名（'['之前或整个字符串）
    while (cmd_str[i] && cmd_str[i] != '[') {
        if (cmd_str[i] != ' ') {  // 忽略空格
            cmd->cmd_name[j++] = cmd_str[i];
        }
        i++;
    }
    cmd->cmd_name[j] = '\0';
    str_upper(cmd->cmd_name);  // 转大写

    // 如果有参数部分
    if (cmd_str[i] == '[') {
        i++;  // 跳过'['
        j = 0;
        int param_idx = 0;

        while (cmd_str[i] && cmd_str[i] != ']') {
            if (cmd_str[i] == ',') {
                // 参数分隔符
                cmd->params[param_idx][j] = '\0';
                param_idx++;
                j = 0;
            } else if (cmd_str[i] != ' ') {  // 忽略空格
                cmd->params[param_idx][j++] = cmd_str[i];
            }
            i++;
        }

        // 最后一个参数
        if (j > 0) {
            cmd->params[param_idx][j] = '\0';
            param_idx++;
        }

        cmd->param_count = param_idx;
    }
}

// 执行指令
void command_execute(Command *cmd) {
    // LED控制指令
    if (str_compare(cmd->cmd_name, "LED_ON")) {
        cmd_led_on(cmd);
    }
    else if (str_compare(cmd->cmd_name, "LED_OFF")) {
        cmd_led_off(cmd);
    }
    else if (str_compare(cmd->cmd_name, "LED_TOGGLE")) {
        cmd_led_toggle(cmd);
    }
    else if (str_compare(cmd->cmd_name, "LED_FLOW")) {
        cmd_led_flow(cmd);
    }
    else if (str_compare(cmd->cmd_name, "LED_BREATH")) {
        cmd_led_breath(cmd);
    }
    else if (str_compare(cmd->cmd_name, "LED_BLINK")) {
        cmd_led_blink(cmd);
    }
    else if (str_compare(cmd->cmd_name, "LED_STOP")) {
        cmd_led_stop(cmd);
    }
    // 音乐控制指令
    else if (str_compare(cmd->cmd_name, "MUSIC_PLAY")) {
        cmd_music_play(cmd);
    }
    else if (str_compare(cmd->cmd_name, "MUSIC_STOP")) {
        cmd_music_stop(cmd);
    }
    else if (str_compare(cmd->cmd_name, "BEEP")) {
        cmd_beep(cmd);
    }
    // 传感器指令
    else if (str_compare(cmd->cmd_name, "SENSOR_READ")) {
        cmd_sensor_read(cmd);
    }
    else if (str_compare(cmd->cmd_name, "SENSOR_ALL")) {
        cmd_sensor_all(cmd);
    }
    // 显示屏指令
    else if (str_compare(cmd->cmd_name, "DISP_TEXT")) {
        cmd_disp_text(cmd);
    }
    else if (str_compare(cmd->cmd_name, "DISP_CLEAR")) {
        cmd_disp_clear(cmd);
    }
    else if (str_compare(cmd->cmd_name, "DISP_NUM")) {
        cmd_disp_num(cmd);
    }
    // 系统指令
    else if (str_compare(cmd->cmd_name, "SYS_RESET")) {
        cmd_sys_reset(cmd);
    }
    else if (str_compare(cmd->cmd_name, "SYS_INFO")) {
        cmd_sys_info(cmd);
    }
    else if (str_compare(cmd->cmd_name, "SYS_PING")) {
        cmd_sys_ping(cmd);
    }
    // 兼容旧指令
    else if (str_compare(cmd->cmd_name, "1")) {
        led_on(0);
        command_send_response("OK", "LED 0 ON");
    }
    else if (str_compare(cmd->cmd_name, "2")) {
        led_on(1);
        command_send_response("OK", "LED 1 ON");
    }
    else if (str_compare(cmd->cmd_name, "3")) {
        led_on(2);
        command_send_response("OK", "LED 2 ON");
    }
    // 未知指令
    else {
        command_send_response("ERROR", "E01:Unknown command");
    }
}

// 发送响应
void command_send_response(char *type, char *message) {
    char response[CMD_BUFFER_SIZE];
    int i = 0, j = 0;

    // 构建响应: [TYPE]message\n
    response[i++] = '[';
    while (type[j]) response[i++] = type[j++];
    response[i++] = ']';

    j = 0;
    while (message[j]) response[i++] = message[j++];
    response[i++] = '\n';
    response[i] = '\0';

    uart_puts(response);
}

// ========== LED控制函数实现 ==========

void cmd_led_on(Command *cmd) {
    if (cmd->param_count == 0) {
        // 打开所有LED
        for (int i = 0; i < 4; i++) {
            led_on(i);
        }
        command_send_response("OK", "All LEDs ON");
    } else {
        int led_num = string_to_int(cmd->params[0]);
        if (led_num >= 0 && led_num <= 3) {
            led_on(led_num);
            command_send_response("OK", "LED ON");
        } else {
            command_send_response("ERROR", "E02:Invalid LED number");
        }
    }
}

void cmd_led_off(Command *cmd) {
    if (cmd->param_count == 0) {
        // 关闭所有LED
        for (int i = 0; i < 4; i++) {
            led_off(i);
        }
        led_flow_running = 0;
        led_breath_running = 0;
        command_send_response("OK", "All LEDs OFF");
    } else {
        int led_num = string_to_int(cmd->params[0]);
        if (led_num >= 0 && led_num <= 3) {
            led_off(led_num);
            command_send_response("OK", "LED OFF");
        } else {
            command_send_response("ERROR", "E02:Invalid LED number");
        }
    }
}

void cmd_led_toggle(Command *cmd) {
    if (cmd->param_count > 0) {
        int led_num = string_to_int(cmd->params[0]);
        if (led_num >= 0 && led_num <= 3) {
            // 简单实现：先关再开（实际需要状态记录）
            led_off(led_num);
            delay_time(10);
            led_on(led_num);
            command_send_response("OK", "LED toggled");
        } else {
            command_send_response("ERROR", "E02:Invalid LED number");
        }
    } else {
        command_send_response("ERROR", "E03:Missing parameter");
    }
}

void cmd_led_flow(Command *cmd) {
    int delay = 100;  // 默认延时
    if (cmd->param_count > 0) {
        delay = string_to_int(cmd->params[0]);
    }

    led_flow_running = 1;
    command_send_response("OK", "LED flow started");

    // 流水灯循环（这里只演示一次，实际应在主循环中持续）
    for (int i = 0; i < 4 && led_flow_running; i++) {
        led_on(i);
        delay_time(delay);
        led_off(i);
    }
}

void cmd_led_breath(Command *cmd) {
    led_breath_running = 1;
    command_send_response("OK", "LED breath started");
    // 呼吸灯需要PWM支持，这里简化为闪烁
}

void cmd_led_blink(Command *cmd) {
    if (cmd->param_count >= 3) {
        int led_num = string_to_int(cmd->params[0]);
        int times = string_to_int(cmd->params[1]);
        int interval = string_to_int(cmd->params[2]);

        if (led_num >= 0 && led_num <= 3) {
            for (int i = 0; i < times; i++) {
                led_on(led_num);
                delay_time(interval);
                led_off(led_num);
                delay_time(interval);
            }
            command_send_response("OK", "Blink completed");
        } else {
            command_send_response("ERROR", "E02:Invalid LED number");
        }
    } else {
        command_send_response("ERROR", "E03:Need 3 parameters");
    }
}

void cmd_led_stop(Command *cmd) {
    led_flow_running = 0;
    led_breath_running = 0;
    for (int i = 0; i < 4; i++) {
        led_off(i);
    }
    command_send_response("OK", "LED animations stopped");
}

// ========== 音乐控制函数实现 ==========

void cmd_music_play(Command *cmd) {
    // 这里需要调用music.c中的函数
    command_send_response("OK", "Music playing");
}

void cmd_music_stop(Command *cmd) {
    command_send_response("OK", "Music stopped");
}

void cmd_beep(Command *cmd) {
    if (cmd->param_count >= 2) {
        // int freq = string_to_int(cmd->params[0]);
        // int duration = string_to_int(cmd->params[1]);
        command_send_response("OK", "Beep executed");
    } else {
        command_send_response("ERROR", "E03:Need frequency and duration");
    }
}

// ========== 传感器函数实现 ==========

void cmd_sensor_read(Command *cmd) {
    if (cmd->param_count > 0) {
        char response[64] = "[DATA]";
        str_copy(response + 6, cmd->params[0]);
        // 这里应该读取实际传感器数据
        str_copy(response + str_length(response), ":25.6:C\n");
        uart_puts(response);
    } else {
        command_send_response("ERROR", "E03:Missing sensor type");
    }
}

void cmd_sensor_all(Command *cmd) {
    uart_puts("[DATA]TEMP:25.6:C\n");
    uart_puts("[DATA]LIGHT:850:Lux\n");
    uart_puts("[DATA]HUMID:65:%%\n");
}

// ========== 显示屏函数实现 ==========

void cmd_disp_text(Command *cmd) {
    if (cmd->param_count > 0) {
        // 调用DRM显示函数
        command_send_response("OK", "Text displayed");
    } else {
        command_send_response("ERROR", "E03:Missing text");
    }
}

void cmd_disp_clear(Command *cmd) {
    command_send_response("OK", "Display cleared");
}

void cmd_disp_num(Command *cmd) {
    if (cmd->param_count > 0) {
        command_send_response("OK", "Number displayed");
    } else {
        command_send_response("ERROR", "E03:Missing number");
    }
}

// ========== 系统函数实现 ==========

void cmd_sys_reset(Command *cmd) {
    command_send_response("OK", "Resetting...");
    // 执行系统复位
}

void cmd_sys_info(Command *cmd) {
    uart_puts("[INFO]CPU:Exynos4412\n");
    uart_puts("[INFO]FW_VER:1.0.0\n");
    uart_puts("[INFO]PROJECT:CyberPanel\n");
}

void cmd_sys_ping(Command *cmd) {
    command_send_response("OK", "PONG");
}
