// Data class: the application state
class State{
    public:
        int   index;
        float temperature;
        void toString(char* string)  {
            sprintf(string,"%i %f",index, temperature);
        }
};
