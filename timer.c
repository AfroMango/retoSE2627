#include <stdint.h>
#include "lpc2378.h"
#include "timer.h"

//implementar timer_init()

uint8_t timer_init(uint8_t timerId,
                   uint32_t time_ms,
                   lpc_timer* myTimer)
{
    uint8_t ret = ERR_TIMER_OK;

    myTimer->configured = 0;
    myTimer->timer_id = timerId;
    myTimer->time_ms = time_ms;

    if(myTimer->timer_id != 1)
    {
        ret = ERR_TIMER_INVALID_TIMER;
    }
    else if(myTimer->time_ms == 0)
    {
        ret = ERR_TIMER_INVALID_TIME;
    }
    else
    {
        // Configuramos el reloj de TIMER1
        PCLKSEL0 &= ~(1u << 5);
        PCLKSEL0 |= (1u << 4);

        // Configuramos el preescalador
        T1PR = 3999u;

        // Reiniciamos el temporizador
        T1TCR = 2u;

        // Configuramos el tiempo
        T1MR0 = myTimer->time_ms;

        // Interrupcion y reinicio en Match 0
        T1MCR = 3u;

        // Limpiamos interrupciones pendientes
        T1IR = 255u;

        // Configuramos TIMER1 como IRQ
        VICIntSelect &= ~(1u << 5);

        myTimer->configured = 1;
    }

    return ret;
}

//implementar timer_start()
void timer_start(lpc_timer* myTimer)
{
    if(myTimer->configured && myTimer->timer_id == 1)
    {
        T1TCR = 1u;
    }

    return;
}

//implementar timer_stop()
void timer_reset(lpc_timer* myTimer)
{
    if(myTimer->configured && myTimer->timer_id == 1)
    {
        T1TCR = 2u;
        T1TCR = 1u;
    }

    return;
}

//implementar timer_clearInterrupt()
void timer_clearInterrupt(lpc_timer* myTimer)
{
    if(myTimer->configured && myTimer->timer_id == 1)
    {
        T1IR = 255u;
    }

    return;
}