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

	void createFourSpheresScene(ShaderProgram* program);
	void createForestScene2();
	void createSolarScene();
	void createBackSideScene();
	void setScene(std::size_t index);
	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void window_size_callback(GLFWwindow* window, int width, int height);
	static void cursor_callback(GLFWwindow* window, double x, double y);
	void addSignature(Scene* s);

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
};