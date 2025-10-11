#pragma once

#ifndef _MESH_H_
#define _MESH_H_

#include "StandardIncludes.h"
#include "Texture.h"
#include "Shader.h"

class Mesh
{
public:
	Mesh(const std::string& _settings);
	~Mesh();

	glm::vec3 GetPosition() { return position; }
	glm::vec3 GetRotation() { return deltaRotation; }
	glm::vec3 GetLightColor() { return lightColor; }
	glm::mat4 GetUnscaledWorld() { return glm::scale(world, glm::vec3(1) / scale); }

	void SetPosition(glm::vec3 _position) { position = _position; }
	void SetScale(glm::vec3 _scale) { scale = _scale; }
	void SetRotation(glm::vec3 _rotation) { deltaRotation = _rotation; }
	void SetLightPosition(glm::vec3 _lightPosition) { lightPosition = _lightPosition; }
	void SetLightColor(glm::vec3 _lightColor) { lightColor = _lightColor; }
	void SetCameraPosition(glm::vec3 _cameraPosition) { cameraPosition = _cameraPosition; }
	void SetParent(glm::mat4 _parent) { parent = _parent; }

	void Create(Shader* _shader);
	void Render(glm::mat4 _wvp);

	void RotateWorld(float _angle, glm::vec3 axis);
	void MoveTexture(float _dx, float _dy);

private:
	Shader* shader = nullptr;
	Texture* texture1 = nullptr;
	GLuint vertexBuffer = 0;
	GLuint indexBuffer = 0;
	std::vector<GLfloat> vertexData;
	std::vector<GLuint> indexData;
	
	glm::mat4 parent = glm::mat4(1);
	glm::mat4 world = glm::mat4(1);
	glm::vec3 position{ 0.0f, 0.0f, 0.0f };
	glm::vec3 deltaRotation{ 0.0f, 0.0f, 0.0f };
	glm::vec3 rotation{ 0.0f, 0.0f, 0.0f };
	glm::vec3 scale{ 1.0f, 1.0f, 1.0f };

	glm::vec3 lightPosition{ 0.0f, 0.0f, 0.0f };
	glm::vec3 lightColor{ 1.0f, 1.0f, 1.0f };
	glm::vec3 cameraPosition{ 0, 0, 0 };

	glm::vec2 texTranslation = glm::vec2(0.0);
	json::JSON meshSettings;

	void SetShaderVariables(glm::mat4 _pv);
	void BindAttributes();
	void CalculateTransform();
};

#endif

