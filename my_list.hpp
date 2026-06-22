//
// Created by evgen on 09.06.2026.
//

#ifndef OTUS_LAB3_MY_LIST_HPP
#define OTUS_LAB3_MY_LIST_HPP
namespace detail {
    template <typename T>
    struct Node {
        T value;
        Node* next;
        Node(const T& value) : value(value), next(nullptr) {}
    };
} // namespace detail
template <typename T, typename Allocator = std::allocator<T>>
class MyList {
public:
    void push_back(const T& value) {
        auto ptr = std::allocator_traits<NodeAllocator>::allocate(alloc, 1);
        std::allocator_traits<NodeAllocator>::construct(alloc, ptr, value);
        if (head == nullptr) {
            head = ptr;
        } else {
            tail->next = ptr;
        }
        tail = ptr;
        size_of_list++;
    }
    size_t size() const { return size_of_list; }
    bool empty() const { return size_of_list == 0; }


    struct Iterator {
    public:
        explicit Iterator(detail::Node<T>* node) : base(node) {}
        const T& operator*() const { return base->value; }
        Iterator& operator++() {
            base = base->next;
            return *this;
        }
        bool operator!=(const Iterator& other) const { return base != other.base; }

    private:
        detail::Node<T>* base = nullptr;
    };



    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }

private:
    using NodeAllocator = typename std::allocator_traits<Allocator>::template rebind_alloc<detail::Node<T>>;
    NodeAllocator alloc;
    detail::Node<T>* head = nullptr;
    detail::Node<T>* tail = nullptr;
    size_t size_of_list = 0;
};

#endif // OTUS_LAB3_MY_LIST_HPP
