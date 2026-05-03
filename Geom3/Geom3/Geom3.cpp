#include <cmath>
#include <iomanip>
#include <iostream>

struct Point {
  double x_coord;
  double y_coord;
};

int Orientation(const Point& first, const Point& second, const Point& third) {
  double val = (second.y_coord - first.y_coord) * (third.x_coord - second.x_coord) -
               (second.x_coord - first.x_coord) * (third.y_coord - second.y_coord);
  if (val == 0) {
    return 0;
  }
  return (val > 0) ? 1 : 2;
}

bool OnSegment(const Point& first, const Point& second, const Point& third) {
  return (second.x_coord <= std::max(first.x_coord, third.x_coord) &&
          second.x_coord >= std::min(first.x_coord, third.x_coord) &&
          second.y_coord <= std::max(first.y_coord, third.y_coord) &&
          second.y_coord >= std::min(first.y_coord, third.y_coord));
}

bool DoSegmentsIntersect(const Point& first, const Point& second,
                         const Point& third, const Point& fours) {
  int o1 = Orientation(first, second, third);
  int o2 = Orientation(first, second, fours);
  int o3 = Orientation(third, fours, first);
  int o4 = Orientation(third, fours, second);

  if (o1 != o2 && o3 != o4) {
    return true;
  }
  if (o1 == 0 && OnSegment(first, third, second)) {
    return true;
  }
  if (o2 == 0 && OnSegment(first, fours, second)) {
    return true;
  }
  if (o3 == 0 && OnSegment(third, first, fours)) {
    return true;
  }
  if (o4 == 0 && OnSegment(third, second, fours)) {
    return true;
  }
  return false;
}

double DistanceToSegment(const Point& pt_a, const Point& pt_b,
                         const Point& pt_c) {
  double vec_ab_x = pt_b.x_coord - pt_a.x_coord;
  double vec_ab_y = pt_b.y_coord - pt_a.y_coord;
  double vec_ac_x = pt_c.x_coord - pt_a.x_coord;
  double vec_ac_y = pt_c.y_coord - pt_a.y_coord;
  double len_ab_squared = vec_ab_x * vec_ab_x + vec_ab_y * vec_ab_y;

  if (len_ab_squared < std::numeric_limits<double>::epsilon()) {
    return std::sqrt(vec_ac_x * vec_ac_x + vec_ac_y * vec_ac_y);
  }
  double projection_factor =
      (vec_ac_x * vec_ab_x + vec_ac_y * vec_ab_y) / len_ab_squared;

  if (projection_factor < 0) {
    return std::sqrt(vec_ac_x * vec_ac_x + vec_ac_y * vec_ac_y);
  }
  if (projection_factor > 1) {
    double vec_bc_x = pt_c.x_coord - pt_b.x_coord;
    double vec_bc_y = pt_c.y_coord - pt_b.y_coord;
    return std::sqrt(vec_bc_x * vec_bc_x + vec_bc_y * vec_bc_y);
  }

  double proj_d_x = pt_a.x_coord + projection_factor * vec_ab_x;
  double proj_d_y = pt_a.y_coord + projection_factor * vec_ab_y;
  return std::sqrt((pt_c.x_coord - proj_d_x) * (pt_c.x_coord - proj_d_x) +
                   (pt_c.y_coord - proj_d_y) * (pt_c.y_coord - proj_d_y));
}
double DistenceBeetweenSegments(const Point& first, const Point& second,
                                const Point& third, const Point& fours) {
  double dist1 = DistanceToSegment(first, second, third);
  double dist2 = DistanceToSegment(first, second, fours);
  double dist3 = DistanceToSegment(third, fours, first);
  double dist4 = DistanceToSegment(third, fours, second);

  return std::min(std::min(dist1, dist2), std::min(dist3, dist4));
}

int main() {
  const int kMagik = 9;
  Point pt_a;
  Point pt_b;
  Point pt_c;
  Point pt_d;

  std::cin >> pt_a.x_coord >> pt_a.y_coord;
  std::cin >> pt_b.x_coord >> pt_b.y_coord;
  std::cin >> pt_c.x_coord >> pt_c.y_coord;
  std::cin >> pt_d.x_coord >> pt_d.y_coord;

  std::cout << std::fixed << std::setprecision(kMagik);

  if (DoSegmentsIntersect(pt_a, pt_b, pt_c, pt_d)) {
      std::cout << 0 << std::endl;
  } else {
      std::cout << DistenceBeetweenSegments(pt_a, pt_b, pt_c, pt_d) << std::endl;
  }
}