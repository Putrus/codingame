#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template <class T>
class Vector2
{
public:
   Vector2();
   Vector2(T x, T y);
   Vector2(Vector2 const& other);
   Vector2(T value);
   virtual ~Vector2();
   Vector2 operator+(const Vector2& rhs) const;
   Vector2 operator-(const Vector2& rhs) const;
   Vector2 operator*(T num) const;
   Vector2 operator/(T num) const;
   Vector2& operator+=(Vector2 const& rhs);
   Vector2& operator-=(Vector2 const& rhs);
   Vector2& operator*=(T num);
   T distance(const Vector2& other) const;
   Vector2 closest(const Vector2& first, const Vector2& second) const;
   double length() const;
   double lengthSq() const;
   double dot(const Vector2& other) const;
   Vector2<double> normalized() const;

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
Vector2<T> Vector2<T>::operator+(Vector2 const& rhs) const
{
   return { this->x + rhs.x, this->y + rhs.y };
}

template <class T>
Vector2<T> Vector2<T>::operator-(Vector2 const& rhs) const
{
   return { this->x - rhs.x, this->y - rhs.y };
}

template <class T>
Vector2<T> Vector2<T>::operator*(T num) const
{
   return { this->x * num, this->y * num };
}

template <class T>
Vector2<T> Vector2<T>::operator/(T num) const
{
   return { this->x / num, this->y / num };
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
T Vector2<T>::distance(const Vector2& other) const
{
   T dx = this->x - other.x;
   T dy = this->y - other.y;

   return (T)std::sqrt((double)(dx * dx + dy * dy));
}

template <class T>
Vector2<T> Vector2<T>::closest(const Vector2& first, const Vector2& second) const
{
   T dist_first = this->distance(first);
   T dist_second = this->distance(second);

   return (dist_first < dist_second) ? first : second;
}

template <class T>
double Vector2<T>::length() const
{
   return std::sqrt((double)(this->x * this->x + this->y * this->y));
}

template <class T>
double Vector2<T>::lengthSq() const
{
   return (double)(this->x * this->x + this->y * this->y);
}

template <class T>
double Vector2<T>::dot(const Vector2& other) const
{
   return (double)(this->x * other.x + this->y * other.y);
}

template <class T>
Vector2<double> Vector2<T>::normalized() const
{
   double len = this->length();
   if (len < 1e-6)
   {
      return { 0.0, 0.0 };
   }

   return { (double)this->x / len, (double)this->y / len };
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

std::vector<double> getLineParameters(Vector2<double> p1, Vector2<double> p2)
{
   double a = (p2.y - p1.y) / (p2.x - p1.x);
   double b = p1.y - a * p1.x;
   return { a, b };
}

class Pod
{
public:
   Vector2<int> position;
   Vector2<int> velocity;
   int angle;
   int next_check_point_id;
};

std::istream& operator>>(std::istream& is, Pod& pod)
{
   is >> pod.position >> pod.velocity >> pod.angle >> pod.next_check_point_id;
   return is;
}

constexpr int POD_SIZE = 2;

double getAngleToTarget(const Vector2<double>& from, const Vector2<double>& to)
{
   Vector2<double> diff = to - from;
   double rad = std::atan2(diff.y, diff.x);
   double deg = rad * 180.0 / M_PI;
   if (deg < 0.0)
   {
      deg += 360.0;
   }

   return deg;
}

double getAngleDiff(double current_angle, double target_angle)
{
   double diff = target_angle - current_angle;
   while (diff > 180.0)
   {
      diff -= 360.0;
   }
   while (diff < -180.0)
   {
      diff += 360.0;
   }

   return diff;
}

bool willPassCheckpoint(const Vector2<double>& pos, const Vector2<double>& vel, const Vector2<double>& cp, double radius)
{
   Vector2<double> next_pos = pos + vel;
   if (next_pos.distance(cp) <= radius)
   {
      return true;
   }

   Vector2<double> seg = vel;
   double seg_len_sq = seg.lengthSq();
   if (seg_len_sq < 1e-4)
   {
      return pos.distance(cp) <= radius;
   }

   Vector2<double> to_cp = cp - pos;
   double t = to_cp.dot(seg) / seg_len_sq;
   if (t < 0.0) t = 0.0;
   if (t > 1.0) t = 1.0;

   Vector2<double> closest_pt = pos + seg * t;
   return closest_pt.distance(cp) <= radius;
}

bool willCollide(const Vector2<double>& p1, const Vector2<double>& v1,
   const Vector2<double>& p2, const Vector2<double>& v2, double radius)
{
   Vector2<double> dp = p2 - p1;
   Vector2<double> dv = v2 - v1;
   double dv_len_sq = dv.lengthSq();
   if (dv_len_sq < 1e-4)
   {
      return dp.length() <= radius;
   }

   double t = -dp.dot(dv) / dv_len_sq;
   if (t < 0.0) t = 0.0;
   if (t > 1.0) t = 1.0;

   Vector2<double> closest = dp + dv * t;
   return closest.length() <= radius;
}

class RaceController
{
public:
   RaceController(int laps, const std::vector<Vector2<int>>& checkpoints);
   std::string getAction(int pod_index, const Pod pods[POD_SIZE], const Pod opponents[POD_SIZE]);

private:
   int findBestBoostCheckpoint() const;
   Vector2<double> calculateAimPoint(const Vector2<double>& pos, const Vector2<double>& vel, const Vector2<double>& target) const;
   std::string computeRacerCommand(int pod_idx, const Pod pods[POD_SIZE]);
   std::string computeBlockerCommand(int blocker_idx, int opp_runner_idx, const Pod pods[POD_SIZE], const Pod opponents[POD_SIZE]);

   int laps;
   std::vector<Vector2<int>> checkpoints;
   int best_boost_cp;
   bool boost_available[POD_SIZE];
   int pod_laps[POD_SIZE];
   int prev_pod_cp[POD_SIZE];
   int opp_laps[POD_SIZE];
   int prev_opp_cp[POD_SIZE];
   int shield_cooldown[POD_SIZE];
   int assigned_runner;
   int turn;
   std::string commands[POD_SIZE];
};

RaceController::RaceController(int laps, const std::vector<Vector2<int>>& checkpoints)
   : laps(laps), checkpoints(checkpoints), assigned_runner(0), turn(0)
{
   for (int i = 0; i < POD_SIZE; i++)
   {
      boost_available[i] = true;
      pod_laps[i] = 0;
      prev_pod_cp[i] = -1;
      opp_laps[i] = 0;
      prev_opp_cp[i] = -1;
      shield_cooldown[i] = 0;
   }

   best_boost_cp = findBestBoostCheckpoint();
}

int RaceController::findBestBoostCheckpoint() const
{
   int best_cp = 0;
   double max_dist = 0.0;
   int n = checkpoints.size();
   for (int i = 0; i < n; i++)
   {
      int next_i = (i + 1) % n;
      Vector2<double> curr(checkpoints[i].x, checkpoints[i].y);
      Vector2<double> next(checkpoints[next_i].x, checkpoints[next_i].y);
      double d = curr.distance(next);
      if (d > max_dist)
      {
         max_dist = d;
         best_cp = next_i;
      }
   }

   return best_cp;
}

Vector2<double> RaceController::calculateAimPoint(const Vector2<double>& pos, const Vector2<double>& vel, const Vector2<double>& target) const
{
   Vector2<double> to_target = target - pos;
   double dist = to_target.length();
   double speed = vel.length();

   if (dist < 600.0 || speed < 40.0)
   {
      return target;
   }

   double fade = std::min(1.0, (dist - 400.0) / 1400.0);
   double compensation_factor = std::min(dist / speed, 1.5) * fade;

   Vector2<double> compensated = target - vel * compensation_factor;

   Vector2<double> comp_dir = compensated - pos;
   if (comp_dir.length() > 1e-4 && comp_dir.dot(to_target) < 0.45 * comp_dir.length() * dist)
   {
      compensated = pos + to_target.normalized() * dist * 0.8;
   }

   return compensated;
}

std::string RaceController::computeRacerCommand(int pod_idx, const Pod pods[POD_SIZE])
{
   const Pod& pod = pods[pod_idx];
   Vector2<double> pos(pod.position.x, pod.position.y);
   Vector2<double> vel(pod.velocity.x, pod.velocity.y);
   int target_cp_id = pod.next_check_point_id;
   Vector2<double> curr_cp(checkpoints[target_cp_id].x, checkpoints[target_cp_id].y);

   int cp_count = checkpoints.size();
   if (willPassCheckpoint(pos, vel, curr_cp, 520.0))
   {
      target_cp_id = (target_cp_id + 1) % cp_count;
      curr_cp = Vector2<double>(checkpoints[target_cp_id].x, checkpoints[target_cp_id].y);
   }

   int next_cp_id = (target_cp_id + 1) % cp_count;
   Vector2<double> next_cp(checkpoints[next_cp_id].x, checkpoints[next_cp_id].y);
   Vector2<double> to_next = (next_cp - curr_cp).normalized();
   Vector2<double> target_point = curr_cp + to_next * 300.0;

   Vector2<double> aim_point = calculateAimPoint(pos, vel, target_point);

   double target_angle = getAngleToTarget(pos, aim_point);
   double angle_diff = (pod.angle == -1) ? 0.0 : getAngleDiff((double)pod.angle, target_angle);
   double abs_angle_diff = std::abs(angle_diff);

   double angle_rad = abs_angle_diff * M_PI / 180.0;
   double align_factor = (abs_angle_diff >= 90.0) ? 0.0 : std::pow(std::cos(angle_rad), 1.5);
   int thrust = (int)std::round(100.0 * align_factor);

   double dist_to_target = pos.distance(curr_cp);
   double corner_angle = std::abs(getAngleDiff(
      getAngleToTarget(pos, curr_cp),
      getAngleToTarget(curr_cp, next_cp)
   ));

   double speed = vel.length();
   bool is_final_checkpoint = (pod_laps[pod_idx] >= laps - 1 && target_cp_id == 0);
   if (!is_final_checkpoint && corner_angle > 85.0)
   {
      double rad = (corner_angle / 2.0) * M_PI / 180.0;
      double safe_speed = std::max(250.0, 650.0 * std::cos(rad));

      if (speed > safe_speed)
      {
         double brake_dist = 500.0 + (speed - safe_speed) * 3.0;
         if (dist_to_target < brake_dist)
         {
            double min_thrust = (safe_speed / 650.0) * 80.0;
            double progress = (dist_to_target - 300.0) / (brake_dist - 300.0);
            progress = std::max(0.0, std::min(1.0, progress));
            int brake_thrust = (int)std::round(min_thrust + (100.0 - min_thrust) * progress);
            thrust = std::min(thrust, brake_thrust);
            thrust = std::max(thrust, 45);
         }
      }
   }

   int other_idx = 1 - pod_idx;
   Vector2<double> other_pos(pods[other_idx].position.x, pods[other_idx].position.y);
   Vector2<double> other_vel(pods[other_idx].velocity.x, pods[other_idx].velocity.y);
   Vector2<double> rel_vel = vel - other_vel;
   if (rel_vel.length() > 150.0 && willCollide(pos, vel, other_pos, other_vel, 820.0))
   {
      if (pod_laps[pod_idx] < pod_laps[other_idx] ||
         (pod_laps[pod_idx] == pod_laps[other_idx] && dist_to_target > other_pos.distance(curr_cp)))
      {
         thrust = std::min(thrust, 50);
      }
   }

   if (boost_available[pod_idx] && abs_angle_diff <= 18.0)
   {
      if (target_cp_id == best_boost_cp && dist_to_target > 3000.0)
      {
         boost_available[pod_idx] = false;
         return std::to_string((int)aim_point.x) + " " + std::to_string((int)aim_point.y) + " BOOST";
      }
      if (pod_idx == 0 && turn <= 3 && dist_to_target > 4200.0)
      {
         boost_available[pod_idx] = false;
         return std::to_string((int)aim_point.x) + " " + std::to_string((int)aim_point.y) + " BOOST";
      }
   }

   return std::to_string((int)aim_point.x) + " " + std::to_string((int)aim_point.y) + " " + std::to_string(thrust);
}

std::string RaceController::computeBlockerCommand(int blocker_idx, int opp_runner_idx, const Pod pods[POD_SIZE], const Pod opponents[POD_SIZE])
{
   const Pod& blocker = pods[blocker_idx];
   Vector2<double> pos(blocker.position.x, blocker.position.y);
   Vector2<double> vel(blocker.velocity.x, blocker.velocity.y);

   const Pod& opp_runner = opponents[opp_runner_idx];
   Vector2<double> opp_pos(opp_runner.position.x, opp_runner.position.y);
   Vector2<double> opp_vel(opp_runner.velocity.x, opp_runner.velocity.y);

   int cp_count = checkpoints.size();
   int opp_target_cp = opp_runner.next_check_point_id;
   Vector2<double> opp_cp(checkpoints[opp_target_cp].x, checkpoints[opp_target_cp].y);

   double dist_to_opp = pos.distance(opp_pos);
   double dist_opp_to_cp = opp_pos.distance(opp_cp);
   double dist_blocker_to_cp = pos.distance(opp_cp);

   Vector2<double> intercept_target;

   if (dist_to_opp < 1600.0)
   {
      intercept_target = opp_pos + opp_vel * 1.3;
   }
   else if (dist_blocker_to_cp < dist_opp_to_cp + 900.0)
   {
      Vector2<double> opp_to_cp = (opp_cp - opp_pos).normalized();
      intercept_target = opp_cp - opp_to_cp * 250.0;
   }
   else
   {
      int opp_next_cp = (opp_target_cp + 1) % cp_count;
      Vector2<double> opp_next_pos(checkpoints[opp_next_cp].x, checkpoints[opp_next_cp].y);
      Vector2<double> cp_to_next = (opp_next_pos - opp_cp).normalized();
      intercept_target = opp_next_pos - cp_to_next * 250.0;
   }

   Vector2<double> aim_point = calculateAimPoint(pos, vel, intercept_target);
   double target_angle = getAngleToTarget(pos, aim_point);
   double angle_diff = (blocker.angle == -1) ? 0.0 : getAngleDiff((double)blocker.angle, target_angle);
   double abs_angle_diff = std::abs(angle_diff);

   double angle_rad = abs_angle_diff * M_PI / 180.0;
   double align_factor = (abs_angle_diff >= 90.0) ? 0.0 : std::pow(std::cos(angle_rad), 1.5);
   int thrust = (int)std::round(100.0 * align_factor);

   if (boost_available[blocker_idx] && abs_angle_diff <= 18.0 && dist_to_opp > 4500.0)
   {
      boost_available[blocker_idx] = false;
      return std::to_string((int)aim_point.x) + " " + std::to_string((int)aim_point.y) + " BOOST";
   }

   bool shield_ram = false;
   if (turn > 5 && shield_cooldown[blocker_idx] == 0)
   {
      for (int o = 0; o < POD_SIZE; o++)
      {
         Vector2<double> o_pos(opponents[o].position.x, opponents[o].position.y);
         Vector2<double> o_vel(opponents[o].velocity.x, opponents[o].velocity.y);
         double cur_dist = pos.distance(o_pos);
         if (cur_dist < 800.0 || willCollide(pos, vel, o_pos, o_vel, 750.0))
         {
            Vector2<double> rel_vel = vel - o_vel;
            Vector2<double> to_opp = o_pos - pos;
            if (rel_vel.length() > 350.0 && rel_vel.dot(to_opp) > 150.0)
            {
               shield_ram = true;
               break;
            }
         }
      }
   }

   if (shield_ram)
   {
      shield_cooldown[blocker_idx] = 3;
      return std::to_string((int)aim_point.x) + " " + std::to_string((int)aim_point.y) + " SHIELD RAM";
   }

   return std::to_string((int)aim_point.x) + " " + std::to_string((int)aim_point.y) + " " + std::to_string(thrust);
}

std::string RaceController::getAction(int pod_index, const Pod pods[POD_SIZE], const Pod opponents[POD_SIZE])
{
   if (pod_index == 0)
   {
      turn++;

      for (int i = 0; i < POD_SIZE; i++)
      {
         if (prev_pod_cp[i] != -1)
         {
            if (prev_pod_cp[i] == (int)checkpoints.size() - 1 && pods[i].next_check_point_id == 0)
            {
               pod_laps[i]++;
            }
         }
         prev_pod_cp[i] = pods[i].next_check_point_id;
         if (shield_cooldown[i] > 0)
         {
            shield_cooldown[i]--;
         }
      }

      for (int i = 0; i < POD_SIZE; i++)
      {
         if (prev_opp_cp[i] != -1)
         {
            if (prev_opp_cp[i] == (int)checkpoints.size() - 1 && opponents[i].next_check_point_id == 0)
            {
               opp_laps[i]++;
            }
         }
         prev_opp_cp[i] = opponents[i].next_check_point_id;
      }

      int cp_count = checkpoints.size();
      double pod_prog[POD_SIZE];
      for (int i = 0; i < POD_SIZE; i++)
      {
         Vector2<double> cp_pos(checkpoints[pods[i].next_check_point_id].x, checkpoints[pods[i].next_check_point_id].y);
         Vector2<double> p_pos(pods[i].position.x, pods[i].position.y);
         double dist = p_pos.distance(cp_pos);
         pod_prog[i] = (pod_laps[i] * cp_count + pods[i].next_check_point_id) * 100000.0 - dist;
      }

      if (turn <= 6)
      {
         assigned_runner = (pod_prog[0] >= pod_prog[1]) ? 0 : 1;
      }
      else
      {
         int other = 1 - assigned_runner;
         if (pod_prog[other] > pod_prog[assigned_runner] + 25000.0)
         {
            assigned_runner = other;
         }
      }

      int runner_idx = assigned_runner;
      int blocker_idx = 1 - runner_idx;

      double opp_prog[POD_SIZE];
      for (int i = 0; i < POD_SIZE; i++)
      {
         Vector2<double> cp_pos(checkpoints[opponents[i].next_check_point_id].x, checkpoints[opponents[i].next_check_point_id].y);
         Vector2<double> p_pos(opponents[i].position.x, opponents[i].position.y);
         double dist = p_pos.distance(cp_pos);
         opp_prog[i] = (opp_laps[i] * cp_count + opponents[i].next_check_point_id) * 100000.0 - dist;
      }
      int opp_runner_idx = (opp_prog[0] >= opp_prog[1]) ? 0 : 1;

      commands[runner_idx] = computeRacerCommand(runner_idx, pods);

      if (pod_prog[blocker_idx] > opp_prog[opp_runner_idx] - 15000.0 &&
          pod_prog[blocker_idx] > pod_prog[runner_idx] - 20000.0)
      {
         commands[blocker_idx] = computeRacerCommand(blocker_idx, pods);
      }
      else
      {
         commands[blocker_idx] = computeBlockerCommand(blocker_idx, opp_runner_idx, pods, opponents);
      }
   }

   return commands[pod_index];
}

int main()
{
   int laps;
   std::cin >> laps; std::cin.ignore();
   int checkpoint_count;
   std::cin >> checkpoint_count; std::cin.ignore();

   std::vector<Vector2<int>> checkpoints;
   for (int i = 0; i < checkpoint_count; i++)
   {
      Vector2<int> checkpoint;
      std::cin >> checkpoint; std::cin.ignore();
      checkpoints.push_back(checkpoint);
   }

   RaceController controller(laps, checkpoints);

   while (1)
   {
      Pod pods[POD_SIZE];
      Pod opponents[POD_SIZE];

      for (int i = 0; i < POD_SIZE; i++)
      {
         std::cin >> pods[i]; std::cin.ignore();
      }
      for (int i = 0; i < POD_SIZE; i++)
      {
         std::cin >> opponents[i]; std::cin.ignore();
      }
      std::cout << controller.getAction(0, pods, opponents) << std::endl;
      std::cout << controller.getAction(1, pods, opponents) << std::endl;
   }
}
