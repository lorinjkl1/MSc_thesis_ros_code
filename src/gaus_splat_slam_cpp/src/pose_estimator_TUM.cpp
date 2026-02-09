
#include "gaus_splat_slam_cpp/pose_estimator_TUM.hpp"


PoseEstimatorNode_TUM::PoseEstimatorNode_TUM() : Node("pose_estimator_node"), 
  median_filter(Eigen::Matrix<double, 6, 3>::Zero()),
  lowpass_filter(Eigen::Matrix<double, 6, 1>::Zero()),
  prev_pose(Eigen::Matrix<double, 7, 1>::Zero()),
  kalman(std::make_unique<CustomKalman>()), 
  #if USE_DATASET
    imu_buffer(std::make_unique<RingBuffer<Eigen::Matrix<double, 7, 1>,10000>>()), 
  #else
    imu_buffer(std::make_unique<RingBuffer<Eigen::Matrix<double, 7, 1>,1024>>()), 
  #endif
  perf_cnt(std::make_unique<PerfDebugTimer>()), 
  perf_cnt_2(std::make_unique<PerfDebugTimer>()), 
  #if USE_DATASET
    image_msg(std::make_unique<sensor_msgs::msg::Image>()), 
    depth_msg(std::make_unique<sensor_msgs::msg::Image>()), 
  #else
    image_msg(std::make_unique<sensor_msgs::msg::CompressedImage>()), 
    depth_msg(std::make_shared<sensor_msgs::msg::CompressedImage>()), 
  #endif

  cam_info_msg(std::make_unique<sensor_msgs::msg::CameraInfo>()) {


    //constructor:
  rclcpp::QoS qos_profile_shallow(5);
  qos_profile_shallow.reliability(RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT);
  qos_profile_shallow.durability(RMW_QOS_POLICY_DURABILITY_VOLATILE);
  qos_profile_shallow.history(RMW_QOS_POLICY_HISTORY_KEEP_LAST);

  rclcpp::QoS qos_profile_deep(200);
  qos_profile_deep.reliability(RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT);
  qos_profile_deep.durability(RMW_QOS_POLICY_DURABILITY_VOLATILE);
  qos_profile_deep.history(RMW_QOS_POLICY_HISTORY_KEEP_LAST);


  rclcpp::QoS qos_profile_publish(5);
  qos_profile_shallow.reliability(RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  qos_profile_shallow.durability(RMW_QOS_POLICY_DURABILITY_VOLATILE);
  qos_profile_shallow.history(RMW_QOS_POLICY_HISTORY_KEEP_LAST);




  #if USE_DATASET
    imu_sub = this->create_subscription<sensor_msgs::msg::Imu>("/imu", qos_profile_deep, std::bind(&PoseEstimatorNode_TUM::imu_cb, this, std::placeholders::_1));
    //cam_sub = this->create_subscription<realsense2_camera_msgs::msg::RGBD>("/camera/camera/rgbd", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::cam_cb, this, std::placeholders::_1));
    map_sub = this->create_subscription<geometry_msgs::msg::PoseStamped>("/map_pose", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::map_cb, this, std::placeholders::_1));
    image_sub = this->create_subscription<sensor_msgs::msg::Image>("/camera/rgb/image_color", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::image_cb, this, std::placeholders::_1));
    depth_sub = this->create_subscription<sensor_msgs::msg::Image>("/camera/depth/image", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::depth_cb, this, std::placeholders::_1));
    cam_info_sub = this->create_subscription<sensor_msgs::msg::CameraInfo>("/camera/rgb/camera_info", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::cam_info_cb, this, std::placeholders::_1));

  #else
    imu_sub = this->create_subscription<sensor_msgs::msg::Imu>("/camera/camera/imu", qos_profile_deep, std::bind(&PoseEstimatorNode_TUM::imu_cb, this, std::placeholders::_1));
    //cam_sub = this->create_subscription<realsense2_camera_msgs::msg::RGBD>("/camera/camera/rgbd", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::cam_cb, this, std::placeholders::_1));
    map_sub = this->create_subscription<geometry_msgs::msg::PoseStamped>("/map_pose", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::map_cb, this, std::placeholders::_1));
    image_sub = this->create_subscription<sensor_msgs::msg::CompressedImage>("/camera/camera/color/image_raw/compressed", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::image_cb, this, std::placeholders::_1));
    depth_sub = this->create_subscription<sensor_msgs::msg::CompressedImage>("/camera/camera/aligned_depth_to_color/image_raw/compressedDepth", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::depth_cb, this, std::placeholders::_1));
    cam_info_sub = this->create_subscription<sensor_msgs::msg::CameraInfo>("/camera/camera/color/camera_info", qos_profile_shallow, std::bind(&PoseEstimatorNode_TUM::cam_info_cb, this, std::placeholders::_1));
  #endif



  tf2_pub = std::make_shared<tf2_ros::StaticTransformBroadcaster>(this);
  sync_pub = this->create_publisher<gaussian_splatting_interface::msg::SynchedData>("/synched_data", qos_profile_publish);
  pose_pub = this->create_publisher<geometry_msgs::msg::PoseStamped>("/pose_estimate", qos_profile_publish);
  imu_pose_pub = this->create_publisher<geometry_msgs::msg::PoseStamped>("/imu_pose_estimate", qos_profile_publish);

                      
  publish_static_tf();
  return;
}

void PoseEstimatorNode_TUM::publish_static_tf(){
    geometry_msgs::msg::TransformStamped t;

    t.header.stamp = this->get_clock()->now();
    t.header.frame_id = "world";
    //t.child_frame_id = "odom";
    t.child_frame_id = "map";

    t.transform.translation.x = 0;
    t.transform.translation.y = 0;
    t.transform.translation.z = 0;

    t.transform.rotation.w = 1;
    t.transform.rotation.x = 0;
    t.transform.rotation.y = 0;
    t.transform.rotation.z = 0;
    tf2_pub->sendTransform(t);
  return;
}

void PoseEstimatorNode_TUM::imu_cb(sensor_msgs::msg::Imu::UniquePtr msg){

  RCLCPP_INFO(this->get_logger(), "IMU cb");
  // first time: set kalman time offset
  if(kalman->get_last_timestamp() <= 0.0){//this if is probably suboptimal
    RCLCPP_INFO(this->get_logger(), "timestamp init");
    start_secs = msg->header.stamp.sec; 
    double timestamp = (double)msg->header.stamp.sec - (double)start_secs + (double)msg->header.stamp.nanosec / 1000000000;
    kalman->init(timestamp); 
  }


  //uint32_t nanosecs = msg->header.stamp.nanosec;
  //int32_t secs = msg->header.stamp.sec;
  double timestamp = (double)msg->header.stamp.sec - (double)start_secs + (double)msg->header.stamp.nanosec / 1000000000;
  //RCLCPP_INFO(this->get_logger(), "timestamp : %g",timestamp);


  // push imu data into ringbuffer
  //std::array<double,6> measurement;
  Eigen::Matrix<double, 7, 1> measurement = Eigen::Matrix<double, 7, 1>::Zero();
  measurement(0)=msg->linear_acceleration.x;
  measurement(1)=msg->linear_acceleration.y;
  measurement(2)=msg->linear_acceleration.z;
  measurement(3)=msg->angular_velocity.x;
  measurement(4)=msg->angular_velocity.y;
  measurement(5)=msg->angular_velocity.z;
  measurement(6)=timestamp;


#if !USE_DATASET

  // correct accelerometer data with calibration
  measurement.segment<3>(0) = correct_accel_meas(measurement.segment<3>(0));

  //filter measured data
  median_filter.col(0) = median_filter.col(1);
  median_filter.col(1) = median_filter.col(2);
  median_filter.col(2) = measurement.segment<6>(0);


  Eigen::Matrix<double, 6, 1> meas = Eigen::Matrix<double, 6, 1>::Zero();
  for(int i=0;i<6;i++){// THIS ONLY WORKS FOR A WINDOW OF 3 !!!!!!!!!!!
    if((median_filter.row(i)(0) != median_filter.row(i).maxCoeff()) && (median_filter.row(i)(0) != median_filter.row(i).minCoeff())){
      meas(i) = median_filter.row(i)(0);
    }else if((median_filter.row(i)(1) != median_filter.row(i).maxCoeff()) && (median_filter.row(i)(1) != median_filter.row(i).minCoeff())){
      meas(i) = median_filter.row(i)(1);
    }else {
      meas(i) = median_filter.row(i)(2);
    }
  }


  lowpass_filter = 0.7*meas + 0.3*lowpass_filter;

  measurement.segment<6>(0) = lowpass_filter;

#endif

  imu_buffer->push(measurement); 



  if(imu_buffer->get_buffer_filled() <= 0.8){
    //RCLCPP_INFO(this->get_logger(), "buffer not full %i , %g",imu_buffer->get_number_of_items() ,imu_buffer->get_buffer_filled());
    //RCLCPP_INFO(this->get_logger(), "imu function took %f ms",perf_cnt->stop());
    return;
  }else{

    //if ringbuffer is xx% full -> do kalman step directly
    RCLCPP_INFO(this->get_logger(), "ringbuffer almost full. %i",imu_buffer->get_number_of_items());
    measurement = imu_buffer->pop();
    timestamp = measurement(6);
    kalman->imu_step(measurement.segment<6>(0),timestamp);
    //RCLCPP_INFO(this->get_logger(), "kalman steped...");

    if(publish_high_frequency_pose_estimate){
    //publish debug imu pose
    auto pose_estimate = kalman->get_pose_estimate();
    auto pose_msg = geometry_msgs::msg::PoseStamped();

    pose_msg.header = msg->header;
    //pose_msg.header.frame_id = "odom";
    pose_msg.header.frame_id = "map";
    pose_msg.pose.position.x = pose_estimate(0);
    pose_msg.pose.position.y = pose_estimate(1);
    pose_msg.pose.position.z = pose_estimate(2);
    pose_msg.pose.orientation.w = pose_estimate(3);
    pose_msg.pose.orientation.x = pose_estimate(4);
    pose_msg.pose.orientation.y = pose_estimate(5);
    pose_msg.pose.orientation.z = pose_estimate(6);
    
    imu_pose_pub->publish(pose_msg);
    //RCLCPP_INFO(this->get_logger(), "pose published...");
  }

  }

  return;
}


void PoseEstimatorNode_TUM::cam_info_cb(sensor_msgs::msg::CameraInfo::UniquePtr msg){
  RCLCPP_INFO(this->get_logger(), "cam info cb");
  cam_info_msg = std::move(msg);
  return;
}

#if USE_DATASET
void PoseEstimatorNode_TUM::image_cb(sensor_msgs::msg::Image::UniquePtr msg){
#else
void PoseEstimatorNode_TUM::image_cb(sensor_msgs::msg::CompressedImage::UniquePtr msg){
#endif
  perf_cnt_2->start();

  RCLCPP_INFO(this->get_logger(), "color cb");
  image_msg = std::move(msg);

  if(depth_msg->header.stamp.sec && depth_msg->header.stamp.nanosec){
    double image_timestamp = (double)image_msg->header.stamp.sec + (double)image_msg->header.stamp.nanosec / 1000000000;
    double depth_timestamp = (double)depth_msg->header.stamp.sec + (double)depth_msg->header.stamp.nanosec / 1000000000;
    if(std::abs(image_timestamp - depth_timestamp)<=0.02){
      publish_sync();
    }
  }

  return;

}
#if USE_DATASET
void PoseEstimatorNode_TUM::depth_cb(sensor_msgs::msg::Image::UniquePtr msg){
#else
void PoseEstimatorNode_TUM::depth_cb(sensor_msgs::msg::CompressedImage::UniquePtr msg){
#endif
  perf_cnt_2->start();

  RCLCPP_INFO(this->get_logger(), "depth cb");
  depth_msg = std::move(msg);
  if(image_msg->header.stamp.sec && image_msg->header.stamp.nanosec){//check if image_msg exists
    double image_timestamp = (double)image_msg->header.stamp.sec + (double)image_msg->header.stamp.nanosec / 1000000000;
    double depth_timestamp = (double)depth_msg->header.stamp.sec + (double)depth_msg->header.stamp.nanosec / 1000000000;
    if(std::abs(image_timestamp - depth_timestamp)<=0.02){
      publish_sync();
    }
  }
  
  return;
}

void PoseEstimatorNode_TUM::publish_sync(){

  //perf_cnt->start();
  RCLCPP_INFO(this->get_logger(), "sync cb");
  double timestamp = (double)image_msg->header.stamp.sec - (double)start_secs + (double)image_msg->header.stamp.nanosec / 1000000000;

  //update kalman to timestamp
  update_kalman_to_timestamp(timestamp);


  //get pose estimate
  Eigen::Matrix<double, 7, 1> pose = kalman->get_pose_estimate();

  #if USE_DATASET
    auto depth_raw = depth_msg;
    RCLCPP_INFO(this->get_logger(), depth_raw->encoding.c_str());
  #else
    auto depth_raw = compressed_depth_image_transport::decodeCompressedDepthImage(*depth_msg);
  #endif
  auto depth_raw_cv = cv_bridge::toCvCopy(depth_raw,depth_raw->encoding);
  
  #if DEBUG_VIEWS
    cv::Mat display1, display2;
    depth_raw_cv->image.copyTo(display1);
  #endif
  
  //#if !USE_DATASET
    preprocess_depth(&depth_raw_cv->image);
  //#endif
 
  #if DEBUG_VIEWS
    depth_raw_cv->image.copyTo(display2);
  
    display1 *=5;
    display2 *=5;
    cv::imshow("depth", display1);
    cv::imshow("Morphologied", display2);
    //cv::imshow("Difference", display2-display1);
  #endif


  if(cam_info_msg->height <=0){
    RCLCPP_ERROR(this->get_logger(), "Camera Ino Msg is missing. Skipping frame");
    return;
  }



  #if USE_DATASET
    //cv::Mat image_raw = cv::imdecode(image_msg->data ,cv::IMREAD_COLOR);
    cv::Mat image_raw = cv_bridge::toCvCopy(image_msg,image_msg->encoding)->image;
  #else
    cv::Mat image_raw = cv::imdecode(image_msg->data ,cv::IMREAD_COLOR);
  #endif

  #if DEBUG_VIEWS
    cv::Mat display3, display4;
    image_raw.copyTo(display3);
  #endif

  preprocess_color(&image_raw);
  
  #if DEBUG_VIEWS
    image_raw.copyTo(display4);
    cv::imshow("color", display3);
    cv::imshow("filtered", display4);
    cv::waitKey(5);
  #endif

 

  RCLCPP_INFO(this->get_logger(), "decompressed images");


  //construct & publish sync message
  auto sync_msg = gaussian_splatting_interface::msg::SynchedData();
  sync_msg.header = image_msg->header;
  sync_msg.header.frame_id = "map";
  sync_msg.pose.position.x = pose(0);
  sync_msg.pose.position.y = pose(1);
  sync_msg.pose.position.z = pose(2);
  sync_msg.pose.orientation.w = pose(3);
  sync_msg.pose.orientation.x = pose(4);
  sync_msg.pose.orientation.y = pose(5);
  sync_msg.pose.orientation.z = pose(6);
  sync_msg.height = cam_info_msg->height;
  sync_msg.width = cam_info_msg->width;
  sync_msg.cam_matrix = cam_info_msg->k;

  RCLCPP_WARN(this->get_logger(), "send pose : %f, y: %f, z: %f ::: w: %f, x: %f, y: %f, z: %f ",pose(0),pose(1),pose(2),pose(3),pose(4),pose(5),pose(6));

  RCLCPP_INFO(this->get_logger(), "simple data");


  
  for(uint32_t i=0; i< cam_info_msg->d.size() ; i++){
    if(i>=5){
      RCLCPP_INFO(this->get_logger(), "This camera distortion model is not supported !!!");
      break;
    }
    sync_msg.dist_coeffs[i] = cam_info_msg->d[i];
  }

  RCLCPP_INFO(this->get_logger(), "cam info");


  if (sync_msg.image.size() != image_raw.total() * image_raw.elemSize()){
    //sync_msg.image.resize(sync_msg.height * sync_msg.width * 3);
    sync_msg.image.resize(image_raw.total() * image_raw.elemSize());
  }


  RCLCPP_INFO(this->get_logger(), "image channels: %d",image_raw.channels());
  
  for(uint32_t i = 0; i<image_raw.total() * 3; i++){
    sync_msg.image[i]=image_raw.data[i];
  }


  RCLCPP_INFO(this->get_logger(), "image");



  if (sync_msg.depth.size() != depth_raw_cv->image.total()){
    sync_msg.depth.resize(depth_raw_cv->image.total());
  }

  #if USE_DATASET

   RCLCPP_INFO(this->get_logger(), "continuous : %d", depth_raw_cv->image.isContinuous());
    for(int i = 0; i<depth_raw_cv->image.total() ; i+=1){
      //uint16_t value = static_cast<uint16_t>(depth_raw_cv->image.data[i]) | (static_cast<uint16_t>(depth_raw_cv->image.data[i+1]) << 8);
      uint16_t value = (uint16_t)(depth_raw_cv->image.at<float>(i)*1000);//scale depth data to mm

      sync_msg.depth[i]=value;
    }
    //depth_raw_cv->image.convertTo(sync_msg.depth,CV_16U);
    #else
    for(uint32_t i = 0; i<depth_raw_cv->image.total()*2 ; i+=2){
      uint16_t value = static_cast<uint16_t>(depth_raw_cv->image.data[i]) | (static_cast<uint16_t>(depth_raw_cv->image.data[i + 1]) << 8);
      sync_msg.depth[i/2]=value;
    }
    #endif
  


  RCLCPP_INFO(this->get_logger(), "depth");


  sync_pub->publish(sync_msg);

  RCLCPP_INFO(this->get_logger(), "published");

  return;

}


void PoseEstimatorNode_TUM::map_cb(geometry_msgs::msg::PoseStamped::UniquePtr msg){
  RCLCPP_INFO(this->get_logger(), "map callback...");
  
  double timestamp = (double)msg->header.stamp.sec - (double)start_secs + (double)msg->header.stamp.nanosec / 1000000000;
  Eigen::Matrix<double, 7, 1> map_pose;

  map_pose(0) = msg->pose.position.x;
  map_pose(1) = msg->pose.position.y;
  map_pose(2) = msg->pose.position.z;
  map_pose(3) = msg->pose.orientation.w;
  map_pose(4) = msg->pose.orientation.x;
  map_pose(5) = msg->pose.orientation.y;
  map_pose(6) = msg->pose.orientation.z;


  auto pose_estimate = kalman->get_pose_estimate();

  RCLCPP_WARN(this->get_logger(), "kalman before x: %f, y: %f, z: %f ::: w: %f, x: %f, y: %f, z: %f ",pose_estimate(0),pose_estimate(1),pose_estimate(2),pose_estimate(3),pose_estimate(4),pose_estimate(5),pose_estimate(6));
  RCLCPP_WARN(this->get_logger(), "map before x: %f, y: %f, z: %f ::: w: %f, x: %f, y: %f, z: %f ",map_pose(0),map_pose(1),map_pose(2),map_pose(3),map_pose(4),map_pose(5),map_pose(6));


  kalman->map_step(map_pose,timestamp);


  pose_estimate = kalman->get_pose_estimate();

  RCLCPP_WARN(this->get_logger(), "kalman after  x: %f, y: %f, z: %f ::: w: %f, x: %f, y: %f, z: %f ",pose_estimate(0),pose_estimate(1),pose_estimate(2),pose_estimate(3),pose_estimate(4),pose_estimate(5),pose_estimate(6));


  auto pose_msg = geometry_msgs::msg::PoseStamped();

  pose_msg.header = msg->header;
  //pose_msg.header.frame_id = "odom";
  pose_msg.header.frame_id = "map";
  pose_msg.pose.position.x = pose_estimate(0);
  pose_msg.pose.position.y = pose_estimate(1);
  pose_msg.pose.position.z = pose_estimate(2);
  pose_msg.pose.orientation.w = pose_estimate(3);
  pose_msg.pose.orientation.x = pose_estimate(4);
  pose_msg.pose.orientation.y = pose_estimate(5);
  pose_msg.pose.orientation.z = pose_estimate(6);


  double global_timestamp = (double)msg->header.stamp.sec + (double)msg->header.stamp.nanosec / 1000000000;
  auto now = rclcpp::Node::now();

  double timestamp_now = now.seconds() ;//+ (double)now.nanoseconds() / 1000000000;

  RCLCPP_WARN(this->get_logger(), "SYSTEM LATENCY : %f",timestamp_now-global_timestamp);
  RCLCPP_WARN(this->get_logger(), "NOW : %f",timestamp_now);
  RCLCPP_WARN(this->get_logger(), "CAPTURE : %f",global_timestamp);

  
  pose_pub->publish(pose_msg);

  return;

}


void PoseEstimatorNode_TUM::preprocess_color(cv::Mat* image){

  cv::Mat copy;
  //image->copyTo(copy);
  cv::cvtColor(*image,copy,cv::COLOR_RGB2BGR);

  uint32_t filter_size = 7;
  cv::bilateralFilter(copy,*image,filter_size,30,40);

}

void PoseEstimatorNode_TUM::preprocess_depth(cv::Mat* depth){
  
  //RCLCPP_WARN(this->get_logger(), "DEPTH DEBUG dims: %d \n",depth->dims );
  //RCLCPP_WARN(this->get_logger(), "DEPTH DEBUG size: %d \n",depth->size);
  //RCLCPP_WARN(this->get_logger(), "DEPTH DEBUG type: %d \n",depth->type());

  //auto bin_orig = cv::Mat::ones(depth->rows,depth->cols,cv::uint8_t);
  cv::Mat bin_orig;
  cv::Mat bin_new;
  cv::Mat depth_new;

  //depth->copyTo(depth_orig);
  cv::threshold(*depth,bin_orig,0,1,cv::THRESH_BINARY); //binarize 0s
  bin_orig.copyTo(bin_new);


  uint32_t morph_size = 11;
  cv::Mat kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE,cv::Size(morph_size,morph_size),cv::Point(morph_size/2,morph_size/2));
  cv::morphologyEx(bin_new,bin_new,cv::MORPH_CLOSE,kernel,cv::Point(-1,-1),1);

  morph_size = 7;
  kernel = cv::getStructuringElement(cv::MORPH_ELLIPSE,cv::Size(morph_size,morph_size),cv::Point(morph_size/2,morph_size/2));
  cv::morphologyEx(bin_new,bin_new,cv::MORPH_DILATE,kernel,cv::Point(-1,-1),1);

  uint32_t sum=0;
  uint32_t cnt=0;
  depth->copyTo(depth_new);


  //fill new area with mean form kernel
  for(int i=0; i<depth->rows; i++){
    for(int j=0; j<depth->cols; j++){
      if (bin_new.at<uint16_t>(i,j)!=0 && bin_orig.at<uint16_t>(i,j)==0){
        
        for(int size=1;size<=6;size++){
          //kernel:
          sum=0;
          cnt=0;

          for(int kern= -size;kern<=size;kern++){

            if(i+kern >= 0 && i+kern < depth->rows && j+size < depth->cols && depth->at<uint16_t>(i+kern,j+size) > 0){
              sum += depth->at<uint16_t>(i+kern,j+size);
              cnt +=1;
            }
            
            if(i+kern >= 0 && i+kern < depth->rows && j-size >= 0 && depth->at<uint16_t>(i+kern,j-size) > 0){
              sum += depth->at<uint16_t>(i+kern,j-size);
              cnt +=1;
            }

            if(i+size < depth->rows && j+kern >= 0 && j+kern < depth->cols && depth->at<uint16_t>(i+size,j+kern) > 0){
              sum += depth->at<uint16_t>(i+size,j+kern);
              cnt +=1;
            }

            if(i-size >= 0 && j+kern >= 0 && j+kern < depth->cols && depth->at<uint16_t>(i-size,j+kern) > 0){
              sum += depth->at<uint16_t>(i-size,j+kern);
              cnt +=1;
            }

          }
          if(cnt >0){
            if(cnt==1){
              depth_new.at<uint16_t>(i,j)=uint16_t(sum);
            }else{
              depth_new.at<uint16_t>(i,j)=uint16_t(sum/cnt);
            }
            
            //RCLCPP_WARN(this->get_logger(), "SUM : %d",sum);
            //RCLCPP_WARN(this->get_logger(), "CNT : %d",cnt);
            break;
          }
          if(size==6){
            RCLCPP_WARN(this->get_logger(), "WHY is there no pixel with valid value in range?!??");
          }
        }
      }
    }
  }
      
  depth_new.copyTo(*depth);

}




void PoseEstimatorNode_TUM::update_kalman_to_timestamp(double timestamp){
  uint32_t debug_cnt = 0;

  double kalman_timestamp = kalman->get_last_timestamp();
  while((timestamp - kalman_timestamp >= 1.0/200.0) && (imu_buffer->get_number_of_items() > 0)){

    auto measurement = imu_buffer->pop();
    kalman_timestamp = measurement(6);
    kalman->imu_step(measurement.segment<6>(0),kalman_timestamp);

    debug_cnt++;
  }
  RCLCPP_INFO(this->get_logger(), "kalman steps done: %d",debug_cnt);

  if(abs(timestamp - kalman_timestamp) > 1.0/200.0){
    RCLCPP_INFO(this->get_logger(), "SYNC ISSUE !");
    RCLCPP_INFO(this->get_logger(), "NEWEST IMU DATA TOO OLD FOR IMAGE TIMESTAMP OR IMU FREQUENCY UNSTABLE");
    RCLCPP_INFO(this->get_logger(), "kalman time %g",kalman_timestamp);
    RCLCPP_INFO(this->get_logger(), "timestamp %g",timestamp);
  }

  return;
}




class InterruptException : public std::exception
{
public:
  InterruptException(int s) : S(s) {}
  int S;
};


void sig_to_exception(int s)
{
  throw InterruptException(s);
}

int main(int argc, char ** argv)
{
  (void) argc;
  (void) argv;

  rclcpp::init(argc, argv);
  auto node = std::make_shared<PoseEstimatorNode_TUM>();

  struct sigaction sigIntHandler;
  sigIntHandler.sa_handler = sig_to_exception;
  sigemptyset(&sigIntHandler.sa_mask);
  sigIntHandler.sa_flags = 0;
  sigaction(SIGINT, &sigIntHandler, NULL);

  printf("hello world gaus_splat_slam_cpp package\n");

  


  try{
    rclcpp::spin(node);
    rclcpp::shutdown();

  }catch(InterruptException& e){
    printf("shutting down.....");
    rclcpp::shutdown();
    return 0;
  }
  



  return 0;
}
