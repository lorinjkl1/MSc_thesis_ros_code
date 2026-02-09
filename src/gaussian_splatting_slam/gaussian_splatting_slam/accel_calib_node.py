import rclpy
import numpy as np
import time

from rclpy.node import Node
from sensor_msgs.msg import Imu
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy, DurabilityPolicy
from rclpy.callback_groups import MutuallyExclusiveCallbackGroup

from gaussian_splatting_slam.accel_calib import *



class AccelCalibNode(Node):

    def __init__(self):
        super().__init__('accel_meas')

        qos_profile = QoSProfile(reliability=ReliabilityPolicy.BEST_EFFORT,
                                durability=DurabilityPolicy.VOLATILE,
                                history=HistoryPolicy.KEEP_LAST,
                                depth=50)
        
        cb_group = MutuallyExclusiveCallbackGroup()


        self.imu_sub = self.create_subscription(Imu, '/camera/camera/imu', self._imu_callback, qos_profile,callback_group=cb_group)
        self.imu_sub 

        self.counter = 0
        self.calib_cnt = 0
        self.calib_meas = []



    def _imu_callback(self, msg:Imu): 

        lin_accel_np = np.zeros(3)
        lin_accel_np[0] = msg.linear_acceleration.x
        lin_accel_np[1] = msg.linear_acceleration.y
        lin_accel_np[2] = msg.linear_acceleration.z


        if self.counter > 0 and self.counter < 2500:
            self.get_logger().info("move to pos")
        
        if self.counter > 2500 and self.counter < 3000:
            self.get_logger().info("keep cam still!!!!!!!")
        
        if self.counter > 3000 and self.counter < 5000:
            self.get_logger().info("calib meas...")
            self.calib_meas.append(lin_accel_np)

        if self.counter > 5000:
            self.get_logger().info(" *** gravity mean: "+str(np.sum(np.linalg.norm(np.array(self.calib_meas),axis=0))/ 2000))
            self.counter = 0
            self.calib_cnt +=1

        self.counter +=1

        if self.calib_cnt > 10:
            calibration = do_calibration(np.array(self.calib_meas))
            self.get_logger().info("######################################################################")
            self.get_logger().info(str(calibration))
            self.get_logger().info("######################################################################")
            time.sleep(120)






def main(args=None):
    rclpy.init(args=args)

    pose_estimator = AccelCalibNode()

    rclpy.spin(pose_estimator)

    #technically destroying and shuutting down is not needed explicitly
    pose_estimator.destroy_node()
    rclpy.shutdown()



if __name__ == '__main__':
    main()





