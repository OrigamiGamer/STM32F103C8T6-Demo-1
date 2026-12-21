#ifndef CHAOS_ENGINE_H
#define CHAOS_ENGINE_H

namespace chaos::core {

    class Engine {
    private:
        bool _terminated = false;

    public:
        Engine();

        ~Engine() = default;

        void start();

        void terminate();
    };

} // namespace chaos::core

#endif // CHAOS_ENGINE_H