#ifndef GLFIRST_GENERATE_HPP
#define GLFIRST_GENERATE_HPP
#include "Vec2.hpp"


class Generate {
private:
    static Vec2f normalizeCoords(const Vec2f& vec2, const Vec2i& screenSpace);
    static float circle(const float& angle);
    static float snail(const float& angle);
    static float flower(const float& angle);
    static float cardioid(const float& angle);
    static float fermat(const float& angle);

public:
    static Vec2f* procedural(const Vec2i& pos, const float& radius,
                             float (*const& generator) (const float&), const int& segments,
                             const Vec2i& screenSpace);

    static Vec2f* circle(const Vec2i& pos, const float& radius,
                         const int& segments,
                         const Vec2i& screenSpace);

    static Vec2f* circleSaw(const Vec2i& pos, const float& innerRadius, const float& outerRadius,
                            const int& segments,
                            const Vec2i& screenSpace);

    static Vec2f* circleLinearGear(const Vec2i& pos, const float& innerRadius, const float& outerRadius,
                                   const int& segments,
                                   const Vec2i& screenSpace);

    static Vec2f* multiRing(const Vec2i& pos, const float& radius,
                            const int& segments, const int& rings,
                            const Vec2i& screenSpace);

    static Vec2f* snail(const Vec2i& pos, const float& radius,
                        const int& segments,
                        const Vec2i& screenSpace);

    static Vec2f* flower(const Vec2i& pos, const float& radius,
        const int& segments,
        const Vec2i& screenSpace);

    static Vec2f* cardioid(const Vec2i& pos, const float& radius,
        const int& segments,
        const Vec2i& screenSpace);

    static Vec2f* fermat(const Vec2i& pos, const float& radius,
        const int& segments,
        const Vec2i& screenSpace);

    static int* linear(const int& size);
    static unsigned* triangulate(const int& size);
};


#endif //GLFIRST_GENERATE_HPP