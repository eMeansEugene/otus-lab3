//
// Created by evgen on 09.06.2026.
//

#ifndef OTUS_LAB3_ALLOCATOR_HPP
#define OTUS_LAB3_ALLOCATOR_HPP
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>

namespace detail {
    template <std::size_t N>
    class MemoryPool {
    public:
        uint8_t* allocate(const std::size_t n_bytes) {
            if (n_bytes > N - used) {
                throw std::bad_alloc();
            }
            auto cur_pos = used;
            used += n_bytes;
            return &data[cur_pos];
        }

    private:
        alignas(std::max_align_t) uint8_t data[N] = {};
        std::size_t used = 0;
    };
} // namespace detail

template <typename T, size_t N>
class Allocator {

public:
    using value_type = T;

    Allocator() : pool(new detail::MemoryPool<N * sizeof(T)>) {}
    Allocator(const Allocator& other) : pool(other.pool) {}
    T* allocate(size_t n) { return reinterpret_cast<T*>(pool->allocate(n * sizeof(T))); }
    void deallocate(T*, size_t ) {}
    bool operator==(const Allocator<T, N>& other) const { return pool == other.pool; }
    bool operator!=(const Allocator<T, N>& other) const { return pool != other.pool; }
    template <typename U>
    struct rebind {
        using other = Allocator<U, N>;
    };
private:
    std::shared_ptr<detail::MemoryPool<N * sizeof(T)>> pool;
};
#endif // OTUS_LAB3_ALLOCATOR_HPP
