#include "bullet.h"
#include <gtc\matrix_transform.hpp>
#include "Shaders\shader.h"
#include "Model Loading\mesh.h"
#include <glew.h>

Bullet::Bullet()
{
	active = false;
	position = glm::vec3(0.0f);
	direction = glm::vec3(0.0f, 0.0f, -1.0f);
	speed = 0.0f;
	lifeRemaining = 0.0f;
	radius = 0.2f;
	damage = 1.0f;
}

void Bullet::init(const glm::vec3& pos, const glm::vec3& dir, float spd, float lifetime, float r, float dmg)
{
	position = pos;
	direction = glm::normalize(dir);
	speed = spd;
	lifeRemaining = lifetime;
	radius = r;
	damage = dmg;
	active = true;
}

void Bullet::update(float deltaTime)
{
	if (!active) return;

	position += direction * speed * deltaTime;
	lifeRemaining -= deltaTime;
	if (lifeRemaining <= 0.0f)
	{
		active = false;
	}
}

void Bullet::deactivate()
{
	active = false;
}

bool Bullet::isActive() const
{
	return active;
}

void Bullet::draw(Shader& shader, Mesh& mesh, const glm::mat4& ProjectionMatrix, const glm::mat4& ViewMatrix) const
{
	if (!active) return;

	shader.use();
	GLuint MatrixID = glGetUniformLocation(shader.getId(), "MVP");
	GLuint ModelMatrixID = glGetUniformLocation(shader.getId(), "model");

	glm::mat4 ModelMatrix = glm::mat4(1.0f);
	ModelMatrix = glm::translate(ModelMatrix, position);
	ModelMatrix = glm::scale(ModelMatrix, glm::vec3(radius, radius, radius));

	glm::mat4 MVP = ProjectionMatrix * ViewMatrix * ModelMatrix;
	glUniformMatrix4fv(MatrixID, 1, GL_FALSE, &MVP[0][0]);
	glUniformMatrix4fv(ModelMatrixID, 1, GL_FALSE, &ModelMatrix[0][0]);

	mesh.draw(shader);
}

const glm::vec3& Bullet::getPosition() const
{
	return position;
}

float Bullet::getRadius() const
{
	return radius;
}

float Bullet::getDamage() const
{
	return damage;
}