Color Corrected Traffic Lights and Color Correction Checker

## Description

**version 1.0**

This program allows a user to select one of the three common types of color blindness as well as typical vision. The program then allows for the input of a colors RGB values in order to see if they can be distinguished from red based on  which type of colorblindness a person experiences.

**version 2.0 Updates**
The updated version of the program allows to either choose version 1 as an option or the new version 2. The version 2 path asks you to input 3 different colors and select a type of color blindness, then it shows you what the color looks like with the color blind vision disorder compared to typical vision. Finally it shows you how far the colors are from each other with typical vision and the color blind vision disorder.

**Bugs Fixed**
Version 1 menu used else(option == 2);, its updated in the new version with a different menu.
In version 1 typing a letter caused the program to loop forever. The menu and option 2 now use a different format which fixes it. (option 1 still utilizes the old code)

**Known limitations**
Option 1 still uses a more inaccurate simulation numbers. Option 2 uses updated and accurate numbers from more developed literature.

**Where each concept is used:**
**Arrays:** VisionNames, ColorNames, Reds/Greens/Blues, SimReds/SimGreens/SImBlues. FirstCOlor/SecondColor.
**Vectors:** filelines has an unknown size so a vectors use was appropriate here.
**Functions** InRangeCheck (int), clampChannel (int), colorsimulator (void), colordistance (double), rateddistance (string), reportsave (bool).
**Pass-by-value** InRangeCheck prompt/min/max and colordistance
**Pass-by-referance:** color simulator changes red, green, and blue directly (&) addiotnally used in filelines.
**File IO:** reportsave writes filelines to palette_test.txt using ofstream.

**Version 3.0 Updates**
The new version 3 adds a color class options that is available on both options. The class is split among two files these being Color.h and Color.cpp. A color contains the name of the color, its red, green, and blue values. Option 1 the traffic light check now uses the updated color blind simulation found in option 2. Option 1 results are now saved to a file called palette_test.txt. Updated the color blind vision disorder menu to not include typical vision because it is always included now.

**Color class:** 

**Private variables:** 
The variables inside the class include name, red, green, blue.
**Constructor**
The constructor Color(newName, newRed, newGreen, newBlue) allows a color to be built and this color is corrected using clampchannel to ensure it stays between the range of 0 and 255.
**Public functions:**
There are multiple here which include getName which returns the color name, toString which returns the RGB values as text, simulate which performs the action of calculating what the color looks like while experiencing selected color blindness and finally distance too which returns the distance between two colors.
**Private function:** 
Multiple are present here that were already present in version 2 these include: clampchannel, colorsimulator and colordistance.

**Bugs Fixed**
A bug from option 1 that caused the program to loop forever when typing a letter into the terminal was fixed using InRangeCheck.
Option 1 now uses updated and more accurate color simulation numbers which fixes one of the limitations present in version 2.
Option 1 asked for yellow or green but was never used and now it saves the color in the output and saved file. Further more the results are saved to the palette_test.txt.
Now typing a lowercase y allows you to repeat option 1 and finally spelling mistakes in prompts throgout were corrected.

**Known Limitations**
Color names are limited to being one word colors and this simulation is for full colorblindness and not for milder versions.

**Where each concept is used:**
**Variables**
There are constants such as palette_colors and low_distance, addionatally there are variables like option and cvdtype.
**Console IO**
Every menu incldue things such as std::cin and std::cout and InRangeCheck prompts the user to repeat input until it is correct.
**Decisions**
There are decisons present within the menu choices in main the color blind vision disorder type in simulate, the rating in the ratedisatnce section and the pass/fail message in TLCcheck.
**Iterations**
The menu while loop , the tryagain loop in TLCcheck, the for loops in the CCCchecker and the loop present in InRangeCheck.
**Arrays**
vision_names and FirstColor/SecondColor.
**Vectors**
filelines, Palette and SimPalette.
**Functions**
ChooseVisionType, InRangeCheck, ratedistance, reportsave, TLCcheck, CCCchecker, simulate and distanceto.
**Pass by Value**
TLCcheck gets the color referance from value and InRnageCheck gets prompt, min, and max.
**Pass by Referances**
filelines is passed by with & so TLCcheck anbd CCCchecker can add to it
**File IO**
reportsave writes filelines to palette_test.txt using ofstream.
**Classes**
In Color.h, color is declared and defined in Color.cpp. It is used in CVD.cpp for TrafficRed, Candidate, Palette,a dn SimPalette.
## Developer

Dalton Donahue

## Example

To run the program, give the following commands:

```
g++ --std=c++11 *.cpp -o cvp
./cvp
```

Here is an example of the program running:

```
Enter the number that corresponds with the type of colorblindness you experience:
1. Protanopia
2. Deutranopia
3. Tritanopia
4. Typical Vision
Enter:1
Which color light are you choosing: 1 for yellow or 2 for green
Enter 1 or 2: 2
Please enter your RGB values for your candidate color
R:20
G:200
B:35
The difference in color with this color blind vision disorder is 121.926
This color should be far away enough from red to be distinguishable for you.
Would you like to try again? (Y=Yes/ANY_CHARACTER=No)
N

```
Version 2 program running:
```
Please select an option:
1. Traffic light check.
2. Color comparison checker.
3. Save and quit.
Choose an option:2
Enter the number that corresponds with the type of colorblindness you experience:
1. Protanopia
2. Deuteranopia
3. Tritanopia
Enter:3
Please enter the name (one word) and RGB values for color 1
Name:pink 
R:255
G:192
B:203
Please enter the name (one word) and RGB values for color 2
Name:yellow
R:255
G:255
B:0
Please enter the name (one word) and RGB values for color 3
Name:orange
R:255
G:165
B:0
With Tritanopia, pink (255, 192, 203) looks like (255, 189, 196)
With Tritanopia, yellow (255, 255, 0) looks like (255, 217, 178)
With Tritanopia, orange (255, 165, 0) looks like (255, 134, 115)
The difference between pink and yellow is 313.519 with typical vision and 61.5142 with Tritanopia (HARD)
The difference between pink and orange is 292.12 with typical vision and 158.814 with Tritanopia (EASY)
The difference between yellow and orange is 180 with typical vision and 188.399 with Tritanopia (EASY)
At least one pair is not distinguishable from one another.
Please select an option:
1. Traffic light check.
2. Color comparison checker.
3. Save and quit.
Choose an option:
```
**Version 3.0 Running**
```
Please select an option:
1. Traffic light check.
2. Color comparison checker.
3. Save and quit.
Choose an option:1
Enter the number that corresponds with the type of colorblindness you experience:
1. Protanopia
2. Deuteranopia
3. Tritanopia
Enter:2
Which color traffic light are you choosing: 1 for yellow or 2 for green
Enter 1 or 2: 2
Please enter your RGB values for your candidate color
R:20
G:200
B:35
With Deuteranopia, Red (220, 20, 20) looks like (93, 76, 18) and your Green (20, 200, 35) looks like (171, 142, 42)
The difference between Red and Green is 478.454 with typical vision and 184.818 with Deuteranopia (EASY)
This color should be far enough away from Red to be distinguishable for you.
Would you like to try another color? (Y=Yes/ANY_CHARACTER=No)
N
Please select an option:
1. Traffic light check.
2. Color comparison checker.
3. Save and quit.
Choose an option:2
Enter the number that corresponds with the type of colorblindness you experience:
1. Protanopia
2. Deuteranopia
3. Tritanopia
Enter:2
Please enter the name (one word) and RGB values for color 1
Name:Red
R:214
G:39
B:40
Please enter the name (one word) and RGB values for color 2
Name:Green
R:44
G:160
B:44
Please enter the name (one word) and RGB values for color 3
Name:Orange
R:255
G:127
B:14
With Deuteranopia, Red (214, 39, 40) looks like (103, 88, 38)
With Deuteranopia, Green (44, 160, 44) looks like (144, 122, 49)
With Deuteranopia, Orange (255, 127, 14) looks like (200, 157, 16)
The difference between Red and Green is 361.893 with typical vision and 95.3997 with Deuteranopia (RISKY)
The difference between Red and Orange is 193.091 with typical vision and 211.173 with Deuteranopia (EASY)
The difference between Green and Orange is 348.667 with typical vision and 125.738 with Deuteranopia (RISKY)
At least one pair is not distinguishable from one another.
Please select an option:
1. Traffic light check.
2. Color comparison checker.
3. Save and quit.
Choose an option:3
Saved 4 lines to palette_test.txt
```
**palette_test.txt**
```
Traffic light | Deuteranopia | Red vs Green (20, 200, 35) | 184.818323 | EASY
Color comparison | Deuteranopia | Red vs Green | 95.399714 | RISKY
Color comparison | Deuteranopia | Red vs Orange | 211.172670 | EASY
Color comparison | Deuteranopia | Green vs Orange | 125.738118 | RISKY
```
