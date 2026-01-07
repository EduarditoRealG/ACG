#pragma once
#include <vector>
#include "bullet.h"
#include <glm.hpp>

class Mesh;
class Shader;
class Window;
class Camera;

class BulletManager
{
public:
	BulletManager(size_t capacity = 128);

	void update(float deltaTime);
	void draw(Shader& shader, Mesh& mesh, const glm::mat4& ProjectionMatrix, const glm::mat4& ViewMatrix);
	void spawn(const glm::vec3& position, const glm::vec3& direction, float speed = 200.0f, float lifetime = 3.0f, float radius = 0.3f, float damage = 1.0f);

private:
	std::vector<Bullet> pool;
	size_t capacity;
};