import rclpy
import numpy as np
import time
import cv2
from rclpy.node import Node
#from geometry_msgs.msg import Vector3
from sensor_msgs.msg import Imu, CameraInfo, Image, CompressedImage
from rclpy.qos import QoSProfile, ReliabilityPolicy, HistoryPolicy, DurabilityPolicy
from geometry_msgs.msg import Quaternion, PoseStamped, Pose, Point, Vector3
from std_msgs.msg import Int64, String, Header
from rclpy.callback_groups import ReentrantCallbackGroup, MutuallyExclusiveCallbackGroup
from rclpy.executors import MultiThreadedExecutor
from cv_bridge import CvBridge


from gaussian_splatting_interface.msg import SynchedData




import cv2
from cv_bridge import CvBridge

class CustomMsgVisualiser(Node):

    def __init__(self):
        super().__init__('pose_estimator')

        self.DEBUG = True

        qos_profile = QoSProfile(reliability=ReliabilityPolicy.BEST_EFFORT,
                                durability=DurabilityPolicy.VOLATILE,
                                history=HistoryPolicy.KEEP_LAST,
                                depth=5)
        

        cb_group = MutuallyExclusiveCallbackGroup()


        self.sync_sub = self.create_subscription(SynchedData, '/synched_data', self._sync_callback, qos_profile,callback_group=cb_group)
        self.sync_sub
        #self.sync_msg = SynchedData()

        self.cv_bridge = CvBridge()

 


    def _sync_callback(self,msg:SynchedData):


        self.get_logger().info("timestamp secs: " + str(msg.header.stamp.sec))
        self.get_logger().info("timestamp nanosecs: " + str(msg.header.stamp.nanosec))
        self.get_logger().info("position: " + str(msg.pose.position.x) + " , " + str(msg.pose.position.y) + " , " + str(msg.pose.position.z))
        self.get_logger().info("orientation: " + str(msg.pose.orientation.w) + " , " + str(msg.pose.orientation.x) + " , " + str(msg.pose.orientation.y)+ " , " + str(msg.pose.orientation.z))
        self.get_logger().info("image size: " + str(msg.width) + " , " + str(msg.height))
        self.get_logger().info("cam matrix: " + str(msg.cam_matrix))
        self.get_logger().info("dist coeffs: " + str(msg.dist_coeffs))




        image_np = np.array(msg.image).astype(np.uint8)
        depth_np = np.array(msg.depth).astype(np.uint16)

        self.get_logger().info("shape :" + str(image_np.shape))
        self.get_logger().info("shape :" + str(depth_np.shape))


        image_np = image_np.reshape((msg.height,msg.width,3))
        depth_np = depth_np.reshape((msg.height,msg.width))


        self.get_logger().info("shape :" + str(image_np.shape))
        self.get_logger().info("shape :" + str(depth_np.shape))
        self.get_logger().info("type :" + str(image_np.dtype))
        self.get_logger().info("type :" + str(depth_np.dtype))
        self.get_logger().info("type :" + str(type(image_np[0,0,0])))
        self.get_logger().info("type :" + str(type(depth_np[0,0])))



        cv2.imshow("image",image_np)
        cv2.imshow("depth",depth_np.astype(np.float32) / float(np.max(depth_np)))
        cv2.waitKey(1)



def main(args=None):
    rclpy.init(args=args)

    pose_estimator = CustomMsgVisualiser()

    rclpy.spin(pose_estimator)

    #technically destroying and shuutting down is not needed explicitly
    pose_estimator.destroy_node()
    rclpy.shutdown()





if __name__ == '__main__':
    main()



