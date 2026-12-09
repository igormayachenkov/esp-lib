#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/idf_additions.h"
// #include "freertos/queue.h"
// #include "driver/gpio.h"
// #include "esp_log.h"
// #include "rom/ets_sys.h"
// #include "radio.h"
// #include "esp_task_wdt.h"
// //#include "radio_data.h"

// #include <string.h>
// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "freertos/event_groups.h"
// #include "esp_system.h"
// #include "esp_wifi.h"
// #include "esp_event.h"
#include "esp_log.h"
// #include "nvs_flash.h"

// #include "lwip/err.h"
// #include "lwip/sys.h"

#include "radio.h"


//-----------------------------------------------------------------------------------------------------
// THE TASK
void taskRadio( void *pvParameters )
{
    Radio* radio = (Radio*) pvParameters;

    while(1){
        radio->loop();
        
        vTaskDelay( 8000 / portTICK_PERIOD_MS );
    }
     vTaskDelete( NULL );
}

Radio::Radio(const char* name){
    this->name = name;
}

void Radio::init(int coreId, int taskPrio){
    // Create radio task
    TaskHandle_t xHandleRadio = NULL; // Used to pass back the created task's handle. 
    /* Create Radio task, storing the handle. */
    BaseType_t result = xTaskCreatePinnedToCore(
        taskRadio,       /* Function that implements the task. */
        "Radio",         /* Text name for the task. */
        4096,            /* Stack size in words, not bytes. */
        ( void * ) this,    /* Parameter passed into the task. */
        tskIDLE_PRIORITY+taskPrio,/* Priority at which the task is created. */
        &xHandleRadio, // Used to pass back a handle by which the created task can be referenced.
        coreId //core ID
    );      
    if( result == pdPASS )  ESP_LOGI(name, "Task Radio created");
    else{
        ESP_LOGE(name, "Task Radio NOT created, result: %d", result);
        throw Error::E_create_task_failed;
    }
}

void Radio::loop(){
    ESP_LOGI(name, "loop");
}

