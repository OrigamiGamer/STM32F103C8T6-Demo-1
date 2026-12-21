#include "Core/Queue.h"

namespace chaos::core {

    template <typename T>
    Queue<T>::Queue(uint32_t length)
    {
        if (length > 0)
        {
            _queue = new T[length]();
        }
    }

    template <typename T>
    Queue<T>::~Queue()
    {
        delete[] _queue;
    }

    template <typename T>
    void Queue<T>::push_back(T value)
    {
    }

    template <typename T>
    void Queue<T>::pop_front()
    {
    }

} // namespace chaos::core
