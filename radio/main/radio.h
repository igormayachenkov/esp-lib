class Radio{
    private:
        const char* name;
        QueueHandle_t queue;
    public:
        typedef enum {
            E_radio_OK              = 0,
            E_create_task_failed    = 1,
        } Error;

        Radio(const char* name);
        void init(int coreId, int taskPrio);
        void task();
        void postState(State &state);
};