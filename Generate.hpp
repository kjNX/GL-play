#ifndef GLFIRST_GENERATE_HPP
#define GLFIRST_GENERATE_HPP
#include "Vec2.hpp"


class Generate {
private:
    static Vec2f normalizeCoords(const Vec2f& vec2, const int& width, const int& height);

public:
    static Vec2f* circle(const int& posX, const int& posY,
        const float& radius, const int& segments,
        const int& width, const int& height);

    static Vec2f* circleSaw(const int& posX, const int& posY,
        const float& innerRadius, const float& outerRadius, const int& segments,
        const int& width, const int& height);

    static Vec2f* circleLinearGear(const int& posX, const int& posY,
        const float& innerRadius, const float& outerRadius, const int& segments,
        const int& width, const int& height);

    static int* linear(const int& size);
    static int* closedLine(const int& size);
    static int* fill(const int& size);
};


#endif //GLFIRST_GENERATE_HPP