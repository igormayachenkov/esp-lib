class Radio{
    private:
        const char* name;
    public:
        typedef enum {
            E_radio_OK              = 0,
            E_create_task_failed    = 1,
        } Error;
        Radio(const char* name);
        void init(int coreId, int taskPrio);
        void loop();
};