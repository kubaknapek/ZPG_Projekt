#pragma once
#include "Scene.h"

class ClassroomScene : public Scene
{
public:
	ClassroomScene(Model* eb408Model, Model* doorModel, Model* chairModel, Model* tableModel, Model* monitorModel,
		Model* whiteboardModel, ShaderProgram* textureProgram, Model* loginModel, ShaderProgram* yellowProgram);
};