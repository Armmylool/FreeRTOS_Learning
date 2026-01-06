#include <Arduino.h>

#if CONFIG_FREERTOS_UNICORE
static const BaseType_t cpu_core = 0;
#else
static const BaseType_t cpu_core = 1;
#endif

#define LED_BUILTIN GPIO_NUM_2 /* Setting The LED_PIN*/
static const int led_pin = LED_BUILTIN;

const int led_rate_1 = 500; /*  LED_Blinking_Rate 1 */
const int led_rate_2 = 323; /*  LED_Blinking_Rate 2 */

void toggle_LED_1(void *)
{
  while (1)
  {
    digitalWrite(led_pin, HIGH);
    vTaskDelay(led_rate_1 / portTICK_PERIOD_MS);
    digitalWrite(led_pin, LOW);
    vTaskDelay(led_rate_1 / portTICK_PERIOD_MS);
  }
}

void toggle_LED_2(void *)
{
  while (1)
  {
    digitalWrite(led_pin, HIGH);
    vTaskDelay(led_rate_2 / portTICK_PERIOD_MS);
    digitalWrite(led_pin, LOW);
    vTaskDelay(led_rate_2 / portTICK_PERIOD_MS);
  }
}

void setup()
{
  pinMode(led_pin, OUTPUT);
  xTaskCreatePinnedToCore(toggle_LED_1, "LED_1", 1024, NULL, 1, NULL, cpu_core); /*Assign the Function to core usage*/
  xTaskCreatePinnedToCore(toggle_LED_2, "LED_2", 1024, NULL, 1, NULL, cpu_core);
}

void loop()
{
}