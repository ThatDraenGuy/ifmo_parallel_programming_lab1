#pragma once

#include <random>

// Заметки по рандомизации:
// каждый поток получает свой экземпляр RandomNumberProvider с уникальным seed-ом (seed из аргументов программы + порядковый номер потока);
// благодаря этому не нужна синхронизация обращений к провайдеру, сохраняется воспроизводимость при последующих запусках
// с тем же сидом, и каждый поток получает свой набор чисел от провайдера;
// порядковые номера потоков задаются отдельно для каждого расчёта площади.
// Т.е. запуск программы на парах чисел в stdin A B \n C D и запуск на парах чисел C D \n A B произведёт одинаковые вычисления
// для соответствующих одинаковых пар (рандомизация не зависит от предыдущих расчётов)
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
