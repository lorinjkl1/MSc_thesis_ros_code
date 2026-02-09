#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <cstdio>
#include <memory>
#include <array>
#include <iostream>
#include <stdint.h>

template <typename T, uint32_t buffer_size > 
class RingBuffer {

private:
  std::array<T,buffer_size> buffer;
  uint32_t read_index;
  uint32_t write_index;


public:
  RingBuffer() :  read_index(0), write_index(0){  };

  uint32_t get_number_of_items() const{
    int64_t diff = int64_t(write_index) - int64_t(read_index);
    
    if (diff  < 0){
      return uint32_t(diff + buffer_size);
    }
    return uint32_t(diff);
  }

  constexpr uint32_t get_buffer_size() const{
    return buffer_size;
  }

  double get_buffer_filled() const{
    return double(get_number_of_items()) / double(buffer_size);
  }

  void push(T value){
    write_index++;
    if(write_index >= buffer_size){
      write_index = 0;
    }
    buffer[write_index] = value;
    if(write_index == read_index){
      std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
      std::cout << "!!! The ringbuffer is completly full  !!!\n";
      std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    }
    return;
  }


  T pop(){
    read_index++;
    if(read_index >= buffer_size){
      read_index = 0;
    }
    if(write_index == read_index){
      std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
      std::cout << "!!! The ringbuffer is completly empty !!!\n";
      std::cout << "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    }
    return buffer[read_index];
  }
  
};

#endif