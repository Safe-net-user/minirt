#ifndef WINDOW_H
#define WINDOW_H

#include "minirt.h"

void	my_mlx_put(t_mrt *mrt, int x, int y, int color);
int		key_hook(int keycode, void *param);
int		free_mlx_mrt(t_mrt *mrt);
int		key_hook(int keycode, void *param);
void	free_mlx(t_mrt *mrt);

#endif //WINDOW_H
