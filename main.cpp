#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <vector>

const int palette_colors = 3;
const int palette_pairs = 3;
const int CVD_types = 4;
const double low_distance = 75.0;
const double max_distance = 150.0;
const std::string myfile = "palette_test.txt";

void TLCcheck();
void CCCchecker(std::vector<std::string>& filelines);

int InRangeCheck(std::string prompt, int minV, int maxV);
int clampChannel(double Val);
void colorsimulator(int cvdtype, int& red, int& green, int& blue);
double colordistance(int red1, int green1, int blue1, int red2, int green2, int blue2);
std::string ratedistance(double distance);
bool reportsave(std::string filename, std::vector<std::string>& filelines);

int main() {
std::vector<std::string> filelines;
int option = 0;

  while(option != 3) {
    std::cout << "Please select an option:" << std::endl;
    std::cout << "1. Traffic light check." << std::endl;
    std::cout << "2. Color comparison checker." << std::endl;
    std::cout << "3. Save and quit." << std::endl;
    
   option = InRangeCheck("Choose an option:", 1, 3);
    if (option == 1) {
      TLCcheck();
    } else if (option == 2){
      CCCchecker(filelines);
    }
  }

  if (reportsave(myfile, filelines)) {
    std::cout << "Saved " << filelines.size() << " lines to " << myfile << std::endl;
  } else {
    std::cout << "Error: could not save the report." << std::endl;
  }



return 0;

 }






void TLCcheck(){
int redR = 220;
int redG = 20;
int redB = 20;
int CVDchoice;
int Threshold = 75;
char AGAIN = 'Y';

    do {
        std::cout << "Enter the number that corresponds with the type of colorblindness you experience:" << std::endl;
        std::cout << "1. Protanopia" << std::endl << "2. Deutranopia" << std::endl << "3. Tritanopia" << std::endl << "4. Typical Vision" << std::endl;
        std::cout << "Enter:";
        std::cin >> CVDchoice;
        
             if (CVDchoice < 1 || CVDchoice > 4) {
                std::cout << "Invlaid option please select a number betwen 1 and 4." << std::endl;
                std::cout << "Enter:";
                std::cin >> CVDchoice;
            }
    } while (CVDchoice < 1 || CVDchoice > 4);


    while (AGAIN == 'Y') {
    int LightColor;
    int Rvalue1;
    int Bvalue1;
    int Gvalue1;
    //CVD matrix numbers
    double matrixR;
    double matrixG;
    double matrixB;
    double CVDcolorR;
    double CVDcolorG;
    double CVDcolorB;
        do {
            std::cout << "Which color traffic light are you choosing: 1 for yellow or 2 for green" << std::endl;
            std::cout << "Enter 1 or 2: ";
            std::cin >> LightColor;
                
                if (LightColor < 1 || LightColor > 2) {
                std::cout << "Invlaid option please select the numbers 1 or 2." << std::endl;
                std::cout << "Enter 1 or 2: ";
                std::cin >> LightColor;
                }
            } while (LightColor < 1 || LightColor > 2) ;
    
    std::cout << "Please enter your RGB values for your canidate color" << std::endl;
     do {
    std::cout << "R:";
    std::cin >> Rvalue1;
     if (Rvalue1 < 0 || Rvalue1 > 255) {
        std::cout << "The number must be between 0 and 255, please try again." << std::endl;
        std::cout << "R:";
        std::cin >> Rvalue1;
     }
     
     } while (Rvalue1 < 0 || Rvalue1 > 255);
     do {
    std::cout << "G:";
    std::cin >> Gvalue1;
    if (Gvalue1 < 0 || Gvalue1 > 255) {
        std::cout << "The number must be between 0 and 255, please try again." << std::endl;
        std::cout << "G:";
        std::cin >> Gvalue1;
    } 
        } while (Gvalue1 < 0 || Gvalue1 > 255);
     do {
    std::cout << "B:";
    std::cin >> Bvalue1;
    if (Bvalue1 < 0 || Bvalue1 > 255) {
        std::cout << "The number must be between 0 and 255, please try again." << std::endl;
        std::cout << "B:";
        std::cin >> Bvalue1;
    }

    } while (Bvalue1 < 0 || Bvalue1 > 255);
    

        //protanoptia 
        // Matrix =   .567  0.433  0.000
                   // 0.558  0.442  0.000
                  //  0.000  0.242  0.758
        if (CVDchoice == 1) {
            matrixR = 0.567 * redR + 0.433 * redG;
            matrixG = 0.558 * redR + 0.442 * redG;
            matrixB = 0.242 * redG + 0.758 * redB;
            CVDcolorR = 0.567 * Rvalue1 + 0.433 * Gvalue1;
            CVDcolorG = 0.558 * Rvalue1 + 0.442 * Gvalue1;
            CVDcolorB = 0.242 * Gvalue1 + 0.758 * Bvalue1;

        }
        //deuteranopia
        //matrix = 0.625  0.375  0.000
                //0.700  0.300  0.000
                //0.000  0.300  0.700
        else if (CVDchoice == 2) {
            matrixR = 0.625 * redR + 0.375 * redG;
            matrixG = 0.700 * redR + 0.300 * redG;
            matrixB = 0.300 * redG + 0.700 * redB;
            CVDcolorR = 0.625 * Rvalue1 + 0.375 * Gvalue1;
            CVDcolorG = 0.700 * Rvalue1 + 0.300 * Gvalue1;
            CVDcolorB = 0.300 * Gvalue1 + 0.700 * Bvalue1; 
        }
        //Tritanopia
        //matrix = 0.950  0.050  0.000
                 //0.000  0.433  0.567
                 //0.000  0.475  0.525
        else if (CVDchoice == 3) {
            matrixR = 0.950 * redR + 0.050 * redG;
            matrixG = 0.433 * redG + 0.567 * redB;
            matrixB = 0.475 * redG + 0.525 * redB;
            CVDcolorR = 0.950 * Rvalue1 + 0.050 * Gvalue1;
            CVDcolorG = 0.433 * Gvalue1 + 0.567 * Bvalue1;
            CVDcolorB = 0.475 * Gvalue1 + 0.525 * Bvalue1;
        }
        else {
            matrixR = redR;
            matrixG = redG;
            matrixB = redB;
            CVDcolorR = Rvalue1;
            CVDcolorG = Gvalue1;
            CVDcolorB = Bvalue1;
        }
             
    
double RedAvg = (matrixR + CVDcolorR) / 2;
double DeltaR = (matrixR - CVDcolorR);
double DeltaG = (matrixG - CVDcolorG);
double DeltaB = (matrixB - CVDcolorB);
double FormulaR = 2 + (RedAvg / 256);
double FormulaG = 4;
double FormulaB = 2 + ((255 - RedAvg) / 256);
double Colordif = sqrt(FormulaR * DeltaR * DeltaR + FormulaG * DeltaG * DeltaG + FormulaB * DeltaB *DeltaB);

std::cout << "The difference in color with this color blind vision disorder is " << Colordif << std::endl;

    if (Colordif >= Threshold) {
    std::cout << "This color should be far away enough from red to be distinguishable for you." << std::endl;

        std::cout << "Would you like to try again? (Y=Yes/ANY_CHARACTER=No)" << std::endl;
    
}
else {
std::cout << "Fail: this color may not be far enough away from red to be distinguishable." << std::endl;
std::cout << "Would you like to select a new color and try again? (Y=Yes/ANY_CHARACTER = No)" << std::endl;
}
std::cin >> AGAIN;
    }
}

void CCCchecker(std::vector<std::string>& filelines) {
    
    std::string VisionNames[CVD_types] = {"Typical Vision", "Protanopia", "Deuteranopia", "Tritanopia"};

    
    std::string ColorNames[palette_colors];
    int Reds[palette_colors];
    int Greens[palette_colors];
    int Blues[palette_colors];

    
    int SimReds[palette_colors];
    int SimGreens[palette_colors];
    int SimBlues[palette_colors];

    
    int FirstColor[palette_pairs] = {0, 0, 1};
    int SecondColor[palette_pairs] = {1, 2, 2};

    std::cout << "Enter the number that corresponds with the type of colorblindness you experience:" << std::endl;
    for (int i = 1; i < CVD_types; i++) {
        std::cout << i << ". " << VisionNames[i] << std::endl;
    }
    int cvdtype = InRangeCheck("Enter:", 1, 3);

    
    for (int i = 0; i < palette_colors; i++) {
        std::cout << "Please enter the name (one word) and RGB values for color " << i + 1 << std::endl;
        std::cout << "Name:";
        std::cin >> ColorNames[i];
        Reds[i] = InRangeCheck("R:", 0, 255);
        Greens[i] = InRangeCheck("G:", 0, 255);
        Blues[i] = InRangeCheck("B:", 0, 255);
    }

    
    for (int i = 0; i < palette_colors; i++) {
        SimReds[i] = Reds[i];
        SimGreens[i] = Greens[i];
        SimBlues[i] = Blues[i];
        colorsimulator(cvdtype, SimReds[i], SimGreens[i], SimBlues[i]);

        std::cout << "With " << VisionNames[cvdtype] << ", " << ColorNames[i] << " (" << Reds[i] << ", " << Greens[i] << ", " << Blues[i]
                  << ") looks like (" << SimReds[i] << ", " << SimGreens[i] << ", " << SimBlues[i] << ")" << std::endl;
    }

  
    bool AllEasy = true;
    for (int p = 0; p < palette_pairs; p++) {
        int a = FirstColor[p];
        int b = SecondColor[p];
        double NormalDistance = colordistance(Reds[a], Greens[a], Blues[a], Reds[b], Greens[b], Blues[b]);
        double CVDdistance = colordistance(SimReds[a], SimGreens[a], SimBlues[a], SimReds[b], SimGreens[b], SimBlues[b]);
        std::string Verdict = ratedistance(CVDdistance);

        if (Verdict != "EASY") {
            AllEasy = false;
        }

        std::cout << "The difference between " << ColorNames[a] << " and " << ColorNames[b] << " is " << NormalDistance
                  << " with typical vision and " << CVDdistance << " with " << VisionNames[cvdtype] << " (" << Verdict << ")" << std::endl;

        filelines.push_back(VisionNames[cvdtype] + " | " + ColorNames[a] + " vs " + ColorNames[b] + " | " + std::to_string(CVDdistance) + " | " + Verdict);
    }

    if (AllEasy) {
        std::cout << "Every pair is distinguishable from one another." << std::endl;
    }
    else {
        std::cout << "At least one pair is not distinguishable from one another." << std::endl;
    }
}

int InRangeCheck(std::string prompt, int minV, int maxV) {
    int Value;
    std::cout << prompt;
    std::cin >> Value;

    
    while (std::cin.fail() || Value < minV || Value > maxV) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "The number must be between " << minV << " and " << maxV << ", please try again." << std::endl;
        std::cout << prompt;
        std::cin >> Value;
    }
    return Value;
}

int clampChannel(double Val) {
    if (Val < 0) {
        return 0;
    }
    else if (Val > 255) {
        return 255;
    }
    return int(Val + 0.5);
}

void colorsimulator(int cvdtype, int& red, int& green, int& blue) {
    double NewRed = red;
    double NewGreen = green;
    double NewBlue = blue;

    //protanopia
    if (cvdtype == 1) {
        NewRed = 0.152286 * red + 1.052583 * green - 0.204868 * blue;
        NewGreen = 0.114503 * red + 0.786281 * green + 0.099216 * blue;
        NewBlue = -0.003882 * red - 0.048116 * green + 1.051998 * blue;
    }
    //deuteranopia
    else if (cvdtype == 2) {
        NewRed = 0.367322 * red + 0.860646 * green - 0.227968 * blue;
        NewGreen = 0.280085 * red + 0.672501 * green + 0.047413 * blue;
        NewBlue = -0.011820 * red + 0.042940 * green + 0.968881 * blue;
    }
    //tritanopia
    else if (cvdtype == 3) {
        NewRed = 1.255528 * red - 0.076749 * green - 0.178779 * blue;
        NewGreen = -0.078411 * red + 0.930809 * green + 0.147602 * blue;
        NewBlue = 0.004733 * red + 0.691367 * green + 0.303900 * blue;
    }

    red = clampChannel(NewRed);
    green = clampChannel(NewGreen);
    blue = clampChannel(NewBlue);
}

double colordistance(int red1, int green1, int blue1, int red2, int green2, int blue2) {
    double RedAvg = (red1 + red2) / 2.0;
    double DeltaR = red1 - red2;
    double DeltaG = green1 - green2;
    double DeltaB = blue1 - blue2;
    double FormulaR = 2 + (RedAvg / 256);
    double FormulaG = 4;
    double FormulaB = 2 + ((255 - RedAvg) / 256);
    return sqrt(FormulaR * DeltaR * DeltaR + FormulaG * DeltaG * DeltaG + FormulaB * DeltaB * DeltaB);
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
