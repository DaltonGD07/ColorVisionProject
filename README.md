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
