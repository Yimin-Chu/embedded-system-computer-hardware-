/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>
#include <math.h>
#include "config.h"
#include "fixedpt.h"
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define LUT_SIZE 314

static float sin_lut[LUT_SIZE];

static fixedpt fixed_sin_lut[LUT_SIZE];

//build lookup table (fixed)
static void init_fixed_sin_lut(void)
{
  for (int i = 0; i < LUT_SIZE; i++)
  {
    float x = (2.0f * (float)M_PI) * ((float)i / (float)LUT_SIZE);
    float s = sinf(x);                    // Step 1: float sin
    fixed_sin_lut[i] = float_to_fixed(s); // Step 2: float -> Q3.28 fixed
  }
}

//square wave(fixed)
static fixedpt square_sample_lut_fixed(int i, int N_terms)
{
  fixedpt sum = 0;
  const fixedpt two_over_pi = fixed_div(float_to_fixed(2.0f) ,float_to_fixed(M_PI));

  for (int n = 0; n < N_terms; n++)
  {
    int k = 2 * n + 1;            // 1,3,5,...
    int idx = (k * i) % LUT_SIZE; // LUT index

    // coeff = 1/k (Q3.28)
    fixedpt coeff = fixed_div(float_to_fixed(1.0f) , float_to_fixed(k));

    // term = coeff * sin(kx)
    fixedpt term = fixed_mul(coeff, fixed_sin_lut[idx]);

    sum = fixed_add(sum, term);
  }

  // y = 0.5 + (2/pi)*sum
  return fixed_add(float_to_fixed(0.5f), fixed_mul(two_over_pi, sum));
}

//build lookup table (float)
static void init_sin_lut(void)
{
  for (int i = 0; i < LUT_SIZE; i++)
  {
    float x = (2.0f * (float)M_PI) * ((float)i / (float)LUT_SIZE);
    sin_lut[i] = sin(x);
  }
}

//square wave(float)
static float square_sample_lut(int i, int N_terms)
{
  float sum = 0.0f;
  for (int n = 0; n < N_terms; n++)
  {
    int k = 2 * n + 1;            // 1,3,5,...
    int idx = (k * i) % LUT_SIZE; // LUT 索引
    sum += (1.0f / (float)k) * sin_lut[idx];
  }
  return 0.5f + (2.0f / (float)M_PI) * sum;
}

// Scale float value (0.0-1.0) to DAC range (0-4095)
static uint16_t scale_float_to_dac(float value)
{
  // Clamp value to [0.0, 1.0]
  if (value < 0.0f) value = 0.0f;
  if (value > 1.0f) value = 1.0f;
  return (uint16_t)(value * 4095.0f);
}

// Scale fixed point value (0.0-1.0 in fixed) to DAC range (0-4095)
static uint16_t scale_fixed_to_dac(fixedpt value)
{
  // Convert fixed point to float using macro, then scale
  float float_val = FXD_TO_FLOAT(value);
  return scale_float_to_dac(float_val);
}

// Stage: 0-5 = float n=1-6, 6-11 = fixed n=1-6
// Start at 11 so first press gives stage 0 (n=1)
volatile int button_value = 11;

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DAC_Init();
  MX_TIM6_Init();
  MX_USART3_Init();
	
	uint32_t sum = 0, max_i = 100;
	uint16_t start_time, end_time;
	
	char uart_buf[50];
  int uart_buf_len;

	for (volatile int i=0; i<10; i++){ 
			sum += i;			
	}
	
	volatile double a=12.2f, b=3.4f, c;

	HAL_TIM_Base_Start(&htim6);
	start_time = __HAL_TIM_GET_COUNTER(&htim6);
	c = a + b;	
	end_time = __HAL_TIM_GET_COUNTER(&htim6);		
	/* COMMENTED OUT FOR DEMO - Print statements affect timing
	uart_buf_len = sprintf(uart_buf, "Add: %d cycles\r\n", (end_time-start_time));
	HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
	
	HAL_TIM_Base_Start(&htim6);
	start_time = __HAL_TIM_GET_COUNTER(&htim6);
	c = a - b;	
	end_time = __HAL_TIM_GET_COUNTER(&htim6);		
	uart_buf_len = sprintf(uart_buf, "Sub: %d cycles\r\n", (end_time-start_time));
	HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
	
	
	HAL_TIM_Base_Start(&htim6);
	start_time = __HAL_TIM_GET_COUNTER(&htim6);
	c = a * b;	
	end_time = __HAL_TIM_GET_COUNTER(&htim6);		
	uart_buf_len = sprintf(uart_buf, "Mul: %d cycles\r\n", (end_time-start_time));
	HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
	
	
	HAL_TIM_Base_Start(&htim6);
	start_time = __HAL_TIM_GET_COUNTER(&htim6);
	c = a / b;	
	end_time = __HAL_TIM_GET_COUNTER(&htim6);		
	uart_buf_len = sprintf(uart_buf, "Div: %d cycles\r\n", (end_time-start_time));
	HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
	*/


  // Initialize fixed point frac_bits
  extern int frac_bits;
	frac_bits= 28;

  // Initialize lookup tables
  init_sin_lut();
  init_fixed_sin_lut();
  
  // Start DAC channel 1
  HAL_DAC_Start(&hdac, DAC_CHANNEL_1);

  //=======================================================
  // PRINTING VERSION - Press B1 to print each stage
  // Each button press prints one stage's values
  //=======================================================
  
  uart_buf_len = sprintf(uart_buf, "\r\n=== Press B1 to print each stage ===\r\n");
  HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
  
  // Start at 11 so first press gives stage 0 (n=1)
  button_value = 11;
  
  int last_stage = -1;  // Track last stage to detect button press
  
  while (1)
  {
    int current_stage = button_value;
    int n_terms;
    int use_float;
    uint16_t dac_value;
    
    // Determine mode and n_terms based on stage
    if (current_stage < 6) {
      // Stages 0-5: Floating-point, n = 1-6
      use_float = 1;
      n_terms = current_stage + 1;
    } else {
      // Stages 6-11: Fixed-point, n = 1-6
      use_float = 0;
      n_terms = current_stage - 5;
    }
    
    // When button is pressed (stage changed), print values for this stage
    if (current_stage != last_stage)
    {
      uint16_t min_val = 4095;
      uint16_t max_val = 0;
      
      // Print stage header
      if (use_float) {
        uart_buf_len = sprintf(uart_buf, "\r\n=== Stage %d: FLOAT n=%d ===\r\n", current_stage, n_terms);
      } else {
        uart_buf_len = sprintf(uart_buf, "\r\n=== Stage %d: FIXED n=%d ===\r\n", current_stage, n_terms);
      }
      HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
      
      // Generate samples and print values
      for(int i = 0; i < LUT_SIZE; i++)
      {
        if (use_float) {
          float sample = square_sample_lut(i, n_terms);
          dac_value = scale_float_to_dac(sample);
        } else {
          fixedpt sample = square_sample_lut_fixed(i, n_terms);
          dac_value = scale_fixed_to_dac(sample);
        }
        
        // Track min/max
        if (dac_value < min_val) min_val = dac_value;
        if (dac_value > max_val) max_val = dac_value;
        
        // Print every 31st sample to reduce output
        if (i % 31 == 0) {
          uart_buf_len = sprintf(uart_buf, "i=%3d, DAC=%4u\r\n", i, dac_value);
          HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
        }
        
        // Output to DAC
        HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, dac_value);
      }
      
      // Print min/max summary
      uart_buf_len = sprintf(uart_buf, "MIN=%4u, MAX=%4u, Range=%4u\r\n", min_val, max_val, max_val - min_val);
      HAL_USART_Transmit(&husart3, (uint8_t *)uart_buf, uart_buf_len, 100);
      
      last_stage = current_stage;
    }
    else
    {
      // Stage not changed, just output to DAC without printing
      for(int i = 0; i < LUT_SIZE; i++)
      {
        if (use_float) {
          float sample = square_sample_lut(i, n_terms);
          dac_value = scale_float_to_dac(sample);
        } else {
          fixedpt sample = square_sample_lut_fixed(i, n_terms);
          dac_value = scale_fixed_to_dac(sample);
        }
        
        // Output to DAC (12-bit right aligned)
        HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1, DAC_ALIGN_12B_R, dac_value);
      }
    }
  }
}
