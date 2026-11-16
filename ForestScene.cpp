#include "ForestScene.h"
#include "Translate.h"
#include "Rotate.h"
#include "Scale.h"
#include "DynamicRotate.h"
#include "TransformComposite.h"
#include <cstdlib>
#include <cmath>
#include <ctime>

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
	ShaderProgram* brownProgram, ShaderProgram* treeProgram, ShaderProgram* greenProgram,
	ShaderProgram* clockProgram, ShaderProgram* colorProgram, ShaderProgram* yellowProgram,
	Light* fireflyLight)
{
	srand(static_cast<unsigned int>(time(nullptr)));

	TransformComposite* ground = new TransformComposite();
	ground->add(new Translate(glm::vec3(0.0f, -0.9f, 0.0f)));
	ground->add(new Scale(glm::vec3(30.0f, 1.0f, 30.0f)));
	addObject(new DrawableObject(plainModel, brownProgram, ground));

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

	for (int i = 0; i < 74; i++)
	{
		float x = (rand() % 3000) / 100.0f - 15.0f;
		float z = (rand() % 3000) / 100.0f - 15.0f;
		if ((fabs(x) < 1.5f && fabs(z) < 1.5f) || (fabs(x - 5.0f) < 1.5f && fabs(z + 4.0f) < 1.5f))
		{
			i--;
			continue;
		}
		float size = 0.5f + (rand() % 11) / 100.0f;
		addObject(new DrawableObject(bushModel, greenProgram,
			placeAndScale(glm::vec3(x, -0.9f, z), glm::vec3(size))));
	}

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

	TransformComposite* firefly = new TransformComposite();
	firefly->add(new Translate(fireflyLight->getPosition()));
	firefly->add(new Scale(glm::vec3(0.04f)));
	addObject(new DrawableObject(sphereModel, yellowProgram, firefly));

	addSignature(loginModel, yellowProgram);
}