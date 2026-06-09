//
// Created by evgen on 09.06.2026.
//

#ifndef OTUS_LAB3_ALLOCATOR_HPP
#define OTUS_LAB3_ALLOCATOR_HPP
#include <cstddef>
#include <cstdint>

namespace details {
    template <std::size_t N>
    class MemoryPool {
    public:
        uint8_t* allocate(std::size_t n_bytes) {
            if (n_bytes > N - used) {
                std::throw ;
            }
        }
    private:
        alignas(std::max_align_t)  uint8_t data[N] = {0};
        std::size_t used = 0;

    };
}
#endif //OTUS_LAB3_ALLOCATOR_HPP
