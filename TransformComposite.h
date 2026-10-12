#pragma once
#include "Transformation.h"
#include <vector>

class TransformComposite : public Transformation
{
public:
	~TransformComposite() {
		for (auto* child : children) {
			delete child;

		}
	}

	void add(Transformation* t) { 
		children.push_back(t);
	}   

	glm::mat4 getMatrix() const override
	{
		glm::mat4 result(1.0f);
	
		for (const auto* child : children) {
			result = result * child->getMatrix();
		}
		return result;
	}

private:
	std::vector<Transformation*> children;
};