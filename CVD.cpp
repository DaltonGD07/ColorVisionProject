#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include "Color.h"

const int palette_colors = 3;
const int palette_pairs = 3;
const int CVD_types = 4;
const double low_distance = 75.0;
const double max_distance = 150.0;
const std::string myfile = "palette_test.txt";
const std::string vision_names[CVD_types] = {"Typical Vision", "Protanopia", "Deuteranopia",
            "Tritanopia"};

void TLCcheck(Color Reference, std::vector<std::string>& filelines);
void CCCchecker(std::vector<std::string>& filelines);
int ChooseVisionType();
int InRangeCheck(std::string prompt, int minV, int maxV);
std::string ratedistance(double distance);
bool reportsave(std::string filename, std::vector<std::string>& filelines);

int main() {
    std::vector<std::string> filelines;
    Color TrafficRed("Red", 220, 20, 20);
    int option = 0;

    while (option != 3) {
        std::cout << "Please select an option:" << std::endl;
        std::cout << "1. Traffic light check." << std::endl;
        std::cout << "2. Color comparison checker." << std::endl;
        std::cout << "3. Save and quit." << std::endl;

        option = InRangeCheck("Choose an option:", 1, 3);
        if (option == 1) {
            TLCcheck(TrafficRed, filelines);
        }
        else if (option == 2) {
            CCCchecker(filelines);
        }
    }

    if (reportsave(myfile, filelines)) {
        std::cout << "Saved " << filelines.size() << " lines to " << myfile << std::endl;
    }
    else {
        std::cout << "Error: could not save the report." << std::endl;
    }

    return 0;
}

void TLCcheck(Color Reference, std::vector<std::string>& filelines) {
    char Again = 'Y';
    int cvdtype = ChooseVisionType();

    while (Again == 'Y' || Again == 'y') {
        std::cout << "Which color traffic light are you choosing: 1 for yellow or 2 for green"
                  << std::endl;
        int LightChoice = InRangeCheck("Enter 1 or 2: ", 1, 2);
        std::string LightName = "Yellow";
        if (LightChoice == 2) {
            LightName = "Green";
        }

        std::cout << "Please enter your RGB values for your candidate color" << std::endl;
        int RedValue = InRangeCheck("R:", 0, 255);
        int GreenValue = InRangeCheck("G:", 0, 255);
        int BlueValue = InRangeCheck("B:", 0, 255);
        Color Candidate(LightName, RedValue, GreenValue, BlueValue);

        Color SimReference = Reference.simulate(cvdtype);
        Color SimCandidate = Candidate.simulate(cvdtype);
        double NormalDistance = Reference.distanceTo(Candidate);
        double CVDdistance = SimReference.distanceTo(SimCandidate);
        std::string Verdict = ratedistance(CVDdistance);

        std::cout << "With " << vision_names[cvdtype] << ", "
                  << Reference.getName() << " " << Reference.toString()
                  << " looks like " << SimReference.toString()
                  << " and your " << Candidate.getName() << " " << Candidate.toString()
                  << " looks like " << SimCandidate.toString() << std::endl;
        std::cout << "The difference between " << Reference.getName()
                  << " and " << Candidate.getName() << " is " << NormalDistance
                  << " with typical vision and " << CVDdistance
                  << " with " << vision_names[cvdtype] << " (" << Verdict << ")" << std::endl;

        if (Verdict == "HARD") {
            std::cout << "Fail: this color may not be far enough away from "
                      << Reference.getName() << " to be distinguishable." << std::endl;
        }
        else {
            std::cout << "This color should be far enough away from "
                      << Reference.getName() << " to be distinguishable for you." << std::endl;
        }

        filelines.push_back("Traffic light | " + vision_names[cvdtype] + " | "
                            + Reference.getName() + " vs " + Candidate.getName() + " "
                            + Candidate.toString() + " | " + std::to_string(CVDdistance)
                            + " | " + Verdict);

        std::cout << "Would you like to try another color? (Y=Yes/ANY_CHARACTER=No)" << std::endl;
        std::cin >> Again;
        std::cin.ignore(1000, '\n');
    }
}

void CCCchecker(std::vector<std::string>& filelines) {
    int FirstColor[palette_pairs] = {0, 0, 1};
    int SecondColor[palette_pairs] = {1, 2, 2};
    std::vector<Color> Palette;
    std::vector<Color> SimPalette;

    int cvdtype = ChooseVisionType();

    for (int i = 0; i < palette_colors; i++) {
        std::string Name;
        std::cout << "Please enter the name (one word) and RGB values for color " << i + 1
                  << std::endl;
        std::cout << "Name:";
        std::cin >> Name;
        std::cin.ignore(1000, '\n');
        int RedValue = InRangeCheck("R:", 0, 255);
        int GreenValue = InRangeCheck("G:", 0, 255);
        int BlueValue = InRangeCheck("B:", 0, 255);
        Palette.push_back(Color(Name, RedValue, GreenValue, BlueValue));
    }

    for (int i = 0; i < palette_colors; i++) {
        SimPalette.push_back(Palette[i].simulate(cvdtype));
        std::cout << "With " << vision_names[cvdtype] << ", "
                  << Palette[i].getName() << " " << Palette[i].toString()
                  << " looks like " << SimPalette[i].toString() << std::endl;
    }

    bool AllEasy = true;
    for (int p = 0; p < palette_pairs; p++) {
        int a = FirstColor[p];
        int b = SecondColor[p];
        double NormalDistance = Palette[a].distanceTo(Palette[b]);
        double CVDdistance = SimPalette[a].distanceTo(SimPalette[b]);
        std::string Verdict = ratedistance(CVDdistance);

        if (Verdict != "EASY") {
            AllEasy = false;
        }

        std::cout << "The difference between " << Palette[a].getName()
                  << " and " << Palette[b].getName() << " is " << NormalDistance
                  << " with typical vision and " << CVDdistance
                  << " with " << vision_names[cvdtype] << " (" << Verdict << ")" << std::endl;

        filelines.push_back("Color comparison | " + vision_names[cvdtype] + " | "
                            + Palette[a].getName() + " vs " + Palette[b].getName() + " | "
                            + std::to_string(CVDdistance) + " | " + Verdict);
    }

    if (AllEasy) {
        std::cout << "Every pair is distinguishable from one another." << std::endl;
    }
    else {
        std::cout << "At least one pair is not distinguishable from one another." << std::endl;
    }
}

int ChooseVisionType() {
    std::cout << "Enter the number that corresponds with the type of colorblindness you experience:"
              << std::endl;
    for (int i = 1; i < CVD_types; i++) {
        std::cout << i << ". " << vision_names[i] << std::endl;
    }
    return InRangeCheck("Enter:", 1, CVD_types - 1);
}

int InRangeCheck(std::string prompt, int minV, int maxV) {
    int Value;
    std::cout << prompt;
    std::cin >> Value;

    while (std::cin.fail() || Value < minV || Value > maxV) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "The number must be between " << minV << " and " << maxV
                  << ", please try again." << std::endl;
        std::cout << prompt;
        std::cin >> Value;
    }
    std::cin.ignore(1000, '\n');
    return Value;
}

std::string ratedistance(double distance) {
    if (distance < low_distance) {
        return "HARD";
    }
    else if (distance < max_distance) {
        return "RISKY";
    }
    return "EASY";
}

bool reportsave(std::string filename, std::vector<std::string>& filelines) {
    std::ofstream outfile;
    outfile.open(filename);
    if (!outfile.is_open()) {
        return false;
    }
    for (std::string line : filelines) {
        outfile << line << std::endl;
    }
    outfile.close();
    return true;
}
