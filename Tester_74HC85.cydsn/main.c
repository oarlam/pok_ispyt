#include "project.h"
#define LED_ON   (0u)
#define LED_OFF  (1u)

static void writeA(uint8 val)
{
    Pin_A0_Write((val >> 0) & 1u);
    Pin_A1_Write((val >> 1) & 1u);
    Pin_A2_Write((val >> 2) & 1u);
    Pin_A3_Write((val >> 3) & 1u);
}

static void writeB(uint8 val)
{
    Pin_B0_Write((val >> 0) & 1u);
    Pin_B1_Write((val >> 1) & 1u);
    Pin_B2_Write((val >> 2) & 1u);
    Pin_B3_Write((val >> 3) & 1u);
}

static void writeCascade(uint8 val)
{
    Pin_ILT_Write((val >> 0) & 1u);
    Pin_IEQ_Write((val >> 1) & 1u);
    Pin_IGT_Write((val >> 2) & 1u);
}

static uint8 checkOutputs(uint8 exp_lt, uint8 exp_eq, uint8 exp_gt)
{
    if ((Pin_OLT_Read() & 1u) != exp_lt)
    {
        return 0u;
    }
    if ((Pin_OEQ_Read() & 1u) != exp_eq)
    {
        return 0u;
    }
    if ((Pin_OGT_Read() & 1u) != exp_gt)
    {
        return 0u;
    }
    return 1u;
}

static uint8 test_74HC85(void)
{
    uint8 a, b, c;
    uint8 lt, eq, gt;
    uint8 exp_lt, exp_eq, exp_gt;

    for (a = 0u; a < 16u; a++)
    {
        writeA(a);
        for (b = 0u; b < 16u; b++)
        {
            writeB(b);
            for (c = 0u; c < 8u; c++)
            {
                
                writeCascade(c);
                CyDelayUs(10u);

                lt = (c >> 0) & 1u;
                eq = (c >> 1) & 1u;
                gt = (c >> 2) & 1u;

                if (a < b)
                {
                    exp_lt = 1u; exp_eq = 0u; exp_gt = 0u;
                }
                else if (a > b)
                {
                    exp_lt = 0u; exp_eq = 0u; exp_gt = 1u;
                }
                else /* a == b */
                {
                    if (eq == 1u)
                    {
                        exp_lt = 0u; exp_eq = 1u; exp_gt = 0u;
                    }
                    else if (lt == 1u && gt == 0u)
                    {
                        exp_lt = 1u; exp_eq = 0u; exp_gt = 0u;
                    }
                    else if (lt == 0u && gt == 1u)
                    {
                        exp_lt = 0u; exp_eq = 0u; exp_gt = 1u;
                    }
                    else if (lt == 1u && gt == 1u)
                    {
                        exp_lt = 0u; exp_eq = 0u; exp_gt = 0u;
                    }
                    else /* 0, 0, 0 */
                    {
                        exp_lt = 1u; exp_eq = 0u; exp_gt = 1u;
                    }
                }

                if (checkOutputs(exp_lt, exp_eq, exp_gt) == 0u)
                {
                    return 0u;
                }
            }
        }
    }

    return 1u;
}

int main(void)
{
    CyGlobalIntEnable;

    LED_OK_Write(LED_OFF);
    LED_ERR_Write(LED_OFF);

    for (;;)
    {
        if (test_74HC85() == 1u)
        {
            LED_OK_Write(LED_ON);
            LED_ERR_Write(LED_OFF);
        }
        else
        {
            LED_OK_Write(LED_OFF);
            LED_ERR_Write(LED_ON);
        }

        CyDelay(200);
    }
}