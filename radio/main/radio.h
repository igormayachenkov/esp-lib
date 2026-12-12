#include "connection.h"

template <class T>
class Radio{
    private:
        const char* name;
        Connection& connection;
        QueueHandle_t queue;        
    public:
        typedef enum {
            E_radio_OK              = 0,
            E_create_task_failed    = 1,
        } Error;

        Radio(const char* name, Connection& conn) : connection(conn){
            this->name = name;
            queue = xQueueCreate(10, sizeof(T));
        }

        void init(int coreId, int taskPrio){
            // Create radio task
            TaskHandle_t xHandleRadio = NULL; // Used to pass back the created task's handle. 
            /* Create Radio task, storing the handle. */
            BaseType_t result = xTaskCreatePinnedToCore(
                //taskRadio,       /* Function that implements the task. */
                Radio::taskRadio,       /* Function that implements the task. */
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

        static void taskRadio( void *pvParameters ){
            Radio* radio = (Radio*) pvParameters;
            radio->task();
            vTaskDelete( NULL );
        }
        void task(){
            T msg;
            char request[32];
            char response[32];
            while(1){
                // Get a new message (blocking)
                if(xQueueReceive(queue, (void*)&msg, portMAX_DELAY)==pdPASS){
                    msg.toString(request);
                    ESP_LOGI(name, "-> message to send: '%s'", request);

                    // Send/receive by network socket
                    connection.send_receive(request,response);
                }
                
                vTaskDelay( 3000 / portTICK_PERIOD_MS );
            }
        }

        void postState(void* state){
            if(xQueueSend(queue, state, 0 ) == pdPASS) 
                ESP_LOGI(name, "message was sent. queue size: %d",uxQueueMessagesWaiting(queue));
            else 
                ESP_LOGE(name, "Failed to post the message. queue size: %d",uxQueueMessagesWaiting(queue));
        }
};