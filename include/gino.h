#ifndef ENGINE_GINO_H
# define ENGINE_GINO_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "stb_image.h"

#define G_TRUE 1
#define G_FALSE 0
#define G_DEBUG 0
#define PATH_MAX 4096

typedef char GBool;

typedef struct s_shader
{
    GLuint          id;
    GLenum          type;
    const char      *source_file;
}   t_shader;

typedef struct s_raw_texture
{
    unsigned char   *raw_data;
    unsigned int    width;
    unsigned int    height;
    unsigned int    nr_channels;
}   t_raw_texture;

typedef struct s_g_init
{
    const char      *window_title;
    void            (* key_callback)(GLFWwindow* window, int key, int scancode, int action, int mods);
    void            (* framebuffer_size_callback)(GLFWwindow* window, int width, int height);
    void            (*error_callback)(int error, const char *description);
    uint64_t        x_res;
    uint64_t        y_res;
    uint8_t         version_major;
    uint8_t         version_minor;
}   t_g_init;

GLFWwindow  *g_init(t_g_init init_params);
char        *read_file(const char *source_path);
void        log_error(const char *preamble, const char *fmt, ...);
t_shader    *g_new_shader(const char *source_file, GLenum type);
unsigned int	create_texture(const char *file_path);
t_raw_texture	load_texture(const char *file_path);

#endif