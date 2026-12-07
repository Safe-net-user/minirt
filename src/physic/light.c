#include "light.h"
#include "maths/vec4.h"
#include "shape/color.h"
#include "core.h"
#include "core/intersection.h"
#include "core/ray.h"

int is_shadowed(t_mrt *mrt, const t_vec4 normal, const t_point p)
{
	t_vec4		v;
	t_point		origin;
	t_intersect	inter;
	float		distance;
	t_vec4		direction;

	origin = add_vector_to_point(p, mul_vector(normal, TINY_EPSILON));
	v = sub_points(mrt->light.coords, origin);
	distance = compute_magnitude(v);
	direction = normalize_vector(v);
	inter = intersect_any(mrt, set_ray(origin, direction));
	if (inter.is_hit && inter.t < distance)
		return (true);
	return (false);
}

int	lighting(const t_rgba object_color, const t_amb_light al, const t_light light, const t_point point, const t_vec4 normal, const int is_shadowed)
{
	t_rgba		final_color;
	t_vec4	v_light;
	float	dot_product;

	// Ambient reflection
	final_color = compute_ambient(object_color, al);
	if (is_shadowed)
		return (rgba_to_int(final_color));
	// Diffuse reflection
	v_light = sub_points(light.coords, point);
	v_light = normalize_vector(v_light);
	dot_product = compute_dot(normal, v_light);
	if (dot_product <= 0)
		return (rgba_to_int(final_color));
	// on utilise directement light.ratio car par defaut, on nous demande de ne pas utiliser la couleur des lumières
	final_color = add_rgba(final_color, mul_rgba(mul_rgba(object_color, light.ratio), dot_product));
	return (rgba_to_int(final_color));
}
