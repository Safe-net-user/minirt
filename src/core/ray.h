#ifndef RAY_H
# define RAY_H

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "maths/vec4.h"
#include "maths/point.h"

typedef enum e_shape_type {
	SPHERE,
	CYLINDER,
	PLANE,
}	__attribute__((__packed__))t_shape_t;

typedef struct s_intersect
{
	size_t	id;
	float		t;
	t_shape_t	shape_t;
	bool		is_hit;
	uint8_t		padding[2];
}	t_intersect;

typedef struct s_ray
{
	t_point		origin;
	t_vec4		direction;
	t_intersect	intersect;
}	t_ray;

static inline __attribute__((always_inline)) t_ray	set_ray(const t_point p, const t_vec4 v)
{
	return ((t_ray){
		.origin = p,
		.direction = v,
		.intersect = {
			.is_hit = 0,
			.t = INFINITY,
		}
	});
}

t_point	position(t_ray r, float t);

#endif //RAY_H
