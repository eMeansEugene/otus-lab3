#include "allocator.hpp"
#include "my_list.hpp"
#include <iostream>
#include <map>

unsigned long long factorial(const int n) {
    return n == 0 ? 1 : n * factorial(n - 1);
}
constexpr size_t NUM_OF_ELEMENTS = 10;
int main() {

    // classic
    std::map <int, int> map_classic;
    for (size_t i = 0; i < NUM_OF_ELEMENTS; i++) {
        map_classic[i] = factorial(i);
    }

    // map with my allocator
    std::map<int, int, std::less<int>, Allocator<int, NUM_OF_ELEMENTS>> map_new_alloc;
    for (size_t i = 0; i < NUM_OF_ELEMENTS; i++) {
        map_new_alloc[i] = factorial(i);
    }

    // show data
    for (auto [fst, snd] : map_new_alloc) {
        std::cout << fst << " " << snd << '\n';
    }
    std::cout << '\n';

    // my list with standard allocator
    MyList<int> my_list;
    for (size_t i = 0; i < NUM_OF_ELEMENTS; i++) {
        my_list.push_back(i);
    }

    // my list with classic allocator
    MyList<int, Allocator<int, NUM_OF_ELEMENTS>> my_list_alloc;
    for (size_t i = 0; i < NUM_OF_ELEMENTS; i++) {
        my_list_alloc.push_back(i);
    }

    for (auto &el : my_list_alloc) {
        std::cout << el << '\n';
    }
    return 0;
}
