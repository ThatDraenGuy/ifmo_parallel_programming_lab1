#pragma once

#include <future>

struct WorkerTask {
  int seed;
  int radius;
  int count;
};

struct WorkerResult {
  int hitCount;
};

void worker(WorkerTask task, std::promise<WorkerResult>&& resultPromise);
