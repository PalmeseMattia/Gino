#include "./include/gino.h"

void glfw_error_callback(int error, const char *description);
void glfw_key_callback (GLFWwindow* window, int key, int scancode, int action, int mods);
void setup_vao_vbo(GLFWwindow *window, unsigned int *VAO, unsigned int *VBO, unsigned int *EBO);
unsigned int create_shader_program(void);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{

	GLFWwindow		*window;
	t_g_init		init_params;
	unsigned int	VAO, VBO, EBO, shaderProgram;
	unsigned int	texture_id;

	init_params = (t_g_init){
		.window_title = "GINO L'ENGINE PICCOLINO",
		.error_callback = glfw_error_callback,
		.framebuffer_size_callback = framebuffer_size_callback,
		.key_callback = glfw_key_callback,
		.version_major = 4,
		.version_minor = 6,
		.x_res = 800,
		.y_res = 800
	};

	window = g_init(init_params);

	// Load texture
	texture_id = create_texture("./assets/benni.png");

	shaderProgram = create_shader_program();
	setup_vao_vbo(window, &VAO, &VBO, &EBO);
	//glUseProgram(shaderProgram);
	GLint timeLoc = glGetUniformLocation(shaderProgram, "time");

	while (!glfwWindowShouldClose(window))
	{
		float t = (float)glfwGetTime();
		
		glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

		glBindTexture(GL_TEXTURE_2D, texture_id);
		glUseProgram(shaderProgram);
		
		glUniform1f(timeLoc, t);
        
		glBindVertexArray(VAO);

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return (0);
}

unsigned int	create_texture(const char *file_path)
{
	unsigned int	texture_id;
	t_raw_texture	raw_texture;

	raw_texture = load_texture(file_path);
	if (raw_texture.raw_data == NULL)
	{
		log_error("TEXTURE::READING", "failed to read texture");
		return 0;
	}
	glGenTextures(1, &texture_id);
	glBindTexture(GL_TEXTURE_2D, texture_id);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, raw_texture.width, raw_texture.height, 0, GL_RGB, GL_UNSIGNED_BYTE, raw_texture.raw_data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(raw_texture.raw_data);
	return (texture_id);
}

// Maybe allocata sull'heap?
t_raw_texture	load_texture(const char *file_path)
{
	t_raw_texture	texture;
	unsigned int	width, height, nr_channels;
	unsigned char	*texture_data;

	stbi_set_flip_vertically_on_load(G_TRUE);
	texture.raw_data = stbi_load(file_path, &width, &height, &nr_channels, 0);
	texture.width = width;
	texture.height = height;
	texture.nr_channels = nr_channels;
	return (texture);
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

void setup_vao_vbo(GLFWwindow *window, unsigned int *VAO, unsigned int *VBO, unsigned int *EBO)
{
	float vertices[] = {
        // positions          // colors				// texture cords
         0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,		1.0f, 1.0f,
         0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,		1.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,		0.0f, 0.0f,
        -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,		0.0f, 1.0f
    };
	unsigned int indices[] = {
		0,1,3,
		1,2,3
	};

	glGenVertexArrays(1, VAO);
	glGenBuffers(1, VBO);
	glGenBuffers(1, EBO);

	glBindVertexArray(*VAO);

	glBindBuffer(GL_ARRAY_BUFFER, *VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) 0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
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
