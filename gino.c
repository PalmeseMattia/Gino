#include "./include/gino.h"

GLFWwindow   *g_init(t_g_init init_params)
{
// TODO Mettere questa cacca in una funzione che inizializzi la finestra 🪟
	if (!glfwInit())
	{
		fprintf(stderr, "GLFW Init Error!\n");
		return (G_FALSE);
	}
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, init_params.version_major);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, init_params.version_minor);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwSetErrorCallback(init_params.error_callback);
	
	fprintf(stdout, "Creating GLFW Window!\n");
	GLFWwindow *window = glfwCreateWindow(init_params.x_res, init_params.y_res, init_params.window_title, NULL, NULL);
	if (!window)
	{
		fprintf(stderr, "Error while creating GLFW windows that probably you already saw!\n");
		return (NULL);
	}
	fprintf(stdout, "Window created!\n");

	// Make current context
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, init_params.framebuffer_size_callback);

	gladLoadGL();

	glfwSetKeyCallback(window, init_params.key_callback);
    return (window);
}

t_shader *g_new_shader(const char *source_file, GLenum type)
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

    if (G_DEBUG)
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

void log_error(const char *preamble, const char *fmt, ...)
{
    va_list args;

    fprintf(stderr, "[%s] ", preamble);
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fputc('\n', stderr);
}

// TODO: manage some errors like file not found, no eof ecc...
// what happens with large files?
char *read_file(const char *source_path)
{
    FILE            *file;
    char            *file_content;
    unsigned long   length;

    file = fopen(source_path, "r");
    fseek(file, 0, SEEK_END);
    length = ftell(file);
    fseek(file, 0, SEEK_SET);

    file_content = (char *)calloc(length + 1, sizeof(char));
    if (!file_content)
        return (NULL);
    
    fread(file_content, sizeof(char), length, file);

    fclose(file);
    return (file_content);
}