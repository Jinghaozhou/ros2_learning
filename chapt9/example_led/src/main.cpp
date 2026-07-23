#include <Arduino.h>
// setup 函数
void setup()
{
    Serial.begin(115200); // 设置串口波特率为115200
    pinMode(2,OUTPUT); // 设置 二号引脚 为输出模式
}
// loop 函数
void loop()
{   
    digitalWrite(2,LOW); // 设置 二号引脚 为第低电平，打开led
    delay(100); // 延时0.1秒 
    digitalWrite(2,HIGH); // 设置 二号引脚 为高电平，关闭led
    delay(100); // 延时0.1秒
}