#include <Arduino.h>
//setup 函数
void setup()
{
    Serial.begin(115200);//设置串口波特率为115200   
}
//loop 函数 
void loop()
{
    Serial.printf("Hello, world! \n");//打印信息
    delay(1000);//延时1秒
}