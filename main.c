#include "./include/gino.h"

void glfw_error_callback(int error, const char *description);
void glfw_key_callback (GLFWwindow* window, int key, int scancode, int action, int mods);
void setup_vao_vbo(GLFWwindow *window, unsigned int *VAO, unsigned int *VBO);
unsigned int create_shader_program(void);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{

	unsigned int VAO, VBO, shaderProgram;

	// TODO Mettere questa cacca in una funzione che inizializzi la finestra 🪟
	if (!glfwInit())
	{
		fprintf(stderr, "GLFW Init Error!\n");
		return (1);
	}
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwSetErrorCallback(glfw_error_callback);
	
	fprintf(stdout, "Creating GLFW Window!\n");
	GLFWwindow *window = glfwCreateWindow(800, 800, "GINO L'ENGINE PICCOLINO", NULL, NULL);
	if (!window)
	{
		fprintf(stderr, "Error while creating GLFW windows that probably you already saw!\n");
		return (1);
	}
	fprintf(stdout, "Window created!\n");

	// Make current context
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	gladLoadGL();

	glfwSetKeyCallback(window, glfw_key_callback);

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
    vertexShader = gino_new_shader("./shaders/generic.vert", GL_VERTEX_SHADER);
    fragmentShader = gino_new_shader("./shaders/generic.frag", GL_FRAGMENT_SHADER);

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