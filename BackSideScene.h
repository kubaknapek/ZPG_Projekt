#pragma once
#include "Scene.h"

class BackSideScene : public Scene {

public: 
	BackSideScene(Model* sphereModel, ShaderProgram* phongProgram,Model* loginModel, ShaderProgram* yellowProgram);
};