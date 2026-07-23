#include <Arduino.h>

#define TRIG 27
#define ECHO 21

// setup 函数
void setup()
{
    Serial.begin(115200); // 初始化串口，波特率为 115200    
    pinMode(2,OUTPUT); // 设置 二号引脚 为输出模式
    pinMode(TRIG,OUTPUT); // 设置 TRIG 引脚 为输出模式  
    pinMode(ECHO,INPUT); // 设置 ECHO 引脚 为输入模式       

}
// loop 函数
void loop()
{   
    digitalWrite(2,HIGH); // 设置 二号引脚 为高电平，点亮 LED
    delay(1000); // 延时1秒
    digitalWrite(2,LOW); // 设置 二号引脚 为低电平，熄灭 LED
    delay(1000); // 延时1秒
    digitalWrite(TRIG,HIGH); // 设置 TRIG 引脚 为高电平，发射超声波 
    delayMicroseconds(10); // 延时10微秒    
    digitalWrite(TRIG,LOW); // 设置 TRIG 引脚 为低电平，停止发射超声波

    double delta_time = pulseIn(ECHO,HIGH); // 读取 ECHO 引脚的高电平时间，单位为微秒   
    float distance = delta_time * 0.034 / 2; // 计算距离，单位为厘米    
    Serial.printf("Distance: %.f cm\n",distance); // 打印距离信息

}