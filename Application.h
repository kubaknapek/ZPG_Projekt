#pragma once
#include <vector>
#include <cstddef>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Scene.h"
#include "Shader.h"
#include "ShaderProgram.h"
#include "Model.h"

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
	
	void createTriangleScene(); 
	void createSphereScene();    
	void createForestScene();  
	void createLoginScene();     
	void createForestScene2();
	void createSolarScene();
	void setScene(std::size_t index);
	static void error_callback(int error, const char* description);
	static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
	static void window_size_callback(GLFWwindow* window, int width, int height);
	void addSignature(Scene* s);   

	GLFWwindow* window;
	std::vector<Scene*> scenes;
	std::size_t currentScene;
	Shader* vertexShader;
	std::vector<Shader*> fragmentShaders;
	ShaderProgram* greenProgram;
	ShaderProgram* yellowProgram;
	ShaderProgram* brownProgram;

	Model* triangleModel;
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
};