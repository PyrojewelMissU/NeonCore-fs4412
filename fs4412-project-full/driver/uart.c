#include "exynos_4412.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

//串口初始化
void uart_init()
{
    //1.配置与UART对应的GPIO引脚复用模式
    GPA1.CON |= ((0X2 << 0) | (0X2 << 4));

    //2.配置与GPA1_0 GPA1_1相连接的UART设备，为UART2

    //ULCON同时管理串口数据长度，停止位数，校验位数，工作模式
    //只需要修改控制数据长度的复位值，改为8位数据位,低2位设置为11即可，即0x3
    //停止位1位，无校验位，普通工作模式都是ULCON的复位值，即其余位数都不用改
    UART2.ULCON2 = 0x3;

    //UCON用于工作模式的管理，此处只需要设置发送模式和接收模式的参数
    //发送模式和接收模式都使用轮询模式即可，低四位设置为0101即可，即0x5
    UART2.UCON2 = 0x5;

    //UBRDIV和UFRACVAL用于波特率控制，波特率计算需要参照芯片手册的公式以及输入串口的时钟频率
    UART2.UBRDIV2 = 53;
    UART2.UFRACVAL2 = 4;

}


//串口数据发送
void uart_send(char data)
{
    int flag = 0;

    //UTXH2内存放待发送的数据
    UART2.UTXH2 = data;

    //通过检查UTRSTAT寄存器的指定位数来判断是否可以发数据
    //bit2位为1时，数据发送缓冲区为空，代表缓冲区内数据已经发完，可以发送新数据
    //必须等待缓冲区清空再发新数据，否则会导致旧数据被新数据覆盖
    do{
    flag = UART2.UTRSTAT2 & (0X1 << 2);
    }while(!flag);
}

//串口数据接收（非阻塞模式）
char uart_recv()
{
    int flag = 0;

    //检查UTRSTAT寄存器的指定位数来判断是否可以收数据
    //bit0为1，缓冲区内存在数据，可以读取数据
    flag = UART2.UTRSTAT2 & (0X1 << 0);

    // 如果没有数据，立即返回0，不阻塞
    if (!flag) {
        return 0;
    }

    //读取值从URXH2获取，仅获取8位二进制数
    return (UART2.URXH2 & 0XFF);

}


//串口打印字符串
void uart_puts(char *str)
{
    const char *p;

    for(p = str;*p != '\0';p++)
    {
        uart_send(*p);
    }

}

//int a = 100;  
//char buffer[1024];
//sprintf(buffer,"a = %d\n",a);//buffer: a = 100
//printf("a = %d,c = %d,e = %d\n",a,c,e);
int uart_printf(const char *fmt,...)  
{
	int i = 0;

	va_list args;  
	unsigned int n;
	char buffer[1024];
	
	
	/*
	*初始化va_list类型的args，使其指向函数参数列表中第一个可变参数(即 fmt 后面的参数)。
	*例如，调用 uart_printf("Value: %d, %s", 42, "test") 时，args 会指向 42 和 "test" 的地址。
	*/
	 va_start(args,fmt);
	
	/*
	*这是标准库函数 sprintf 的可变参数版本。它的核心功能是：
	*解析格式字符串 fmt ：
	*识别 fmt 中的格式占位符（如 %d, %s, %x 等）。
	*按需转换可变参数：
	*根据占位符类型，将 args 中的参数转换为字符串。例如：
	*%d → 将整型 42 转换为 "42"。
	*%s → 直接引用字符串 "test"。
	*拼接结果到 buffer ：
	*将转换后的字符串按顺序写入 buffer，最终生成完整的格式化字符串。例如，buffer 内容变为 "Value: 42, test"。
	*/ 
	 n = vsprintf(buffer,fmt,args);
	 
	 //清理 va_list 的内存状态，确保可变参数列表的正确释放。
	 va_end(args);

	//串口打印拼装好的字符串buffer
	 uart_puts(buffer);

	 return;
}
