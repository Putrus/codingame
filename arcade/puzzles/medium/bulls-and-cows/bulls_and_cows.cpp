#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

constexpr int SECRET_SIZE = 4;
constexpr int MAX_SECRET = 9999;

struct Cattle
{
   int bulls = 0;
   int cows = 0;
   bool operator==(const Cattle& other) const
   {
      return this->bulls == other.bulls && this->cows == other.cows;
   }

   bool operator!=(const Cattle& other) const
   {
      return !(*this == other);
   }
};


std::istream& operator>>(std::istream& is, Cattle& cattle)
{
   is >> cattle.bulls >> cattle.cows;
   return is;
}

std::ostream& operator<<(std::ostream& os, const Cattle& cattle)
{
   os << cattle.bulls << ' ' << cattle.cows;
   return os;
}


Cattle calcCattle(const std::string& secret, const std::string& guess)
{
   Cattle cattle{};

   int secret_count[10] = {};
   int guess_count[10] = {};

   for (int i = 0; i < SECRET_SIZE; ++i)
   {
      if (secret[i] == guess[i])
         cattle.bulls++;

      secret_count[secret[i] - '0']++;
      guess_count[guess[i] - '0']++;
   }

   for (int i = 0; i < 10; ++i)
   {
      cattle.cows += std::min(secret_count[i], guess_count[i]);
   }

   cattle.cows -= cattle.bulls;

   return cattle;
}

int main()
{
   int n;
   std::cin >> n; std::cin.ignore();
   std::vector<std::pair<std::string, Cattle>> guesses;
   for (int i = 0; i < n; i++)
   {
      std::string guess;
      Cattle cattle;
      std::cin >> guess >> cattle; std::cin.ignore();
      guesses.push_back({ guess, cattle });
   }

   for (int i = 0; i <= MAX_SECRET; ++i)
   {
      std::string secret = std::to_string(i);
      while (secret.size() != SECRET_SIZE)
      {
         secret = "0" + secret;
      }

      int corrects = 0;
      for (int j = 0; j < guesses.size(); ++j)
      {
         if (guesses[j].second != calcCattle(secret, guesses[j].first))
         {
            break;
         }
         ++corrects;
      }

      if (corrects == guesses.size())
      {
         std::cout << secret << std::endl;
         return 0;
      }

   }
}
