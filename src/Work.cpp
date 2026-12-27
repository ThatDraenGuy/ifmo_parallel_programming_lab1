#include "Work.h"
#include "Random.h"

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
