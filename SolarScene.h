#pragma once
#include "Scene.h"

class SolarScene : public Scene {


public:
	SolarScene(Model* sunModel, Model* earthModel, Model* moonModel, Model* rocketModel,
		ShaderProgram* colorProgram, ShaderProgram* phongColorProgram,
		Model* loginModel, ShaderProgram* yellowProgram);
};