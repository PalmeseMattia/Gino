#ifndef ENGINE_GINO_H
# define ENGINE_GINO_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define GINO_DEBUG 0
#define PATH_MAX 4096

typedef struct s_shader
{
    GLuint          id;
    GLenum          type;
    const char      *source_file;
}   t_shader;

char *read_file(const char *source_path);
void log_error(const char *preamble, const char *fmt, ...);
t_shader *gino_new_shader(const char *source_file, GLenum type);

#endif