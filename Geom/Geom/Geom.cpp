#include <iostream>
#include <vector>

struct Point {
 public:
  double coord_x;
  double coord_y;
};

double CrossProduct(const Point& first_point, const Point& second_point,
                    const Point& third_point) {
  return (second_point.coord_x - first_point.coord_x) *
         (third_point.coord_y - first_point.coord_y) -
         (second_point.coord_y - first_point.coord_y) *
         (third_point.coord_x - first_point.coord_x);
}

bool IsConvexPolygone(const std::vector<Point>& vertices) {
  size_t num = vertices.size();
  int direction = 0;

  for (size_t i = 0; i < num; ++i) {
    double cp = CrossProduct(vertices[i], vertices[(i + 1) % num],
                             vertices[(i + 2) % num]);
    if (direction == 0) {
      if (cp > 0) {
        direction = 1;
      } else {
        direction = -1;
      }
    } else if (direction != 0 && (cp > 0 && direction == -1 ||
                                  cp < 0 && direction == 1)) {
      return false;
    }
  }
  return true;
}

int main() {
  size_t num;
  std::cin >> num;
  std::vector<Point> vertices(num);

  for (size_t i = 0; i < num; ++i) {
    std::cin >> vertices[i].coord_x >> vertices[i].coord_y;
  }

  if (IsConvexPolygone(vertices)) {
    std::cout << "YES\n";
  } else {
    std::cout << "NO\n";
  }
}