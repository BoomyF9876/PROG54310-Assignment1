#pragma once

#ifndef _CAMERA_H_
#define _CAMERA_H_

#include "StandardIncludes.h"

class Camera
{
public:
	Camera(
		const std::string& _filename,
		Resolution _resolution,
		glm::vec3 _up = { 0, 1, 0 }
	);
	~Camera() = default;

	void LookAt(const glm::vec3& _position, const glm::vec3& _lookAt, const glm::vec3& _up);

	glm::mat4 GetProjection() { return projection; }
	glm::mat4 GetView() { return view; }
	glm::vec3 GetPosition() { return position; }
private:
	glm::mat4 projection = {};
	glm::mat4 view = {};
	glm::vec3 position = {};
};

#endif

