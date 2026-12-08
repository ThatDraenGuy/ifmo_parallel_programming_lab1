#include "Hello.h"
#include <future>
#include <iostream>
#include <numeric>
#include <random>
#include <thread>


class RandomNumberProvider
{
  public:
  RandomNumberProvider(double min, double max, int seed)
      : generator(seed)
      , distribution(min, max)
  {
  }

  double getDouble()
  {
    return distribution(generator);
  }

  private:
  std::mt19937 generator;
  std::uniform_real_distribution<double> distribution;
};

struct WorkerTask {
  int seed;
  int radius;
  int count;
};

struct WorkerResult {
  int hitCount;
};


void worker(WorkerTask task, std::promise<WorkerResult>&& resultPromise)
{
  RandomNumberProvider rand{(double)-task.radius, (double)task.radius, task.seed};

  int hitCount         = 0;
  double radiusSquared = task.radius * task.radius;
  for (int i = 0; i < task.count; i++) {
    double pointX = rand.getDouble();
    double pointY = rand.getDouble();
    if (pointX * pointX + pointY * pointY <= radiusSquared) {
      hitCount++;
    }
  }
  resultPromise.set_value(WorkerResult{hitCount});
}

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
