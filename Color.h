#ifndef COLOR_H
#define COLOR_H

#include <string>

class Color {
    public:
        Color(std::string newName, int newRed, int newGreen, int newBlue);
        std::string getName() const;
        std::string toString() const;
        Color simulate(int cvdtype) const;
        double distanceTo(Color other) const;

    private:
        std::string name;
        int red;
        int green;
        int blue;

        int clampChannel(double value) const;
};

#endif
