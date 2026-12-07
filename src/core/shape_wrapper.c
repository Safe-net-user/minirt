#include <stddef.h>
#include <stdint.h>

#include "minirt.h"
#include "core.h"
#include "physic/light.h"
#include "maths/point.h"
#include "shape/sphere.h"
#include "core/ray.h"
#include "maths/vec4.h"
#include "shape/color.h"
#include "window/window.h"
#include <stdio.h>

void	sphere_wrapper(t_mrt *mrt, t_ray r, size_t x, size_t y)
{
	t_point	pos;
	t_vec4	normal;
	t_rgba	obj_color;
	pos = position(r, r.intersect.t);
	normal = normal_sp(
		set_point(
			((float *)mrt->sphere.st.x->buffer)[r.intersect.id],
			((float *)mrt->sphere.st.y->buffer)[r.intersect.id],
			((float *)mrt->sphere.st.z->buffer)[r.intersect.id]), pos);
	obj_color = set_rgba(
		((uint8_t *)mrt->sphere.sr.r->buffer)[r.intersect.id],
		((uint8_t *)mrt->sphere.sr.g->buffer)[r.intersect.id],
		((uint8_t *)mrt->sphere.sr.b->buffer)[r.intersect.id],
		0.0f);
	my_mlx_put(
		mrt, x, y, lighting(obj_color, mrt->amb_light, mrt->light, pos, normal, is_shadowed(mrt, normal, pos)));
}

void	plane_wrapper(t_mrt *mrt, t_ray r, size_t x, size_t y)
{
	t_point	pos;
	t_vec4	normal;
	t_rgba	obj_color;

	pos = position(r, r.intersect.t);
	normal = normal_pl(mrt->plane, r.intersect.id);
	obj_color = set_rgba(
		((uint8_t *)mrt->plane.pr.r->buffer)[r.intersect.id],
		((uint8_t *)mrt->plane.pr.g->buffer)[r.intersect.id],
		((uint8_t *)mrt->plane.pr.b->buffer)[r.intersect.id],
		0.0f);
	my_mlx_put(
		mrt, x, y, lighting(obj_color, mrt->amb_light, mrt->light, pos, normal, is_shadowed(mrt, normal, pos)));
}
/*
void	cylinder_wrapper(t_mrt *mrt, t_ray r, size_t x, size_t y)
{
	t_point	pos;
	t_vec4	normal;
	t_rgba	obj_color;

	pos = position(r, r.intersect.t);
	normal = normal_cy();
}*/
