#include "Camera.h"

Camera::Camera(
	const std::string& _filename,
	Resolution _resolution,
	glm::vec3 _up
)
{
	json::JSON settings = Get(LoadJson(_filename), "Camera");

	projection = glm::perspective(
		glm::radians(Get(settings, "fov").ToFloat()),
		(double)_resolution.width / (double)_resolution.height,
		Get(settings, "near").ToFloat(),
		Get(settings, "far").ToFloat()
	);

	view = glm::lookAt(LoadVec3FromJson(Get(settings, "Position")), LoadVec3FromJson(Get(settings, "LookAt")), _up);
}

void Camera::LookAt(const glm::vec3& _position, const glm::vec3& _lookAt, const glm::vec3& _up)
{
	position = _position;
	view = glm::lookAt(_position, _lookAt, _up);
}
