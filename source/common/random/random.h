#ifndef __RANDOM_H
#define __RANDOM_H

// External headers
#include <random>

namespace random {

    static constexpr uint64 MAX = UINT64_MAX; // max int value that can be generated

    /// <summary>
    /// rng::engine is a random number generation engine providing an interface
    /// for generating a pseudorandom sequence of values as integers or doubles.
    /// It is guaranteed to output the same sequence of values for any given seed.
    /// </summary>
    class engine {
    public:
        engine() = default;
        engine(uint64 seed): _engine(seed) { }

        // Delete copy constructor
        engine(const engine& other) = delete;
        engine(engine&& other) = delete;

        /// <summary>
        /// Reseeds the random number generation engine.
        /// </summary>
        /// <param name="seed">The seed to use.</param>
        void seed(uint64 seed) { _engine.seed(seed); }

        /// <summary>
        /// Retrieves the underlying Mersenne Twister engine.
        /// </summary>
        /// <returns>The underlying Mersenne Twister engine.</returns>
        std::mt19937_64& base() { return _engine; }

        /// <summary>
        /// Generates the next value in the pseudorandom sequence as an int.
        /// </summary>
        /// <returns>A random uint64 value in the range [0, rng::MAX]</returns>
        uint64 rand() { return _dist(_engine); }

        /// <summary>
        /// Generates the next value in the pseudorandom sequence as an int.
        /// </summary>
        /// <returns>A random uint64 value in the range [0, max]</returns>
        uint64 rand(uint64 max) {
            std::uniform_int_distribution<uint64> dist(0, max);
            return dist(_engine);
        }

        /// <summary>
        /// Generates the next value in the pseudorandom sequence as a double.
        /// </summary>
        /// <returns>A random double value in the range [0.0, 1.0)</returns>
        double randf() { return _distf(_engine); }

        // Delete assignment operator
        engine& operator=(const engine& other) = delete;
        engine& operator=(engine&& other) = delete;

    private:
        std::mt19937_64 _engine;
        std::uniform_int_distribution<uint64> _dist;
        std::uniform_real_distribution<double> _distf;
    };

    /// <summary>
    /// Generates true or false based on a given probability.
    /// </summary>
    /// <param name="c">The percentage chance to return true.</param>
    /// <returns>true or false based on the provided probability.</returns>
    bool chance(double c);

    /// <summary>
    /// Generates true or false based on a given probability
    /// using a provided random number generation engine.
    /// </summary>
    /// <param name="c">The percentage chance to return true.</param>
    /// <param name="e">The engine to use.</param>
    /// <returns>true or false based on the provided probability.</returns>
    bool chance(double c, engine& e);

    /// <summary>
    /// Shuffles the order of elements in a container in a given range.
    /// </summary>
    /// <param name="begin">The start of the range.</param>
    /// <param name="end">The end of the range.</param>
    template <typename It>
    void shuffle(It begin, It end) {
        static engine rng(std::time(nullptr));
        std::shuffle(begin, end, rng.base());
    }

    /// <summary>
    /// Shuffles the order of elements in a container in a given range
    /// using a provided random number generation engine.
    /// </summary>
    /// <param name="begin">The start of the range.</param>
    /// <param name="end">The end of the range.</param>
    /// <param name="e">The engine to use.</param>
    template <typename It>
    void shuffle(It begin, It end, engine& e) {
        static engine rng(std::time(nullptr));
        std::shuffle(begin, end, e.base());
    }

}

#endif
