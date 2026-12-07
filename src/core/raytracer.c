#include <stddef.h>
#include <stdio.h>
#include "core.h"
#include "macros.h"
#include "minirt.h"
#include "mlx.h"
#include "core/ray.h"
#include "entity/camera.h"
#include "core/intersection.h"

t_intersect intersect_any(t_mrt *mrt, t_ray r)
{
	size_t id;

	id = 0;
	while (id < mrt->sphere.st.x->size)
		intersect_sphere(&mrt->sphere, id++, &r);
	id = 0;
	while (id < mrt->plane.pt.x->size)
		intersect_plane(&mrt->plane, id++, &r);
	return (r.intersect);
}

static void	scene_intersect(t_mrt *mrt, t_ray *r)
{
	size_t	id;

	id = 0;
	while (id < mrt->sphere.st.x->size)
	{
		intersect_sphere(&mrt->sphere, id, r);
		id++;
	}
	id = 0;
	while (id < mrt->plane.pt.x->size)
	{
		intersect_plane(&mrt->plane, id, r);
		id++;
	}
}

static void	set_lut_funct(t_lutfunct *lutfunct)
{
	lutfunct[0] = sphere_wrapper;
	lutfunct[1] = NULL;
	lutfunct[2] = plane_wrapper;
}

void	launch_ray_tracer(t_mrt *mrt)
{
	t_ray	r;
	size_t	x;
	size_t	y;
	t_lutfunct	lutfunct[3];

	set_lut_funct(lutfunct);
	y = 0;
	mrt->img = mlx_new_image(mrt->mlx, WINDOW_WIDTH, WINDOW_HEIGHT);
	mrt->addr = mlx_get_data_addr(
			mrt->img, &mrt->bpp, &mrt->ll, &mrt->endian);
	while (y < WINDOW_HEIGHT)
	{
		x = 0;
		while (x < WINDOW_WIDTH)
		{
			r = camera_ray(mrt->cam, x, y);
			scene_intersect(mrt, &r);
			if (r.intersect.is_hit)
				lutfunct[r.intersect.shape_t](mrt, r, x, y);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(mrt->mlx, mrt->mlx_win, mrt->img, 0, 0);
}