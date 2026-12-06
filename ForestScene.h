#pragma once
#include <vector>
#include "Scene.h"
#include "Light.h"
#include "Transformation.h"

class Texture;

class ForestScene : public Scene
{
public:
	ForestScene(Model* plainModel, Model* treeModel, Model* bushModel,
		Model* clockMesh, Model* moonModel, Model* sphereModel, Model* loginModel,
		ShaderProgram* lightProgram, ShaderProgram* treeProgram, ShaderProgram* clockProgram,
		ShaderProgram* colorProgram, ShaderProgram* yellowProgram,
		Model* coinModel, ShaderProgram* textureProgram, Texture* coinTex,
		const std::vector<Light*>& fireflyLights,
		const float* bushVertices, std::size_t bushBytes, ShaderProgram* bushProgram);

	void updateFireflies();
	bool collectCoins(const glm::vec3& playerPos);
	int getCollected() const { return collected; }
	int getTotalCoins() const { return totalCoins; }

private:
	std::vector<Light*> lights;
	std::vector<Transformation*> moves;

	std::vector<DrawableObject*> coinObjects;
	std::vector<glm::vec3> coinPositions;
	int collected = 0;
	int totalCoins = 0;
};