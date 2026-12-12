#include <cstdio>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/idf_additions.h"
//#include "freertos/queue.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "rom/ets_sys.h"
#include "state.h"
#include "wifi.h"
#include "radio.h"

static const char *TAG = "main";

static gpio_num_t ERROR_GPIO = GPIO_NUM_32;
static gpio_num_t BLINK_GPIO = GPIO_NUM_33;
static gpio_num_t POWER_GPIO = GPIO_NUM_13;

class StateConverter: public DataConverter{
    public:
        void toString(void* data, char* string) override {
            State* state = (State*)data;
            sprintf(string,"%i %f",state->index, state->temperature);
        }
};

extern "C" void app_main(void)
{
    ESP_LOGW(TAG, "********************   INIT   ********************");

    // CONFIGURE LEDS
    gpio_reset_pin(ERROR_GPIO);
    gpio_reset_pin(BLINK_GPIO);
    gpio_reset_pin(POWER_GPIO);
    gpio_set_direction(ERROR_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);
    gpio_set_direction(POWER_GPIO, GPIO_MODE_INPUT_OUTPUT);
    gpio_set_level(ERROR_GPIO, 0);
    gpio_set_level(BLINK_GPIO, 0);
    gpio_set_level(POWER_GPIO, 0);

    // WIFI
    // initWiFi(
    //     "MGTS_GPON_1178", // SSID 
    //     "K1V03ZUV",       // password 
    //     60 // reconnection_interval_seconds
    // );
    //connectWiFi();

    // RADIO
    StateConverter conv;
    Radio radio("radio", sizeof(State), conv);
    try{
        radio.init(
            1, // core ID
            10 // task prio
        );
    }catch(Radio::Error e){
        ESP_LOGE(TAG, "Radio initialization error: %d", e);
    }

    // LOOP
    ESP_LOGW(TAG, "******************** START LOOP ********************");
    for(int i=1;;i++){
        // Blink
        gpio_set_level(BLINK_GPIO, i%2);

        // WiFi
        // if(i==10) connectWiFi();
        // if(i==30) disconnectWiFi();

        // New state
        State state = { .index = i, .temperature=i*11.1f };
        ESP_LOGI(TAG, "%d) state = {%d, %f}", i, state.index, state.temperature);

        // Post to Radio
        radio.postState(state);


        vTaskDelay( 2000 / portTICK_PERIOD_MS );
    }

}
