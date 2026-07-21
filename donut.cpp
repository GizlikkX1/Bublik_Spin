#include "donut.h"

#include <cmath>
#include <vector>
#include <cstring>

Donut::Donut(int width, int height)
    : width_(width), height_(height), a_(0.0f), b_(0.0f) {}

void Donut::setSize(int width, int height) {
    width_ = width;
    height_ = height;
}

float Donut::computeK1() const {
    float k = K2 * 3.0f / (8.0f * (R1 + R2));
    float kx = width_ * k;
    float ky = height_ * k / ASPECT;
    return kx < ky ? kx : ky;
}

std::string Donut::renderFrame() {
    int numPixels = width_ * height_;
    std::vector<char> output(numPixels, ' ');
    std::vector<float> zBuffer(numPixels, 0.0f);

    float K1 = computeK1();

    float sinA = std::sin(a_);
    float cosA = std::cos(a_);
    float sinB = std::sin(b_);
    float cosB = std::cos(b_);

    for (float theta = 0.0f; theta < 6.28f; theta += 0.07f) {
        float sinTheta = std::sin(theta);
        float cosTheta = std::cos(theta);

        float h = cosTheta + R2;
        float d1 = sinTheta;
        float d2 = cosTheta;

        for (float phi = 0.0f; phi < 6.28f; phi += 0.02f) {
            float sinPhi = std::sin(phi);
            float cosPhi = std::cos(phi);

            float x = h * (cosB * cosPhi + sinA * sinB * sinPhi) - d1 * cosA * sinB;
            float y = h * (sinB * cosPhi - sinA * cosB * sinPhi) + d1 * cosA * cosB;
            float z = d1 * sinA + h * cosA * sinPhi + K2;
            float ooz = 1.0f / z;

            int xp = static_cast<int>(width_ / 2.0f + K1 * ooz * x);
            int yp = static_cast<int>(height_ / 2.0f - K1 * ooz * y * ASPECT);

            int idx = xp + yp * width_;
            if (idx < 0 || idx >= numPixels) continue;

            float luminance = cosPhi * cosTheta * sinB - cosA * cosTheta * sinPhi
                            - sinA * sinTheta + cosB * (cosA * sinTheta - cosTheta * sinA * sinPhi);

            if (ooz > zBuffer[idx]) {
                zBuffer[idx] = ooz;
                int lumIdx = static_cast<int>(luminance * 8.0f);
                if (lumIdx < 0) lumIdx = 0;
                if (lumIdx > 11) lumIdx = 11;
                const char* chars = ".,-~:;=!*#$@";
                output[idx] = chars[lumIdx];
            }
        }
    }

    a_ += 0.04f;
    b_ += 0.02f;

    std::string result;
    result.reserve(numPixels + height_);
    for (int i = 0; i < height_; ++i) {
        result.append(output.data() + i * width_, width_);
        result.push_back('\n');
    }

    return result;
}
