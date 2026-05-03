#include <iostream>
#include <vector>

struct segment {
	int left = 0;
	int right = 0;
	int acceleration = 0;
	
	
};
int main() {
  int n;
  std::cin >> n;
  std::vector<segment> segments_list;
  segment temp_segment = segment();
  for (int i = 0; i < n; i++) {
	std::cin >> temp_segment.left
		     >> temp_segment.right
		     >> temp_segment.acceleration;
	segments_list.push_back(segment(temp_segment));
  }
  std::vector<int> time_to_distance;
  int total_time = 0;
  int total_speed = 0;
  int current = 0;
  int current_distance = 0;
  for (int i = 0; i < segments_list.size(); i++) {
	current_distance += total_speed;
	while (current < segments_list[i].right)
	{
	  
	}
  }
}
