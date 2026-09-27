Color Corrected Traffic Lights

## Description

**version 1.0**

This program allows a user to select one of the three common types of color blindness as well as typical vision. The program then allows for the input of a colors RGB values in order to see if they can be distinguished from red based on  which type of colorblindness a person experiences.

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
