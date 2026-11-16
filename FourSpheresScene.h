#pragma once
#include "Scene.h"

class FourSpheresScene : public Scene
{
public:
	FourSpheresScene(Model* sphereModel, ShaderProgram* program,Model* loginModel, ShaderProgram* yellowProgram);
};
