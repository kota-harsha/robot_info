#include "robot_info_class.cpp"
#include "robotinfo_msgs/RobotInfo10Fields.h"
#include <ros/ros.h>
#include "hydraulic_system_monitor.cpp"

// #include "ros/node_handle.h"

#include <string>

using namespace std;

class AGVRobotInfo : public RobotInfo {
    private:
        string maximum_payload;
        HydraulicSystemMonitor monitor;

    public:
        AGVRobotInfo(){}

        AGVRobotInfo(ros::NodeHandle* node_handle) : RobotInfo(node_handle) {
            maximum_payload = "maximum_payload: 100 Kg";
        }

        void publish_data() override {
            robotinfo_msgs::RobotInfo10Fields msg;
            
            // Fill in the parent class data
            msg.data_field_01 = robot_description;
            msg.data_field_02 = serial_number;
            msg.data_field_03 = ip_address;
            msg.data_field_04 = firmware_version;
            
            // Add the AGV-specific data
            msg.data_field_05 = maximum_payload;
            
            // Hydraulic System Monitor Variables
            msg.data_field_06 = monitor.getHydraulicOilTemperature();
            msg.data_field_07 = monitor.getHydraulicOilTankFillLevel();
            msg.data_field_08 = monitor.getHydraulicOilPressure();

            //Leaving Empty
            msg.data_field_09 = "";
            msg.data_field_10 = "";
            
            publisher.publish(msg);
        }
};

int main(int argc, char **argv) {
    // Initialize ROS node
    ros::init(argc, argv, "agv_robot_info_node");
    ros::NodeHandle nh;
    
    AGVRobotInfo robot = AGVRobotInfo(&nh);
    
    ros::Rate loop_rate(1);
    
    ROS_INFO("AGV Robot Info Node started");
    
    // Main loop
    while (ros::ok()) {
        robot.publish_data();
        
        ros::spinOnce();
        loop_rate.sleep();
    }
    
    return 0;
}