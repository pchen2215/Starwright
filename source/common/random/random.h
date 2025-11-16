#ifndef __RANDOM_H
#define __RANDOM_H

// External headers
#include <random>

namespace rng {

    // Constants
    static constexpr uint64 MAX = UINT64_MAX;

    // Aliases
    using seed_t = uint64;
    using engine_t = std::mt19937_64;

    /// <summary>
    /// Seeds the shared Mersenne Twister engine used by the provided
    /// global generators.
    /// </summary>
    /// <param name="seed">The seed value for the shared engine.</param>
    void initialize(seed_t seed = engine_t::default_seed);

    /// <summary>
    /// Generates true or false based on a percentage chance.
    /// Uses the shared randf() generator.
    /// </summary>
    /// <param name="c">The percentage chance to return true.</param>
    /// <returns>true or false based on the provided probability.</returns>
    bool chance(double c);

    /// <summary>
    /// Retrieves the shared Mersenne Twister engine.
    /// </summary>
    /// <returns>The engine.</returns>
    engine_t& get_engine();
    
    /// <summary>
    /// Functor for generating random values.
    /// </summary>
    /// <typeparam name="Distribution">The distribution used by the generator.</typeparam>
    template <typename Distribution>
    class generator {
    public:
        generator(bool shared) { _engine = shared ? &get_engine() : new engine_t; }
        generator(const generator& other): _distribution(other._distribution) {
            _engine = other.is_shared() ? &get_engine() : new engine_t(*other._engine);
        }
        generator(generator&& other): _distribution(std::move(other._distribution)),
                                      _engine(other._engine) { other._engine = nullptr; }
        ~generator() { if (!is_shared()) { delete _engine; } }

        /// <summary>
        /// Seeds the underlying Mersenne Twister engine.
        /// If called on a shared generator, the shared engine will be reseeded.
        /// </summary>
        /// <param name="seed">The seed value.</param>
        void seed(seed_t seed) { assert(_engine != nullptr); _engine->seed(seed); }

        // Operators
        auto operator()() { return _distribution(*_engine); }
        generator& operator=(const generator& other) {
            if (this == &other) { return *this; }
            _distribution = other._distribution;
            if (!is_shared()) { delete _engine; }
            _engine = other.is_shared() ? &get_engine() : new engine_t(*other._engine);
            return *this;
        }
        generator& operator=(generator&& other) {
            if (this == &other) { return *this; }
            _distribution = std::move(other._distribution);
            if (!is_shared()) { delete _engine; }
            _engine = other._engine;
            other._engine = nullptr;
            return *this;
        }

    private:
        Distribution _distribution;
        engine_t* _engine;

        /// <summary>
        /// Checks if the underlying engine is the shared engine.
        /// </summary>
        /// <returns>true if the underlying engine is the shared engine,
        /// else false.</returns>
        bool is_shared() const { return _engine == &get_engine(); }
    };

    // Shared generator for uint64 values in the range [0, rng::MAX]
    extern generator<std::uniform_int_distribution<uint64>> rand;

    // Shared generator for double values in the range [0.0, 1.0)
    extern generator<std::uniform_real_distribution<double>> randf;

}

#endif
