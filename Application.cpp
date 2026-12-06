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
#include "models/shrek.h"
#include "models/fiona.h"
#include "models/toilet.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "TransformComposite.h"
#include "DynamicRotate.h"
#include <glm/gtc/matrix_transform.hpp>
#include "BackSideScene.h"
#include "SolarScene.h"
#include "FourSpheresScene.h"
#include "ForestScene.h"
#include "TextureScene.h"
#include "Skybox.h"
#include "models/skycube.h"
#include "models/eb408.h"
#include "models/door.h"
#include "models/table.h"
#include "models/orangeChair.h"
#include "ClassroomScene.h"
#include "models/whiteboard.h"
#include "models/monitor.h"
#include "models/coinTexture.h"
#include "models/camaro.h"
#include "Texture.h"
#include "LineMove.h"
#include "BazierMove.h"
#include "RoadScene.h"
static const float MOUSE_SENSITIVITY = 0.003f;
static const float FLASHLIGHT_BRIGHTNESS = 6.0f;
static const std::size_t NIGHT_SCENE = 4;
static const float CAR_ANGLE = 0.0f;
static const float CAR_SCALE = 0.1f;
double Application::cursorX = 0.0;
double Application::cursorY = 0.0;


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
	camera(new Camera()), lastX(0.0), lastY(0.0),
	textureVertexShader(nullptr), textureProgram(nullptr), plainTextureModel(nullptr)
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

	if (key == GLFW_KEY_O) { app->mode = 0; app->hasA = false; std::cout << "Rezim: oznaceni" << std::endl; }
	if (key == GLFW_KEY_I) { app->mode = 1; app->hasA = false; std::cout << "Rezim: vkladani" << std::endl; }
	if (key == GLFW_KEY_M) { app->mode = 2; app->hasA = false; std::cout << "Rezim: pohyb (klikni na 2 body)" << std::endl; }
	if (key == GLFW_KEY_B) { app->mode = 3; app->bezierPoints.clear(); std::cout << "Rezim: auto na Bezierove krivce (klikej body 4, 7, 10 ..., pak Enter)" << std::endl; }
	if (key == GLFW_KEY_P) { app->mode = 4; std::cout << "Rezim: posun bodu (klikni na ridici bod, pak na nove misto)" << std::endl; }
	if (key == GLFW_KEY_ENTER && app->mode == 3)
	{
		int n = (int)app->bezierPoints.size();
		if (n >= 4 && (n - 1) % 3 == 0)
		{
			app->placeBezierCar(app->bezierPoints);
			app->bezierPoints.clear();
		}
		else
			std::cout << "Potrebuji 4, 7, 10 ... bodu, mas " << n << std::endl;
	}
	if (key == GLFW_KEY_F)
	{
		app->flashlightOn = !app->flashlightOn;
		glm::vec3 c;
		if (app->flashlightOn) {
			c = glm::vec3(FLASHLIGHT_BRIGHTNESS);
		}
		else {
			c = glm::vec3(0.0f);;
		}
		app->flashlight->setDiffuse(c);
		app->flashlight->setSpecular(c);

	}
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
	cursorX = x;
	cursorY = y;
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
void Application::handleClick(GLuint index, GLfloat depth, glm::vec3 pos)
{
	if (mode == 0)
	{
		if (index > 0)
			scenes[currentScene]->removeByID(index);
		return;
	}

	if (depth >= 1.0f)
		return;

	if (mode == 1)
	{
		placeCoin(pos);
	}
	else if (mode == 2)
	{
		if (!hasA)
		{
			pointA = pos;
			hasA = true;
			printf("Bod A: [%f, %f, %f]\n", pos.x, pos.y, pos.z);
		}
		else
		{
			printf("Bod B: [%f, %f, %f]\n", pos.x, pos.y, pos.z);
			placeMovingCoin(pointA, pos);
			hasA = false;
		}
	}
	else if (mode == 3)
	{
		bezierPoints.push_back(pos);
		printf("Bod %zu: [%f, %f, %f]\n", bezierPoints.size(), pos.x, pos.y, pos.z);
	}
	else if (mode == 4)
	{
		
		for (size_t i = 0; i < controlIds.size(); i++)
		{
			if (index != 0 && index == (controlIds[i] & 0xFF))
			{
				selected = (int)i;
				printf("Vybran bod %d\n", selected);
				return;
			}
		}

	
		if (selected != -1 && curve != nullptr)
		{
			curvePoints[selected] = pos;
			curve->setPoint(selected, pos);
			selected = -1;
			drawCurve();
		}
	}
}


void Application::placeBezierCar(const std::vector<glm::vec3>& points)
{
	std::vector<glm::vec3> p = points;
	for (size_t k = 3; k + 1 < p.size(); k += 3)
		//p[k+1] = 2·p[k] − p[k−1]. C1 
		p[k + 1] = 2.0f * p[k] - p[k - 1];   

	curve = new BazierMove(p, 0.4f, true);
	curvePoints = p;
	selected = -1;

	TransformComposite* t = new TransformComposite();
	t->add(curve);
	t->add(new Rotate(CAR_ANGLE, glm::vec3(0.0f, 1.0f, 0.0f)));
	t->add(new Scale(glm::vec3(CAR_SCALE)));
	scenes[currentScene]->addObject(new DrawableObject(carModel, colorProgram, t));

	drawCurve();
}

void Application::drawCurve()
{
	Scene* s = scenes[currentScene];


	s->clearDecorations(0);
	for (GLuint id : controlIds)
		s->removeByID(id);
	controlIds.clear();


	int steps = 20 * curve->getSegmentCount();
	for (int i = 0; i <= steps; i++)
	{
		glm::vec3 p = curve->getPoint(i / 20.0f);
		TransformComposite* c = new TransformComposite();
		c->add(new Translate(p));
		c->add(new Scale(glm::vec3(0.05f)));
		s->addDecoration(0, new DrawableObject(sphereModel, yellowProgram, c));
	}


	for (size_t i = 0; i < curvePoints.size(); i++)
	{
		TransformComposite* c = new TransformComposite();
		c->add(new Translate(curvePoints[i]));
		c->add(new Scale(glm::vec3(0.12f)));
		DrawableObject* obj = new DrawableObject(sphereModel, yellowProgram, c);
		s->addObject(obj);
		controlIds.push_back(obj->getID());
	}
}

void Application::button_callback(GLFWwindow* window, int button, int action, int mods)
{
	if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;

	int width, height;
	glfwGetFramebufferSize(window, &width, &height);

	GLint x = (GLint)cursorX;
	GLint y = (GLint)cursorY;
	GLint newy = height - y;

	GLuint index = 0;
	glReadPixels(x, newy, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_INT, &index);
	printf("Clicked on pixel %d, %d, stencil index %u\n", x, newy, index);

	GLfloat depth = 0.0f;
	glReadPixels(x, newy, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

	Application* app = (Application*)glfwGetWindowUserPointer(window);

	glm::vec3 screenPos = glm::vec3(x, newy, depth);
	glm::mat4 view = app->camera->getCamera();
	glm::mat4 projection = app->camera->getProjection();
	glm::vec4 viewport = glm::vec4(0, 0, width, height);

	glm::vec3 pos = glm::unProject(screenPos, view, projection, viewport);
	printf("unProject: depth %f, world position [%f, %f, %f]\n", depth, pos.x, pos.y, pos.z);

	app->handleClick(index, depth, pos);
}

void Application::placeCoin(glm::vec3 pos)
{
	TransformComposite* t = new TransformComposite();
	t->add(new Translate(pos + glm::vec3(0.0f, 0.06f, 0.0f)));
	t->add(new Scale(glm::vec3(0.3f)));
	scenes[currentScene]->addObject(new DrawableObject(coinModel, textureProgram, t, nullptr, coinTex));
}
void Application::placeMovingCoin(glm::vec3 a, glm::vec3 b)
{
	glm::vec3 lift = glm::vec3(0.0f, 0.018f, 0.0f);

	TransformComposite* t = new TransformComposite();
	t->add(new LineMove(a + lift, b + lift, 1.0f));
	t->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	t->add(new Scale(glm::vec3(0.3f)));
	scenes[currentScene]->addObject(new DrawableObject(coinModel, textureProgram, t, nullptr, coinTex));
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
	glfwWindowHint(GLFW_SAMPLES, 4);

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
	glEnable(GL_STENCIL_TEST);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glfwSetMouseButtonCallback(window, button_callback);
	glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
	glEnable(GL_MULTISAMPLE);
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
	textureVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/texture.vert");
	skyboxVertexShader = new Shader(GL_VERTEX_SHADER, "shaders/skybox.vert");
	Shader* skyboxFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/skybox.frag");
	skyboxProgram = new ShaderProgram(skyboxVertexShader, skyboxFragment, camera);
	Shader* multiLightFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/multiLight.frag");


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
	Shader* textureFragment = new Shader(GL_FRAGMENT_SHADER, "shaders/texture.frag");
	fragmentShaders = { green, yellow, brown, colorFragment, treeFragment, ambientFragment, lambertFragment, phongFragment, blinnFragment, phongColorFragment, textureFragment };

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
	textureProgram = new ShaderProgram(textureVertexShader, textureFragment, camera);


	sceneLight = new Light(glm::vec3(0.0f, 0.0f, 0.0f));



	lambertProgram->setLight(sceneLight);
	phongProgram->setLight(sceneLight);
	blinnProgram->setLight(sceneLight);
	phongColorProgram->setLight(sceneLight);
	//sceneLight->setPosition(glm::vec3(3.0f, 0.0f, 0.0f));

	multiLightProgram = new ShaderProgram(phongVertexShader, multiLightFragment, camera);
	redLight = new Light(glm::vec3(2.0f, 0.0f, 2.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f));
	sunLight = new Light(Light::DIRECTIONAL, glm::vec3(0.0f), glm::vec3(-1.0f, -1.0f, -1.0f), glm::vec3(0.5f, 0.5f, 0.6f), glm::vec3(0.5f, 0.5f, 0.6f));
	
	spotLight = new Light(Light::SPOT, glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(1.0f), glm::vec3(1.0f));
	spotLight->setCutoff(25.0f);

	flashlight = new Light(Light::SPOT, glm::vec3(0.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(FLASHLIGHT_BRIGHTNESS), glm::vec3(FLASHLIGHT_BRIGHTNESS));
	flashlight->setCutoff(15.0f);
	flashlight->setCone(10.0f, 18.0f);

	multiLightProgram->addLight(flashlight);


	//multiLightProgram->addLight(spotLight);
	//multiLightProgram->addLight(sunLight);
	//multiLightProgram->addLight(sceneLight);
	//multiLightProgram->addLight(redLight);

	forestProgram = new ShaderProgram(phongVertexShader, multiLightFragment, camera);
	moonLight = new Light(Light::DIRECTIONAL, glm::vec3(0.0f), glm::vec3(-0.3f, -1.0f, -0.2f), glm::vec3(0.15f, 0.18f, 0.35f), glm::vec3(0.1f, 0.1f, 0.2f));
	forestProgram->addLight(moonLight);
	forestProgram->addLight(flashlight);
	treeProgram->addLight(moonLight);
	treeProgram->addLight(flashlight);


	Shader* multiLightInstVert = new Shader(GL_VERTEX_SHADER, "shaders/multiLightInstanced.vert");
	forestInstProgram = new ShaderProgram(multiLightInstVert, multiLightFragment, camera);
	forestInstProgram->addLight(moonLight);
	forestInstProgram->addLight(flashlight);
	for (int i = 0; i < 5;i++) {
		float x = (rand() % 1200) / 100.0f - 6.0f;
		float y = -0.4f + (rand() % 120) / 100.0f;
		float z = (rand() % 1200) / 100.0f - 6.0f;
		glm::vec3 color = glm::vec3(1.0f, 0.9f, 0.3f);
		Light* l = new Light(glm::vec3(x, y, z), color * 3.0f, color * 3.0f);
		forestProgram->addLight(l);
		treeProgram->addLight(l);
		forestInstProgram->addLight(l);
		fireflyLights.push_back(l);

	}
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
	plainTextureModel = new Model(plainTexture, sizeof(plainTexture), false, true);
	shrekModel = new Model(shrek, sizeof(shrek), false, true);
	fionaModel = new Model(fiona, sizeof(fiona), false, true);
	toiletModel = new Model(toilet, sizeof(toilet), false, true);
	trackTex = new Texture("textures/track.png", 10);
	grassTex = new Texture("textures/grass.png", 11);

	skyboxModel = new Model(skycube, sizeof(skycube));

	skybox = new Skybox(skyboxModel, skyboxProgram, camera, {
	"skybox/cubemap/posx.jpg", "skybox/cubemap/negx.jpg",
	"skybox/cubemap/posy.jpg", "skybox/cubemap/negy.jpg",
	"skybox/cubemap/posz.jpg", "skybox/cubemap/negz.jpg" }, 4);

	eb408Model = new Model(eb408, sizeof(eb408), false, true);
	doorModel = new Model(door, sizeof(door), false, true);
	chairModel = new Model(orangeChair, sizeof(orangeChair), false, true);
	tableModel = new Model(table, sizeof(table), false, true);
	whiteboardModel = new Model(whiteboard, sizeof(whiteboard), false, true);
	monitorModel = new Model(monitor, sizeof(monitor), false, true);
	coinModel = new Model(coinTexture, sizeof(coinTexture), false, true);
	coinTex = new Texture("textures/coin.png", 7);
	carModel = new Model(camaro, sizeof(camaro), true);

	scenes.push_back(new FourSpheresScene(sphereModel, ambientProgram, loginModel, yellowProgram));
	scenes.push_back(new FourSpheresScene(sphereModel, lambertProgram, loginModel, yellowProgram));
	scenes.push_back(new FourSpheresScene(sphereModel, phongProgram, loginModel, yellowProgram));
	scenes.push_back(new FourSpheresScene(sphereModel, blinnProgram, loginModel, yellowProgram));

	forestScene = new ForestScene(plainModel, treeModel, bushModel, clockMesh, moonModel, sphereModel, loginModel, forestProgram, treeProgram, clockProgram, colorProgram, yellowProgram, coinModel, textureProgram, coinTex, fireflyLights, bushes, sizeof(bushes), forestInstProgram);
	scenes.push_back(forestScene);

	scenes.push_back(new SolarScene(sunModel, earthModel, moonModel, rocketModel, colorProgram, phongColorProgram, loginModel, yellowProgram));
	
	scenes.push_back(new BackSideScene(sphereModel, phongProgram, loginModel, yellowProgram));

	scenes.push_back(new RoadScene(plainTextureModel, textureProgram, trackTex, grassTex, treeModel, treeProgram, loginModel, yellowProgram));
	//scenes.push_back(new TextureScene(plainTextureModel, shrekModel, fionaModel, toiletModel, textureProgram, loginModel, yellowProgram));
	scenes.push_back(new ClassroomScene(eb408Model, doorModel, chairModel, tableModel, monitorModel, whiteboardModel, textureProgram, loginModel, yellowProgram));

	setScene(0);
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


		flashlight->setPosition(camera->getEye());
		flashlight->setDirection(camera->getTarget());
		forestScene->updateFireflies();

		if (currentScene == NIGHT_SCENE && forestScene->collectCoins(camera->getEye()))
		{
			std::string title = "ZPG - Penizky: " + std::to_string(forestScene->getCollected()) + "/" + std::to_string(forestScene->getTotalCoins());
			glfwSetWindowTitle(window, title.c_str());
			if (forestScene->getCollected() == forestScene->getTotalCoins())
				std::cout << "Vyhral jsi! Sebral jsi vsechny penizky." << std::endl;
		}

		clockProgram->setShaderProgram();
		clockProgram->setUniform("clockAngles",
			glm::vec3(hrs / 12.0f * TWO_PI, mins / 60.0f * TWO_PI, sec / 60.0f * TWO_PI));

		if (currentScene == NIGHT_SCENE)
			glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
		glStencilFunc(GL_ALWAYS, 0, 0xFF);
		if (currentScene == 7 or currentScene == 8)
		{
			skybox->draw();
			glClear(GL_DEPTH_BUFFER_BIT);
		}
		scenes[currentScene]->draw();

		glfwPollEvents();
		glfwSwapBuffers(window);
	}
}