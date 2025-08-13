#include <string>
#include <ros/ros.h>

#include "ros/node_handle.h"
#include "ros/publisher.h"

#include "robotinfo_msgs/RobotInfo10Fields.h"

using namespace std;

class RobotInfo {
    protected:
        string robot_description;
        string serial_number;
        string ip_address;
        string firmware_version;
        
        ros::NodeHandle *nh;
        ros::Publisher publisher;

    public:
        RobotInfo(){}

        RobotInfo (ros::NodeHandle* node_handle) : nh(node_handle) {
            robot_description = "robot_description: Mir100";
            serial_number = "serial_number: 567A359";
            ip_address = "ip_address: 169.254.5.180";
            firmware_version = "firmware_version: 3.5.8";

            publisher = nh->advertise<robotinfo_msgs::RobotInfo10Fields>("robot_info", 1000);
        }

        virtual void publish_data() {
            robotinfo_msgs::RobotInfo10Fields msg;

            msg.data_field_01 = robot_description;
            msg.data_field_02 = serial_number;
            msg.data_field_03 = ip_address;
            msg.data_field_04 = firmware_version;
            msg.data_field_05 = "";
            msg.data_field_06 = "";
            msg.data_field_07 = "";
            msg.data_field_08 = "";
            msg.data_field_09 = "";
            msg.data_field_10 = "";

            publisher.publish(msg);
        }
};