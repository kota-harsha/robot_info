#include "robot_info_class.cpp"
#include <ros/ros.h>

int main(int argc, char **argv){
    ros::init(argc, argv, "robot_info_node");
    ros::NodeHandle nh;

    RobotInfo robot = RobotInfo(&nh);

    ros::Rate loop_rate(1);
    
    ROS_INFO("Robot Info Node started");
    
    // Main loop
    while (ros::ok()) {
        // Publish robot info data
        robot.publish_data();
        
        ros::spinOnce();
        loop_rate.sleep();
    }

    return 0;

}