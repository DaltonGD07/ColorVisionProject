#include <iostream>
#include <string>
#include <cmath>

int main() {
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
    


return 0;
}