/* HL-1 V8.0 流水灯
 * 依据原理图：D1~D8 接 P1.0~P1.7（低电平点亮，1K 排阻上拉）
 * 报警器：8550 PNP，基极接 P1.1，低电平响 -> 全程保持高电平，绝不驱动
 * P2 保持高（P2.2~2.4 为 74HC138 位选，P2.6/P2.7 为 74HC573 锁存使能）
 */
#include <reg52.h>

void DelayMs(unsigned int ms)
{
    unsigned int i, j;
    for (i = ms; i > 0; i--)
        for (j = 110; j > 0; j--);
}

void main(void)
{
    unsigned char i;

    P0 = 0xFF;
    P1 = 0xFF;
    P2 = 0xFF;
    P3 = 0xFF;

    while (1)
    {
        for (i = 0; i < 8; i++)
        {
            if (i == 1)          /* P1.1 是蜂鸣器，跳过 */
                continue;

            P1 = (unsigned char)~(1 << i);   /* 只点亮 P1.i 对应的 LED */
            DelayMs(150);
        }

        P1 = 0xFF;               /* 全灭 */
        DelayMs(200);
    }
}
