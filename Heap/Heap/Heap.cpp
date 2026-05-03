#include <iostream>
#include <vector>

using T = int;

class BinaryHeap {
    size_t size_;
    std::vector<T> heap_;
    void SieveUp(int ind) {
        int ind_parent;
        while (ind != 0)
        {
            ind_parent = (ind - 1) / 2;
            if (heap_[ind_parent] >= ind)
            {
                return;
            }
            std::swap(heap_[ind_parent], heap_[ind]);
            ind = ind_parent;
        }
    }
    void SieveUp(int ind) {
        int ind_parent;
        while (ind < heap_.size())
        {
            int ind_l = ind * 2 + 1;
            int ind_r = ind * 2 + 2;
            int max_ind = ind;
            if (heap_[max_ind] < heap_[ind_l])
            {
                max_ind = ind_l;
            }
            if (heap_[max_ind] < heap_[ind_r])
            {
                max_ind = ind_r;
            }

        }
    }
public:
    int Max() {
        if (heap_.empty())
        {
            throw ("Вы упали)");
        }
        return heap_[0];
    }
    void Add(int x) {
        heap_.push_back(x);
        SieveUp(static_cast<int>(heap_.size() - 1));

    }
};

int main()
{
    
}

