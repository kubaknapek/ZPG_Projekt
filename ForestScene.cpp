#include "ForestScene.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "DynamicRotate.h"
#include "TransformComposite.h"
#include "Material.h"
#include "Texture.h"
#include "InstancedObject.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cstdlib>
#include <cmath>
#include <ctime>
#include <iostream>
static Transformation* placeAndScale(const glm::vec3& pos, const glm::vec3& scale)
{
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(pos));
	c->add(new Scale(scale));
	return c;
}

static Transformation* placeRotateScale(const glm::vec3& pos, float angleDegrees, const glm::vec3& scale)
{
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(pos));
	c->add(new Rotate(angleDegrees, glm::vec3(0.0f, 1.0f, 0.0f)));
	c->add(new Scale(scale));
	return c;
}

ForestScene::ForestScene(Model* plainModel, Model* treeModel, Model* bushModel,
	Model* clockMesh, Model* moonModel, Model* sphereModel, Model* loginModel,
	ShaderProgram* lightProgram, ShaderProgram* treeProgram, ShaderProgram* clockProgram,
	ShaderProgram* colorProgram, ShaderProgram* yellowProgram,
	Model* coinModel, ShaderProgram* textureProgram, Texture* coinTex,
	const std::vector<Light*>& fireflyLights,
	const float* bushVertices, std::size_t bushBytes, ShaderProgram* bushProgram)
{
	srand(static_cast<unsigned int>(time(nullptr)));

	Material* groundMaterial = new Material(glm::vec3(0.3f), glm::vec3(0.25f, 0.18f, 0.10f), glm::vec3(0.02f), 4.0f);
	Material* bushMaterial = new Material(glm::vec3(0.05f), glm::vec3(0.05f, 0.20f, 0.05f), glm::vec3(0.02f), 8.0f);

	TransformComposite* ground = new TransformComposite();
	ground->add(new Translate(glm::vec3(0.0f, -0.9f, 0.0f)));
	ground->add(new Scale(glm::vec3(30.0f, 1.0f, 30.0f)));
	addObject(new DrawableObject(plainModel, lightProgram, ground, groundMaterial));

	for (int i = 0; i < 74; i++)
	{
		float x = (rand() % 3000) / 100.0f - 15.0f;
		float z = (rand() % 3000) / 100.0f - 15.0f;
		if ((fabs(x) < 1.5f && fabs(z) < 1.5f) || (fabs(x - 5.0f) < 1.5f && fabs(z + 4.0f) < 1.5f))
		{
			i--;
			continue;
		}

		float angle = static_cast<float>(rand() % 360);
		float size = 0.25f + (rand() % 21) / 100.0f;
		addObject(new DrawableObject(treeModel, treeProgram,
			placeRotateScale(glm::vec3(x, -0.9f, z), angle, glm::vec3(size))));
	}

	
	std::vector<glm::vec3> bushPositions;
	while (bushPositions.size() < 10000)
	{
		float x = (rand() % 3000) / 100.0f - 15.0f;
		float z = (rand() % 3000) / 100.0f - 15.0f;
		bushPositions.push_back(glm::vec3(x, -0.9f, z));
	}
	addObject(new InstancedObject(bushVertices, bushBytes, bushPositions, bushProgram, bushMaterial));

	TransformComposite* clock1 = new TransformComposite();
	clock1->add(new Translate(glm::vec3(0.0f, 0.3f, 0.0f)));
	clock1->add(new Rotate(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock1->add(new Scale(glm::vec3(-0.5f, 0.5f, 0.5f)));
	addObject(new DrawableObject(clockMesh, clockProgram, clock1));

	TransformComposite* clock2 = new TransformComposite();
	clock2->add(new Translate(glm::vec3(5.0f, 0.3f, -4.0f)));
	clock2->add(new Rotate(180.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	clock2->add(new Scale(glm::vec3(-0.5f, 0.5f, 0.5f)));
	addObject(new DrawableObject(clockMesh, clockProgram, clock2));

	TransformComposite* moonTransform = new TransformComposite();
	moonTransform->add(new DynamicRotate(15.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransform->add(new Translate(glm::vec3(20.0f, 6.0f, 0.0f)));
	moonTransform->add(new DynamicRotate(40.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
	moonTransform->add(new Scale(glm::vec3(2.0f)));
	addObject(new DrawableObject(moonModel, colorProgram, moonTransform));

	
	for (Light* l : fireflyLights)
	{
		glm::vec3 center(-10.0f + (rand() % 2000) / 100.0f, (rand() % 80) / 100.0f, -10.0f + (rand() % 2000) / 100.0f);
		float radius = 1.5f + (rand() % 200) / 100.0f;
		float speed = 20.0f + (float)(rand() % 60);

		TransformComposite* t = new TransformComposite();
		t->add(new Translate(center));
		t->add(new DynamicRotate(speed, glm::vec3(0.0f, 1.0f, 0.0f)));
		t->add(new Translate(glm::vec3(radius, 0.0f, 0.0f)));
		t->add(new Scale(glm::vec3(0.04f)));

		addObject(new DrawableObject(sphereModel, yellowProgram, t));
		lights.push_back(l);
		moves.push_back(t);
	}


	totalCoins = 10;
	for (int i = 0; i < totalCoins; i++)
	{
		glm::vec3 p(-12.0f + (rand() % 2400) / 100.0f, -0.5f, -12.0f + (rand() % 2400) / 100.0f);

		TransformComposite* t = new TransformComposite();
		t->add(new Translate(p));
		t->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 1.0f, 0.0f)));
		t->add(new Scale(glm::vec3(0.3f)));

		DrawableObject* o = new DrawableObject(coinModel, textureProgram, t, nullptr, coinTex);
		addObject(o);
		coinObjects.push_back(o);
		coinPositions.push_back(p);
		std::cout << "Mince " << i << ": x=" << p.x << " z=" << p.z << std::endl;
	}

	addSignature(loginModel, yellowProgram);
}

void ForestScene::updateFireflies()
{
	for (std::size_t i = 0; i < lights.size(); i++)
	{
		glm::vec3 pos = glm::vec3(moves[i]->getMatrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
		lights[i]->setPosition(pos);
	}
}

bool ForestScene::collectCoins(const glm::vec3& playerPos)
{
	bool changed = false;
	for (std::size_t i = 0; i < coinObjects.size(); )
	{
		float dx = coinPositions[i].x - playerPos.x;
		float dz = coinPositions[i].z - playerPos.z;
		if (dx * dx + dz * dz < 0.8f * 0.8f)
		{
			removeByID(coinObjects[i]->getID());
			coinObjects.erase(coinObjects.begin() + i);
			coinPositions.erase(coinPositions.begin() + i);
			collected++;
			changed = true;
		}
		else
			i++;
	}
	return changed;
}
