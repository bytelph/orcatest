// binary_insertion_sort.cpp
// 二分插入排序（Binary Insertion Sort）
//
// 原理:
//   插入排序的已处理前缀 [0, i) 始终有序。普通插入排序找 arr[i] 的
//   插入位置时从后往前线性扫描；二分插入排序改为在有序前缀上用
//   二分查找（std::upper_bound）定位，把每次定位的比较次数从 O(n)
//   降到 O(log n)。
//
// 复杂度:
//   比较次数: O(n log n)
//   移动次数: O(n²)  —— 整体时间复杂度仍是 O(n²)，但对“比较开销大”
//                       的元素（如长字符串）更友好
//   额外空间: O(1)
// 稳定性: 稳定（用 upper_bound，相等元素不会交换相对次序）
//
// 编译: g++ -std=c++17 -O2 binary_insertion_sort.cpp -o sort_demo

#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <utility>
#include <vector>

// 对 [first, last) 做二分插入排序，要求 RandomIt（随机访问迭代器）。
template <typename RandomIt, typename Compare = std::less<>>
void binary_insertion_sort(RandomIt first, RandomIt last, Compare comp = Compare{}) {
    if (std::distance(first, last) < 2) return;

    for (RandomIt it = std::next(first); it != last; ++it) {
        auto key = std::move(*it);

        // 在有序前缀 [first, it) 中二分查找插入点：
        // upper_bound 返回第一个满足 comp(key, x) 的位置，即“严格大于 key”
        // 的第一个元素。用 upper_bound 而不是 lower_bound，才能保证相等
        // 元素保持在 key 左边，从而保持排序稳定。
        RandomIt pos = std::upper_bound(first, it, key, comp);

        // 把 [pos, it) 整体右移一位，给 key 腾出位置
        std::move_backward(pos, it, std::next(it));
        *pos = std::move(key);
    }
}

void print(const std::vector<int>& v) {
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}

int main() {
    std::vector<int> data{5, 2, 9, 1, 5, 6, 3, 8, 0, 7};
    std::cout << "排序前: ";
    print(data);

    binary_insertion_sort(data.begin(), data.end());

    std::cout << "升序后: ";
    print(data);

    // 传自定义比较器即可降序
    std::vector<int> desc{4, 1, 3, 2};
    binary_insertion_sort(desc.begin(), desc.end(), std::greater<int>{});
    std::cout << "降序后: ";
    print(desc);

    return 0;
}
