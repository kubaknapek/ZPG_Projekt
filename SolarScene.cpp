#include "SolarScene.h"
#include "Translate.h"
#include "Scale.h"
#include "DynamicRotate.h"
#include "TransformComposite.h"

SolarScene::SolarScene(Model* sunModel, Model* earthModel, Model* moonModel, Model* rocketModel,
	ShaderProgram* colorProgram, ShaderProgram* phongColorProgram,
	Model* loginModel, ShaderProgram* yellowProgram)
{
	TransformComposite* sunTransform = new TransformComposite();
	sunTransform->add(new Scale(glm::vec3(0.25f)));
	addObject(new DrawableObject(sunModel, colorProgram, sunTransform));

	TransformComposite* earthTransform = new TransformComposite();
	earthTransform->add(new DynamicRotate(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	earthTransform->add(new Translate(glm::vec3(0.6f, 0.0f, 0.0f)));
	earthTransform->add(new Scale(glm::vec3(0.1f)));
	addObject(new DrawableObject(earthModel, phongColorProgram, earthTransform));

	TransformComposite* moonTransform = new TransformComposite();
	moonTransform->add(new DynamicRotate(45.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	moonTransform->add(new Translate(glm::vec3(0.6f, 0.0f, 0.0f)));
	moonTransform->add(new DynamicRotate(90.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	moonTransform->add(new Translate(glm::vec3(0.2f, 0.0f, 0.0f)));
	moonTransform->add(new Scale(glm::vec3(0.05f)));
	addObject(new DrawableObject(moonModel, phongColorProgram, moonTransform));

	TransformComposite* rocketTransform = new TransformComposite();
	rocketTransform->add(new DynamicRotate(20.0f, glm::vec3(0.0f, 0.0f, 1.0f)));
	rocketTransform->add(new Translate(glm::vec3(1.0f, 0.0f, 0.0f)));
	rocketTransform->add(new Scale(glm::vec3(0.04f)));
	addObject(new DrawableObject(rocketModel, phongColorProgram, rocketTransform));

	addSignature(loginModel, yellowProgram);
}