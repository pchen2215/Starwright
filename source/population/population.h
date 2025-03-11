#ifndef POPULATION_H
#define POPULATION_H

#define MAX_AGE 150

class Population {
public:
    /**
     * @brief Default constructor.
     *
     * Constructs a null population.
     */
    Population();

    // @brief Converts population distribution to its next iteration.
    void iterate();

    // @brief Getter for total population size.
    uint64_t size() const;
    // @brief Getter for population size of given age.
    uint64_t size(size_t age) const;
    // @brief Adds the given amount of people to the given age.
    void add(size_t age, uint64_t amount);
    // @brief Removes the given amount of people from the given age.
    void remove(size_t age, uint64_t amount);

    // @brief Setter for fertility of the given age.
    void set_fertility(size_t age, float fertility);
    // @brief Setter for survival rate of the given age.
    void set_survival_rate(size_t age, float survival_rate);
private:
    struct AgeClass {
        AgeClass(uint64_t size = 0, float fertility = 0.0f, float survival_rate = 0.0f);
        uint64_t size;
        float fertility;
        float survival_rate;
    };
    uint64_t m_total_size;
    std::array<AgeClass, MAX_AGE + 1> m_population;
};

#endif
