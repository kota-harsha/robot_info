#include <string>

using namespace std;

class HydraulicSystemMonitor {
    private:
        string hydraulic_oil_temperature;
        string hydraulic_oil_tank_fill_level;
        string hydraulic_oil_pressure;
    
    public:
        HydraulicSystemMonitor() {
            hydraulic_oil_temperature = "hydraulic_oil_temperature: 45C";
            hydraulic_oil_tank_fill_level = "hydraulic_oil_tank_fill_level: 100%";
            hydraulic_oil_pressure = "hydraulic_oil_pressure: 250 bar";
        }

        string getHydraulicOilTemperature() {
            return hydraulic_oil_temperature;
        }

        string getHydraulicOilTankFillLevel(){
            return hydraulic_oil_tank_fill_level;
        }

        string getHydraulicOilPressure(){
            return hydraulic_oil_pressure;
        }
};