#ifndef CORE_H
#define CORE_H

#include "minirt.h"

typedef void (*t_lutfunct)(t_mrt *,  t_ray, size_t, size_t);

void	launch_ray_tracer(t_mrt *mrt);
void	sphere_wrapper(t_mrt *mrt, t_ray r, size_t x, size_t y);
void	plane_wrapper(t_mrt *mrt, t_ray r, size_t x, size_t y);
t_intersect intersect_any(t_mrt *mrt, t_ray r);

#endif //CORE_H
