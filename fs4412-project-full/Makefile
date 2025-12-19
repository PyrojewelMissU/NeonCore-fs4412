# 配置交叉编译工具链前缀为arm-none-eabi-
CROSS_COMPILE = arm-none-eabi-
# 定义C编译器为交叉编译版本的gcc
CC  = $(CROSS_COMPILE)gcc
# 定义链接器为交叉编译版本的ld
LD  = $(CROSS_COMPILE)ld
# 定义对象文件转换工具为交叉编译版本的objcopy
OBJCOPY = $(CROSS_COMPILE)objcopy
# 最终生成的ELF可执行文件名
APP = fs4412.elf
# 最终生成的二进制文件名
BIN = fs4412.bin
# 指定C语言头文件搜索路径为当前目录下的include文件夹
CINCLUDES = -I ./include

# 链接器选项配置
LDFLAGS += -static       # 强制静态链接（不依赖动态库）
LDFLAGS += -L ./lib      # 添加库文件搜索路径
LDFLAGS += -lc -lm -lnosys # 链接C标准库、数学库、无操作系统系统调用模拟库
LDFLAGS += -lgcc         # 链接GCC运行时支持库

# 包含外部配置文件
include config.mk

# 主构建规则：生成ELF可执行文件和二进制文件
$(APP):start/start.o main.o  $(COBJS)
# 链接对象文件，指定代码段起始地址为0x40000000
# $@代表上述构建规则生成的目标文件 fs4412,bin
# $^代表上述构建规则中 目标文件所需要的全部依赖文件 即start.o main.o 以及config.mk中添加的所有.o文件
	$(LD) -Ttext=0x40000000 $^ -o $@ $(LDFLAGS)
# 将ELF文件转换为原始二进制文件
	$(OBJCOPY) -O binary $(APP) $(BIN)	

# 通用汇编文件编译规则（.S文件生成.o文件）
%.o:%.S
# $<本来是代表上述构建规则中的第一个依赖文件，即第一个.S文件
# 但是此处的构建规则中使用了%指定依赖文件,那就会去一个个的找所有的.S文件
# 将.S依赖文件一个一个的根据构建规则生成.o文件
	$(CC) -c $< -o $@

# 通用C文件编译规则（.c文件生成.o文件）
%.o:%.c
# 与上面的.S生成.o的规则一样
# 也是去寻找所有的.c文件，一个一个的根据构建规则，生成.o文件
	$(CC) -c $< -o $@  $(CINCLUDES)



