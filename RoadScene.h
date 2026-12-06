#pragma once

#include "Scene.h"
#include "Texture.h"

class RoadScene : public Scene
{
public:
	RoadScene(Model* plainTextureModel, ShaderProgram* textureProgram,
		Texture* trackTex, Texture* grassTex,
		Model* treeModel, ShaderProgram* treeProgram,
		Model* loginModel, ShaderProgram* yellowProgram);
};