#include "bulletManager.h"

BulletManager::BulletManager(size_t capacity)
	: capacity(capacity)
{
	pool.resize(capacity);
}

void BulletManager::update(float deltaTime)
{
	for (auto& b : pool)
	{
		if (b.isActive())
			b.update(deltaTime);
	}
}

void BulletManager::draw(Shader& shader, Mesh& mesh, const glm::mat4& ProjectionMatrix, const glm::mat4& ViewMatrix)
{
	for (const auto& b : pool)
	{
		if (b.isActive())
			b.draw(shader, mesh, ProjectionMatrix, ViewMatrix);
	}
}

void BulletManager::spawn(const glm::vec3& position, const glm::vec3& direction, float speed, float lifetime, float radius, float damage)
{
	// find first inactive bullet
	for (auto& b : pool)
	{
		if (!b.isActive())
		{
			b.init(position, direction, speed, lifetime, radius, damage);
			return;
		}
	}

	// pool exhausted -> overwrite oldest bullet (simple fallback)
	pool[0].init(position, direction, speed, lifetime, radius, damage);
}