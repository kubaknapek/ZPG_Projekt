#include "ClassroomScene.h"
#include "Translate.h"
#include "Rotate.h"
#include "TransformComposite.h"
#include "Texture.h"
#include "DrawableObject.h"

ClassroomScene::ClassroomScene(Model* eb408Model, Model* doorModel, Model* chairModel, Model* tableModel, Model* monitorModel,
	Model* whiteboardModel, ShaderProgram* textureProgram, Model* loginModel, ShaderProgram* yellowProgram)
{
	Texture* roomTexture = new Texture("textures/T_EB408.png", 0);
	Texture* doorTexture = new Texture("textures/T_door_basecolor.png", 1);
	Texture* chairTexture = new Texture("textures/T_OrangeChair_BaseColor.png", 2);
	Texture* tableTexture = new Texture("textures/T_Table_BaseColor.png", 3);
	Texture* boardTexture = new Texture("textures/T_Whiteboard_BaseColor.png", 5);
	Texture* monitorTexture = new Texture("textures/T_Monitor.png", 6);

	const glm::vec3 base(0.0f, -1.6f, -4.0f);
	const glm::vec3 up(0.0f, 1.0f, 0.0f);

	auto place = [&](Model* model, Texture* texture, glm::vec3 pos, float angleY)
		{
			TransformComposite* t = new TransformComposite();
			t->add(new Translate(base + pos));
			if (angleY != 0.0f)
				t->add(new Rotate(angleY, up));
			addObject(new DrawableObject(model, textureProgram, t, nullptr, texture));
		};

	place(eb408Model, roomTexture, glm::vec3(0.0f), 0.0f);
	place(doorModel, doorTexture, glm::vec3(-3.48f, 0.0f, 7.55f), 180.0f);
	place(whiteboardModel, boardTexture, glm::vec3(-3.75f, 0.0f, 3.8f), 0.0f);

	const float rowX[3] = { -1.9f, 0.2f, 2.3f };
	const float tableZ[2] = { 2.4f, 4.8f };
	for (int r = 0; r < 3; r++)
	{
		for (int t = 0; t < 2; t++)
		{
			place(tableModel, tableTexture, glm::vec3(rowX[r], 0.0f, tableZ[t]), 90.0f);
			place(chairModel, chairTexture, glm::vec3(rowX[r] + 0.65f, 0.0f, tableZ[t] - 0.45f), -90.0f);
			place(chairModel, chairTexture, glm::vec3(rowX[r] + 0.65f, 0.0f, tableZ[t] + 0.45f), -90.0f);

			
			place(monitorModel, monitorTexture, glm::vec3(rowX[r] + 0.2f, 0.67f, tableZ[t]), 90.0f);
		}
	}

	place(tableModel, tableTexture, glm::vec3(0.8f, 0.0f, 7.2f), 0.0f);
	place(tableModel, tableTexture, glm::vec3(2.6f, 0.0f, 7.2f), 0.0f);


	place(tableModel, tableTexture, glm::vec3(-3.0f, 0.0f, 1.2f), 90.0f);
	place(chairModel, chairTexture, glm::vec3(-3.55f, 0.0f, 1.2f), 90.0f);
	place(monitorModel, monitorTexture, glm::vec3(-2.8f, 0.67f, 1.2f), -90.0f);

	addSignature(loginModel, yellowProgram);
}