#include "Random.h"
#include "Work.h"
#include <future>
#include <iostream>
#include <thread>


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
    std::cout << threadHitCount << std::endl;
    hitCount += threadHitCount;
  }

  std::cout << hitCount << std::endl;
  return 4.0 * radius * radius * hitCount / checkCount;
}


int main(int argc, char** argv)
{
  double res = calculateArea(1, 100000, 1, 10);
  std::cout << res << std::endl;
  return 0;
}
