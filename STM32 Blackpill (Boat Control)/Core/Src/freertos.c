/* USER CODE BEGIN Header */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "LoRa.h"
#include "stdio.h"
#include "usbd_cdc_if.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern UART_HandleTypeDef huart1;
extern SPI_HandleTypeDef hspi1;
extern ADC_HandleTypeDef hadc1;
extern ASV_Info INFO_1;

LoRa myLoRa;

uint16_t adc_result[2];
extern uint8_t usb_buffer[64];
extern volatile uint8_t new_data_flag;
extern uint32_t map_servo(int angle);
extern TIM_HandleTypeDef htim1;

extern TIM_HandleTypeDef htim11;
extern volatile uint32_t step_counter;
extern volatile uint32_t target_steps;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
/* USER CODE END Variables */
/* Definitions for ToArduino */
osThreadId_t ToArduinoHandle;
const osThreadAttr_t ToArduino_attributes = {
  .name = "ToArduino",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for LoraComm */
osThreadId_t LoraCommHandle;
const osThreadAttr_t LoraComm_attributes = {
  .name = "LoraComm",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for VoltageScaling */
osThreadId_t VoltageScalingHandle;
const osThreadAttr_t VoltageScaling_attributes = {
  .name = "VoltageScaling",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for USBComm */
osThreadId_t USBCommHandle;
const osThreadAttr_t USBComm_attributes = {
  .name = "USBComm",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for WaterShooter */
osThreadId_t WaterShooterHandle;
const osThreadAttr_t WaterShooter_attributes = {
  .name = "WaterShooter",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal7,
};
/* Definitions for ServoControl */
osThreadId_t ServoControlHandle;
const osThreadAttr_t ServoControl_attributes = {
  .name = "ServoControl",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal6,
};
/* Definitions for StepperControl */
osThreadId_t StepperControlHandle;
const osThreadAttr_t StepperControl_attributes = {
  .name = "StepperControl",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal5,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
/* USER CODE END FunctionPrototypes */

void StartToArduino(void *argument);
void StartLoraComm(void *argument);
void StartVoltageScaling(void *argument);
void StartUSBComm(void *argument);
void StartWaterShooter(void *argument);
void StartServoControl(void *argument);
void StartStepperControl(void *argument);

extern void MX_USB_DEVICE_Init(void);
void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of ToArduino */
  ToArduinoHandle = osThreadNew(StartToArduino, NULL, &ToArduino_attributes);

  /* creation of LoraComm */
  LoraCommHandle = osThreadNew(StartLoraComm, NULL, &LoraComm_attributes);

  /* creation of VoltageScaling */
  VoltageScalingHandle = osThreadNew(StartVoltageScaling, NULL, &VoltageScaling_attributes);

  /* creation of USBComm */
  USBCommHandle = osThreadNew(StartUSBComm, NULL, &USBComm_attributes);

  /* creation of WaterShooter */
  WaterShooterHandle = osThreadNew(StartWaterShooter, NULL, &WaterShooter_attributes);

  /* creation of ServoControl */
  ServoControlHandle = osThreadNew(StartServoControl, NULL, &ServoControl_attributes);

  /* creation of StepperControl */
  StepperControlHandle = osThreadNew(StartStepperControl, NULL, &StepperControl_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartToArduino */
/* USER CODE END Header_StartToArduino */
void StartToArduino(void *argument)
{
  /* init code for USB_DEVICE */
  MX_USB_DEVICE_Init();
  /* USER CODE BEGIN StartToArduino */
  char msg_safe = '0';
  char msg_emrg = '1';
  for(;;)
  {
      if(huart1.gState == HAL_UART_STATE_READY)
      {
          if(INFO_1.boat_state == 1)
              HAL_UART_Transmit_IT(&huart1, (uint8_t *)&msg_emrg, 1);
          else if(INFO_1.boat_state == 0)
              HAL_UART_Transmit_IT(&huart1, (uint8_t *)&msg_safe, 1);
      }
      osDelay(500);
  }
  /* USER CODE END StartToArduino */
}

/* USER CODE BEGIN Header_StartLoraComm */
/**
* @brief Function implementing the LoraComm thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartLoraComm */
void StartLoraComm(void *argument)
{
  /* USER CODE BEGIN StartLoraComm */

	uint8_t rx_buffer[1];
	uint32_t last_time_packet;
	const uint32_t timeout = 2000;


		LoRa myLoRa;

		myLoRa.hSPIx                 = &hspi1;
		myLoRa.CS_port               = NSS_SPI_GPIO_Port;
		myLoRa.CS_pin                = NSS_SPI_Pin;
		myLoRa.reset_port            = RESET_SPI_GPIO_Port;
		myLoRa.reset_pin             = RESET_SPI_Pin;
		myLoRa.DIO0_port		     = DIO0_SPI_GPIO_Port;
		myLoRa.DIO0_pin				 = DIO0_SPI_Pin;

		myLoRa.frequency             = 433;
		myLoRa.spredingFactor        = SF_7;
		myLoRa.bandWidth			 = BW_125KHz;
		myLoRa.crcRate               = CR_4_5;
		myLoRa.power				 = POWER_20db;
		myLoRa.overCurrentProtection = 100;
		myLoRa.preamble			     = 8;


	if(LoRa_init(&myLoRa) != LORA_OK)
	{
		while(1)
		{
			osDelay(100);
		}
	}

  /* Infinite loop */
  for(;;)
  {
	int packet = LoRa_receive(&myLoRa, rx_buffer, 2);

	if(packet >= 2 && rx_buffer[0] == 0x3B)
	{
		last_time_packet = osKernelGetTickCount();

		if(rx_buffer[1] == '0') // safe
		{
			HAL_GPIO_WritePin(mosfetPin_GPIO_Port, mosfetPin_Pin, GPIO_PIN_SET);
			INFO_1.boat_state = 0;
		}

		else if(rx_buffer[1] == '1')
		{
			HAL_GPIO_WritePin(mosfetPin_GPIO_Port, mosfetPin_Pin, GPIO_PIN_RESET); // turn on the mosfet
			INFO_1.boat_state = 1;
		}
	}

	else
	{
		if((osKernelGetTickCount() - last_time_packet) > timeout)
		{
			HAL_GPIO_WritePin(mosfetPin_GPIO_Port, mosfetPin_Pin, GPIO_PIN_RESET);
			INFO_1.boat_state = 1;
		}
	}
    osDelay(100);
  }
  /* USER CODE END StartLoraComm */
}

/* USER CODE BEGIN Header_StartVoltageScaling */
/**
* @brief Function implementing the VoltageScaling thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartVoltageScaling */
void StartVoltageScaling(void *argument)
{
  /* USER CODE BEGIN StartVoltageScaling */
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*) adc_result , 2);

	float multiplier = 7.8f; // 1 / (10 / (10 + 68))
  /* Infinite loop */
  for(;;)
  {
	INFO_1.VBat_4s = ((float) adc_result[0] / 4095.0f) * 3.3f * multiplier;
	INFO_1.VBat_6s = ((float) adc_result[1] / 4095.0f) * 3.3f * multiplier;

	if(INFO_1.VBat_4s < 13.0f || INFO_1.VBat_6s < 19.0f) // voltage drop protection
	{
		HAL_GPIO_WritePin(mosfetPin_GPIO_Port, mosfetPin_Pin, GPIO_PIN_RESET);
		INFO_1.boat_state = 1;
	}



	osDelay(200);
  }
  /* USER CODE END StartVoltageScaling */
}

/* USER CODE BEGIN Header_StartUSBComm */
/**
* @brief Function implementing the USBComm thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartUSBComm */
void StartUSBComm(void *argument)
{
  /* USER CODE BEGIN StartUSBComm */
	char usb_msg[256];
/* Infinite loop */
	for(;;)
	{
		if(new_data_flag == 1)
		{
			// water shooter mission
			int duration;
			if(sscanf((char*) usb_buffer, "$S,%d", &duration) == 1)
			{
				INFO_1.shoot_duration = duration;
				INFO_1.shoot_state = 1;
			}
			// arm mission
			else
			{
				int s1, s2, s3, stp, spd;
				if(sscanf((char*) usb_buffer, "$ARM,%d,%d,%d,%d,%d", &s1, &s2, &s3, &stp, &spd) == 5)
				{
					if(INFO_1.stepper_state == 0)
					{
						INFO_1.servo_1 = s1;
						INFO_1.servo_2 = s2;
						INFO_1.servo_3 = s3;
						INFO_1.servo_state = 1;
						INFO_1.stepper_steps = stp;
						INFO_1.stepper_speed = (uint16_t)spd;

						INFO_1.stepper_run = 1;
						INFO_1.stepper_state = 1;
					}
				}
			}

			new_data_flag = 0;
		}

		int len = sprintf(usb_msg,
				"Boat_state:%d,V_4s:%.2f,V_6s:%.2f,Shooter_duration:%d,Shoot_state:%d,servo1:%d,servo2:%d,servo3:%d,Step:%ld,Stepper_State:%d\r\n",
				INFO_1.boat_state,
				INFO_1.VBat_4s,
				INFO_1.VBat_6s,
				INFO_1.shoot_duration,
				INFO_1.shoot_state,
				INFO_1.servo_1,
				INFO_1.servo_2,
				INFO_1.servo_3,
				INFO_1.stepper_steps,
				INFO_1.stepper_state);

    CDC_Transmit_FS((uint8_t*) usb_msg, len);
    osDelay(200);
  }
  /* USER CODE END StartUSBComm */
}

/* USER CODE BEGIN Header_StartWaterShooter */
/**
* @brief Function implementing the WaterShooter thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartWaterShooter */
void StartWaterShooter(void *argument)
{
  /* USER CODE BEGIN StartWaterShooter */

  /* Infinite loop */
for(;;)
{
	if(INFO_1.shoot_state == 1)
	{
		if(INFO_1.boat_state == 0)
		{
			HAL_GPIO_WritePin(Shoot_Water_GPIO_Port, Shoot_Water_Pin, GPIO_PIN_SET);

			osDelay(INFO_1.shoot_duration * 1000); // the shooting water duration set here

			HAL_GPIO_WritePin(Shoot_Water_GPIO_Port, Shoot_Water_Pin, GPIO_PIN_RESET);
		}

		INFO_1.shoot_state = 0;
	}

	osDelay(100);
}
  /* USER CODE END StartWaterShooter */
}

/* USER CODE BEGIN Header_StartServoControl */
/**
* @brief Function implementing the ServoControl thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartServoControl */
void StartServoControl(void *argument)
{
  /* USER CODE BEGIN StartServoControl */
  /* Infinite loop */
  for(;;)
  {
	if(INFO_1.servo_state == 1)
	{
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, map_servo(INFO_1.servo_1));
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, map_servo(INFO_1.servo_2));
		__HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, map_servo(INFO_1.servo_3));

		INFO_1.servo_state = 0;
	}
    osDelay(50);
  }
  /* USER CODE END StartServoControl */
}

/* USER CODE BEGIN Header_StartStepperControl */
/**
* @brief Function implementing the StepperControl thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartStepperControl */
void StartStepperControl(void *argument)
{
  /* USER CODE BEGIN StartStepperControl */
  /* Infinite loop */
  for(;;)
  {
	if(INFO_1.stepper_run == 1 && INFO_1.stepper_state == 0)
	{
		INFO_1.stepper_state = 1;

		step_counter = 0;
		target_steps = abs(INFO_1.stepper_steps);

		HAL_GPIO_WritePin(Dir_pin_GPIO_Port, Dir_pin_Pin, (INFO_1.stepper_steps > 0) ? GPIO_PIN_SET : GPIO_PIN_RESET);

		__HAL_TIM_SET_AUTORELOAD(&htim11, INFO_1.stepper_speed);
		__HAL_TIM_SET_COMPARE(&htim11, TIM_CHANNEL_1, INFO_1.stepper_speed / 2);

		HAL_TIM_PWM_Start_IT(&htim11, TIM_CHANNEL_1);

		INFO_1.stepper_run = 0;
	}
    osDelay(20);
  }
  /* USER CODE END StartStepperControl */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
/* USER CODE END Application */

