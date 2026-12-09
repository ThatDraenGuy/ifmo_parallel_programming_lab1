#pragma once

#include <random>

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
