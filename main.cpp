#include <iostream>
#include <random>
#include <map>
#include <iomanip>

using namespace std;

map<int, int> runSimulation(int N, double p, int sims, mt19937 &gen)
{
      map<int, int> history;

      bernoulli_distribution goLeft(p);

      for (int i = 0; i < sims; ++i)
      {
            int position = 0;

            for (int j = 0; j < N; ++j)
            {
                  if (goLeft(gen))
                  {
                        --position;
                  }
                  else
                  {
                        ++position;
                  }
            }

            history[position]++;
      }

      return history;
}

int main()
{
      int N = 10;     // total steps
      double p = 0.5; // probability left. right probability is 1-p
      double l = 0.5; // step length

      random_device rd;
      mt19937 gen(rd());

      int totalSimulations = 100000;

      auto outcomes = runSimulation(N, p, totalSimulations, gen);

      for (auto const &[pos, count] : outcomes)
      {
            double probability = static_cast<double>(count) / totalSimulations;
            double physicalDistance = pos * l;

            cout << "Position m: " << setw(3) << pos
                 << " | Meters: " << setw(12) << physicalDistance << "m"
                 << " | Prob: " << fixed << setprecision(5) << probability << endl;
      }

      return 0;
}