#pragma once

#include <glm.hpp>

class Shader;
class Mesh;

class Bullet
{
public:
	Bullet();

	void init(const glm::vec3& position, const glm::vec3& direction, float speed, float lifetime, float radius, float damage);
	void update(float deltaTime);
	void deactivate();
	bool isActive() const;

	void draw(class Shader& shader, Mesh& mesh, const glm::mat4& ProjectionMatrix, const glm::mat4& ViewMatrix) const;

	const glm::vec3& getPosition() const;
	float getRadius() const;
	float getDamage() const;

private:
	glm::vec3 position;
	glm::vec3 direction;
	float speed;
	float lifeRemaining;
	float radius;
	float damage;
	bool active;
};