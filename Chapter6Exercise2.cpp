/*
 *
 *   Code File Name: Chapter6Exercise2.cpp
 *
 *   Programmer: Avery Ayers
 *
 *   Due Date: 04/24/2026
 *
 *   Requirements: Write a program to determine the perimeter and area
 *   of several different geometric objects.
 *
 */

//////////////////// PSEUDOCODE //////////////////// 
/*
 * Prompt user to choose one of the following options
 *  Get the Perimeter and Area of A Rectangle
 *      If chosen, run a function prompting user to enter length and width
 *      which calculates the two results after it gets this information
 *  Get the Perimeter and Area of A Circle
 *      If chosen, run a function prompting user to enter the radius
 *      which calculates the two results after it gets this information
 *  Get the Perimeter and Area of a Triangle
 *      If chosen, have the user enter the side lengths and height of the triangle
 *      and then determine the area and perimeter based on those values
 *  Get the Area of an n-gon with any number of sides
 *      If chosen, run a function prompting user to enter the number of sides
 *      the n-gon has and then ask user for either the side length, circumradius,
 *      or apothem.
 */

#include <iostream>
#include <cmath>
double Rectangle_Area(double length, double width) {
    return length * width;
}

double Rectangle_Perimeter(double length, double width) {
    return (length * 2) + (width * 2);
}

// Check this later, this might not properly give pi
double Circle_Perimeter(double radius) {
    return 2 * M_PI * radius;
}

double Circle_Area(double radius) {
    return 2 * M_PI * std::pow(radius, 2);
}

// Triangle perimeter is simply a sum so there is not function for it

double Triangle_Area(double base, double height) {
    return (base * height)/2;
}

/* The S in the function name represents that this function accepts side lengths
 * For clarity the formula for this in plaintext is A = ns^2 / 4 tan(pi / n) 
 * Where n is the number of sides and s is the side length.
 * This formula can also be found on this wikipedia article.
 * https://en.wikipedia.org/wiki/Regular_polygon
 * n represents the number of sides
 */
double Area_N_Gon_S(double poly_side_length, int n) {
    return (n*std::pow(poly_side_length, 2)) / (4 * std::tan(M_PI / n));
}

/* The r in the function name represents that this function accepts a circumradius.
 * In plaintext, the formula is A = (1/2) * n * r^2 * sin(2 pi/n) where r is the
 * radius of the polygon and n is the number of sides.
 */
double Area_N_Gon_R(double radius, int n) {
    return (1/2) * n * std::pow(radius, 2) * std::sin((2 * M_PI) / n);
}

/* The a in the function name represents that this functions accepts a apothem
 * In plaintext, the formula is A = na^2 * tan(pi/n) where a is the apothem
 * and n is the number of sides the polygon has.
 */
double Area_N_Gon_A(double apothem, int n) {
    return n * std::pow(apothem, 2) * std::tan(M_PI / n);
}

int main() {
    std::cout << "Hello, this is a program for calculating polgons and circles\n"; 
    int option;
    do {
        std::cout << "Please choose one of the options below\n"
            << "1. Find the Perimeter and Area of a Rectangle\n"
            << "2. Find the Perimeter and Area of a Circle\n"
            << "3. Find the Perimeter and Area of a Triangle\n"
            << "4. Find the Area of an n-gon\n"
            << "5. Exit the program\n";   
        std::cin >> option;
    } while(option <= 0 && option > 5);
    /* All options, with the exception of the n-gon, find the perimeter
     * as well as the area. This flag will be modified to 0 if n-gon
     * was selected so that the if statement at the end of the program
     * will choose the right path so that the right information is printed
     */
    bool area_and_perimeter = 1;
    double area;
    double perimeter;
    switch(option) {
        case 1:
            double length;
            double width;

            std::cout << "Please enter the length of the rectangle\n";
            std::cin >> length;
            std::cout << "Please enter the width of the rectangle\n";
            std::cin >> width;

            area = Rectangle_Area(length, width);
            perimeter = Rectangle_Perimeter(length, width);
            break;
        case 2:
            double radius;

            std::cout << "Please enter the radius of the circle\n";
            std::cin >> radius;

            area = Circle_Area(radius);
            perimeter = Circle_Perimeter(radius);
            break;
        case 3:
            double height;
            double base;
            /* I would make this into an array but passing pointers as arguments 
             *   is something I have limited experience with
             */
            double side_a;
            double side_b;
            double side_c;

            std::cout << "Please enter the height of the triangle\n";
            std::cin >> height;
            std::cout << "Please enter the base length of the triangle\n";
            std::cin >> base;
            std::cout << "Please enter the length of side a of the triangle\n";
            std::cin >> side_a;
            std::cout << "Please enter the length of side b of the triangle.\n"
                << "This should be the side from which the height was measured.\n";
            std::cin >> side_b;
            std::cout << "Please enter the lenght of side c of the triangle.\n";
            std::cin >> side_c;

            area = Triangle_Area(base, height);
            perimeter = side_a + side_b + side_c;
            break;
        case 4:
            area_and_perimeter = 0;
            /* As stated in the comments near the eunctions, 
             * n represents the number of sides
             */
            int n;
            std::cout << "Please enter the number of sides this polygon has\n";
            std::cin >> n;
            int choice;
            do {
                std::cout << "There are three ways to determine the area of a polygon\n"
                        << "1. Side Length\n"
                        << "2. Circumradius\n"
                        << "3. Apothem\n"
                        << "Please enter a number below to indicate your choice\n";   
                std::cin >> choice;
            } while(choice < 0 && choice > 3);

            switch(choice) {
                case 1:
                    double side_length;
                    std::cout << "Please enter the side length\n";
                    std::cin >> side_length;
                    area = Area_N_Gon_S(side_length, n);
                    break;
                case 2:
                    double circumradius;
                    std::cout << "Please enter the circumradius\n";
                    std::cin >> circumradius;
                    area = Area_N_Gon_A(circumradius, n);
                    break;
                case 3:
                    double apothem;
                    std::cout << "Please enter the apothem";
                    std::cin >> apothem;
                    area = Area_N_Gon_R(apothem, n);
                    break;
            }
            break;
        default:
            return 0;
    }

    std::cout << "The area of the object is "
            << area << std::endl;
    if(area_and_perimeter) {
        std::cout << "The length of the object's perimeter is "
            << perimeter << std::endl;
    }

}

