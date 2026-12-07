#include "intersection.h"
#include <math.h>
#include "macros.h"
#include <stdio.h>

#include "ray.h"
#include "../maths/point.h"
#include "../maths/vec4.h"
#include "core/ray.h"
#include "shape/sphere.h"
#include "shape/cylinder.h"
#include "maths/point.h"
#include "maths/vec4.h"
/*

void	intersect_cylinder(t_cylinder *cy, const size_t id, t_ray *r)
{
	t_point	ct;
	t_point	bt;
	t_vec4	axis;
	t_vec4	normal;
	float	radius;
	float	t;
	t_point	p;

	axis = normalize_vector(set_vec4(
		((float *)cy->ct.dx->buffer)[id],
		((float *)cy->ct.dy->buffer)[id],
		((float *)cy->ct.dz->buffer)[id]
		));
	tp = mul_poin set_point(
		((float *)cy->ct.x->buffer)[id],
	((float *)cy->ct.x->buffer)[id],
	((float *)cy->ct.x->buffer)[id])


	radius = ((float *)cy->ct.radius->buffer)[id];
	if (r->direction.z)
	{
		t = -(r->origin.y / r->direction.y);
		p = position(*r, t);
		if (p.x * p.x + p.z * p.z <= radius * radius)
		{
			r->intersect.shape_t = CYLINDER;
			r->intersect.t = t;
			r->intersect.id = id;
			r->intersect.is_hit = 1;
			return ;
		}

	}

}*/

void	intersect_plane(t_plane *pl, const size_t id, t_ray *r)
{
	t_vec4	normal;
	float	dot;
	float	t;

	normal = normal_pl(*pl, id);
	dot = compute_dot(normal, r->direction);
	if (fabsf(dot) < EPSILON)
		return ;					// mean ray is // P
	t = compute_dot(sub_points(
		set_point(
			((float *)pl->pt.x->buffer)[id],
			((float *)pl->pt.y->buffer)[id],
			((float *)pl->pt.z->buffer)[id]),
			r->origin), normal) / dot;
	if (t < r->intersect.t && t >= EPSILON)
	{
		r->intersect.shape_t = PLANE;
		r->intersect.t = t;
		r->intersect.id = id;
		r->intersect.is_hit = 1;
	}
}

void	intersect_sphere(t_sphere *sp, size_t id, t_ray *r)
{
	t_vec4		sphere;
	t_point		sp_coords;
	float		radius;
	float		a;
	float		b;
	float		c;
	float		discriminant;
	float		sqrt_d;
	float		t[2];

	sp_coords = set_point(
		((float *)sp->st.x->buffer)[id],
		((float *)sp->st.y->buffer)[id],
		((float *)sp->st.z->buffer)[id]
	);
	sphere = sub_points(r->origin, sp_coords);
	radius = ((float *)sp->st.radius->buffer)[id];
	a = compute_dot(r->direction, r->direction);
	b = 2.0f * compute_dot(r->direction, sphere);
	c = compute_dot(sphere, sphere) - radius * radius;
	discriminant = b * b - 4.0f * a * c;
	if (discriminant < 0.0f)
		return ;
	sqrt_d = fsqrt(discriminant);
	t[0] = (-b - sqrt_d) / (2.0f * a);
	t[1] = (-b + sqrt_d) / (2.0f * a);
	if (t[0] >= EPSILON && r->intersect.t >= t[0])
	{
		r->intersect.shape_t = SPHERE;
		r->intersect.t = t[0];
		r->intersect.id = id;
		r->intersect.is_hit = 1;
	}
	else if (t[0] < 0 && t[1] >= EPSILON && r->intersect.t >= t[1])
	{
		r->intersect.shape_t = SPHERE;
		r->intersect.t = t[1];
		r->intersect.id = id;
		r->intersect.is_hit = 1;
	}
}