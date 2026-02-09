
#include <cstdio>
#include <array>
#include <iostream>


#include "gaus_splat_slam_cpp/ringbuffer.hpp"
#include "gaus_splat_slam_cpp/custom_kalman.hpp"


int main_ringbuffer(int argc, char ** argv)
{
  (void) argc;
  (void) argv;

  std::cout << "debug ringbuffer ....\n";

  RingBuffer<double,110> imu_buffer;

  std::cout << "ringbuffer\n";

  std::cout << "test 1\n";
  for(u_int32_t i =0;i<100;i++){
    std::cout << i << "\n";
    imu_buffer.push(double(i));
    std::cout << imu_buffer.pop() << "\n";
  }

  std::cout << "test 2\n";
  imu_buffer.push(double(0));
  for(u_int32_t i =1;i<100;i++){
    imu_buffer.push(double(i));
    std::cout << i << "\n";
    std::cout << imu_buffer.pop() << "\n";
  }
  std::cout << imu_buffer.pop() << "\n";


  std::cout << "test 3\n";
  for(u_int32_t i =0;i<100;i++){
    imu_buffer.push(double(i));
    std::cout << i << "\n";
  }
  for(u_int32_t i =0;i<100;i++){
    std::cout << imu_buffer.pop() << "\n";
  }


  std::cout << "test 4\n";
  for(u_int32_t i =0;i<110;i++){
    imu_buffer.push(double(i));
    std::cout << i << "\n";
  }
  for(u_int32_t i =0;i<110;i++){
    std::cout << imu_buffer.pop() << "\n";
  }

  std::cout << "test 5\n";
  for(u_int32_t i =0;i<111;i++){
    imu_buffer.push(double(i));
    std::cout << i << "\n";
  }
  for(u_int32_t i =0;i<111;i++){
    std::cout << imu_buffer.pop() << "\n";
  }
  

  RingBuffer<std::array<double,6>,110> imu_buffer2;

  std::cout << "TESTTESTTEST\n";

  std::array<double,6> value;
  value[0]=1;
  value[2]=1;
  value[4]=1;
  value[1]=0;
  value[3]=0;
  value[5]=0;

  for(auto const& i :value){
    std::cout << i << "\n";
  }
  
  imu_buffer2.push(value);

  auto result = imu_buffer2.pop();
  for(auto const& i :result){
    std::cout << i << "\n";
  }


  std::cout << "TESTTESTTEST22222\n";


  for(u_int32_t i =0;i<100;i++){
    value[0]=i;
    imu_buffer2.push(value);
    std::cout << value[0] << "\n";
  }

  for(u_int32_t i =0;i<100;i++){
    auto result = imu_buffer2.pop();
    std::cout << result[0] << "\n";
  }



  return 0;
}





int main(int argc, char ** argv)
{
  (void) argc;
  (void) argv;

  std::cout << "debug kalman ....\n";

  CustomKalman kalman;

  Eigen::VectorXd measurement = Eigen::VectorXd::Zero(6);
  measurement(0)=0.0;
  measurement(1)=0.0;
  measurement(2)=9.81;
  measurement(3)=0.0;
  measurement(4)=0.0;
  measurement(5)=0.0;

  double timestamp = double(1.0);
  std::cout << "start imu step....\n";
  kalman.imu_step(measurement,timestamp);


  std::cout << "TESTTESTTEST\n";



  return 0;
}
