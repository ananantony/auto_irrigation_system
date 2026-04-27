/**
 * @file    bsp_relay.c
 * @brief   泵与四区阀继电器的 GPIO 封装
 */
#include "bsp_relay.h"

#include "main.h"
#include "stm32f1xx_hal.h"

static bool s_pump_energ;
static bool s_v_energ[4];

static const uint16_t s_rly_pin[4U] = {
    RLY_VALVE_Z1_Pin, RLY_VALVE_Z2_Pin, RLY_VALVE_Z3_Pin, RLY_VALVE_Z4_Pin
};

/* 吸合=低、释放=高 */
static void Bsp_Relay_WriteOnPin(GPIO_TypeDef *port, uint32_t pin, bool is_energize)
{
    GPIO_PinState s = is_energize ? GPIO_PIN_RESET : GPIO_PIN_SET;
    HAL_GPIO_WritePin(port, (uint16_t)pin, s);
}

void Bsp_Relay_DeenergizeAll(void)
{
    uint8_t u;

    Bsp_Relay_WriteOnPin(RLY_PUMP_CH1_GPIO_Port, RLY_PUMP_CH1_Pin, false);
    s_pump_energ = false;
    for (u = 0U; u < 4U; u++) {
        Bsp_Relay_WriteOnPin(RLY_VALVE_Z1_GPIO_Port, s_rly_pin[u], false);
        s_v_energ[u] = false;
    }
}

void Bsp_Relay_PumpSetEnergize(bool is_on)
{
    Bsp_Relay_WriteOnPin(RLY_PUMP_CH1_GPIO_Port, RLY_PUMP_CH1_Pin, is_on);
    s_pump_energ = is_on;
}

void Bsp_Relay_ValveSet(uint8_t idx, bool is_energize)
{
    if (idx >= 4U) {
        return;
    }
    Bsp_Relay_WriteOnPin(RLY_VALVE_Z1_GPIO_Port, s_rly_pin[idx], is_energize);
    s_v_energ[idx] = is_energize;
}

void Bsp_Relay_ValveOpenSingle(uint8_t idx)
{
    uint8_t u;

    if (idx >= 4U) {
        return;
    }
    for (u = 0U; u < 4U; u++) {
        Bsp_Relay_WriteOnPin(RLY_VALVE_Z1_GPIO_Port, s_rly_pin[u], (u == idx) ? true : false);
        s_v_energ[u] = (u == idx);
    }
}

void Bsp_Relay_AllValvesOff(void)
{
    uint8_t u;

    for (u = 0U; u < 4U; u++) {
        Bsp_Relay_WriteOnPin(RLY_VALVE_Z1_GPIO_Port, s_rly_pin[u], false);
        s_v_energ[u] = false;
    }
}

void Bsp_Relay_ValveOff(uint8_t idx)
{
    Bsp_Relay_ValveSet(idx, false);
}

bool Bsp_Relay_PumpGetEnergized(void)
{
    return s_pump_energ;
}

bool Bsp_Relay_ValveGetEnergized(uint8_t idx)
{
    if (idx >= 4U) {
        return false;
    }
    return s_v_energ[idx];
}
