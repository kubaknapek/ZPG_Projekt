#include "RoadScene.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "TransformComposite.h"
#include <cstdlib>
#include <cmath>

static const float TRACK_SIZE = 15.0f;  


static Transformation* treeTransform(float x, float z)
{
	float angle = (float)(rand() % 360);
	float size = 0.25f + (rand() % 21) / 100.0f;
	TransformComposite* c = new TransformComposite();
	c->add(new Translate(glm::vec3(x, -0.9f, z)));
	c->add(new Rotate(angle, glm::vec3(0.0f, 1.0f, 0.0f)));
	c->add(new Scale(glm::vec3(size)));
	return c;
}

RoadScene::RoadScene(Model* plainTextureModel, ShaderProgram* textureProgram,
	Texture* trackTex, Texture* grassTex,
	Model* treeModel, ShaderProgram* treeProgram,
	Model* loginModel, ShaderProgram* yellowProgram)
{
	
	TransformComposite* outer = new TransformComposite();
	outer->add(new Translate(glm::vec3(0.0f, -0.92f, 0.0f)));
	outer->add(new Scale(glm::vec3(100.0f, 1.0f, 100.0f)));
	addObject(new DrawableObject(plainTextureModel, textureProgram, outer, nullptr, grassTex));

	
	TransformComposite* track = new TransformComposite();
	track->add(new Translate(glm::vec3(0.0f, -0.88f, 0.0f)));
	track->add(new Scale(glm::vec3(TRACK_SIZE, 1.0f, TRACK_SIZE)));
	addObject(new DrawableObject(plainTextureModel, textureProgram, track, nullptr, trackTex));


	


	float half = TRACK_SIZE / 2.0f + 1.0f;
	for (int i = 0; i < 40; i++)
	{
		float x = (rand() % 8000) / 100.0f - 40.0f;
		float z = (rand() % 8000) / 100.0f - 40.0f;
		if (fabs(x) < half && fabs(z) < half)
		{
			i--;
			continue;
		}
		addObject(new DrawableObject(treeModel, treeProgram, treeTransform(x, z)));
	}

	addSignature(loginModel, yellowProgram);
}