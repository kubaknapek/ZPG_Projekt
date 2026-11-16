#include "TextureScene.h"
#include "Translate.h"
#include "Scale.h"
#include "TransformComposite.h"
#include "Texture.h"

TextureScene::TextureScene(Model* plainTextureModel, Model* shrekModel, Model* fionaModel, Model* toiletModel,
	ShaderProgram* textureProgram, Model* loginModel, ShaderProgram* yellowProgram)
{
	
	Texture* floorTexture = new Texture("textures/wooden_fence.jpg", 0);
	Texture* shrekTexture = new Texture("textures/shrek.png", 1);
	Texture* fionaTexture = new Texture("textures/fiona.png", 2);
	Texture* toiletTexture = new Texture("textures/toiled.jpg", 3);


	TransformComposite* floorT = new TransformComposite();
	floorT->add(new Translate(glm::vec3(0.0f, -1.0f, 0.0f)));
	floorT->add(new Scale(glm::vec3(4.0f)));
	addObject(new DrawableObject(plainTextureModel, textureProgram, floorT, nullptr, floorTexture));


	TransformComposite* shrekT = new TransformComposite();
	shrekT->add(new Translate(glm::vec3(-0.8f, -1.0f, 0.0f)));
	shrekT->add(new Scale(glm::vec3(0.5f)));
	addObject(new DrawableObject(shrekModel, textureProgram, shrekT, nullptr, shrekTexture));


	TransformComposite* fionaT = new TransformComposite();
	fionaT->add(new Translate(glm::vec3(0.8f, -1.0f, 0.0f)));
	fionaT->add(new Scale(glm::vec3(0.5f)));
	addObject(new DrawableObject(fionaModel, textureProgram, fionaT, nullptr, fionaTexture));


	TransformComposite* toiletT = new TransformComposite();
	toiletT->add(new Translate(glm::vec3(0.0f, -1.0f, -1.5f)));
	toiletT->add(new Scale(glm::vec3(0.25f)));
	addObject(new DrawableObject(toiletModel, textureProgram, toiletT, nullptr, toiletTexture));

	addSignature(loginModel, yellowProgram);
}