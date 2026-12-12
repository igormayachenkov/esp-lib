#include <stdio.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/idf_additions.h"
#include "freertos/queue.h"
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

#include "state.h"
#include "radio.h"


//-----------------------------------------------------------------------------------------------------
// THE TASK
void taskRadio( void *pvParameters ){
    Radio* radio = (Radio*) pvParameters;
    radio->task();
    vTaskDelete( NULL );
}

void Radio::task(){
    //State state;
    char str[33];
    unsigned char data[13];
    while(1){
        if(xQueueReceive(queue, data, portMAX_DELAY)==pdPASS){
            dataConverter.toString(data, str);
            ESP_LOGI(name, "-> received: '%s'", str);
        }
        
        vTaskDelay( 3000 / portTICK_PERIOD_MS );
    }
}
//------------------------------------------------------------------------------------------------------

Radio::Radio(const char* name, int sizeofData,  DataConverter& conv):dataConverter(conv){
    this->name = name;
    queue = xQueueCreate(10, sizeofData);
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

void Radio::postState(State &state){
    if(xQueueSend(queue, (void*)&state, 0 ) == pdPASS) 
        ESP_LOGI(name, "message was sent. queue size: %d",uxQueueMessagesWaiting(queue));
    else 
        ESP_LOGE(name, "Failed to post the message. queue size: %d",uxQueueMessagesWaiting(queue));
}

