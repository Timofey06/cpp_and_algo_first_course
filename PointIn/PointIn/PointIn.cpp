#include <iostream>
#include <vector>
#include <tuple>

using Point = std::pair<int, int>;

bool IsPointOnSegment(int px, int py, int x0, int y0, int x1, int y1) {
  int cross = (py - y0) * (x1 - x0) - (px - x0) * (y1 - y0);
  if (abs(cross) > 1e-10) {
    return false;
  }
  int dot = (px - x0) * (x1 - x0) + (py - y0) * (y1 - y0);
  if (dot < 0) {
    return false;
  }
  int squared_length = (x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0);
  return dot <= squared_length;
}

bool IsPointInPolygon(int px, int py, const std::vector<Point>& polygon) {
  int num = polygon.size();
  bool inside = false;
  int x0 = polygon[0].first;
  int y0 = polygon[0].second;

  for (int i = 1; i <= num; ++i) {
    int x1 = polygon[i % num].first;
    int y1 = polygon[i % num].second;

    if (py > std::min(y0, y1)) {
      if (py <= std::max(y0, y1)) {
        if (px <= std::max(x0, x1)) {
          if (y0 != y1) {
            double xinters = (static_cast<double>(py - y0) * (x1 - x0) / (y1 - y0)) + x0;
            if (x0 == x1 || px <= xinters) {
              inside = !inside;
            }
          }
        }
      }
    }
    x0 = x1;
    y0 = y1;
  }
  return inside;
}

int main() {
  int num, px, py;
  std::cin >> num >> px >> py;
  std::vector<Point> polygon(num);

  for (int i = 0; i < num; ++i) {
    int x, y;
    std::cin >> x >> y;
    polygon[i] = std::make_pair(x, y);
  }

  if (IsPointInPolygon(px, py, polygon)) {
    std::cout << "YES" << std::endl;
  }
  else {
    bool on_border = false;
    for (int i = 0; i < num; ++i) {
      int x0 = polygon[i].first;
      int y0 = polygon[i].second;
      int x1 = polygon[(i + 1) % num].first;
      int y1 = polygon[(i + 1) % num].second;

      if (IsPointOnSegment(px, py, x0, y0, x1, y1)) {
        on_border = true;
        break;
      }
    }
    std::cout << (on_border ? "YES" : "NO") << std::endl;
  }
}