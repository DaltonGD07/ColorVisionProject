#include "Color.h"
#include <cmath>
#include <string>

Color::Color(std::string newName, int newRed, int newGreen, int newBlue) {
    name = newName;
    red = clampChannel(newRed);
    green = clampChannel(newGreen);
    blue = clampChannel(newBlue);
}

std::string Color::getName() const {
    return name;
}

std::string Color::toString() const {
    return "(" + std::to_string(red) + ", " + std::to_string(green) + ", "
           + std::to_string(blue) + ")";
}

Color Color::simulate(int cvdtype) const {
    double NewRed = red;
    double NewGreen = green;
    double NewBlue = blue;

    if (cvdtype == 1) {
        NewRed = 0.152286 * red + 1.052583 * green - 0.204868 * blue;
        NewGreen = 0.114503 * red + 0.786281 * green + 0.099216 * blue;
        NewBlue = -0.003882 * red - 0.048116 * green + 1.051998 * blue;
    }
    else if (cvdtype == 2) {
        NewRed = 0.367322 * red + 0.860646 * green - 0.227968 * blue;
        NewGreen = 0.280085 * red + 0.672501 * green + 0.047413 * blue;
        NewBlue = -0.011820 * red + 0.042940 * green + 0.968881 * blue;
    }
    else if (cvdtype == 3) {
        NewRed = 1.255528 * red - 0.076749 * green - 0.178779 * blue;
        NewGreen = -0.078411 * red + 0.930809 * green + 0.147602 * blue;
        NewBlue = 0.004733 * red + 0.691367 * green + 0.303900 * blue;
    }

    return Color(name, clampChannel(NewRed), clampChannel(NewGreen), clampChannel(NewBlue));
}

double Color::distanceTo(Color other) const {
    double RedAvg = (red + other.red) / 2.0;
    double DeltaR = red - other.red;
    double DeltaG = green - other.green;
    double DeltaB = blue - other.blue;
    double FormulaR = 2 + (RedAvg / 256);
    double FormulaG = 4;
    double FormulaB = 2 + ((255 - RedAvg) / 256);

    return std::sqrt(FormulaR * DeltaR * DeltaR + FormulaG * DeltaG * DeltaG
       + FormulaB * DeltaB * DeltaB);
}

int Color::clampChannel(double value) const {
    if (value < 0) {
        return 0;
    }
    else if (value > 255) {
        return 255;
    }
    return int(value + 0.5);
}
