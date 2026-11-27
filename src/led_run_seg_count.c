/* HL-1：跑马灯 + 数码管动态计数
 * 流水灯：P1.0~P1.7（低电平点亮），每 100ms 移一位
 * 数码管：DU=P2.6 段选，WE=P2.7 位选，位选 0xFE~0xDF（P0.0 最左），每 1ms 扫一位
 * 显示内容：每秒 +1，从 000000 开始
 * 蜂鸣器 FM=P2.3：只在 main 里置 1，之后不碰；不整字节写 P2
 */
#include <reg52.h>

sbit DU = P2^6;
sbit WE = P2^7;
sbit FM = P2^3;

unsigned char code LEDDATA[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};
unsigned char code SEL[6] = {0xFE, 0xFD, 0xFB, 0xF7, 0xEF, 0xDF};

unsigned char disp[6] = {0, 0, 0, 0, 0, 0};   /* 左 -> 右 */
unsigned char scan = 0;                        /* 当前扫描位 */
unsigned char t100 = 0;                        /* 100ms 计数 */
unsigned char t1s  = 0;                        /* 1s 计数 */
unsigned char led  = 7;                        /* 跑马灯位置，首次移到 L0 */

void Timer0Init(void)
{
    TMOD &= 0xF0;
    TMOD |= 0x01;                 /* 定时器0，方式1，16位 */
    TH0 = 0xFC; TL0 = 0x66;       /* 1ms @ 11.0592MHz，12T */
    EA = 1;
    ET0 = 1;
    TR0 = 1;
}

void IncDisp(void)
{
    char i = 5;

    disp[i]++;
    while (i > 0 && disp[i] >= 10)
    {
        disp[i] = 0;
        i--;
        disp[i]++;
    }
    if (disp[0] >= 10)
        disp[0] = 0;
}

void Timer0Isr(void) interrupt 1
{
    TH0 = 0xFC; TL0 = 0x66;

    /* 数码管：每次刷新一位 */
    WE = 1; P0 = SEL[scan]; WE = 0;
    P0 = 0x00;
    DU = 1; P0 = LEDDATA[disp[scan]]; DU = 0;
    if (++scan >= 6) scan = 0;

    /* 每 100ms：跑马灯移一位；每 1s：数值 +1 */
    if (++t100 >= 100)
    {
        t100 = 0;
        led = (led + 1) & 0x07;
        P1 = (unsigned char)~(1 << led);

        if (++t1s >= 10)
        {
            t1s = 0;
            IncDisp();
        }
    }
}

void main(void)
{
    FM = 1;            /* 关蜂鸣器：唯一一次操作 */
    P1 = 0xFF;         /* 灯全灭 */

    P0 = 0x00; DU = 1; DU = 0;   /* 段全灭 */
    P0 = 0xFF; WE = 1; WE = 0;   /* 位全灭 */

    Timer0Init();

    while (1)
    {
    }
}
