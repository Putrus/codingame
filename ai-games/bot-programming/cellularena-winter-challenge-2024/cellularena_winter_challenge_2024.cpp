#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <queue>
#include <unordered_map>
#include <map>
#include <sstream>
#include <set>

template <class T>
class Vector2
{
public:
   Vector2();
   Vector2(T x, T y);
   Vector2(Vector2 const& other);
   Vector2(T value);
   virtual ~Vector2();
   Vector2 operator+(const Vector2& rhs);
   Vector2 operator-(const Vector2& rhs);
   Vector2 operator*(T num);
   Vector2& operator+=(Vector2 const& rhs);
   Vector2& operator-=(Vector2 const& rhs);
   Vector2& operator*=(T num);
   bool operator<(Vector2 const& other) const;
   T distance(const Vector2& other);
   Vector2 closest(const Vector2& first, const Vector2& second);

   T x;
   T y;
};

template <class T>
Vector2<T>::Vector2() : x((T)0), y((T)0) {}

template <class T>
Vector2<T>::Vector2(T x, T y) : x(x), y(y) {}

template <class T>
Vector2<T>::Vector2(const Vector2& other) : x(other.x), y(other.y) {}

template <class T>
Vector2<T>::Vector2(T value) : x(value), y(value) {}

template <class T>
Vector2<T>::~Vector2() {}

template <class T>
Vector2<T> Vector2<T>::operator+(Vector2 const& rhs)
{
   return { this->x + rhs.x, this->y + rhs.y };
}

template <class T>
Vector2<T> Vector2<T>::operator-(Vector2 const& rhs)
{
   return { this->x - rhs.x, this->y - rhs.y };
}

template <class T>
Vector2<T> Vector2<T>::operator*(T num)
{
   return { this->x * num, this->y * num };
}

template <class T>
Vector2<T>& Vector2<T>::operator+=(Vector2 const& rhs)
{
   this->x += rhs.x;
   this->y += rhs.y;

   return *this;
}

template <class T>
Vector2<T>& Vector2<T>::operator-=(Vector2 const& rhs)
{
   this->x -= rhs.x;
   this->y -= rhs.y;

   return *this;
}

template <class T>
Vector2<T>& Vector2<T>::operator*=(T num)
{
   this->x *= num;
   this->y *= num;

   return *this;
}

template <class T>
bool Vector2<T>::operator<(const Vector2<T>& other) const
{
   if (x != other.x)
      return x < other.x;

   return y < other.y;
}

template <class T>
T Vector2<T>::distance(const Vector2& other)
{
   T dx = this->x - other.x;
   T dy = this->y - other.y;

   return std::sqrt(dx * dx + dy * dy);
}

template <class T>
Vector2<T> Vector2<T>::closest(const Vector2& first, const Vector2& second)
{
   T dist_first = this->distance(first);
   T dist_second = this->distance(second);

   return (dist_first < dist_second) ? first : second;
}

template <class T>
std::ostream& operator<<(std::ostream& os, Vector2<T> const& vec)
{
   os << vec.x << ' ' << vec.y;

   return os;
}

template <class T>
std::istream& operator>>(std::istream& is, Vector2<T>& vec)
{
   is >> vec.x >> vec.y;

   return is;
}

template <class T>
bool operator==(Vector2<T> const& lhs, Vector2<T> const& rhs)
{
   return lhs.x == rhs.x && lhs.y == rhs.y;
}

template <class T>
bool operator!=(Vector2<T> const& lhs, Vector2<T> const& rhs)
{
   return lhs.x != rhs.x || lhs.y != rhs.y;
}

struct Entity
{
   Vector2<int> position;
   std::string type; // WALL, ROOT, BASIC, TENTACLE, HARVESTER, SPORER, A, B, C, D
   int owner; // 1 if your organ, 0 if enemy organ, -1 if neither
   int organ_id; // id of this entity if it's an organ, 0 otherwise
   std::string organ_dir; // N,E,S,W or X if not an organ
   int organ_parent_id;
   int organ_root_id;
};

std::istream& operator>>(std::istream& is, Entity& entity)
{
   is >> entity.position >> entity.type >> entity.owner >> entity.organ_id >>
      entity.organ_dir >> entity.organ_parent_id >> entity.organ_root_id;
   return is;
}

enum class EntityType
{
   Empty = 0,
   Wall,
   Root,
   Basic,
   Tentacle,
   Harvester,
   Sporer,
   A,
   B,
   C,
   D
};

EntityType entityTypeFromString(const std::string& type_str)
{
   if (type_str == "WALL")
   {
      return EntityType::Wall;
   }
   else if (type_str == "ROOT")
   {
      return EntityType::Root;
   }
   else if (type_str == "BASIC")
   {
      return EntityType::Basic;
   }
   else if (type_str == "TENTACLE")
   {
      return EntityType::Tentacle;
   }
   else if (type_str == "HARVESTER")
   {
      return EntityType::Harvester;
   }
   else if (type_str == "SPORER")
   {
      return EntityType::Sporer;
   }
   else if (type_str == "A")
   {
      return EntityType::A;
   }
   else if (type_str == "B")
   {
      return EntityType::B;
   }
   else if (type_str == "C")
   {
      return EntityType::C;
   }
   else if (type_str == "D")
   {
      return EntityType::D;
   }
   else
   {
      return EntityType::Empty;
   }
}

struct Player
{
   std::unordered_map<int, std::vector<Entity>> organisms;
   struct Proteins
   {
      int a;
      int b;
      int c;
      int d;
   } proteins;
};

std::istream& operator>>(std::istream& is, Player::Proteins& proteins)
{
   is >> proteins.a >> proteins.b >> proteins.c >> proteins.d;
   return is;
}

   const std::vector<Vector2<int>> DIRECTIONS = {
      {0, -1},
      {0,  1},
      {-1, 0},
      {1,  0}
   };

   const std::vector<std::pair<std::string, std::vector<int>>> ORGAN_COSTS = {
      { "BASIC",     { 1, 0, 0, 0 } },
      { "HARVESTER", { 0, 0, 1, 1 } },
      { "TENTACLE",  { 0, 1, 1, 0 } },
      { "SPORER",    { 0, 1, 0, 1 } },
      { "ROOT",      { 1, 1, 1, 1 } }
   };

bool canAfford(const std::string& organ, const Player::Proteins& proteins)
{
   auto find = std::find_if(ORGAN_COSTS.begin(), ORGAN_COSTS.end(), [organ, proteins](const auto& cost)
      {
         return cost.first == organ && cost.second[0] <= proteins.a &&
            cost.second[1] <= proteins.b && cost.second[2] <= proteins.c &&
            cost.second[3] <= proteins.d;
      });
   return find != ORGAN_COSTS.end();
}

std::string findAffordableOrgan(const Player::Proteins& proteins)
{
   for (const auto& cost : ORGAN_COSTS)
   {
      if (cost.second[0] <= proteins.a &&
         cost.second[1] <= proteins.b && cost.second[2] <= proteins.c &&
         cost.second[3] <= proteins.d)
      {
         return cost.first; 
      }
   }
   return "UNKNOWN";
}

void updateProteins(Player::Proteins& proteins, const std::string& grow_type)
{
   auto find = std::find_if(ORGAN_COSTS.begin(), ORGAN_COSTS.end(), [grow_type](const auto& cost)
      {
         return cost.first == grow_type;
      });
   proteins.a -= find->second[0];
   proteins.b -= find->second[1];
   proteins.c -= find->second[2];
   proteins.d -= find->second[3];
}

int getSporeRange(const Vector2<int>& position,
   const std::vector<std::vector<EntityType>>& grid)
{
   int range = 0;

   for (int x = position.x + 1; x < grid[0].size(); ++x)
   {
      if (grid[position.y][x] != EntityType::Empty &&
         grid[position.y][x] != EntityType::A &&
         grid[position.y][x] != EntityType::B &&
         grid[position.y][x] != EntityType::C &&
         grid[position.y][x] != EntityType::D)
         break;

      range++;
   }

   return range;
}

int main()
{
   int width; // columns in the game grid
   int height; // rows in the game grid
   std::cin >> width >> height; std::cin.ignore();
   bool harvester_grown = false;
   int a_pos_x = 0;
   std::set<Vector2<int>> controlled_resources;
   // game loop
   while (1)
   {
      int entity_count;
      std::cin >> entity_count; std::cin.ignore();
      Player player;
      Player opponent;
      std::vector<std::vector<EntityType>> grid(height, std::vector<EntityType>(width));
      for (int i = 0; i < entity_count; i++)
      {
         Entity entity;
         std::cin >> entity; std::cin.ignore();
         if (entity.owner == 1)
         {
            if (player.organisms.find(entity.organ_root_id) == player.organisms.end())
            {
               player.organisms.insert({ entity.organ_root_id, { entity }});
            }
            else
            {
               player.organisms.at(entity.organ_root_id).push_back(entity);
            }
         }
         else if (entity.owner == 0)
         {
            if (opponent.organisms.find(entity.organ_root_id) == opponent.organisms.end())
            {
               opponent.organisms.insert({ entity.organ_root_id, { entity }});
            }
            else
            {
               opponent.organisms.at(entity.organ_root_id).push_back(entity);
            }
         }
         else if (entity.type == "A")
         {
            a_pos_x = entity.position.x;
         }

         grid[entity.position.y][entity.position.x] = entityTypeFromString(entity.type);
      }

      std::cin >> player.proteins; std::cin.ignore();
      std::cin >> opponent.proteins; std::cin.ignore();
      int required_actions_count; // your number of organisms, output an action for each one in any order
      std::cin >> required_actions_count; std::cin.ignore();

      if (required_actions_count != player.organisms.size())
      {
         std::cerr << "Required actions count isn't equal to player organisms size!" << std::endl;
      }

      for (const auto& organism : player.organisms)
      {
         bool action_chosen = false;
         std::stringstream action;
         Vector2<int> best_target_position = { 0, 0 };
         std::string grow_type = findAffordableOrgan(player.proteins);
         for (const auto& organ : organism.second)
         {
            if (action_chosen)
            {
               break;
            } 
            EntityType type = entityTypeFromString(organ.type);
            if (type == EntityType::Sporer && player.organisms.size() < 2)
            {
               if (getSporeRange(organ.position, grid) == 0)
               {
                  continue;
               }
               if (canAfford("ROOT", player.proteins))
               {
                  grow_type = "ROOT";
                  action << "SPORE " << organ.organ_id << " " << Vector2<int>(a_pos_x - 1, organ.position.y);
               }
               action_chosen = true;
            }
            else
            {
               for (const auto& direction : DIRECTIONS)
               {
                  Vector2<int> target_position = organ.position;
                  target_position += direction;

                  // Sprawdzenie granic planszy
                  if (target_position.x < 0 || target_position.x >= width ||
                     target_position.y < 0 || target_position.y >= height ||
                     controlled_resources.find(target_position) != controlled_resources.end())
                     continue;

                  EntityType target_type = grid[target_position.y][target_position.x];

                  // only empty type
                  if (!(target_type == EntityType::Empty ||
                     target_type == EntityType::A ||
                     target_type == EntityType::B ||
                     target_type == EntityType::C ||
                     target_type == EntityType::D))
                     continue;

                  // checking potential resource position
                  for (const auto& resource_direction : DIRECTIONS)
                  {
                     Vector2<int> resource_position = target_position;
                     resource_position += resource_direction;

                     if (controlled_resources.find(resource_position) != controlled_resources.end())
                        continue;

                     if (resource_position.x < 0 || resource_position.x >= width ||
                        resource_position.y < 0 || resource_position.y >= height)
                        continue;

                     EntityType resource_type =
                        grid[resource_position.y][resource_position.x];

                     if (resource_type == EntityType::A ||
                        resource_type == EntityType::B ||
                        resource_type == EntityType::C ||
                        resource_type == EntityType::D)
                     {
                        if (canAfford("HARVESTER", player.proteins))
                        {
                           std::string dir = "X";

                           if (resource_direction.x == 0 && resource_direction.y == -1) dir = "N";
                           else if (resource_direction.x == 0 && resource_direction.y == 1) dir = "S";
                           else if (resource_direction.x == -1 && resource_direction.y == 0) dir = "W";
                           else if (resource_direction.x == 1 && resource_direction.y == 0) dir = "E";

                           grow_type = "HARVESTER";

                           action.str("");
                           action << "GROW " << organ.organ_id << " " <<
                              target_position << " HARVESTER " << dir;

                           controlled_resources.insert(resource_position);

                           action_chosen = true;
                           break;
                        }
                     }
                  }

                  if (action_chosen)
                     break;

                  // basic type
                  if (best_target_position == Vector2<int>(0, 0))
                  {
                     best_target_position = target_position;

                     action.str("");
                     action << "GROW " << organ.organ_id << " " <<
                        target_position << " " << grow_type << " E";
                  }
               }
            }         
         }
         if (grow_type == "UNKNOWN" || action.str().empty())
         {
            std::cout << "WAIT" << std::endl;
         }
         else
         {
            std::cout << action.str() << std::endl;
            updateProteins(player.proteins, grow_type);
         }
      }
   }
}
