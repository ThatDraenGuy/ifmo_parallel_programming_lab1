#include "Work.h"
#include <chrono>
#include <future>
#include <iomanip>
#include <ios>
#include <iostream>
#include <string>
#include <thread>
#include <vector>


double calculateArea(int seed, int checkCount, int radius, int threadCount)
{
  int perThreadCheckCount          = checkCount / threadCount;
  int perThreadCheckCountRemainder = checkCount % threadCount;

  std::vector<std::future<WorkerResult>> results;
  results.reserve(threadCount);

  for (int i = 0; i < threadCount; i++) {
    std::promise<WorkerResult> promise;
    results.push_back(promise.get_future());
    int threadCheckCount = perThreadCheckCount;
    if (i == 0) {
      threadCheckCount += perThreadCheckCountRemainder;
    }

    WorkerTask task{seed + i, radius, threadCheckCount};
    std::thread{worker, task, std::move(promise)}.detach();
  }

  int hitCount = 0;
  for (std::future<WorkerResult>& result : results) {
    result.wait();
    int threadHitCount = result.get().hitCount;
    hitCount += threadHitCount;
  }

  return 4.0 * radius * radius * hitCount / checkCount;
}


int getIntArg(std::string arg, int& res)
{
  try {
    std::size_t pos;
    res = std::stoi(arg, &pos);
    if (pos < arg.size()) {
      std::cerr << "Number has trailing symbols: " << arg << std::endl;
      return 1;
    }
  } catch (std::invalid_argument const& e) {
    std::cerr << "Not a number: " << arg << '\n';
    return 1;
  } catch (std::out_of_range const& e) {
    std::cerr << "Number out of range: " << arg << '\n';
    return 1;
  }
  return 0;
}

int main(int argc, char** argv)
{
  int res;
  int checkCount;
  int seed;
  if (argc == 2) {
    res = getIntArg(argv[1], checkCount);
    if (res) {
      return res;
    }
    seed = 0;
  } else if (argc == 3) {
    int res = getIntArg(argv[1], checkCount);
    if (res) {
      return res;
    }
    res = getIntArg(argv[2], seed);
    if (res) {
      return res;
    }
  } else {
    std::cerr << "Usage: ./system-threads tries [seed]" << std::endl;
    return 1;
  }

  if (checkCount <= 0) {
    std::cerr << "Number of checks has to be positive" << std::endl;
    return 1;
  }
  if (seed < 0) {
    std::cerr << "Seed has to be non-negative" << std::endl;
    return 1;
  }


  int radius;
  int threadCount;

  std::cout << std::fixed << std::setprecision(3);
  while (std::cin >> radius >> threadCount) {
    if (radius <= 0 || threadCount <= 0) {
      std::cerr << "Radius and thread count have to be non-negative" << std::endl;
      return 1;
    }
    auto start_time                                     = std::chrono::high_resolution_clock::now();
    double result                                       = calculateArea(seed, checkCount, radius, threadCount);
    auto end_time                                       = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> exec_time = end_time - start_time;
    std::cout << exec_time.count() << " " << result << "\n";
  }
  return 0;
}
