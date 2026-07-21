#ifndef DONUT_H
#define DONUT_H

#include <string>

class Donut {
public:
    Donut(int width, int height);
    void setSize(int width, int height);
    std::string renderFrame();

private:
    int width_;
    int height_;
    float a_;
    float b_;

    static constexpr float R1 = 1.0f;
    static constexpr float R2 = 2.0f;
    static constexpr float K2 = 5.0f;
    static constexpr float ASPECT = 0.5f;

    float computeK1() const;
};

#endif
