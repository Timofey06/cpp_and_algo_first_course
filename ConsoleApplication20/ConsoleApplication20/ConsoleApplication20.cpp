#include <iostream>
#include <vector>

struct Point {
  double xxx, yyy;
  Point(double xxx, double yyy) : xxx(xxx), yyy(yyy) {}
};

class Geometry {
 public:
  static bool OnSegment(Point point, Point first, Point second) {
    return (first.xxx <= std::max(point.xxx, second.xxx) &&
            first.xxx >= std::min(point.xxx, second.xxx) &&
            first.yyy <= std::max(point.yyy, second.yyy) &&
            first.yyy >= std::min(point.yyy, second.yyy));
  }

  static int Orientation(Point point, Point first, Point second) {
    double val = (first.yyy - point.yyy) * (second.xxx - first.xxx) -
                 (first.xxx - point.xxx) * (second.yyy - first.yyy);
    if (val == 0) {
      return 0;
    }
    return (val > 0) ? 1 : 2;
  }

  static bool DoIntersect(Point p1, Point q1, Point p2, Point q2) {
    int o1 = Orientation(p1, q1, p2);
    int o2 = Orientation(p1, q1, q2);
    int o3 = Orientation(p2, q2, p1);
    int o4 = Orientation(p2, q2, q1);

    if (o1 == 0 && OnSegment(p1, p2, q1)) {
      return true;
    }
    if (o2 == 0 && OnSegment(p1, q2, q1)) {
      return true;
    }
    if (o3 == 0 && OnSegment(p2, p1, q2)) {
      return true;
    }
    if (o4 == 0 && OnSegment(p2, q1, q2)) {
      return true;
    }
    return (o1 != o2 && o3 != o4);
  }

  static bool IsInside(std::vector<Point>& polygon, Point point) {
    int num = polygon.size();
    const double kMagicNumber = 9999;
    Point extreme = {kMagicNumber, point.yyy};
    int count = 0;
    int it = 0;
    do {
      int next = (it + 1) % num;
      if (DoIntersect(polygon[it], polygon[next], point, extreme)) {
        if (Orientation(polygon[it], point, polygon[next]) == 0) {
          return OnSegment(polygon[it], point, polygon[next]);
        }
        count++;
      }
      it = next;
    } while (it != 0);
    return (count % 2 == 1);
  }
};

int main() {
  size_t num;
  std::cin >> num;
  double xxx;
  double yyy;
  std::cin >> xxx >> yyy;
  Point point(xxx, yyy);

  std::vector<Point> vertices;
  for (size_t i = 0; i < num; i++) {
    std::cin >> xxx >> yyy;
    vertices.push_back(Point(xxx, yyy));
  }

  if (Geometry::IsInside(vertices, point)) {
    std::cout << "YES";
  } else {
    std::cout << "NO";
  }
}