class Connection{
private:
    const char* host;
    const int   port;

public:
    Connection(const char* host, const int port):host(host),port(port){
    }
    
    void send_receive(const char* message, char* response);

};


