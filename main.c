#include "./include/gino.h"

void glfw_error_callback(int error, const char *description);
void glfw_key_callback (GLFWwindow* window, int key, int scancode, int action, int mods);
void setup_vao_vbo(GLFWwindow *window, unsigned int *VAO, unsigned int *VBO);
unsigned int create_shader_program(void);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{

	GLFWwindow		*window;
	t_g_init		init_params;
	unsigned int	VAO, VBO, shaderProgram;

	init_params = (t_g_init){
		.window_title = "GINO L'ENGINE PICCOLINO",
		.error_callback = glfw_error_callback,
		.framebuffer_size_callback = framebuffer_size_callback,
		.key_callback = glfw_key_callback,
		.version_major = 3,
		.version_minor = 3,
		.x_res = 800,
		.y_res = 800
	};

	window = g_init(init_params);

	shaderProgram = create_shader_program();
	setup_vao_vbo(window, &VAO, &VBO);
	glUseProgram(shaderProgram);

	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return (0);
}

unsigned int create_shader_program(void)
{
    t_shader    *vertexShader;
	t_shader	*fragmentShader;
    GLint       success;
    char        info_log[512];

	//TODO control return (Che mi ha fatto bestemmiare quindi meglio controllarlo)
    vertexShader = g_new_shader("./shaders/generic.vert", GL_VERTEX_SHADER);
    fragmentShader = g_new_shader("./shaders/generic.frag", GL_FRAGMENT_SHADER);

    // Shader Program
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader->id);
    glAttachShader(shaderProgram, fragmentShader->id);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, info_log);
        fprintf(stderr, "Shader Program Linking Failed:\n%s\n", info_log);
    }

    // TODO: engine custom function to delete shader and free struct.
    // Do i really need a structure for the shader? (ma che lingua si parla qua?)
    glDeleteShader(vertexShader->id);
    glDeleteShader(fragmentShader->id);

    return shaderProgram;
}

void setup_vao_vbo(GLFWwindow *window, unsigned int *VAO, unsigned int *VBO)
{
	float vertices[] = {
		-0.5f, -0.5f, 0.0f,	    1.0f, 0.0f, 0.0f,
		0.5f, -0.5f, 0.0f,		0.0f, 1.0f, 0.0f,
		0.0f, 0.5f, 0.0f,		0.0f, 0.0f , 1.0f
	};

	glGenVertexArrays(1, VAO);
	glGenBuffers(1, VBO);

	glBindVertexArray(*VAO);
	glBindBuffer(GL_ARRAY_BUFFER, *VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *) 0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
}

void glfw_key_callback (GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, GLFW_TRUE);
	}
}

void glfw_error_callback(int error, const char *description)
{
	fprintf(stderr, "GLFW Error %d. Description: \n%s\n", error, description);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}