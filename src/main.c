/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aloimusa <aloimusa@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/21 18:58:35 by aloimusa          #+#    #+#             */
/*   Updated: 2025/07/21 18:58:40 by aloimusa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MLX42.h"
#include "fractol.h"
#include <stdint.h>

void tooltip(const char *s);
void init_fractal(t_fractol *fractal, int ac, char **av);
int parse_julia(char *real, char *imag, double const_real, double const_imag);
uint32_t color(uint32_t iteration, double shift);
void render(t_fractol *fractal);
double ft_strtod(const char *s, char **endptr);
char *ft_strtod2(double *num, const char *s);
uint32_t mandelbrot(double c_real, double c_imag);
uint32_t julia(double z_real, double z_imag, double c_real, double c_imag);
void scroll_hook(double xdelta, double ydelta, void *p);
void key_hook(mlx_key_data_t keydata, void *p);

int main(int ac, char **av)
{
    t_fractol fractal;

    if (ac < 2 || ac > 4)
        tooltip(NULL);
    if (ft_strncmp(av[1], "mandelbrot", 11) != 0 && ft_strncmp(av[1], "julia", 6) != 0)
        tooltip(NULL);
    init_fractal(&fractal, ac, av);
    fractal.mlx = mlx_init(WIDTH, HEIGHT, "fractol", true);
    if (!fractal.mlx)
        exit(EXIT_FAILURE);
    fractal.image = mlx_new_image(fractal.mlx, WIDTH, HEIGHT);
    if (!fractal.image)
    {
        mlx_terminate(fractal.mlx);
        exit(EXIT_FAILURE);
    }
    if (mlx_image_to_window(fractal.mlx, fractal.image, 0, 0) == -1)
    {
        mlx_delete_image(fractal.mlx, fractal.image);
        mlx_terminate(fractal.mlx);
        exit(EXIT_FAILURE);
    }
    render(&fractal);
    mlx_key_hook(fractal.mlx, &key_hook, &fractal);
    mlx_scroll_hook(fractal.mlx, &scroll_hook, &fractal);
    mlx_loop(fractal.mlx);
    mlx_delete_image(fractal.mlx, fractal.image);
    mlx_terminate(fractal.mlx);
    exit(EXIT_SUCCESS);
}

void key_hook(mlx_key_data_t keydata, void *p)
{
    t_fractol *fractal = (t_fractol *)p;
    double speed = 0.15 / fractal->zoom;
    if (keydata.key == MLX_KEY_A && (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT))
        fractal->color_shift += 0.1;
    else if (keydata.key == MLX_KEY_S && (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT))
        fractal->color_shift -= 0.1;
    else if (keydata.key == MLX_KEY_LEFT && (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT))
        fractal->offset_x -= speed;
    else if (keydata.key == MLX_KEY_RIGHT && (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT))
        fractal->offset_x += speed;
    else if (keydata.key == MLX_KEY_DOWN && (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT))
        fractal->offset_y -= speed;
    else if (keydata.key == MLX_KEY_UP && (keydata.action == MLX_PRESS || keydata.action == MLX_REPEAT))
        fractal->offset_y += speed;
    render(fractal);
    if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
        mlx_close_window(fractal->mlx);
}

void scroll_hook(double xdelta, double ydelta, void *p)
{
    t_fractol *fractal = (t_fractol *)p;
    if (ydelta > 0)
        fractal->zoom *= 1.1;
    else if (ydelta < 0)
        fractal->zoom /= 1.1;
    render(fractal);
}

void render(t_fractol *fractal)
{
    int x;
    int y;
    double real;
    double imag;
    uint32_t iteration;

    y = -1;
    while (++y < HEIGHT)
    {
        x = -1;
        while (++x < WIDTH)
        {
            real = (x - WIDTH / 2.0) / (0.25 * fractal->zoom * WIDTH) + fractal->offset_x;
            imag = (y - HEIGHT / 2.0) / (0.25 * fractal->zoom * HEIGHT) + fractal->offset_y;
            if (fractal->ftype == MANDELBROT)
                iteration = mandelbrot(real, imag);
            else
                iteration = julia(real, imag, fractal->const_real, fractal->const_imag);
            mlx_put_pixel(fractal->image, x, y, color(iteration, fractal->color_shift));
        }
    }
}

void render_fast(t_fractol *fractal)
{
    int x;
    int y;
    double real;
    double imag;
    uint32_t iteration;

    y = -4;
    while ((y += 4) < HEIGHT)
    {
        x = -4;
        while ((x += 4) < WIDTH)
        {
            real = (x - WIDTH / 2.0) / (0.25 * fractal->zoom * WIDTH) + fractal->offset_x;
            imag = (y - HEIGHT / 2.0) / (0.25 * fractal->zoom * HEIGHT) + fractal->offset_y;
            if (fractal->ftype == MANDELBROT)
                iteration = mandelbrot(real, imag);
            else
                iteration = julia(real, imag, fractal->const_real, fractal->const_imag);
            mlx_put_pixel(fractal->image, x, y, color(iteration, fractal->color_shift));
            if (x + 1 < WIDTH)
                mlx_put_pixel(fractal->image, x + 1, y, color(iteration, fractal->color_shift));
            if (y + 1 < HEIGHT)
                mlx_put_pixel(fractal->image, x, y + 1, color(iteration, fractal->color_shift));
            if (x + 1 < WIDTH && y + 1 < HEIGHT)
                mlx_put_pixel(fractal->image, x + 1, y + 1,color(iteration, fractal->color_shift));
        }
    }
}

uint32_t color(uint32_t iteration, double shift)
{
    double t;
    int r;
    int g;
    int b;

    if (iteration == MAX_ITERATION)
        return 0x000000FF;
    t = (double)iteration / MAX_ITERATION;
    r = (int)(255 * (0.5 + 0.5 * sin(t * 3.0 + shift)));
    g = (int)(255 * (0.5 + 0.5 * sin(t * 3.0 + shift + 2.094)));
    b = (int)(255 * (0.5 + 0.5 * sin(t * 3.0 + shift + 4.188)));
    return (r << 24) | (g << 16) | (b << 8) | 255;
}

void tooltip(const char *s)
{
    if (s)
        ft_printf(s);
    ft_printf("yo this aint how you do this\n");
    exit(EXIT_SUCCESS);
}

void init_fractal(t_fractol *fractal, int ac, char **av)
{
    char *endptr;

    fractal->zoom = 1.0;
    fractal->offset_x = 0.0;
    fractal->offset_y = 0.0;
    fractal->color_shift = 1.0;
    if (ft_strncmp(av[1], "mandelbrot", 11) == 0)
        fractal->ftype = MANDELBROT;
    else
    {
        fractal->ftype = JULIA;
        if (ac != 4)
            tooltip(NULL);
        fractal->const_real = ft_strtod(av[2], &endptr);
        if (*endptr != '\0')
            tooltip(NULL);
        fractal->const_imag = ft_strtod(av[3], &endptr);
        if (*endptr != '\0')
            tooltip(NULL);
    }
}

double ft_strtod(const char *s, char **endptr)
{
    int i;
    double num;
    short sign;

    i = 0;
    num = 0.0;
    sign = 1;
    *endptr = (char *)s;
    if (!s)
        return (0.0);
    if (s[i] == '-' || s[i] == '+')
        if (s[i++] == '-')
            sign = -1;
    while (s[i] && ft_isdigit(s[i]))
        num = num * 10 + (s[i++] - '0');
    if (s[i] == '.')
        *endptr = ft_strtod2(&num, &s[i + 1]);
    else
        *endptr = (char *)&s[i];
    return (num * sign);
}

char *ft_strtod2(double *num, const char *s)
{
    int i;
    char *ptr;

    i = 0;
    while (s[i] && ft_isdigit(s[i]))
        *num = *num * 10 + (s[i++] - '0');
    ptr = (char *)&s[i];
    while (i-- > 0)
        *num = *num / 10;
    return (ptr);
}

uint32_t mandelbrot(double c_real, double c_imag)
{
    double x;
    double y;
    double xtemp;
    int iteration;

    x = 0.0;
    y = 0.0;
    iteration = 0;
    while ((x * x + y * y <= 4.0) && (iteration < MAX_ITERATION))
    {
        xtemp = x * x - y * y + c_real;
        y = 2 * x * y + c_imag;
        x = xtemp;
        iteration++;
    }
    return (iteration);
}

uint32_t julia(double z_real, double z_imag, double c_real, double c_imag)
{
    double x;
    double y;
    double xtemp;
    int iteration;

    x = z_real;
    y = z_imag;
    iteration = 0;
    while ((x * x + y * y <= 4.0) && (iteration < MAX_ITERATION))
    {
        xtemp = x * x - y * y + c_real;
        y = 2 * x * y + c_imag;
        x = xtemp;
        iteration++;
    }
    return (iteration);
}
