#ifndef PERF_DEBUG_TIMER_H
#define PERF_DEBUG_TIMER_H

#include <cstdio>
#include <chrono>


class PerfDebugTimer {
public:
  PerfDebugTimer(){}

  inline void start(){
    start_time = std::chrono::high_resolution_clock::now();
  }

  inline double stop(){
    duration = std::chrono::high_resolution_clock::now() - start_time;
    return duration.count() * 1000.0; //return milliseconds
  }

private:
  std::chrono::time_point<std::chrono::high_resolution_clock> start_time;
  std::chrono::duration<double> duration;


};



#endif