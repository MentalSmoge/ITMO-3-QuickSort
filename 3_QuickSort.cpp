#include <iostream>
#include "QuickSort.hpp"
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <windows.h>
#include <vector>

void generate_random_array(int* arr, int size, int minVal = 1, int maxVal = 10000)
{
    std::srand((unsigned)std::time(nullptr));
    for (int i = 0; i < size; i++) {
        arr[i] = minVal + std::rand() % (maxVal - minVal + 1);
    }
}

template<typename T>
T median3(T a, T b, T c) {
    if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
    if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
    return c;
}

template<typename T>
std::vector<T> elementwise_median3(const std::vector<T>& A,
    const std::vector<T>& B,
    const std::vector<T>& C)
{
    std::vector<T> M;
    M.reserve(A.size());
    for (size_t i = 0; i < A.size(); ++i) {
        M.push_back(median3(A[i], B[i], C[i]));
    }
    return M;
}

template<typename T>
void print_array(T* first, int length) {
    for (size_t i = 0; i < length; i++)
    {
        std::cout << *(first + i) << " ";
    }
    std::cout << "\n";
}
template<typename T, typename Compare>
long long measure_time(T* first, T* last, Compare comp, bool quicksort, bool hybrid = false) {
    LARGE_INTEGER start, end, freq;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);
    if (quicksort) {
        sort(first, last, comp);
    }
    else if (hybrid) {
        sort(first, last, comp, 90);
    }
    else {
        insertion_sort(first, last, comp);
    }

    QueryPerformanceCounter(&end);

    return (end.QuadPart - start.QuadPart) * 10000000LL / freq.QuadPart;
}

void save_to_CSV(const std::vector<size_t>& sizes,
    const std::vector<long long>& timesQuick,
    const std::vector<long long>& timesInsertion,
    const std::vector<long long>& timesHybrid)
{
    std::ofstream file("results.csv");
    file << "Size,QuickSort,InsertionSort,HybridSort\n";

    for (size_t i = 0; i < sizes.size()-1; i++) {
        file << sizes[i] << "," << timesQuick[i] << "," << timesInsertion[i] << "," << timesHybrid[i] << "\n";
    }

    file.close();
}
int main()
{   
    const int size = 150;
    //int a[size] = { 15, 28, 93, 3, 53, 95, 44, 6, 22, 29, 54, 7, 62, 79, 59, 80, 43, 5, 6, 58 };
    int a[size];
    generate_random_array(a, size);

    print_array<int>(a, size);
    std::vector<size_t> sizes(size);
    for (size_t i = 0; i < size; i++)
    {
        sizes[i] = (i + 1);
    }
    std::vector<long long> timesQuick;
    std::vector<long long> timesInsertion;
    std::vector<long long> timesHybrid;
    std::vector<long long> timesQuick1;
    std::vector<long long> timesInsertion1;
    std::vector<long long> timesHybrid1;
    std::vector<long long> timesQuick2;
    std::vector<long long> timesInsertion2;
    std::vector<long long> timesHybrid2;
    for (size_t i = 1; i < size; i++)
    {
        int test[size];
        std::copy(a, a + i, test);
        timesQuick.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, true));
        std::copy(a, a + i, test);
        timesInsertion.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, false));
        std::copy(a, a + i, test);
        timesHybrid.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, false, true));
    }
    for (size_t i = 1; i < size; i++)
    {
        int test[size];
        std::copy(a, a + i, test);
        timesQuick1.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, true));
        std::copy(a, a + i, test);
        timesInsertion1.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, false));
        std::copy(a, a + i, test);
        timesHybrid1.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, false, true));
        //print_array<int>(test, i);
        //std::cout << measure_time(test, test + i, [](int a, int b) { return a < b; }, false) << "\n";
    }
    for (size_t i = 1; i < size; i++)
    {
        int test[size];
        std::copy(a, a + i, test);
        timesQuick2.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, true));
        std::copy(a, a + i, test);
        timesInsertion2.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, false));
        std::copy(a, a + i, test);
        timesHybrid2.push_back(measure_time(test, test + i, [](int a, int b) { return a < b; }, false, true));
        //print_array<int>(test, i);
        //std::cout << measure_time(test, test + i, [](int a, int b) { return a < b; }, false) << "\n";
    }
    save_to_CSV(sizes, elementwise_median3(timesQuick, timesQuick1, timesQuick2),
        elementwise_median3(timesInsertion, timesInsertion1, timesInsertion2),
        elementwise_median3(timesHybrid, timesHybrid1, timesHybrid2)
    );
    /*for (size_t i = 1; i < size; i++)
    {
        int test[size];
        std::copy(a, a + i, test);
        timesQuick[i-1] = min(measure_time(test, test + i, [](int a, int b) { return a < b; }, true),
            timesQuick[i-1]);
        std::copy(a, a + i, test);
        timesInsertion[i-1] = min(measure_time(test, test + i, [](int a, int b) { return a < b; }, false),
            timesInsertion[i-1]);
    }
    for (size_t i = 1; i < size; i++)
    {
        int test[size];
        std::copy(a, a + i, test);
        timesQuick[i-1] = min(measure_time(test, test + i, [](int a, int b) { return a < b; }, true),
            timesQuick[i-1]);
        std::copy(a, a + i, test);
        timesInsertion[i-1] = min(measure_time(test, test + i, [](int a, int b) { return a < b; }, false),
            timesInsertion[i-1]);
    }*/
    save_to_CSV(sizes, timesQuick, timesInsertion, timesHybrid);
    /*sort(a, a + size, [](int a, int b) { return a < b; });
    print_array<int>(a, size);*/
}

