#include <cmath>

static const double pi = 3.1415;

double get_volume_parallelipiped(double side_one, double side_two, double height) {
	if (side_one < 0 or side_two < 0 or height < 0)
		return -1;
	return side_one * side_two * height;
}

double get_volume_cube(double side) {
	if (side < 0)
		return -1;
	return side * side * side;
}

double get_volume_prism_threeAngle(double side, double height) {
	if (side < 0 or height < 0)
		return -1;
	return height * side * side * pow(3, 0.5) / 4;
}

double get_volume_prism_fourAngle(double side, double height) {
	if (side < 0 or height < 0)
		return -1;
	return side * side * height;
}

double get_volume_pyramid_threeAngle(double side, double height) {
	if (side < 0 or height < 0)
		return -1;
	return height * side * side * pow(3, 0.5) / 12;
}

double get_volume_pyramid_fourAngle(double side, double height) {
	if (side < 0 or height < 0)
		return -1;
	return side * side * height/3;
}


double get_volume_cylinder(double radius, double height){
	if (radius < 0 or height < 0)
		return -1;
	return height * pi * radius * radius;
}

double get_volume_cone(double radius, double height){
	if (radius < 0 or height < 0)
		return -1;
	return pi * radius * radius * height/3;
}

double get_volume_truncatedCone(double sm_radius, double big_radius, double height) {
	if (sm_radius < 0 or big_radius < 0 or height < 0)
		return -1;
	return pi * height * (pow(sm_radius, 2) + sm_radius * big_radius * pow(big_radius, 2))/3;
}