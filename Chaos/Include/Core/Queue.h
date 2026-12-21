#ifndef CHAOS_QUEUE_H
#define CHAOS_QUEUE_H

#include <cstdint>

namespace chaos::core {

    // A static queue with specific length.
    template <typename T>
    class Queue {
    private:
        uint16_t _front;
        uint16_t _back;
        T _queue[];

    public:
        /**
         * @brief Initialize a static queue by specific length.
         * @param length length of the queue.
         */
        Queue(uint32_t length);
        ~Queue();

        void push_back(T value);
        void pop_front();
    };

} // namespace chaos::core

#endif

// namespace chaos::test {

//     void test()
//     {
//         core::Queue<int> queue(32);
//     }

// } // namespace chaos::test