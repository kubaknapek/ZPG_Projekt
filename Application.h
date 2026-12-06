#pragma once
#include <vector>
#include <cstddef>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include "Scene.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Model.h"
#include "Camera.h"
#include "Light.h"
class Skybox;
class Texture;
class ForestScene;
class ForestScene;
class BazierMove;


class Application
{
public:
	Application();
	~Application();

	void initialization();
	void createShaders();
	void createModels();
	void run();

private:

	int mode = 0;
	glm::vec3 pointA = glm::vec3(0.0f);
	bool hasA = false;
	void handleClick(GLuint index, GLfloat depth, glm::vec3 pos);

	void setScene(std::size_t index);
	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void window_size_callback(GLFWwindow* window, int width, int height);
	static void cursor_callback(GLFWwindow* window, double x, double y);
	static void button_callback(GLFWwindow* window, int button, int action, int mods);
	void addSignature(Scene* s);


	static double cursorX, cursorY;
	GLFWwindow* window;
	std::vector<Scene*> scenes;
	std::size_t currentScene;
	Shader* vertexShader;
	std::vector<Shader*> fragmentShaders;
	ShaderProgram* greenProgram;
	ShaderProgram* yellowProgram;
	ShaderProgram* brownProgram;

	Model* sphereModel;
	Model* treeModel;
	Model* plainModel;
	Model* loginModel;
	Model* bushModel;

	Shader* colorVertexShader;
	Shader* colorFragmentShader;
	ShaderProgram* colorProgram;
	Model* sunModel;
	Model* earthModel;
	Model* moonModel;
	Model* rocketModel;
	Model* plainTextureModel;

	Shader* clockVertexShader;
	ShaderProgram* clockProgram;
	Model* clockMesh;

	Shader* treeVertexShader;
	ShaderProgram* treeProgram;

	Shader* ambientVertexShader;
	ShaderProgram* ambientProgram;
	Shader* lambertVertexShader;
	ShaderProgram* lambertProgram;
	Shader* phongVertexShader;
	ShaderProgram* phongProgram;
	ShaderProgram* blinnProgram;
	Shader* phongColorVertexShader;
	ShaderProgram* phongColorProgram;

	Camera* camera;
	double lastX;
	double lastY;



	Shader* textureVertexShader;
	ShaderProgram* textureProgram;
	Model* shrekModel;
	Model* fionaModel;
	Model* toiletModel;
	Shader* skyboxVertexShader;
	ShaderProgram* skyboxProgram;
	Model* skyboxModel;
	Skybox* skybox;


	Model* eb408Model;
	Model* doorModel;
	Model* chairModel;
	Model* tableModel;
	Model* whiteboardModel;
	Model* monitorModel;

	Model* coinModel;
	void placeCoin(glm::vec3 pos);
	void placeMovingCoin(glm::vec3 a, glm::vec3 b);
	Texture* coinTex;

	ShaderProgram* multiLightProgram = nullptr;
	Light* redLight = nullptr;
	Light* sunLight = nullptr;
	Light* spotLight = nullptr;
	Light* flashlight = nullptr;
	Light* sceneLight = nullptr;
	std::vector<Light*> fireflyLights;
	bool flashlightOn = true;
	ShaderProgram* forestProgram = nullptr;
	Light* moonLight = nullptr;
	ForestScene* forestScene = nullptr;

	std::vector<glm::vec3> bezierPoints;
	void placeBezierCar(const std::vector<glm::vec3>& points);

	BazierMove* curve = nullptr;
	std::vector<glm::vec3> curvePoints;
	std::vector<GLuint> controlIds;
	std::vector<GLuint> dotIds;
	int selected = -1;
	void drawCurve();

	Texture* trackTex = nullptr;
	Texture* grassTex = nullptr;
	Model* carModel = nullptr;


	ShaderProgram* forestInstProgram = nullptr;
};