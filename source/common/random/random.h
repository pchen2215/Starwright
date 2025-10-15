#ifndef __RANDOM_H
#define __RANDOM_H

#include <random>

namespace rng {

    // Constants
    static constexpr uint64 MAX = UINT64_MAX;

    // Aliases
    using seed_t = uint64;

    /// <summary>
    /// Functor for generating random values.
    /// </summary>
    /// <typeparam name="D">The distribution type of the generator.</typeparam>
    template <typename D>
    class generator {
    public:
        generator() = default;
        generator(seed_t seed): _engine(seed) { }

        /// <summary>
        /// Seeds the random number generator with a value.
        /// </summary>
        /// <param name="seed">The seed value.</param>
        void seed(seed_t seed) { _engine.seed(seed); }

        /// <summary>
        /// Generates a random value.
        /// </summary>
        /// <returns>The random value.</returns>
        auto operator()() { return _distribution(_engine); }

    private:
        D _distribution;
        std::mt19937_64 _engine;
    };

    // Generator for uint64 values in the range [0, rng::MAX]
    extern generator<std::uniform_int_distribution<uint64>> rand;

    // Generator for double values in the range [0.0, 1.0)
    extern generator<std::uniform_real_distribution<double>> randf;

    /// <summary>
    /// Initializes the global random number generators.
    /// </summary>
    /// <param name="seed">The seed value for the random number generators.</param>
    void initialize(seed_t seed);

    /// <summary>
    /// Generates true or false based on a percentage chance.
    /// Uses the shared randf() generator.
    /// </summary>
    /// <param name="c">The percentage chance to return true.</param>
    /// <returns>true or false based on the provided probability.</returns>
    bool chance(double c);

}

#endif
