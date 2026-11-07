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
#include <cmath>
#include <iostream>
#include "models/sphere.h"
#include "models/tree.h"
#include "models/plain.h"
#include "models/bushes.h"
#include "models/login.h"
#include "models/earth.h"
#include "models/moon.h"
#include "models/sun.h"
#include "models/clock.h"
#include "models/rocket.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "TransformComposite.h"
#include "DynamicRotate.h"
#include <glm/gtc/matrix_transform.hpp>

static const float MOUSE_SENSITIVITY = 0.003f;

static const std::size_t NIGHT_SCENE = 4;
static const glm::vec3 FIREFLY_POSITION = glm::vec3(1.0f, 0.5f, 0.0f);

static Transformation* placeAndScale(const glm::vec3& pos, const glm::vec3& scale)
{
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(pos));
	c->add(new Scale(scale));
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
	sphereModel(nullptr), treeModel(nullptr),
	plainModel(nullptr), loginModel(nullptr), bushModel(nullptr),
	sunModel(nullptr), earthModel(nullptr), moonModel(nullptr), rocketModel(nullptr),
	clockVertexShader(nullptr), clockProgram(nullptr), clockMesh(nullptr),
	treeVertexShader(nullptr), treeProgram(nullptr),
	ambientProgram(nullptr), ambientVertexShader(nullptr),
	lambertProgram(nullptr), lambertVertexShader(nullptr),
	phongProgram(nullptr), phongVertexShader(nullptr),
	blinnProgram(nullptr),
	phongColorProgram(nullptr), phongColorVertexShader(nullptr),
	camera(new Camera()), lastX(0.0), lastY(0.0)
{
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

	int fbWidth, fbHeight;
	glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
	if (fbHeight == 0)
		return;
	glViewport(0, 0, fbWidth, fbHeight);

	Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
	if (app)
		app->camera->setAspectRatio((float)fbWidth / (float)fbHeight);
}

void Application::cursor_callback(GLFWwindow* window, double x, double y)
{
	Application* app = static_cast<Application*>(glfwGetWindowUserPointer(window));
	if (!app)
		return;

	float dx = (float)(x - app->lastX);
	float dy = (float)(y - app->lastY);
	app->lastX = x;
	app->lastY = y;

	if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) != GLFW_PRESS)
		return;

	app->camera->rotate(dx * MOUSE_SENSITIVITY, dy * MOUSE_SENSITIVITY);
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
	glfwSetFramebufferSizeCallback(window, window_size_callback); 
	glfwSetCursorPosCallback(window, cursor_callback);

	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		printf("GLAD initialization failed\n");
		exit(EXIT_FAILURE);
	}

	int width, height;
	glfwGetWindowSize(window, &width, &height);
	window_size_callback(window, width, height);

	glEnable(GL_DEPTH_TEST);
}

void Application::createShaders()
{
	vertexShader = new Shader(GL_VERTEX_SHADER, "shaders/basic.vert");
	colorVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/color.vert");
	clockVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/clock.vert");
	treeVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/tree.vert");
	ambientVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/ambient.vert");
	lambertVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/lambert.vert");
	phongVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/phong.vert");
	phongColorVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/phongColor.vert");

	Shader* green = new Shader(GL_FRAGMENT_SHADER, "shaders/green.frag");
	Shader* yellow = new Shader(GL_FRAGMENT_SHADER, "shaders/yellow.frag");
	Shader* brown = new Shader(GL_FRAGMENT_SHADER, "shaders/brown.frag");
	Shader* colorFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/color.frag");
	Shader* treeFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/tree.frag");
	Shader* ambientFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/ambient.frag");
	Shader* lambertFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/lambert.frag");
	Shader* phongFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/phong.frag");
	Shader* blinnFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/blinn.frag");
	Shader* phongColorFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/phongColor.frag");
	fragmentShaders = { green, yellow, brown, colorFragment, treeFragment, ambientFragment, lambertFragment, phongFragment, blinnFragment, phongColorFragment };

	greenProgram = new ShaderProgram(vertexShader, green, camera);
	yellowProgram = new ShaderProgram(vertexShader, yellow, camera);
	brownProgram = new ShaderProgram(vertexShader, brown, camera);
	colorProgram = new ShaderProgram(colorVertexShader, colorFragment, camera);
	clockProgram = new ShaderProgram(clockVertexShader, colorFragment, camera);
	treeProgram = new ShaderProgram(treeVertexShader, treeFragment, camera);
	ambientProgram = new ShaderProgram(ambientVertexShader, ambientFragment, camera);
	lambertProgram = new ShaderProgram(lambertVertexShader, lambertFragment, camera);
	phongProgram = new ShaderProgram(phongVertexShader, phongFragment, camera);
	blinnProgram = new ShaderProgram(phongVertexShader, blinnFragment, camera);
	phongColorProgram = new ShaderProgram(phongColorVertexShader, phongColorFragment, camera);
}

void Application::createModels()
{
	sphereModel = new Model(sphere, sizeof(sphere));
	treeModel = new Model(tree, sizeof(tree));
	plainModel = new Model(plain, sizeof(plain));
	loginModel = new Model(login_model, sizeof(login_model));
	bushModel = new Model(bushes, sizeof(bushes));
	sunModel = new Model(sun, sizeof(sun), true);
	earthModel = new Model(earth, sizeof(earth), true);
	moonModel = new Model(moon, sizeof(moon), true);
	rocketModel = new Model(rocket, sizeof(rocket), true);
	clockMesh = new Model(clockModel, sizeof(clockModel), true);

	createFourSpheresScene(ambientProgram);   
	createFourSpheresScene(lambertProgram);   
	createFourSpheresScene(phongProgram);     
	createFourSpheresScene(blinnProgram);
	createForestScene2();
	createSolarScene();
	createBackSideScene();
	setScene(0);
}


void Application::createFourSpheresScene(ShaderProgram* program)
{
	Scene* s = new Scene();

	TransformComposite* left = new TransformComposite();
	left->add(new Translate(glm::vec3(-1.0f, 0.0f, 0.0f)));
	left->add(new Scale(glm::vec3(0.3f, 0.8f, 0.3f)));
	s->addObject(new DrawableObject(sphereModel, program, left));

	TransformComposite* top = new TransformComposite();
	top->add(new Translate(glm::vec3(0.0f, 1.0f, 0.0f)));
	top->add(new Scale(glm::vec3(0.4f)));
	s->addObject(new DrawableObject(sphereModel, program, top));

	TransformComposite* right = new TransformComposite();
	right->add(new Translate(glm::vec3(1.0f, 0.0f, 0.0f)));
	right->add(new Scale(glm::vec3(0.4f)));
	s->addObject(new DrawableObject(sphereModel, program, right));

	TransformComposite* bottom = new TransformComposite();
	bottom->add(new Translate(glm::vec3(0.0f, -1.0f, 0.0f)));
	bottom->add(new Scale(glm::vec3(0.4f)));
	s->addObject(new DrawableObject(sphereModel, program, bottom));

	addSignature(s);
	scenes.push_back(s);
}


void Application::createForestScene2()
{
	Scene* s = new Scene();
	srand(static_cast<unsigned int>(time(nullptr)));

	TransformComposite* ground = new TransformComposite();
	ground->add(new Translate(glm::vec3(0.0f, -0.9f, 0.0f)));
	ground->add(new Scale(glm::vec3(30.0f, 1.0f, 30.0f)));
	s->addObject(new DrawableObject(plainModel, brownProgram, ground));


	for (int i = 0; i < 74; i++)
	{
		float x = (rand() % 3000) / 100.0f - 15.0f;
		float z = (rand() % 3000) / 100.0f - 15.0f;
		if ((fabs(x) < 1.5f && fabs(z) < 1.5f) || (fabs(x - 5.0f) < 1.5f && fabs(z + 4.0f) < 1.5f))
		{
			i--;
			continue;
		}

		float angle = static_cast<float>(rand() % 360);
		float size = 0.25f + (rand() % 21) / 100.0f;
		s->addObject(new DrawableObject(treeModel, treeProgram,
			placeRotateScale(glm::vec3(x, -0.9f, z), angle, glm::vec3(size))));
	}


	for (int i = 0; i < 74; i++)
	{
		float x = (rand() % 3000) / 100.0f - 15.0f;
		float z = (rand() % 3000) / 100.0f - 15.0f;
		if ((fabs(x) < 1.5f && fabs(z) < 1.5f) || (fabs(x - 5.0f) < 1.5f && fabs(z + 4.0f) < 1.5f))
		{
			i--;
			continue;
		}
		float size = 0.5f + (rand() % 11) / 100.0f;
		s->addObject(new DrawableObject(bushModel, greenProgram,
			placeAndScale(glm::vec3(x, -0.9f, z), glm::vec3(size))));
	}


	TransformComposite* clock1 = new TransformComposite();
	clock1->add(new Translate(glm::vec3(0.0f, 0.3f, 0.0f)));
	clock1->add(new Rotate(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock1->add(new Scale(glm::vec3(-0.5f, 0.5f, 0.5f)));
	s->addObject(new DrawableObject(clockMesh, clockProgram, clock1));


	TransformComposite* clock2 = new TransformComposite();
	clock2->add(new Translate(glm::vec3(5.0f, 0.3f, -4.0f)));
	clock2->add(new Rotate(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock2->add(new Scale(glm::vec3(-0.5f, 0.5f, 0.5f)));
	s->addObject(new DrawableObject(clockMesh, clockProgram, clock2));


	TransformComposite* moonTransform = new TransformComposite();
	moonTransform->add(new DynamicRotate(15.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransform->add(new Translate(glm::vec3(20.0f, 6.0f, 0.0f)));
	moonTransform->add(new DynamicRotate(40.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransform->add(new Scale(glm::vec3(2.0f)));
	s->addObject(new DrawableObject(moonModel, colorProgram, moonTransform));

	
	TransformComposite* firefly = new TransformComposite();
	firefly->add(new Translate(FIREFLY_POSITION));
	firefly->add(new Scale(glm::vec3(0.04f)));
	s->addObject(new DrawableObject(sphereModel, yellowProgram, firefly));

	addSignature(s);
	scenes.push_back(s);
}


void Application::createSolarScene()
{
	Scene* s = new Scene();


	TransformComposite* sunTransform = new TransformComposite();
	sunTransform->add(new Scale(glm::vec3(0.25f)));
	s->addObject(new DrawableObject(sunModel, colorProgram, sunTransform));


	TransformComposite* earthTransform = new TransformComposite();
	earthTransform->add(new DynamicRotate(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	earthTransform->add(new Translate(glm::vec3(0.6f, 0.0f, 0.0f)));
	earthTransform->add(new Scale(glm::vec3(0.1f)));
	s->addObject(new DrawableObject(earthModel, phongColorProgram, earthTransform));


	TransformComposite* moonTransform = new TransformComposite();
	moonTransform->add(new DynamicRotate(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	moonTransform->add(new Translate(glm::vec3(0.6f, 0.0f, 0.0f)));
	moonTransform->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	moonTransform->add(new Translate(glm::vec3(0.2f, 0.0f, 0.0f)));
	moonTransform->add(new Scale(glm::vec3(0.05f)));
	s->addObject(new DrawableObject(moonModel, phongColorProgram, moonTransform));


	TransformComposite* rocketTransform = new TransformComposite();
	rocketTransform->add(new DynamicRotate(20.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	rocketTransform->add(new Translate(glm::vec3(1.0f, 0.0f, 0.0f)));
	rocketTransform->add(new Scale(glm::vec3(0.04f)));
	s->addObject(new DrawableObject(rocketModel, phongColorProgram, rocketTransform));

	addSignature(s);
	scenes.push_back(s);
}
void Application::createBackSideScene()
{
	Scene* s = new Scene();

	TransformComposite* t = new TransformComposite();
	t->add(new Translate(glm::vec3(0.0f, 0.0f, 1.5f)));   
	t->add(new Scale(glm::vec3(0.5f)));
	s->addObject(new DrawableObject(sphereModel, phongProgram, t));

	addSignature(s);
	scenes.push_back(s);
}

void Application::run()
{
	double lastTime = glfwGetTime();

	while (!glfwWindowShouldClose(window))
	{
		double now = glfwGetTime();
		float deltaTime = (float)(now - lastTime);
		lastTime = now;

		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera->toFront(deltaTime);
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera->toBack(deltaTime);
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera->toLeft(deltaTime);
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera->toRight(deltaTime);


		time_t t = time(nullptr);
		tm lt;
		localtime_s(&lt, &t);
		float sec = (float)lt.tm_sec;
		float mins = lt.tm_min + sec / 60.0f;
		float hrs = (lt.tm_hour % 12) + mins / 60.0f;
		const float TWO_PI = glm::radians(360.0f);

		clockProgram->setShaderProgram();
		clockProgram->setUniform("clockAngles",
			glm::vec3(hrs / 12.0f * TWO_PI, mins / 60.0f * TWO_PI, sec / 60.0f * TWO_PI));

		if (currentScene == NIGHT_SCENE)
			glClearColor(0.01f, 0.01f, 0.05f, 1.0f);   
		else
			glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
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