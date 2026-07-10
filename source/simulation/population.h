#pragma once

namespace sim {

// ================================================================================================
// sim::population_model CLASS DEFINITION

    class population_model {
    public: // ==========================================================================

        static constexpr u32 NUM_COHORTS = 101; // final cohort includes ages >= 100

        std::array<f32, NUM_COHORTS> fertility;
        std::array<f32, NUM_COHORTS> mortality;

        population_model() {
            reset();
        }

        // ==============================================================================

        // Advances model by one week
        void step() {
            _macro.fill(0);
            f64 births = 0;

            births += _micro.back() * fertility.back();
            const u32 last_aged = _micro.back() * (1.0 - mortality.back());

            for (i32 i = NUM_COHORTS - 2; i >= 0; i--) {
                const f64 fert = fertility[i];
                const f64 mort = mortality[i];

                for (i32 j = (i + 1) * 52 - 1; j >= i * 52; j--) {
                    births += _micro[j] * fert;
                    const u32 aged = _micro[j] * (1.0 - mort);

                    _micro[j + 1] = aged;
                    _macro[(j + 1) / 52] += aged;
                }
            }

            _macro[0] += _micro[0] = births;
            _macro.back() = _micro.back() += last_aged;

            _total = 0;
            for (const u32 count: _macro) {
                _total += count;
            }
        }

        // ==============================================================================

        void reset() {
            fertility.fill(0);
            mortality.fill(0);
            _macro.fill(0);
            _micro.fill(0);
            _total = 0;
        }

        void grow(u32 cohort, u32 val);

        void shrink(u32 cohort, u32 val);

        // Scales a cohort's population
        void scale(u32 cohort, f64 val) {
            assert(cohort < NUM_COHORTS && val >= 0);

            _total -= _macro[cohort];
            _macro[cohort] = 0;

            u32 i = cohort * 52;
            const u32 end = std::min<u32>(i + 52, _micro.size());
            while (i < end) {
                _micro[i] *= val;
                _macro[cohort] += _micro[i];
                i++;
            }
            _total += _macro[cohort];
        }

        // ==============================================================================

        void absorb(population_model& src) {
            assert(this != &src);
            if (this == &src) { return; }

            _total += src._total;
            for (u32 i = 0; i < NUM_COHORTS; i++) {
                _macro[i] += src._macro[i];
            }
            for (u32 i = 0; i < src._micro.size(); i++) {
                _micro[i] += src._micro[i];
            }

            src._total = 0;
            src._macro.fill(0);
            src._micro.fill(0);
        }

        void absorb(population_model& src, u32 cohort) {
            assert(cohort < NUM_COHORTS);
            if (this == &src) { return; }

            _total += src._macro[cohort];
            _macro[cohort] += src._macro[cohort];

            u32 i = cohort * 52;
            const u32 end = std::min<u32>(i + 52, _micro.size());
            while (i < end) {
                _micro[i] += src._micro[i];
                src._micro[i] = 0;
                i++;
            }

            src._total -= src._macro[cohort];
            src._macro[cohort] = 0;
        }

        // ==============================================================================

        // Returns total population
        u64 count() const {
            return _total;
        }

        // Returns population in cohort
        u64 count(u32 cohort) const {
            assert(cohort < NUM_COHORTS);
            return _macro[cohort];
        }

        // Returns population in range, exclusive
        u64 count(u32 from, u32 to) const {
            assert(from < to && to < NUM_COHORTS);

            u64 sum = 0;
            while (from < to) {
                sum += _macro[from];
                from++;
            }
            return sum;
        }

    public: // ==========================================================================

        std::array<u32, NUM_COHORTS> _macro;
        std::array<u32, 52 * (NUM_COHORTS - 1) + 1> _micro;
        u64 _total;

    };

}

// ================================================================================================
