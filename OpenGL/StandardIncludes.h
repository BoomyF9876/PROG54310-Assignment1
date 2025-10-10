#pragma once

#ifndef _STANDARDINCLUDES_H_
#define _STANDARDINCLUDES_H_

#include <vector>
#include <cassert>
#include <string>
#include <fstream>
#include <cmath>
#include "json.hpp"

#ifdef _WIN32
#include <Windows.h>
#define M_ASSERT(_cond, _msg) \
	if(!_cond) { OutputDebugStringA(_msg); std::abort(); glfwTerminate(); }
#endif

#define GLM_ENABLE_EXPERIMENTAL
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/matrix_transform.hpp>

inline json::JSON LoadJson(const std::string & _file_name)
{
	std::ifstream inputStream(_file_name);
	std::string str((std::istreambuf_iterator<char>(inputStream)),
		std::istreambuf_iterator<char>());

	return json::JSON::Load(str);
}

inline json::JSON Get(json::JSON & _json, const std::string & _key)
{
	std::string err_msg = "Object does not have key: " + _key;
	M_ASSERT(_json.hasKey(_key), err_msg.c_str());
	return _json[_key];
}

inline glm::vec3 LoadVec3FromJson(json::JSON & _json, const std::string& key_x = "x", const std::string& key_y = "y", const std::string& key_z = "z")
{
	return glm::vec3(Get(_json, key_x).ToFloat(), Get(_json, key_y).ToFloat(), Get(_json, key_z).ToFloat());
}

#include "Resolution.h"

#endif
