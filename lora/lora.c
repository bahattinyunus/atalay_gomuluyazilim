/**
 * @file lora.c
 * @brief STM32 HAL Driver Implementation for E32-TTL-100 LoRa Transceiver.
 */

#include "lora.h"
#include <string.h>

RET_STATUS LoRa_E32_Init(LoRa_E32_Handle *dev,
                         UART_HandleTypeDef *huart,
                         GPIO_TypeDef *m0_port, uint16_t m0_pin,
                         GPIO_TypeDef *m1_port, uint16_t m1_pin,
                         GPIO_TypeDef *aux_port, uint16_t aux_pin)
{
  if (dev == NULL || huart == NULL) {
    return RET_INVALID_PARAM;
  }

  dev->huart = huart;
  dev->m0_port = m0_port;
  dev->m0_pin = m0_pin;
  dev->m1_port = m1_port;
  dev->m1_pin = m1_pin;
  dev->aux_port = aux_port;
  dev->aux_pin = aux_pin;
  dev->current_mode = MODE_INIT;

  return LoRa_E32_SwitchMode(dev, MODE_0_NORMAL);
}

RET_STATUS LoRa_E32_WaitAuxHigh(LoRa_E32_Handle *dev, uint32_t timeout_ms)
{
  if (dev == NULL) {
    return RET_INVALID_PARAM;
  }
  if (dev->aux_port == NULL) {
    HAL_Delay(20);
    return RET_SUCCESS;
  }

  uint32_t start = HAL_GetTick();
  while (HAL_GPIO_ReadPin(dev->aux_port, dev->aux_pin) == GPIO_PIN_RESET) {
    if ((HAL_GetTick() - start) >= timeout_ms) {
      return RET_TIMEOUT;
    }
  }
  HAL_Delay(2);
  return RET_SUCCESS;
}

RET_STATUS LoRa_E32_SwitchMode(LoRa_E32_Handle *dev, enum MODE_TYPE mode)
{
  if (dev == NULL || dev->m0_port == NULL || dev->m1_port == NULL) {
    return RET_INVALID_PARAM;
  }

  RET_STATUS st = LoRa_E32_WaitAuxHigh(dev, 500);
  if (st != RET_SUCCESS) {
    return st;
  }

  switch (mode) {
    case MODE_0_NORMAL:
      HAL_GPIO_WritePin(dev->m0_port, dev->m0_pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(dev->m1_port, dev->m1_pin, GPIO_PIN_RESET);
      break;
    case MODE_1_WAKE_UP:
      HAL_GPIO_WritePin(dev->m0_port, dev->m0_pin, GPIO_PIN_SET);
      HAL_GPIO_WritePin(dev->m1_port, dev->m1_pin, GPIO_PIN_RESET);
      break;
    case MODE_2_POWER_SAVIN:
      HAL_GPIO_WritePin(dev->m0_port, dev->m0_pin, GPIO_PIN_RESET);
      HAL_GPIO_WritePin(dev->m1_port, dev->m1_pin, GPIO_PIN_SET);
      break;
    case MODE_3_SLEEP:
      HAL_GPIO_WritePin(dev->m0_port, dev->m0_pin, GPIO_PIN_SET);
      HAL_GPIO_WritePin(dev->m1_port, dev->m1_pin, GPIO_PIN_SET);
      break;
    default:
      return RET_INVALID_PARAM;
  }

  HAL_Delay(40);
  st = LoRa_E32_WaitAuxHigh(dev, 500);
  if (st == RET_SUCCESS) {
    dev->current_mode = mode;
  }
  return st;
}

RET_STATUS LoRa_E32_ReadConfig(LoRa_E32_Handle *dev, struct CFGstruct *cfg)
{
  if (dev == NULL || cfg == NULL) {
    return RET_INVALID_PARAM;
  }

  RET_STATUS st = LoRa_E32_SwitchMode(dev, MODE_3_SLEEP);
  if (st != RET_SUCCESS) {
    return st;
  }

  uint8_t cmd[3] = { R_CFG, R_CFG, R_CFG };
  if (HAL_UART_Transmit(dev->huart, cmd, sizeof(cmd), 200) != HAL_OK) {
    return RET_HW_ERROR;
  }
  if (HAL_UART_Receive(dev->huart, (uint8_t *)cfg, sizeof(struct CFGstruct), 500) != HAL_OK) {
    return RET_TIMEOUT;
  }

  return LoRa_E32_WaitAuxHigh(dev, 500);
}

RET_STATUS LoRa_E32_WriteConfig(LoRa_E32_Handle *dev, const struct CFGstruct *cfg, uint8_t save_on_power_down)
{
  if (dev == NULL || cfg == NULL) {
    return RET_INVALID_PARAM;
  }

  RET_STATUS st = LoRa_E32_SwitchMode(dev, MODE_3_SLEEP);
  if (st != RET_SUCCESS) {
    return st;
  }

  struct CFGstruct payload = *cfg;
  payload.HEAD = save_on_power_down ? W_CFG_PWR_DWN_SAVE : W_CFG_PWR_DWN_LOSE;

  if (HAL_UART_Transmit(dev->huart, (uint8_t *)&payload, sizeof(payload), 200) != HAL_OK) {
    return RET_HW_ERROR;
  }

  HAL_Delay(50);
  return LoRa_E32_WaitAuxHigh(dev, 500);
}

RET_STATUS LoRa_E32_ReadVersion(LoRa_E32_Handle *dev, struct MVerstruct *ver)
{
  if (dev == NULL || ver == NULL) {
    return RET_INVALID_PARAM;
  }

  RET_STATUS st = LoRa_E32_SwitchMode(dev, MODE_3_SLEEP);
  if (st != RET_SUCCESS) {
    return st;
  }

  uint8_t cmd[3] = { R_MODULE_VERSION, R_MODULE_VERSION, R_MODULE_VERSION };
  if (HAL_UART_Transmit(dev->huart, cmd, sizeof(cmd), 200) != HAL_OK) {
    return RET_HW_ERROR;
  }
  if (HAL_UART_Receive(dev->huart, (uint8_t *)ver, sizeof(struct MVerstruct), 500) != HAL_OK) {
    return RET_TIMEOUT;
  }

  return LoRa_E32_WaitAuxHigh(dev, 500);
}

RET_STATUS LoRa_E32_Reset(LoRa_E32_Handle *dev)
{
  if (dev == NULL) {
    return RET_INVALID_PARAM;
  }

  RET_STATUS st = LoRa_E32_SwitchMode(dev, MODE_3_SLEEP);
  if (st != RET_SUCCESS) {
    return st;
  }

  uint8_t cmd[3] = { W_RESET_MODULE, W_RESET_MODULE, W_RESET_MODULE };
  if (HAL_UART_Transmit(dev->huart, cmd, sizeof(cmd), 200) != HAL_OK) {
    return RET_HW_ERROR;
  }

  HAL_Delay(100);
  return LoRa_E32_WaitAuxHigh(dev, 1000);
}

RET_STATUS LoRa_E32_SendTransparent(LoRa_E32_Handle *dev, const uint8_t *data, size_t len, uint32_t timeout_ms)
{
  if (dev == NULL || data == NULL || len == 0) {
    return RET_INVALID_PARAM;
  }
  if (len > MAX_TX_SIZE) {
    return RET_BUF_TOO_SMALL;
  }

  RET_STATUS st = LoRa_E32_WaitAuxHigh(dev, timeout_ms);
  if (st != RET_SUCCESS) {
    return st;
  }

  if (HAL_UART_Transmit(dev->huart, (uint8_t *)data, (uint16_t)len, timeout_ms) != HAL_OK) {
    return RET_HW_ERROR;
  }
  return LoRa_E32_WaitAuxHigh(dev, timeout_ms);
}

RET_STATUS LoRa_E32_SendFixed(LoRa_E32_Handle *dev, uint8_t addr_h, uint8_t addr_l, uint8_t chan,
                              const uint8_t *data, size_t len, uint32_t timeout_ms)
{
  if (dev == NULL || data == NULL || len == 0) {
    return RET_INVALID_PARAM;
  }
  if (len > (MAX_TX_SIZE - 3)) {
    return RET_BUF_TOO_SMALL;
  }

  uint8_t frame[MAX_TX_SIZE];
  frame[0] = addr_h;
  frame[1] = addr_l;
  frame[2] = chan;
  memcpy(&frame[3], data, len);

  return LoRa_E32_SendTransparent(dev, frame, len + 3, timeout_ms);
}

RET_STATUS LoRa_E32_Receive(LoRa_E32_Handle *dev, uint8_t *buf, size_t len, uint32_t timeout_ms)
{
  if (dev == NULL || buf == NULL || len == 0) {
    return RET_INVALID_PARAM;
  }

  if (HAL_UART_Receive(dev->huart, buf, (uint16_t)len, timeout_ms) != HAL_OK) {
    return RET_TIMEOUT;
  }
  return RET_SUCCESS;
}
