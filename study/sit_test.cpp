#include <iostream>
#include "sit_moduls.h"
#include <string>

using namespace std;

double get_valid_double(const string& prompt);


/*
1) 2 3 4 2 1 2
2) 5 5 5 5 5 5
3) 0 0 0 0 0 0
4) -1 -2 -3 -4 -5 -6
5) 3 4 10 3 2 5
6) 10 10 20 10 5 15
7) 1 1 1 1 0 2
8) 2 2 2 2 0 1
9) 6 8 12 6 4 9
10) 0 5 10 3 1 4
*/

int main() {
    double side_one, side_two, height, radius, sm_radius, big_radius;
    double res;

    side_one = get_valid_double("Enter side one: ");
    side_two = get_valid_double("Enter side two: ");
    height = get_valid_double("Enter height: ");
    radius = get_valid_double("Enter radius: ");
    sm_radius = get_valid_double("Enter small radius: ");
    big_radius = get_valid_double("Enter big radius: ");

    cout << "\n\n";

    res = get_volume_parallelipiped(side_one, side_two, height);
    cout << "parallelepiped = " << res << endl;

    res = get_volume_cube(side_one);
    cout << "cube = " << res << endl;

    res = get_volume_prism_threeAngle(side_one, height);
    cout << "triangular prism = " << res << endl;

    res = get_volume_prism_fourAngle(side_one, height);
    cout << "quadrangular prism = " << res << endl;

    res = get_volume_pyramid_threeAngle(side_one, height);
    cout << "triangular pyramid = " << res << endl;

    res = get_volume_pyramid_fourAngle(side_one, height);
    cout << "quadrangular pyramid = " << res << endl;

    res = get_volume_cylinder(radius, height);
    cout << "cylinder = " << res << endl;

    res = get_volume_cone(radius, height);
    cout << "cone = " << res << endl;

    res = get_volume_truncatedCone(sm_radius, big_radius, height);
    cout << "truncated cone = " << res << endl;
}

double get_valid_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cout << "Error! Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
        else {
            cin.ignore(10000, '\n');
            return value;
        }
    }
}