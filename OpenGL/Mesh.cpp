#include "Mesh.h"

Mesh::Mesh(const std::string& _settings)
{
    meshSettings = LoadJson(_settings);
}

Mesh::~Mesh()
{
	glDeleteBuffers(1, &vertexBuffer);
    glDeleteBuffers(1, &indexBuffer);

    delete texture1;
}

void Mesh::Create(Shader* _shader)
{
    shader = _shader;

    texture1 = new Texture();
    if (meshSettings.hasKey("DiffuseTexture"))
    {
        texture1->LoadTexture(Get(meshSettings, "DiffuseTexture").ToString());
    }
    else
    {
        texture1->LoadTexture("../Assets/Textures/Tacos.jpg");
    }

    json::JSON vertexArr = Get(meshSettings, "VertexData");
    json::JSON indexArr = Get(meshSettings, "IndexData");

    for (int i = 0; i < vertexArr.size(); ++i)
    {
        vertexData.push_back(vertexArr[i].ToFloat());
    }

    for (int i = 0; i < indexArr.size(); ++i)
    {
        indexData.push_back(indexArr[i].ToInt());
    }

    if (meshSettings.hasKey("LightColor"))
    {
        SetLightColor(LoadVec3FromJson(Get(meshSettings, "LightColor"), "r", "g", "b"));
    }
    SetPosition(LoadVec3FromJson(Get(meshSettings, "Position")));
    SetScale(LoadVec3FromJson(Get(meshSettings, "Scale")));

    glGenBuffers(1, &vertexBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);
    glBufferData(GL_ARRAY_BUFFER, vertexData.size() * sizeof(float), vertexData.data(), GL_STATIC_DRAW);

    glGenBuffers(1, &indexBuffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexData.size() * sizeof(int), indexData.data(), GL_STATIC_DRAW);
}

void Mesh::BindAttributes()
{
    glEnableVertexAttribArray(shader->GetAttrVertices());
    glVertexAttribPointer(
        shader->GetAttrVertices(),
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)0
    );

    glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer);

    glEnableVertexAttribArray(shader->GetAttrNormals());
    glVertexAttribPointer(
        shader->GetAttrNormals(),
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(shader->GetAttrTexCoords());
    glVertexAttribPointer(
        shader->GetAttrTexCoords(),
        2,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)(6 * sizeof(float))
    );

    glVertexAttrib2fv(shader->GetAttrTexTranslation(), glm::value_ptr(texTranslation));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1->GetTexture());
    glUniform1i(shader->GetTexSampler1(), 0);
}

void Mesh::SetShaderVariables(glm::mat4 _pv)
{
    shader->SetVec3("DiffuseColor", LoadVec3FromJson(Get(meshSettings, "DiffuseColor"), "r", "g", "b"));
    shader->SetVec3("AmbientLight", LoadVec3FromJson(Get(meshSettings, "AmbientLight"), "r", "g", "b"));
    shader->SetFloat("SpecularStrength", Get(meshSettings, "SpecularStrength").ToFloat());
    shader->SetVec3("SpecularColor", LoadVec3FromJson(Get(meshSettings, "SpecularColor"), "r", "g", "b"));
    shader->SetMat4("World", world);
    shader->SetVec3("LightColor", lightColor);
    shader->SetVec3("LightPosition", lightPosition);
    shader->SetMat4("WVP", _pv * world);
    shader->SetVec3("CameraPosition", cameraPosition);
}

void Mesh::CalculateTransform()
{
    SetRotation(GetRotation() + glm::vec3(0.0f, (float)Get(meshSettings, "RotationRate").ToFloat(), 0.0f));
    world = glm::translate(glm::mat4(1.0f), position);
    world = glm::rotate(world, rotation.x, glm::vec3(1, 0, 0));
    world = glm::rotate(world, rotation.y, glm::vec3(0, 1, 0));
    world = glm::rotate(world, rotation.z, glm::vec3(0, 0, 1));
    world = glm::scale(world, scale);
}

void Mesh::Render(glm::mat4 _pv)
{
    glUseProgram(shader->GetProgramID());

    CalculateTransform();
    SetShaderVariables(_pv);
    BindAttributes();

    glDrawElements(GL_TRIANGLES, indexData.size(), GL_UNSIGNED_INT, (void *)0);

    glDisableVertexAttribArray(shader->GetAttrVertices());
    glDisableVertexAttribArray(shader->GetAttrNormals());
    glDisableVertexAttribArray(shader->GetAttrTexCoords());
    glDisableVertexAttribArray(shader->GetAttrTexTranslation());
}

void Mesh::RotateWorld(float _angle, glm::vec3 axis)
{
    world = glm::rotate(world, _angle, axis);
}

void Mesh::MoveTexture(float _dx, float _dy)
{
    texTranslation += glm::vec2(_dx, _dy);
}