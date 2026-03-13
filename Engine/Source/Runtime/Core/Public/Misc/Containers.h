#pragma once

#include <vector>
#include <list>
#include <set>
#include <map>
#include <unordered_set>
#include <unordered_map>
#include <array>
#include <queue>

template <typename T>
using TArray = std::vector<T>;

template <typename T>
using TDoubleLinkedList = std::list<T>;

template <typename T>
using TSet = std::unordered_set<T>;

template <typename K, typename V>
using TMap = std::unordered_map<K, V>;

template <typename T1, typename T2>
using TPair = std::pair<T1, T2>;

template <typename T, size_t N>
using TStaticArray = std::array<T, N>;

template <typename T>
using TQueue = std::queue<T>;
