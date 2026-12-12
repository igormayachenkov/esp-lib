class DataConverter{
    public:
        virtual void toString(void* data, char* string)=0;
};

class Radio{
    private:
        const char* name;
        DataConverter& dataConverter;
        QueueHandle_t queue;
    public:
        typedef enum {
            E_radio_OK              = 0,
            E_create_task_failed    = 1,
        } Error;

        Radio(const char* name, int sizeofData, DataConverter& dataConverter);
        void init(int coreId, int taskPrio);
        void task();
        void postState(State &state);
};