
#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION 
#include <GLFW/glfw3.h>

#include "Application.h"
#include "Transformation.h"
#include "DrawableObject.h"
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include "sphere.h"
#include "tree.h"
#include "plain.h"
#include "bushes.h"
#include "login.h"

static const float triangle[18] = {
	 0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
	 0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
	-0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
};

Application::Application()
	: window(nullptr), currentScene(0), vertexShader(nullptr),
	greenProgram(nullptr), yellowProgram(nullptr), brownProgram(nullptr),
	triangleModel(nullptr), sphereModel(nullptr), treeModel(nullptr),
	plainModel(nullptr), loginModel(nullptr)
{
}

Application::~Application()
{
	for (Scene* s : scenes)
		delete s; 

	delete greenProgram;
	delete yellowProgram;
	delete brownProgram;

	for (Shader* s : fragmentShaders)
		delete s;
	delete vertexShader;

	delete triangleModel;
	delete sphereModel;
	delete treeModel;
	delete plainModel;
	delete loginModel;
	delete bushModel;

	if (window)
		glfwDestroyWindow(window);
	glfwTerminate();
}

void Application::error_callback(int error, const char* description)
{
	fputs(description, stderr);
}

void Application::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);

	if (action != GLFW_PRESS)
		return;

	Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
	if (!app)
		return;

	
	if (key >= GLFW_KEY_1 && key <= GLFW_KEY_9)
		app->setScene(key - GLFW_KEY_1);
	else if (key >= GLFW_KEY_KP_1 && key <= GLFW_KEY_KP_9)
		app->setScene(key - GLFW_KEY_KP_1);
}

void Application::window_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void Application::setScene(std::size_t index)
{
	if (index >= scenes.size())
	{
		std::cout << "Scena " << (index + 1) << " neexistuje." << std::endl;
		return;
	}
	currentScene = index;
	std::cout << "Scena " << (index + 1) << std::endl;
}

void Application::initialization()
{
	glfwSetErrorCallback(error_callback);

	if (!glfwInit())
		exit(EXIT_FAILURE);

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(800, 600, "ZPG", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	
	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, key_callback);
	glfwSetWindowSizeCallback(window, window_size_callback);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		exit(EXIT_FAILURE);
	}

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);
	glViewport(0, 0, width, height);

	glEnable(GL_DEPTH_TEST);
}

void Application::createShaders()
{
	
	vertexShader = new Shader(GL_VERTEX_SHADER, "shaders/basic.vert");

	Shader* green = new Shader(GL_FRAGMENT_SHADER, "shaders/green.frag");
	Shader* yellow = new Shader(GL_FRAGMENT_SHADER, "shaders/yellow.frag");
	Shader* brown = new Shader(GL_FRAGMENT_SHADER, "shaders/brown.frag");
	fragmentShaders = { green, yellow, brown };

	greenProgram = new ShaderProgram(vertexShader, green);
	yellowProgram = new ShaderProgram(vertexShader, yellow);
	brownProgram = new ShaderProgram(vertexShader, brown);
}

void Application::createModels()
{
	
	triangleModel = new Model(triangle, sizeof(triangle));
	sphereModel = new Model(sphere, sizeof(sphere));
	treeModel = new Model(tree, sizeof(tree));
	plainModel = new Model(plain, sizeof(plain));
	loginModel = new Model(login_model, sizeof(login_model));
	bushModel = new Model(bushes, sizeof(bushes));
	createTriangleScene();
	createSphereScene();
	createForestScene();
	createLoginScene();
	createForestScene2();
	setScene(0);
}

// --- Scene 1: triangle ---
void Application::createTriangleScene()
{
	Scene* s = new Scene();

	Transformation* t = new Transformation();
	s->addObject(new DrawableObject(triangleModel, greenProgram, t));

	addSignature(s);
	scenes.push_back(s);
}

// --- Scene 2: sphere ---
void Application::createSphereScene()
{
	Scene* s = new Scene();

	Transformation* t = new Transformation();
	t->scale(glm::vec3(0.5f));
	s->addObject(new DrawableObject(sphereModel, yellowProgram, t));
	addSignature(s);
	
	scenes.push_back(s);
}

// --- Scene 3: forest 
void Application::createForestScene()
{
	Scene* s = new Scene();

	// Ground 
	Transformation* tGround = new Transformation();
	tGround->translate(glm::vec3(0.0f, -0.9f, 0.9f));
	tGround->scale(glm::vec3(1.0f, 0.3f, 1.0f));
	tGround->rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	s->addObject(new DrawableObject(plainModel, brownProgram, tGround));

	// Trees 
	float xPositions[3] = { -0.6f, 0.0f, 0.6f };
	for (int i = 0; i < 3; i++)
	{
		Transformation* t = new Transformation();
		t->translate(glm::vec3(xPositions[i], -0.8f, 0.0f));
		t->scale(glm::vec3(0.1f));
		s->addObject(new DrawableObject(treeModel, greenProgram, t));
	}

	// Sun
	Transformation* tSun = new Transformation();
	tSun->translate(glm::vec3(0.6f, 0.7f, 0.0f));
	tSun->scale(glm::vec3(0.15f));
	s->addObject(new DrawableObject(sphereModel, yellowProgram, tSun));
	addSignature(s);
	
	scenes.push_back(s);
}

// --- Scena 4: login ---
void Application::createLoginScene()
{
	Scene* s = new Scene();

	Transformation* t = new Transformation();
	t->scale(glm::vec3(0.6f));
	t->rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	s->addObject(new DrawableObject(loginModel, yellowProgram, t));
	addSignature(s);
	scenes.push_back(s);
}


void Application::createForestScene2()
{
	Scene* s = new Scene();
	srand(42); 
	Transformation* tGround = new Transformation();
	tGround->translate(glm::vec3(0.0f, -0.9f, 0.9f));
	tGround->scale(glm::vec3(1.0f, 0.3f, 1.0f));
	tGround->rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f));
	s->addObject(new DrawableObject(plainModel, brownProgram, tGround));

	
	for (int i = 0; i < 12; i++)
	{
		float x = -0.9f + (rand() % 180) / 100.0f; 
		float y = -0.9f + (rand() % 25) / 100.0f;   
		float size = 0.07f + (rand() % 6) / 100.0f;  

		Transformation* t = new Transformation();
		t->translate(glm::vec3(x, y, y));           
		t->scale(glm::vec3(size));
		s->addObject(new DrawableObject(treeModel, greenProgram, t));
	}


	for (int i = 0; i < 12; i++)
	{
		float x = -0.95f + (rand() % 190) / 100.0f;
		float y = -0.95f + (rand() % 25) / 100.0f;   
		float size = 0.06f + (rand() % 5) / 100.0f;
		Transformation* t = new Transformation();
		t->translate(glm::vec3(x, y, y));
		t->scale(glm::vec3(size));
		s->addObject(new DrawableObject(bushModel, greenProgram, t));
	}


	Transformation* tSun = new Transformation();
	tSun->translate(glm::vec3(0.6f, 0.7f, 0.0f));
	tSun->scale(glm::vec3(0.15f));
	s->addObject(new DrawableObject(sphereModel, yellowProgram, tSun));

	addSignature(s);
	scenes.push_back(s);

	
}

void Application::run()
{
	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.5f, 0.75f, 1.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		scenes[currentScene]->draw();

		glfwPollEvents();
		glfwSwapBuffers(window);
	}
}


void Application::addSignature(Scene* s)
{
	
	Transformation* t = new Transformation();
	t->rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)); 
	t->scale(glm::vec3(0.15f));
	t->translate(glm::vec3(-0.8f, 0.88f, -0.5f));
	s->addObject(new DrawableObject(loginModel, yellowProgram, t));
}