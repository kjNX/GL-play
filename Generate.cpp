#include "Generate.hpp"

#include <cmath>

Vec2f Generate::normalizeCoords(const Vec2f& vec2, const Vec2i& screenSpace)
{ return {2 * static_cast<float>(vec2.x) / screenSpace.x, 2 * static_cast<float>(vec2.y) / screenSpace.y}; }

float Generate::circle([[maybe_unused]] const float& angle) { return 1; }
float Generate::snail(const float& angle) { return 2 + 4 * std::sinf(angle); }
float Generate::flower(const float& angle) { return 3 * std::cosf(2 * angle); }
float Generate::cardioid(const float& angle) { return 3 - 3 * std::sinf(angle); }
float Generate::fermat(const float& angle) { return std::sqrtf(angle); }

Vec2f* Generate::procedural(const Vec2i& pos, const float& radius,
    float (*const& generator) (const float&), const int& segments,
    const Vec2i& screenSpace) {
    Vec2f* temp{new Vec2f[segments]};
    int i{0};
    for(float angle{0.f}; angle < 2 * M_PI && i < segments; ++i, angle += 2 * M_PI / segments) {
        const float basics{generator(angle)};
        temp[i] = normalizeCoords({
            basics * cosf(angle) * radius + pos.x,
            basics * sinf(angle) * radius + pos.y,
        }, screenSpace);
    }

    return temp;
}

Vec2f* Generate::circle(const Vec2i& pos, const float& radius,
    const int& segments,
    const Vec2i& screenSpace) { return procedural(pos, radius, circle, segments, screenSpace); }

Vec2f* Generate::circleSaw(const Vec2i& pos, const float& innerRadius, const float& outerRadius,
    const int& segments,
    const Vec2i& screenSpace) {
    Vec2f* innerCircle{circle(pos, innerRadius, segments, screenSpace)};
    Vec2f* outerCircle{circle(pos, outerRadius, segments, screenSpace)};
    for(int i{0}; i < segments; i += 2) outerCircle[i] = innerCircle[i];
    delete[] innerCircle;
    return outerCircle;
}

Vec2f* Generate::circleLinearGear(const Vec2i& pos, const float& innerRadius, const float& outerRadius,
    const int& segments,
    const Vec2i& screenSpace) {
    Vec2f* innerCircle{circle(pos, innerRadius, segments, screenSpace)};
    Vec2f* outerCircle{circle(pos, outerRadius, segments, screenSpace)};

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

Vec2f* Generate::multiRing(const Vec2i& pos, const float& radius,
    const int& segments, const int& rings,
    const Vec2i& screenSpace) {
    Vec2f* temp{new Vec2f[segments * rings]};
    int idx{0};
    float offset{radius / rings};
    for(int i{1}; i <= rings; ++i) {
        Vec2f* aux{circle(pos,offset * i, segments, screenSpace)};
        for(int j{0}; j < segments; ++j, ++idx) temp[idx] = aux[j];
        delete[] aux;
    }
    return temp;
}

Vec2f* Generate::snail(const Vec2i& pos, const float& radius,
    const int& segments,
    const Vec2i& screenSpace) { return procedural(pos, radius, snail, segments, screenSpace); }

Vec2f* Generate::flower(const Vec2i& pos, const float& radius,
    const int& segments,
    const Vec2i& screenSpace) { return procedural(pos, radius, flower, segments, screenSpace); }

Vec2f* Generate::cardioid(const Vec2i& pos, const float& radius,
    const int& segments,
    const Vec2i& screenSpace) { return procedural(pos, radius, cardioid, segments, screenSpace); }

Vec2f* Generate::fermat(const Vec2i& pos, const float& radius,
    const int& segments,
    const Vec2i& screenSpace) { return procedural(pos, radius, fermat, segments, screenSpace); }

int* Generate::linear(const int& size) {
    int* temp{new int[size]};
    for(int i{0}; i < size; ++i) temp[i] = 0;
    return temp;
}

unsigned* Generate::triangulate(const int& size) {
    const int sets{size - 2};
    unsigned* temp{new unsigned[3 * sets]};
    for(int i{0u}; i < sets; ++i) {
        const int& offset{3 * i};
        temp[offset] = 0;
        temp[offset + 1] = i + 1u;
        temp[offset + 2] = i + 2u;
    }

    return temp;
}
