#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#undef GLAD_GL_IMPLEMENTATION 
#include <GLFW/glfw3.h>
#include "Application.h"
#include "Transformation.h"
#include "DrawableObject.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctime>
#include <iostream>
#include "models/sphere.h"
#include "models/tree.h"
#include "models/plain.h"
#include "models/bushes.h"
#include "models/login.h"
#include "models/earth.h"
#include "models/moon.h"
#include "models/sun.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "TransformComposite.h"
#include "DynamicRotate.h"

static const float triangle[18] = {
	 0.0f,  0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
	 0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
	-0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
};

static Transformation* placeAndScale(const glm::vec3& pos, const glm::vec3& scale)
{
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(pos));
	c->add(new Scale(scale));
	return c;
}

static Transformation* makeGround()
{
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(glm::vec3(0.0f, -0.9f, 0.9f)));
	c->add(new Rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
	c->add(new Scale(glm::vec3(1.0f, 1.0f, 0.3f)));
	return c;
}

static Transformation* placeRotateScale(const glm::vec3& pos, float angleDegrees, const glm::vec3& scale)
{
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(pos));
	c->add(new Rotate(angleDegrees, glm::vec3(0.0f, 1.0f, 0.0f)));
	c->add(new Scale(scale));
	return c;
}

Application::Application()
	: window(nullptr), currentScene(0),
	vertexShader(nullptr), colorVertexShader(nullptr),
	greenProgram(nullptr), yellowProgram(nullptr), brownProgram(nullptr), colorProgram(nullptr),
	triangleModel(nullptr), sphereModel(nullptr), treeModel(nullptr),
	plainModel(nullptr), loginModel(nullptr), bushModel(nullptr),
	sunModel(nullptr), earthModel(nullptr), moonModel(nullptr)
{
}

Application::~Application()
{
	for (Scene* s : scenes)
		delete s;

	delete greenProgram;
	delete yellowProgram;
	delete brownProgram;
	delete colorProgram;

	for (Shader* s : fragmentShaders)
		delete s;
	delete vertexShader;
	delete colorVertexShader;

	delete triangleModel;
	delete sphereModel;
	delete treeModel;
	delete plainModel;
	delete loginModel;
	delete bushModel;
	delete sunModel;
	delete earthModel;
	delete moonModel;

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
	colorVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/color.vert");

	Shader* green = new Shader(GL_FRAGMENT_SHADER, "shaders/green.frag");
	Shader* yellow = new Shader(GL_FRAGMENT_SHADER, "shaders/yellow.frag");
	Shader* brown = new Shader(GL_FRAGMENT_SHADER, "shaders/brown.frag");
	Shader* colorFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/color.frag");
	fragmentShaders = { green, yellow, brown, colorFragment };

	greenProgram = new ShaderProgram(vertexShader, green);
	yellowProgram = new ShaderProgram(vertexShader, yellow);
	brownProgram = new ShaderProgram(vertexShader, brown);
	colorProgram = new ShaderProgram(colorVertexShader, colorFragment);
}

void Application::createModels()
{
	triangleModel = new Model(triangle, sizeof(triangle));
	sphereModel = new Model(sphere, sizeof(sphere));
	treeModel = new Model(tree, sizeof(tree));
	plainModel = new Model(plain, sizeof(plain));
	loginModel = new Model(login_model, sizeof(login_model));
	bushModel = new Model(bushes, sizeof(bushes));
	sunModel = new Model(sun, sizeof(sun), true);
	earthModel = new Model(earth, sizeof(earth), true);
	moonModel = new Model(moon, sizeof(moon), true);

	createTriangleScene();
	createSphereScene();
	createForestScene();
	createLoginScene();
	createForestScene2();
	createSolarScene();
	setScene(0);
}

// --- Scena 1: trojúhelník (rotace, potom posun: obíhá kolem středu) ---
void Application::createTriangleScene()
{
	Scene* s = new Scene();

	TransformComposite* t = new TransformComposite();
	//t->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	//t->add(new Translate(glm::vec3(0.5f, 0.0f, 0.0f)));
	t->add(new Translate(glm::vec3(0.5f, 0.0f, 0.0f)));
	t->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	s->addObject(new DrawableObject(triangleModel, greenProgram, t));

	addSignature(s);
	scenes.push_back(s);
}

// --- Scena 2: koule ---
void Application::createSphereScene()
{
	Scene* s = new Scene();

	TransformComposite* t = new TransformComposite();
	t->add(new Scale(glm::vec3(0.5f)));
	s->addObject(new DrawableObject(sphereModel, yellowProgram, t));

	addSignature(s);
	scenes.push_back(s);
}

// --- Scena 3: les ---
void Application::createForestScene()
{
	Scene* s = new Scene();

	s->addObject(new DrawableObject(plainModel, brownProgram, makeGround()));

	float xPositions[3] = { -0.6f, 0.0f, 0.6f };
	for (int i = 0; i < 3; i++)
	{
		s->addObject(new DrawableObject(treeModel, greenProgram,
			placeAndScale(glm::vec3(xPositions[i], -0.8f, 0.0f), glm::vec3(0.1f))));
	}

	s->addObject(new DrawableObject(sphereModel, yellowProgram,
		placeAndScale(glm::vec3(0.6f, 0.7f, 0.0f), glm::vec3(0.15f))));

	addSignature(s);
	scenes.push_back(s);
}

// --- Scena 4: login ---
void Application::createLoginScene()
{
	Scene* s = new Scene();

	TransformComposite* t = new TransformComposite();
	t->add(new Rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
	t->add(new Scale(glm::vec3(0.6f)));
	s->addObject(new DrawableObject(loginModel, yellowProgram, t));

	addSignature(s);
	scenes.push_back(s);
}

// --- Scena 5: les 2 (náhodné stromy a keře) ---
void Application::createForestScene2()
{
	Scene* s = new Scene();
	srand(static_cast<unsigned int>(time(nullptr)));

	s->addObject(new DrawableObject(plainModel, brownProgram, makeGround()));

	for (int i = 0; i < 12; i++)
	{
		float angle = static_cast<float>(rand() % 360);
		float x = -0.9f + (rand() % 180) / 100.0f;
		float y = -0.9f + (rand() % 25) / 100.0f;
		float size = 0.07f + (rand() % 6) / 100.0f;
		s->addObject(new DrawableObject(treeModel, greenProgram,
			placeRotateScale(glm::vec3(x, y, y), angle, glm::vec3(size))));
	}

	for (int i = 0; i < 12; i++)
	{
		float x = -0.95f + (rand() % 190) / 100.0f;
		float y = -0.95f + (rand() % 25) / 100.0f;
		float size = 0.06f + (rand() % 5) / 100.0f;
		s->addObject(new DrawableObject(bushModel, greenProgram,
			placeAndScale(glm::vec3(x, y, y), glm::vec3(size))));
	}

	s->addObject(new DrawableObject(sphereModel, yellowProgram,
		placeAndScale(glm::vec3(0.6f, 0.7f, 0.0f), glm::vec3(0.15f))));

	addSignature(s);
	scenes.push_back(s);
}

// --- Scena 6: sluneční soustava ---
void Application::createSolarScene()
{
	Scene* s = new Scene();

	// Slunce: jen zmenšit
	TransformComposite* sunTransform = new TransformComposite();
	sunTransform->add(new Scale(glm::vec3(0.25f)));
	s->addObject(new DrawableObject(sunModel, colorProgram, sunTransform));

	// Země: oběh kolem Slunce
	TransformComposite* earthTransform = new TransformComposite();
	earthTransform->add(new DynamicRotate(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	earthTransform->add(new Translate(glm::vec3(0.6f, 0.0f, 0.0f)));
	earthTransform->add(new Scale(glm::vec3(0.1f)));
	s->addObject(new DrawableObject(earthModel, colorProgram, earthTransform));

	// Měsíc: transformace Země vlevo (veze se s ní), vlastní oběh a velikost vpravo
	TransformComposite* moonTransform = new TransformComposite();
	moonTransform->add(new DynamicRotate(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	moonTransform->add(new Translate(glm::vec3(0.6f, 0.0f, 0.0f)));
	moonTransform->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	moonTransform->add(new Translate(glm::vec3(0.2f, 0.0f, 0.0f)));
	moonTransform->add(new Scale(glm::vec3(0.05f)));
	s->addObject(new DrawableObject(moonModel, colorProgram, moonTransform));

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
	TransformComposite* t = new TransformComposite();
	t->add(new Translate(glm::vec3(-0.8f, 0.88f, -0.5f)));
	t->add(new Rotate(90.0f, glm::vec3(1.0f, 0.0f, 0.0f)));
	t->add(new Scale(glm::vec3(0.15f)));
	s->addObject(new DrawableObject(loginModel, yellowProgram, t));
}