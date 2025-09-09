/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aloimusa <aloimusa@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:49:05 by aloimusa          #+#    #+#             */
/*   Updated: 2025/06/19 16:49:16 by aloimusa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H
#include "MLX42.h"
#include "libft.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

typedef struct s_fractol
{
    mlx_t       *mlx;
    mlx_image_t *image;
    int         ftype;
    double      zoom;
    double      offset_x;
    double      offset_y;
    double      const_real;
    double      const_imag;
    double      color_shift;
} t_fractol;

enum e_ftype {
    JULIA,
    MANDELBROT,
};

#define WIDTH 200
#define HEIGHT 200
#define MAX_ITERATION 1000

#endif
