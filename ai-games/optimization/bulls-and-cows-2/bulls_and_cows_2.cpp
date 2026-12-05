#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <array>
#include <limits>

struct Cattle
{
   int bulls = 0;
   int cows = 0;

   bool operator==(const Cattle& other) const
   {
      return bulls == other.bulls && cows == other.cows;
   }

   bool operator!=(const Cattle& other) const
   {
      return !(*this == other);
   }
};

inline int countBits(int x)
{
#if defined(__GNUC__) || defined(__clang__)
   return __builtin_popcount(x);
#else
   int c = 0;
   while (x)
   {
      c += (x & 1);
      x >>= 1;
   }
   return c;
#endif
}

Cattle calcCattle(const std::string& secret, const std::string& guess)
{
   Cattle result{};
   int mask_secret = 0;
   int mask_guess = 0;

   for (size_t i = 0; i < secret.size(); ++i)
   {
      if (secret[i] == guess[i])
         result.bulls++;

      mask_secret |= (1 << (secret[i] - '0'));
      mask_guess  |= (1 << (guess[i] - '0'));
   }

   result.cows = countBits(mask_secret & mask_guess) - result.bulls;

   return result;
}

void generateCandidates(std::vector<std::string>& candidates, int length, std::string current = "", int used_mask = 0)
{
   if (current.size() == static_cast<size_t>(length))
   {
      candidates.push_back(current);
      return;
   }

   for (int d = 0; d <= 9; ++d)
   {
      if (current.empty() && d == 0)
         continue;

      if (!(used_mask & (1 << d)))
      {
         current.push_back('0' + d);
         generateCandidates(candidates, length, current, used_mask | (1 << d));
         current.pop_back();
      }
   }
}

std::string chooseBestGuess(const std::vector<std::string>& candidates)
{
   if (candidates.empty())
      return "";

   if (candidates.size() <= 2 || candidates.size() > 300)
      return candidates.front();

   int best_score = std::numeric_limits<int>::max();
   std::string best_guess = candidates.front();

   for (const auto& guess : candidates)
   {
      std::array<int, 121> groups{};

      for (const auto& candidate : candidates)
      {
         Cattle result = calcCattle(candidate, guess);
         int index = result.bulls * 11 + result.cows;
         groups[index]++;
      }

      int worst_score = *std::max_element(groups.begin(), groups.end());

      if (worst_score < best_score)
      {
         best_score = worst_score;
         best_guess = guess;
      }
   }

   return best_guess;
}

int main()
{
   std::ios_base::sync_with_stdio(false);
   std::cin.tie(NULL);

   int number_length;
   if (!(std::cin >> number_length))
      return 0;

   std::vector<std::string> candidates;
   generateCandidates(candidates, number_length);

   std::string guess = candidates.front();

   // game loop
   while (1)
   {
      int bulls;
      int cows;
      if (!(std::cin >> bulls >> cows))
         break;

      if (bulls == -1)
      {
         std::cout << guess << "\n" << std::flush;
         continue;
      }

      Cattle result{bulls, cows};
      candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
         [&](const std::string& candidate)
         {
            return !(calcCattle(candidate, guess) == result);
         }), candidates.end()
      );

      guess = chooseBestGuess(candidates);
      std::cout << guess << "\n" << std::flush;
   }

   return 0;
}
