#include "window.h"
#include "minirt.h"
#include "mlx.h"
#include "shape/shape.h"
#include <stdlib.h>

static void	free_mrt(t_mrt *mrt)
{
	free_cylinder(mrt);
	free_plane(mrt);
	free_sphere(mrt);
}

void free_mlx(t_mrt *mrt)
{
	mlx_destroy_window(mrt->mlx, mrt->mlx_win);
	mlx_destroy_display(mrt->mlx);
	free(mrt->mlx);
}

int	free_mlx_mrt(t_mrt *mrt)
{
	mlx_destroy_window(mrt->mlx, mrt->mlx_win);
	mlx_destroy_image(mrt->mlx, mrt->img);
	mlx_destroy_display(mrt->mlx);
	free(mrt->mlx);
	free_mrt(mrt);
	exit(0);
}

void	my_mlx_put(t_mrt *mrt, int x, int y, const int color)
{
	char    *dst;

	dst = mrt->addr + (y * mrt->ll + x * (mrt->bpp / 8));
	*(unsigned int *)dst = color;
}

int	key_hook(int keycode, void *param)
{
	t_mrt	*mrt;

	mrt = (t_mrt *)param;
	if (keycode == ESC_KEY)
		free_mlx_mrt(mrt);
	return (0);
}