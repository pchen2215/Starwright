#ifndef GALAXY_GENERATION_INFO_H
#define GALAXY_GENERATION_INFO_H

enum Spin {
    CLOCKWISE, COUNTERCLOCKWISE
};

struct GalaxyGenerationInfo {
public:
    // General settings
    int num_stars;
    int num_arms;
    Spin spin;
    float spinal_star_ratio;
    long double radius;
    long double random_offset;
    long double core_density;
    long double arm_separation_distance;
    long double arm_random_offset;
    long double rotation;
private:

};

// ================================================================================================
// Galaxy generation presets

const extern GalaxyGenerationInfo GALAXY_GENERATION_PRESET_1;

// ================================================================================================

#endif
