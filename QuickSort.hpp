#pragma once
template<typename T, typename Compare>
void insertion_sort(T* first, T* last, Compare comp) {
    if (first == last) return;
    for (T* i = first + 1; i != last; ++i) {
        T temp = std::move(*i);
        T* j = i;

        while (j > first && comp(temp, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }

        *j = std::move(temp);
    }
}

template<typename T>
void move_swap(T& first, T& second) {
    T Tmp = std::move(first);
    first = std::move(second);
    second = std::move(Tmp);
}

template<typename T, typename Compare>
T* get_median(T* first, T* last, Compare comp) {
    T* middle = first + (last - first - 1) / 2;
    T* end = last - 1;

    if (comp(*first, *middle)) {
        if (comp(*middle, *end)) {
            return middle;
        }
        else if (comp(*first, *end)) {
            return end;
        }
        else {
            return first;
        }
    }
    else {
        if (comp(*first, *end)) {
            return first;
        }
        else if (comp(*middle, *end)) {
            return end;
        }
        else {
            return middle;
        }
    }

    return middle;
}


template<typename T, typename Compare>
T* hoare_partition(T* first, T* last, Compare comp) {
    T* pivot_ptr = get_median(first, last, comp);
    T pivot = *pivot_ptr;
    T* i = first - 1;
    T* j = last;

    while (true) {
        do {
            ++i;
        } while (comp(*i, pivot));

        do {
            --j;
        } while (comp(pivot, *j));

        if (i >= j) {
            return j;
        }
        move_swap(*i, *j);
    }
}

template<typename T, typename Compare>
void sort(T* first, T* last, Compare comp, int threshold = 1) {
    if (first == nullptr || last == nullptr) {
        return;
    }
    while (last - first > threshold) {
        T* p = hoare_partition(first, last, comp);
        T* left_end = p + 1;
        T* right_begin = p + 1;

        size_t left_len = left_end - first;
        size_t right_len = last - right_begin;
        if (left_len < right_len) {
            sort(first, left_end, comp);
            first = right_begin;
        }
        else {
            sort(right_begin, last, comp);
            last = left_end;
        }
    }
    if (last - first > 1) {
        insertion_sort(first, last, comp);
    }
}