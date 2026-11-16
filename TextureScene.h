#pragma once
#include "Scene.h"

class TextureScene : public Scene
{
public:
	TextureScene(Model* plainTextureModel, Model* shrekModel, Model* fionaModel, Model* toiletModel,
		ShaderProgram* textureProgram, Model* loginModel, ShaderProgram* yellowProgram);
};