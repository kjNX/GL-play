#include "Generate.hpp"

#include <cmath>

Vec2f Generate::normalizeCoords(const Vec2f& vec2, const int& width, const int& height)
{ return {2 * static_cast<float>(vec2.x) / width, 2 * static_cast<float>(vec2.y) / height}; }

Vec2f* Generate::circle(const int& posX, const int& posY,
    const float& radius, const int& segments,
    const int& width, const int& height) {
    Vec2f* temp{new Vec2f[segments]}; // x and y
    int i{0};
    for(float angle{0.f}; angle < 2 * M_PI && i < segments; ++i, angle += 2 * M_PI / segments)
        temp[i] = normalizeCoords(
            {sinf(angle) * radius + posX, cosf(angle) * radius + posY},
            width, height
            );
    return temp;
}

Vec2f* Generate::circleSaw(const int& posX, const int& posY,
    const float& innerRadius, const float& outerRadius, const int& segments,
    const int& width, const int& height) {
    Vec2f* innerCircle{circle(posX, posY, innerRadius, segments, width, height)};
    Vec2f* outerCircle{circle(posX, posY, outerRadius, segments, width, height)};
    for(int i{0}; i < segments; i += 2) outerCircle[i] = innerCircle[i];
    delete[] innerCircle;
    return outerCircle;
}

Vec2f* Generate::circleLinearGear(const int& posX, const int& posY,
    const float& innerRadius, const float& outerRadius, const int& segments,
    const int& width, const int& height) {
    Vec2f* innerCircle{circle(posX, posY, innerRadius, segments, width, height)};
    Vec2f* outerCircle{circle(posX, posY, outerRadius, segments, width, height)};

    Vec2f* temp{new Vec2f[segments * 2]};
    bool second{false};
    for(int i{0}; i < segments; ++i, second = !second) {
        temp[i * 2 + second] = outerCircle[i];
        temp[i * 2 + !second] = innerCircle[i];
    }
    delete[] innerCircle;
    delete[] outerCircle;
    return temp;
}

int* Generate::linear(const int& size) {
    int* temp{new int[size]};
    for(int i{0}; i < size; ++i) temp[i] = 0;
    return temp;
}

int* Generate::closedLine(const int& size) {
    int* temp{new int[size + 1]};
    temp[size] = 0;
    for(int i{0}; i < size; ++i) temp[i] = i;
    return temp;
}

int* Generate::fill(const int& size) {
    const int sets{size - 2};
    int* temp{new int[3 * sets]};
    int step{1};
    int curr{0};
    for(int i{0}; i < sets; ++i) {
        if(curr + step >= size) {
            step <<= 1;
            curr = 0;
        } else {

        }
        temp[i * 3] = curr;
        curr += step;
        temp[i * 3 + 1] = curr;
        curr += step;
        temp[i * 3 + 2] = curr;
    }

    return temp;
}
