#pragma once

#include "Scene.h"
#include "Light.h"

class ForestScene : public Scene
{
public:
	ForestScene(Model* plainModel, Model* treeModel, Model* bushModel,
		Model* clockMesh, Model* moonModel, Model* sphereModel, Model* loginModel,
		ShaderProgram* brownProgram, ShaderProgram* treeProgram, ShaderProgram* greenProgram,
		ShaderProgram* clockProgram, ShaderProgram* colorProgram, ShaderProgram* yellowProgram,
		Light* fireflyLight);
};