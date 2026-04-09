#include "main.h"

/* Private function prototypes */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);

/* Keypad Pins */
#define C1 GPIO_PIN_0
#define C2 GPIO_PIN_1
#define C3 GPIO_PIN_2

#define R1 GPIO_PIN_4
#define R2 GPIO_PIN_5
#define R3 GPIO_PIN_6
#define R4 GPIO_PIN_7

#define ROW_PORT GPIOB
#define COL_PORT GPIOB

/* 7-Segment (Common Cathode) */
uint8_t seg_digits[10] = {
  0x3F, //0
  0x06, //1
  0x5B, //2
  0x4F, //3
  0x66, //4
  0x6D, //5
  0x7D, //6
  0x07, //7
  0x7F, //8
  0x6F  //9
};

#define SEG_S 0x6D

/* Function prototypes */
char keypad_scan(void);
void display_number(uint8_t num);
void display_S(void);

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* Default display */
  display_S();

  while (1)
  {
    char key = keypad_scan();

    if (key != 0)
    {
      if (key >= '0' && key <= '9')
      {
        display_number(key - '0');
      }
      HAL_Delay(200); // debounce
    }
  }
}

/* 🔹 Keypad Scan */
char keypad_scan(void)
{
  char keys[4][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'},
    {'*','0','#'}
  };

  for (int row = 0; row < 4; row++)
  {
    /* Set all rows HIGH */
    HAL_GPIO_WritePin(ROW_PORT, R1|R2|R3|R4, GPIO_PIN_SET);

    /* Make one row LOW */
    switch(row)
    {
      case 0: HAL_GPIO_WritePin(ROW_PORT, R4, GPIO_PIN_RESET); break; // was R1
      case 1: HAL_GPIO_WritePin(ROW_PORT, R3, GPIO_PIN_RESET); break;
      case 2: HAL_GPIO_WritePin(ROW_PORT, R2, GPIO_PIN_RESET); break;
      case 3: HAL_GPIO_WritePin(ROW_PORT, R1, GPIO_PIN_RESET); break;
    }

    /* Check columns */
    if (HAL_GPIO_ReadPin(COL_PORT, C1) == GPIO_PIN_RESET) return keys[row][0];
    if (HAL_GPIO_ReadPin(COL_PORT, C2) == GPIO_PIN_RESET) return keys[row][1];
    if (HAL_GPIO_ReadPin(COL_PORT, C3) == GPIO_PIN_RESET) return keys[row][2];
  }

  return 0;
}

/* 🔹 Display number */
void display_number(uint8_t num)
{
  HAL_GPIO_WritePin(GPIOA, 0xFF, GPIO_PIN_RESET);

  for (int i = 0; i < 8; i++)
  {
    if (seg_digits[num] & (1 << i))
    {
      HAL_GPIO_WritePin(GPIOA, (1 << i), GPIO_PIN_SET);
    }
  }
}

/* 🔹 Display 'S' */
void display_S(void)
{
  HAL_GPIO_WritePin(GPIOA, 0xFF, GPIO_PIN_RESET);

  for (int i = 0; i < 8; i++)
  {
    if (SEG_S & (1 << i))
    {
      HAL_GPIO_WritePin(GPIOA, (1 << i), GPIO_PIN_SET);
    }
  }
}

/* 🔹 GPIO Initialization */
static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* PA0–PA7 → SSD */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3|
                        GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* PB4–PB7 → ROWS OUTPUT */
  GPIO_InitStruct.Pin = R1|R2|R3|R4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* PB0–PB2 → COLUMNS INPUT PULL-UP */
  GPIO_InitStruct.Pin = C1|C2|C3;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* 🔹 System Clock */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                              | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;

  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0);
}
