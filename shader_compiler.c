#include "./include/gino.h"

t_shader *gino_new_shader(const char *source_file, GLenum type)
{
    t_shader        *shader;
    const char      *shader_source;
    GLuint          id;
    GLenum          err;
    int             success;
    char            info_log[512];

    shader = (t_shader *)calloc(1, sizeof(t_shader));
    if (!shader)
        return (NULL);
    shader_source = read_file(source_file);
    shader -> type = type;

    if (GINO_DEBUG)
    {
        shader -> source_file = strndup(source_file, PATH_MAX);
    }

    id = glCreateShader(type);
    if (id == 0)
    {
        err = glGetError();
        if (err == GL_INVALID_ENUM)
            log_error("SHADER::CREATION", "Invalid enum type: %s\n", type);
        else
            log_error("SHADER::CREATION", "An error has occured. ERROR CODE: %li\n", err);
        goto error;
    }
    shader -> id = id;
    glShaderSource(id, 1, &shader_source, NULL);
    glCompileShader(id);
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(id, 512, NULL, info_log);
        log_error("SHADER::COMPILATION", "An error has occured" 
            "during compilation of shader %d: %s\n", id, info_log);
        goto error;
    }

    return (shader);

error:
    if (shader)
        free(shader);
    return (NULL);
}

//TODO: ficcare questi metodi in un luogo comune
void log_error(const char *preamble, const char *fmt, ...)
{
    va_list args;

    fprintf(stderr, "[%s] ", preamble);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputc('\n', stderr);
}
