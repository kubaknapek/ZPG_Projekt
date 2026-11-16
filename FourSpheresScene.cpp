#include "FourSpheresScene.h"
#include "Translate.h"
#include "Scale.h"
#include "TransformComposite.h"
#include "Material.h"

FourSpheresScene::FourSpheresScene(Model* sphereModel, ShaderProgram* program,
	Model* loginModel, ShaderProgram* yellowProgram)
{

	Material* red = new Material(glm::vec3(0.1f, 0.0f, 0.0f), glm::vec3(0.9f, 0.1f, 0.1f), glm::vec3(1.0f), 32.0f);
	Material* green = new Material(glm::vec3(0.0f, 0.1f, 0.0f), glm::vec3(0.1f, 0.8f, 0.2f), glm::vec3(0.2f), 4.0f);
	Material* blue = new Material(glm::vec3(0.0f, 0.0f, 0.1f), glm::vec3(0.2f, 0.3f, 0.9f), glm::vec3(1.0f), 128.0f);
	Material* gold = new Material(glm::vec3(0.1f, 0.08f, 0.0f), glm::vec3(0.8f, 0.6f, 0.1f), glm::vec3(1.0f, 0.9f, 0.5f), 64.0f);

	TransformComposite* left = new TransformComposite();
	left->add(new Translate(glm::vec3(-1.0f, 0.0f, 0.0f)));
	left->add(new Scale(glm::vec3(0.3f, 0.8f, 0.3f)));
	addObject(new DrawableObject(sphereModel, program, left, red));

	TransformComposite* top = new TransformComposite();
	top->add(new Translate(glm::vec3(0.0f, 1.0f, 0.0f)));
	top->add(new Scale(glm::vec3(0.4f)));
	addObject(new DrawableObject(sphereModel, program, top, green));

	TransformComposite* right = new TransformComposite();
	right->add(new Translate(glm::vec3(1.0f, 0.0f, 0.0f)));
	right->add(new Scale(glm::vec3(0.4f)));
	addObject(new DrawableObject(sphereModel, program, right, blue));

	TransformComposite* bottom = new TransformComposite();
	bottom->add(new Translate(glm::vec3(0.0f, -1.0f, 0.0f)));
	bottom->add(new Scale(glm::vec3(0.4f)));
	addObject(new DrawableObject(sphereModel, program, bottom, gold));

	addSignature(loginModel, yellowProgram);
}