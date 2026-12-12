class Message{
    public:
        virtual void toString(char* string)=0;
};

class Radio{
    private:
        const char* name;
        Message& msgBuffer;
        QueueHandle_t queue;
    public:
        typedef enum {
            E_radio_OK              = 0,
            E_create_task_failed    = 1,
        } Error;

        Radio(const char* name, Message& messageBuffer, int sizeofMessage);
        void init(int coreId, int taskPrio);
        void task();
        void postState(void* state);
};