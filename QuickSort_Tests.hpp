#pragma once
#include <gtest/gtest.h>
#include "QuickSort.hpp"
#include <vector>
#include <algorithm>
#include <random>
#include <limits>
#include <string>
#include <array>
#include "DynamicArray.hpp"

template<typename Container>
bool is_sorted(const Container& arr) {
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < arr[i - 1]) return false;
    }
    return true;
}

#pragma region TrivialType
TEST(QuickSortTest, SingleElement) {
    int arr[] = { 42 };
    sort(arr, arr + 1, std::less<int>());
    EXPECT_EQ(arr[0], 42);
}


TEST(QuickSortTest, LargeRandomTest) {
    const int size = 10000;
    DynamicArray<int> arr(size);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(-1000000, 1000000);

    for (int i = 0; i < size; ++i) {
        arr.insert(dis(gen));
    }

    sort(arr.begin(), arr.end(), std::less<int>());

    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, MixedPositiveNegativeNumbers) {
    std::vector<int> arr = { -5, 10, -3, 8, -1, 0, 7, -2, 4, -6 };
    sort(arr.data(), arr.data() + arr.size(), std::less<int>());
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, EdgeCasesInt) {
    std::vector<int> arr = {
        INT_MIN,
        -100,
        0,
        100,
        INT_MAX
    };

    std::shuffle(arr.begin(), arr.end(), std::mt19937{ std::random_device{}() });
    sort(arr.data(), arr.data() + arr.size(), std::less<int>());
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, FloatNumbers) {
    std::vector<float> arr = { 3.14f, 2.71f, 1.41f, 1.62f, 0.0f, -1.0f, -2.5f, 100.0f };
    sort(arr.data(), arr.data() + arr.size(), std::less<float>());
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, DoubleNumbers) {
    std::vector<double> arr = { 3.1415926535, 2.7182818284, 1.4142135623, 1.6180339887 };
    sort(arr.data(), arr.data() + arr.size(), std::less<double>());
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, CharArray) {
    std::vector<char> arr = { 'z', 'a', 'm', 'b', 'c', 'x', 'y', 'd', 'e', 'f' };
    sort(arr.data(), arr.data() + arr.size(), std::less<char>());
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, ThresholdBoundary) {
    std::vector<int> arr = { 5, 3, 1, 4, 2, 1, 7, 9, 23, 10, 8, 4, 2, 90 };

    sort(arr.data(), arr.data() + arr.size(), std::less<int>(), arr.size());
    EXPECT_TRUE(is_sorted(arr));

    std::shuffle(arr.begin(), arr.end(), std::mt19937{ std::random_device{}() });
    sort(arr.data(), arr.data() + arr.size(), std::less<int>(), 1);
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, DescendingOrder) {
    std::vector<int> arr = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    sort(arr.data(), arr.data() + arr.size(), std::greater<int>());

    for (size_t i = 1; i < arr.size(); ++i) {
        EXPECT_GE(arr[i - 1], arr[i]);
    }
}
#pragma endregion
#pragma region NonTrivialType

TEST(QuickSortTest, StringArray) {
    std::vector<std::string> arr = { "banana", "apple", "cherry", "date", "fig", "grape" };
    sort(arr.data(), arr.data() + arr.size(), std::less<std::string>());
    EXPECT_TRUE(is_sorted(arr));
}

struct Enemy {
    std::string name;
    int hp;
    double damage;

    bool operator<(const Enemy& other) const {
        return name < other.name;
    }

    bool operator==(const Enemy& other) const {
        return name == other.name && hp == other.hp && damage == other.damage;
    }
};


TEST(QuickSortTest, CustomStruct) {
    std::vector<Enemy> enemies = {
        {"Big Meany", 99999, 99999.9999},
        {"Small Meany", 25, 32.42},
        {"Big Meaty", 35, 123.74},
        {"Zombie", 2, 123.13},
        {"Skeleton", 1, 1.0}
    };

    sort(enemies.data(), enemies.data() + enemies.size(), [](const Enemy& a, const Enemy& b) { return a < b; });
    EXPECT_TRUE(is_sorted(enemies));
}

TEST(QuickSortTest, CustomComparator) {
    DynamicArray<Enemy> enemies;
    enemies.insert({ "Big Meany", 99999, 99999.9999 });
    enemies.insert({ "Small Meany", 25, 32.42 });
    enemies.insert({ "Big Meaty", 35, 123.74 });
    enemies.insert({ "Zombie", 2, 123.13 });
    enemies.insert({ "Skeleton", 1, 1.0 });

    auto hp_comp = [](const Enemy& a, const Enemy& b) { return a.hp < b.hp; };
    sort(enemies.begin(), enemies.end(), hp_comp);

    for (size_t i = 1; i < enemies.size(); ++i) {
        EXPECT_LE(enemies[i - 1].hp, enemies[i].hp);
    }

    auto dmg_comp = [](const Enemy& a, const Enemy& b) { return a.damage < b.damage; };
    sort(enemies.begin(), enemies.end(), dmg_comp);

    for (size_t i = 1; i < enemies.size(); ++i) {
        EXPECT_LE(enemies[i - 1].damage, enemies[i].damage);
    }
}
#pragma endregion
#pragma region OtherFunctions
TEST(QuickSortTest, InsertionSortStandalone) {
    std::vector<int> arr = { 5, 3, 1, 4, 2 };
    insertion_sort(arr.data(), arr.data() + arr.size(), std::less<int>());
    EXPECT_TRUE(is_sorted(arr));
}

TEST(QuickSortTest, MedianOfThree) {
    int arr[] = { 3, 1, 2 };
    auto* median = get_median(arr, arr + 3, std::less<int>());
    EXPECT_EQ(*median, 2);

    int arr2[] = { 1, 2, 3 };
    median = get_median(arr2, arr2 + 3, std::less<int>());
    EXPECT_EQ(*median, 2);

    int arr3[] = { 2, 3, 1 };
    median = get_median(arr3, arr3 + 3, std::less<int>());
    EXPECT_EQ(*median, 2);
}
#pragma endregion
