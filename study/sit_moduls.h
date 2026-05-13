#ifndef sit_moduls
#define sit_moduls

static const double pi;
double get_volume_parallelipiped(double side_one, double side_two, double height);
double get_volume_cube(double side);
double get_volume_prism_threeAngle(double side, double height);
double get_volume_prism_fourAngle(double side, double height);
double get_volume_pyramid_threeAngle(double side, double height);
double get_volume_pyramid_fourAngle(double side, double height);
double get_volume_cylinder(double radius, double height);
double get_volume_cone(double radius, double height);
double get_volume_truncatedCone(double sm_radius, double big_radius, double height);

#endif 