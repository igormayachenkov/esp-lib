#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "esp_log.h"
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <errno.h>
#include <netdb.h>            // struct addrinfo
#include <arpa/inet.h>
#include "connection.h"

static const char *TAG = "connection";

void Connection::send_receive(const char* message, char* response){
    ESP_LOGW(TAG, "send_receive '%s'", message);

    int sock=-1; // the socket

    try{
        char rx_buffer[128];
        //char host_ip[] = host;
        int addr_family = 0;
        int ip_protocol = 0;

        struct sockaddr_in dest_addr;
        inet_pton(AF_INET, host, &dest_addr.sin_addr);
        dest_addr.sin_family = AF_INET;
        //dest_addr.sin_port = htons(port);
        dest_addr.sin_port = htons(8888);
        addr_family = AF_INET;
        ip_protocol = IPPROTO_IP;

        // Create socket
        sock =  socket(addr_family, SOCK_STREAM, ip_protocol);
        if (sock < 0) throw "Unable to create socket"; 
        ESP_LOGI(TAG, "Socket created: %d, connecting to %s:%d",sock, host, port);

        // Connect
        int err = connect(sock, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
        if (err != 0) throw "Unable to connect";
        ESP_LOGI(TAG, "Successfully connected");


    }catch(char const* e){
        ESP_LOGE(TAG, "%s: %s", e, strerror(errno));
    }catch(...){
        ESP_LOGE(TAG, "error");
    }

    // Close socket
    if (sock != -1) {
        ESP_LOGI(TAG, "Shutting down socket...");
        shutdown(sock, 0);
        close(sock);
    }

}
