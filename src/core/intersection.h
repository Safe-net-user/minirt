#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "shape/sphere.h"
#include "shape/plane.h"
#include "core/ray.h"


#ifndef TINY_EPSILON
# define TINY_EPSILON 0.01
#endif

void	intersect_sphere(t_sphere *sp, size_t sp_id, t_ray *r);
void	intersect_plane(t_plane *pl, size_t id, t_ray *r);

#endif //INTERSECTION_H
