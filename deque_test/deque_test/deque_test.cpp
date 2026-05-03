#include <iostream>
#include <stdexcept>
#include <new>
#include <iterator>
#include <type_traits>


template <typename T = int>
class Deque {
private:
	template <bool IsConst>
	class Iterator;
public:
	using iterator = Iterator<false>;
	using const_iterator = Iterator<true>;
	using reverse_iterator = std::reverse_iterator<iterator>;
	using const_reverse_iterator = std::reverse_iterator<const_iterator>;


	Deque(): size_(0), shift_arr_(0), shift_(2), capasity_(kNodeSize) {
		ConstractData();
	}
	Deque(const Deque& other) : size_(other.size_),
		shift_arr_(other.shift_arr_),
		shift_(other.shift_),
		capasity_(other.capasity_) {

		ConstractData();
		for (size_t i = 0; i < size_; i++) {
			new(&ElemByIndex(i)) T(other[i]);
		}
	}
	Deque(size_t count) : size_(count), shift_arr_(0), shift_(2),
		capasity_(kNodeSize - ((size_ + shift_) % kNodeSize) + size_ + shift_) {

		ConstractData();
		for (size_t i = 0; i < size_; i++) {
			new(&ElemByIndex(i)) T();
		}
	}
	Deque(size_t count, const T& value) : size_(count), shift_arr_(0), shift_(2),
		capasity_(kNodeSize - ((size_ + shift_) % kNodeSize) + size_ + shift_) {

		ConstractData();
		for (size_t i = 0; i < size_; i++) {
			new(&ElemByIndex(i)) T(value);
		}
	}
	~Deque() {
		MemmoryClear();
	}

	T operator=(const Deque<T>& other) {
		MemmoryClear();
		size_ = other.size_;
		shift_arr_ = other.shift_arr_;
		shift_ = other.shift_;
		capasity_ = other.capasity_;

		ConstractData();
		for (size_t i = 0; i < size_; i++) {
			new(&ElemByIndex(i)) T(other[i]);
		}
	}

	size_t size() const { return size_; }
	bool empty() const { return size_ == 0; }

	const T& operator[](size_t index) const { return ElemByIndex(index); }
	T& operator[](size_t index) { return ElemByIndex(index); }

	const T& at(size_t index) const {
		if (index >= size_) {
			throw std::out_of_range("");
		}
		return ElemByIndex(index);
	}
	T& at(size_t index) {
		if (index >= size_) {
			throw std::out_of_range("");
		}
		return ElemByIndex(index);
	}

	void push_back(const T& value) {
		++size_;
		if (data_ == nullptr) {
			capasity_ = kNodeSize;
			ConstractData();
		}
		if (shift_arr_ * kNodeSize + size_ + shift_ > capasity_) {
			Reserve(capasity_ * 2);
		}
		size_t current_bucket = shift_arr_ + (size_ - 1 + shift_) / kNodeSize;
		if (data_[current_bucket] == nullptr) {
			InitiateData(data_[current_bucket]);
		}
		new(&ElemByIndex(size_ - 1)) T(value);
	}
	void pop_back() {
		--size_;
		(&ElemByIndex(size_))->~T();
	}

	void push_front(const T& value) {
		++size_;
		if (shift_ == 0 && shift_arr_ == 0) {
			Reserve(capasity_ * 2, true);
		}
		if (shift_ == 0) {
			--shift_arr_;
			if (data_[shift_arr_] == nullptr) {
			    InitiateData(data_[shift_arr_]);
			}
		}
		shift_ = (shift_ + kNodeSize - 1) % kNodeSize;
	    if (data_ == nullptr) {
			capasity_ = kNodeSize;
	    	ConstractData();
	    }
		new(&ElemByIndex(0)) T(value);
	}
	void pop_front() {
		--size_;
		(&ElemByIndex(0))->~T();
		++shift_;
	}

	iterator begin() {
		T* pointer = &(ElemByIndex(0));
		int64_t in_bucket_index = shift_;
		return iterator(in_bucket_index, pointer);
	}
	const_iterator begin() const {
		T* pointer = &(ElemByIndex(0));
		int64_t in_bucket_index = shift_;
		return const_iterator(in_bucket_index, pointer);
	}
	const_iterator cbegin() const  {
		T* pointer = &(ElemByIndex(0));
		int64_t in_bucket_index = shift_;
		return const_iterator(in_bucket_index, pointer);
	}

	iterator end() {
		T* pointer = ((&(ElemByIndex(size_ - 1))));
		++pointer;
		int64_t in_bucket_index = (shift_ + size_) % kNodeSize + 1;
		return iterator(in_bucket_index, pointer);
	}
	const_iterator end() const {
		T* pointer = (&(ElemByIndex(size_ - 1)));
		++pointer;
		int64_t in_bucket_index = (shift_ + size_) % kNodeSize + 1;
		return const_iterator(in_bucket_index, pointer);
	}
	const_iterator cend() const  {
		T* pointer = (&(ElemByIndex(size_ - 1)));
		++pointer;
		int64_t in_bucket_index = (shift_ + size_) % kNodeSize + 1;
		return const_iterator(in_bucket_index, pointer);
	}

	reverse_iterator rbegin() {
		T* pointer = &(ElemByIndex(size_ - 1));
		int64_t in_bucket_index = (shift_ + size_) % kNodeSize;
		return reverse_iterator(in_bucket_index, pointer);
	}
	const_reverse_iterator rbegin() const {
		T* pointer = &(ElemByIndex(size_ - 1));
		int64_t in_bucket_index = (shift_ + size_) % kNodeSize;
		return const_reverse_iterator(in_bucket_index, pointer);
	}
	const_reverse_iterator crbegin() const  {
		T* pointer = &(ElemByIndex(size_ - 1));
		int64_t in_bucket_index = (shift_ + size_) % kNodeSize;
		return const_reverse_iterator(in_bucket_index, pointer);
	}

	reverse_iterator rend() {
		T* pointer = &(ElemByIndex(0));
		--pointer;
		int64_t in_bucket_index = shift_ - 1;
		return reverse_iterator(in_bucket_index, pointer);
	}
	const_reverse_iterator rend() const {
		T* pointer = &(ElemByIndex(0));
		--pointer;
		int64_t in_bucket_index = shift_ - 1;
		return const_reverse_iterator(in_bucket_index, pointer);
	}
	const_reverse_iterator crend() const  {
		T* pointer = & (ElemByIndex(0));
		--pointer;
		int64_t in_bucket_index = shift_ - 1;
		return const_reverse_iterator(in_bucket_index, pointer);
	}

	void insert(iterator iter, const T& value) {

	}
	void erase(iterator iter) {
		iterator pointer = iter;
		++pointer;
		while (pointer < this->end()) {
			std::swap(*iter, *pointer);
			++iter;
			++pointer;
		}
		--size_;
	}
	

private:

	void ConstractData() {
		data_ = new T * [capasity_ / kNodeSize](nullptr);
		for (size_t i = shift_arr_; i < capasity_ / kNodeSize; i++) {
			InitiateData(data_[i]);
		}
	}
	void InitiateData(T**& binder) const {
		T* new_arr = reinterpret_cast<T*>(new int8_t[kNodeSize * sizeof(T) + sizeof(T***)](0));
		*binder = new_arr;
		int8_t* pointer = reinterpret_cast<int8_t*>(new_arr);
		pointer += kNodeSize * sizeof(T);
		T*** point = reinterpret_cast<T***>(pointer);
		T**** super_pointer = &point;
		*super_pointer = &binder;
 		//std::cout << point << " " << *point << " " << **point;
		for (size_t i = 0; i < kNodeSize; i++) {
			std::cout << new_arr[i] << " ";
		}
		std::cout << '\n';
		std::cout << pointer << " " << *pointer << " ";
	}
	T& ElemByIndex(size_t index) const {
		size_t current_bucket = shift_arr_ + (index + shift_) / kNodeSize;
		size_t current_index = (index + shift_) % kNodeSize;
		return data_[current_bucket][current_index];
	}
	void MemmoryClear() const {
		size_t arr_count = capasity_ / kNodeSize;
		for (size_t i = 0; i < size_; i++) {
			(&ElemByIndex(i))->~T();
		}
		for (size_t i = shift_arr_; i < arr_count; i++) {
			delete[] reinterpret_cast<int8_t*>(data_[i]);
		}
		delete[] data_;
	}
	void Reserve(size_t new_capasity, bool front = false) {
		T** new_data = new T*[new_capasity](nullptr);
		if (front) {
			shift_arr_ = capasity_/kNodeSize;
		}
		for (size_t i = 0; i < capasity_/kNodeSize; i++) {
			new_data[shift_arr_ + i] = data_[i];
			int8_t* pp = reinterpret_cast<int8_t*>(new_data[shift_arr_ + i]);
			pp += kNodeSize * sizeof(T);
			T*** pointer = reinterpret_cast<T***>(pp);
			T**** super_pointer = &pointer;
			//T** pointer = reinterpret_cast<T**>(new_data[shift_arr_ + i][kNodeSize]);
			*super_pointer = &(new_data[shift_arr_ + i]);
		}
		capasity_ = new_capasity;
		delete[] data_;
		data_ = new_data;
	}


	static const size_t kNodeSize = 5;
	size_t size_ = 0;
	size_t shift_arr_ = 0;
	size_t shift_ = 2;
	size_t capasity_ = 0;
	T** data_;
};

template <typename T>
template <bool IsConst>
class Deque<T>::Iterator {
public:	
	using value_type = std::conditional_t<IsConst, const T, T>;
	using pointer = value_type*;
	using bucket_pointer = value_type**;
	using reference = value_type&;
	using difference_type = std::ptrdiff_t;
	using iterator_category = std::random_access_iterator_tag;
	using iterator_concept = std::random_access_iterator_tag;

	Iterator(int64_t in_bucket_index, pointer iter) :
		in_bucket_index_(in_bucket_index), iter_(iter) {}

	iterator& operator++ () {
		++in_bucket_index_;
		if (in_bucket_index_ >= kNodeSize) {
			in_bucket_index_ = 0;
			int8_t* point = reinterpret_cast<int8_t*>(iter_);
			point += sizeof(T);
			bucket_pointer pointer = reinterpret_cast<T***>(point);
			++pointer;
			iter_ = (*(*pointer));
		}
		else {
			++iter_;
		}
		
		return *this;
	}
	iterator operator++ (int) {
		iterator iter_copy = *this;
		++in_bucket_index_;
		if (in_bucket_index_ >= kNodeSize) {
			in_bucket_index_ = 0;
			bucket_pointer point = reinterpret_cast<T**>(iter_);
			point += sizeof(T);
			bucket_pointer pointer = reinterpret_cast<T**>(point);
			iter_ = &((*pointer)[in_bucket_index_]);
		}
		return iter_copy;
	}
	iterator& operator-- (){
		--in_bucket_index_;
		if (in_bucket_index_ < 0) {
			in_bucket_index_ = kNodeSize - 1;
			bucket_pointer point = reinterpret_cast<T**>(iter_[kNodeSize]);
			--point;
			iter_ = (*point)[in_bucket_index_];
		}
		return *this;
	}
	iterator operator-- (int) {
		iterator iter_copy = *this;
		--in_bucket_index_;
		if (in_bucket_index_ < 0) {
			in_bucket_index_ = kNodeSize - 1;
			bucket_pointer point = reinterpret_cast<T**>(iter_[kNodeSize]);
			--point;
			iter_ = (*point)[in_bucket_index_];
		}
		return iter_copy;
	}
	
	iterator& operator+=(int64_t value) {
		bucket_pointer point = reinterpret_cast<T**>(iter_[kNodeSize - in_bucket_index_]);
		in_bucket_index_ += value;
		int64_t bucket_shift = in_bucket_index_ / kNodeSize;
		in_bucket_index_ %= kNodeSize;
		if (in_bucket_index_ < 0) {
			in_bucket_index_ = kNodeSize - in_bucket_index_;
			--bucket_shift;
		}
		point += bucket_shift;
		iter_ = &((*point)[in_bucket_index_]);
		return *this;
	}
	iterator& operator-=(int64_t value) {
		bucket_pointer point = reinterpret_cast<T**>(iter_[kNodeSize - in_bucket_index_]);
		in_bucket_index_ -= value;
		int64_t bucket_shift = in_bucket_index_ / kNodeSize;
		in_bucket_index_ %= kNodeSize;
		if (in_bucket_index_ < 0) {
			in_bucket_index_ = kNodeSize - in_bucket_index_;
			--bucket_shift;
		}
		point += bucket_shift;
		iter_ = (*point)[in_bucket_index_];
		return *this;
	}

	difference_type operator-(const Iterator& other) const {
		int64_t ans = in_bucket_index_ - other.in_bucket_index_;
		bucket_pointer point1 = reinterpret_cast<T**>(iter_[kNodeSize - in_bucket_index_]);
		bucket_pointer point2 = reinterpret_cast<T**>(other.iter_[kNodeSize - other.in_bucket_index_]);
		ans += (point1 - point2) * kNodeSize;
	}

	const reference operator*() const {
		return *iter_;
	}
	reference operator*() {
		return *iter_;
	}

	pointer operator->() {
		return iter_;
	}
	const pointer operator->() const {
		return iter_;
	}

	bool operator==(const Iterator& other) const {
		return iter_ == other.iter_;
	}

	std::strong_ordering operator<=>(Iterator& other) {
		bucket_pointer point1 = reinterpret_cast<T**>(iter_[kNodeSize - in_bucket_index_]);
		bucket_pointer point2 = reinterpret_cast<T**>(other.iter_[kNodeSize - other.in_bucket_index_]);
		if (point1 < point2 || point1 == point2 && iter_ < other.iter_) {
			return std::strong_ordering::less;
		}
		if (point1 > point2 || point1 == point2 && iter_ > other.iter_) {
			return std::strong_ordering::greater;
		}
		return std::strong_ordering::equal;
	}


private:
	int64_t in_bucket_index_;
	pointer iter_;
};





int main()
{
  Deque<int> dek;
  auto it = dek.begin();
  dek.push_back(1);
  dek.push_back(2);
  ++it;
  dek.push_back(3);
  dek.push_back(4);
  ++it;
  ++it;
  
  
  dek.erase(it);
  for (size_t i = 0; i < 7; i++) {
	std::cout << dek.at(i) << " ";
  }
}
