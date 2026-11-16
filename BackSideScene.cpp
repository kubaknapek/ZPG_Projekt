#include "BackSideScene.h"
#include "Translate.h"
#include "Scale.h"
#include "TransformComposite.h"

BackSideScene::BackSideScene(Model* sphereModel, ShaderProgram* phongProgram,
	Model* loginModel, ShaderProgram* yellowProgram)
{
	TransformComposite* t = new TransformComposite();
	t->add(new Translate(glm::vec3(0.0f, 0.0f, 1.5f)));
	t->add(new Scale(glm::vec3(0.5f)));
	addObject(new DrawableObject(sphereModel, phongProgram, t));

	addSignature(loginModel, yellowProgram);
}