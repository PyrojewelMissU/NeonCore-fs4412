/*
 * 指令解析和处理模块
 * 解析来自Qt的串口指令并执行相应功能
 */

#ifndef __COMMAND_H__
#define __COMMAND_H__

// 指令缓冲区大小
#define CMD_BUFFER_SIZE 256

// 参数最大数量
#define MAX_PARAMS 10

// 指令结构体
typedef struct {
    char cmd_name[32];          // 命令名
    char params[MAX_PARAMS][32]; // 参数数组
    int param_count;            // 参数个数
} Command;

// 全局变量
extern char cmd_buffer[CMD_BUFFER_SIZE];
extern int cmd_index;

// 函数声明
void command_init(void);
void command_receive(char ch);
void command_parse(char *cmd_str, Command *cmd);
void command_execute(Command *cmd);
void command_send_response(char *type, char *message);

// LED控制函数
void cmd_led_on(Command *cmd);
void cmd_led_off(Command *cmd);
void cmd_led_toggle(Command *cmd);
void cmd_led_flow(Command *cmd);
void cmd_led_breath(Command *cmd);
void cmd_led_blink(Command *cmd);
void cmd_led_stop(Command *cmd);

// 音乐控制函数
void cmd_music_play(Command *cmd);
void cmd_music_stop(Command *cmd);
void cmd_beep(Command *cmd);

// 传感器读取函数
void cmd_sensor_read(Command *cmd);
void cmd_sensor_all(Command *cmd);

// 显示屏控制函数
void cmd_disp_text(Command *cmd);
void cmd_disp_clear(Command *cmd);
void cmd_disp_num(Command *cmd);

// 系统控制函数
void cmd_sys_reset(Command *cmd);
void cmd_sys_info(Command *cmd);
void cmd_sys_ping(Command *cmd);

// 字符串处理辅助函数
int string_to_int(char *str);
int str_compare(const char *s1, const char *s2);
void str_copy(char *dest, const char *src);
int str_length(const char *str);
void str_upper(char *str);

#endif // __COMMAND_H__
