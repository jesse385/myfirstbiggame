#pragma once
#include <raylib.h>
#include <raymath.h>
#include <cmath>
#include <algorithm>
#include <nlohmann/json.hpp>

//forward declarations
template <typename T>
struct GameMap;

using Json = nlohmann::json;
//---- Vector2 Operator Overloads START---------------------
//dont use if raymath.h is added as it already has overloads
/*
inline Vector2 operator+(const Vector2& a, const Vector2& b) { return{ a.x + b.x, a.y + b.y }; }
inline Vector2 operator-(const Vector2& a, const Vector2& b) { return{ a.x - b.x, a.y - b.y }; }
inline Vector2 operator*(const Vector2& a, float scalar) { return{ a.x * scalar, a.y * scalar }; }
inline Vector2 operator/(const Vector2& a, float scalar) { return{ a.x / scalar, a.y / scalar }; }
inline Vector2& operator*=(Vector2& a, float scalar) { a.x *= scalar; a.y *= scalar; return a; }
inline Vector2& operator/= (Vector2& a, float scalar) { a.x /= scalar; a.y /= scalar; return a; }
inline Vector2& operator+= (Vector2& a, float scalar) { a.x += scalar; a.y += scalar; return a; }
inline Vector2& operator-= (Vector2& a, float scalar) { a.x -= scalar; a.y -= scalar; return a; }
inline bool operator==(const Vector2& a, const Vector2& b) { return a.x == b.x && a.y == b.y; }
inline bool operator!=(const Vector2& a, const Vector2& b) { return a.x != a.x && a.y != b.y; }
inline Vector2& operator +=(Vector2& a, const Vector2& b) { a.x += b.x; a.y += b.y; return a; }
inline Vector2& operator -=(Vector2& a, const Vector2& b) { a.x -= b.x; a.y -= b.y; return a; }
inline Vector2 operator*=( Vector2& a, const Vector2& b) {  a.x *= b.x; a.y *= b.y; return a; }
inline Vector2 operator/=(Vector2& a, const Vector2& b) { a.x /= b.x; a.y /= b.y; return a; }
*/

//---- Vector2 Operator Overloads END ---------------------

//Transform struct includes pos, w, h, and helper functions for dimensions.
struct Transform2D
{
	
	Vector2 pos = {}; //center
	float w = 0;
	float h = 0;

	Vector2 getCenter() const { return { pos.x,pos.y }; }
	Vector2 getTop() const { return{ pos.x, pos.y - h * 0.5f }; }
	Vector2 getBottom() const { return { pos.x,pos.y + h * 0.5f }; }
	Vector2 getLeft() const { return { pos.x - w * 0.5f, pos.y }; }
	Vector2 getRight() const { return { pos.x + w * 0.5f, pos.y }; }
	Vector2 getTopLeft() const { return { pos.x - w * 0.5f, pos.y - h * 0.5f }; }
	Vector2 getTopRight() const { return { pos.x + w * 0.5f, pos.y - h * 0.5f }; }
	Vector2 getBottomLeft() const { return { pos.x - w * 0.5f, pos.y + h * 0.5f }; }
	Vector2 getBottomRight() const { return{ pos.x + w * 0.5f, pos.y + h * 0.5f }; }

	//useful for rendering
	Rectangle getAABB()
	{
		return { pos.x - w * 0.5f, pos.y - h * 0.5f, w, h };
	}

	bool intersectPoint(Vector2 point, float delta = 0)
	{

		Rectangle aabb = getAABB();
		aabb.x -= delta;
		aabb.y -= delta;
		aabb.width += 2 * delta;
		aabb.height += 2 * delta;

		return CheckCollisionPointRec(point, aabb);
	}

	bool intersectTransform(Transform2D other, float delta = 0)
	{

		Rectangle a = getAABB();
		Rectangle b = other.getAABB();

		a.x -= delta;
		a.y -= delta;
		a.width += 2 * delta;
		a.height += 2 * delta;

		b.x -= delta;
		b.y -= delta;
		b.width += 2 * delta;
		b.height += 2 * delta;

		return CheckCollisionRecs(a, b);

	}

};

struct PhysicalEntity
{
	Transform2D transform; //pos and size
	Vector2 lastPos = {};
	Vector2 velocity = {};
	Vector2 acceleration = {};

	bool upTouch = 0;
	bool downTouch = 0;
	bool leftTouch = 0;
	bool rightTouch = 0;
	bool isGrounded() const { return downTouch; }

	Json formatToJson() {
		Json j;
		j["posX"] = transform.pos.x;
		j["posY"] = transform.pos.y;
		j["velX"] = velocity.x;
		j["velY"] = velocity.y;

		return j;
	}

	bool loadFromJson(Json j);

	void PlayerJump(float jumpForce, float playerPosY, float playerHeight, int worldHeight) {
		float bottomEdge = static_cast<float>(worldHeight) - playerHeight;
		bool nearWorldFloor = (playerPosY >= bottomEdge - 0.5f) && (playerPosY <= static_cast<float>(worldHeight));

		
		if (downTouch || nearWorldFloor) {
			velocity.y = -jumpForce;
			downTouch = false;
			
		}
	}

	void Jump(float jumpForce) {
		if (downTouch) {
			velocity.y = -jumpForce;
			downTouch = false;
		}
	}


	void Teleport(Vector2 pos)
	{
		transform.pos = pos;
		lastPos = pos;
	}
	void UpdateForces(float deltaTime)
	{
		velocity += acceleration * deltaTime;
		transform.pos += velocity * deltaTime;

		//universal drag vector (air resistance / friction)
		Vector2 dragVector = Vector2{ velocity.x * std::abs(velocity.x), velocity.y * std::abs(velocity.y) };
		float drag = 0.01f; //tweak as needed

		if (Vector2Length(dragVector) * drag * deltaTime > Vector2Length(velocity))
		{
			velocity = {};
		}
		else
		{
			velocity -= dragVector * drag * deltaTime;
		}

		if (Vector2Length(velocity) < 0.01)
		{
			velocity = {};
		}

		acceleration = {};

	}

	//called at end of frame - update lastPos data
	void UpdateFinal()
	{
		lastPos = { transform.pos.x, transform.pos.y };
	}
	void ApplyGravity()
	{
		acceleration += {0, 20.0};
	}

	//helper
	Vector2& GetPosition()
	{
		return transform.pos;
	}

	//collision functions
	template <typename T>
	void ResolveConstraints(GameMap<T>& gameData);

	template <typename T>
	void CheckCollisionOnce(Vector2& pos, GameMap<T>& gameData);

	template <typename T>
	Vector2 PerformCollisionOnOneAxis(GameMap<T>& gameData, Vector2 pos, Vector2 delta);
};



//template function definitions
template <typename T>
void PhysicalEntity::ResolveConstraints(GameMap<T>& gameData)
{
	upTouch = false;
	downTouch = false;
	leftTouch = false;
	rightTouch = false;

	Vector2& pos = transform.pos;

	float distance = Vector2Distance(lastPos, pos);

	if (distance == 0)
	{
		//no movement
		return;

	}

	float GRANULARITY = 0.8;

	if (distance <= GRANULARITY)
	{
		CheckCollisionOnce(pos, gameData);
	}
	else
	{
		Vector2 newPos = lastPos;
		Vector2 delta = pos - lastPos;
		delta = Vector2Normalize(delta);
		delta *= GRANULARITY * 0.99;

		do
		{
			newPos += delta;
			Vector2 posTest = newPos;
			CheckCollisionOnce(newPos, gameData);
			//check if CheckCollisionOnce changed position -> collision happened
			if (newPos != posTest)
			{
				pos = newPos;
				goto end;
			}
		} while (Vector2Length((newPos + delta) - pos) > GRANULARITY);

		//check one last time
		CheckCollisionOnce(pos, gameData);
	}

end:

	//dont want player to get out of world on x or fall through map on y
	if (pos.x - transform.w / 2 < 0) { pos.x = transform.w / 2; }
	if (pos.x + transform.w / 2 > (gameData.w)) { pos.x = gameData.w - transform.w / 2; }
	if (pos.y + transform.h / 2 > gameData.h) { pos.y = gameData.h - transform.h / 2; }

	//reset velocity at collision
	if (leftTouch && velocity.x < 0) { velocity.x = 0; }
	if (rightTouch && velocity.x > 0) { velocity.x = 0; }
	if (upTouch && velocity.y < 0) { velocity.y = 0; }
	if (downTouch && velocity.y > 0) { velocity.y = 0; }

}

template <typename T>
void PhysicalEntity::CheckCollisionOnce(Vector2& pos, GameMap<T>& gameData)
{
	Vector2 delta = pos - lastPos;

	Vector2 newPos = PerformCollisionOnOneAxis(gameData, { pos.x, lastPos.y }, { delta.x,0 });

	pos = PerformCollisionOnOneAxis(gameData, { newPos.x, pos.y }, { 0, delta.y });

}

template <typename T>
Vector2 PhysicalEntity::PerformCollisionOnOneAxis(GameMap<T>& gameData, Vector2 pos, Vector2 delta)
{
	if (delta.x == 0 && delta.y == 0) { return pos; }

	Vector2 dimensions = { transform.w, transform.h };

	int minX = floor(pos.x - dimensions.x / 2.f - 1);
	int maxX = ceil((pos.x + dimensions.x / 2.f + 1));

	int minY = floor(pos.y - dimensions.y / 2.f - 1);
	int maxY = ceil((pos.y + dimensions.y / 2.f + 1));

	minX = std::max(0, minX);
	minY = std::max(0, minY);
	maxX = std::min(gameData.w, maxX);
	maxY = std::min(gameData.h, maxY);

	for (int y = minY; y < maxY; y++)
	{
		for (int x = minX; x < maxX; x++)
		{
			if (gameData.getBlocUnsafe(x, y).IsCollidable())
			{
				Transform2D entity;
				entity.pos = pos;
				entity.w = dimensions.x;
				entity.h = dimensions.y;

				Transform2D block;
				block.pos = { x + 0.5f, y + 0.5f };
				block.w = 1;
				block.h = 1;

				if (entity.intersectTransform(block, -0.00005f))
				{
					if (delta.x != 0)
					{
						if (delta.x < 0) //moving left
						{
							leftTouch = 1;
							pos.x = x + 1.f + dimensions.x / 2;
							return pos;
						}
						else
						{
							rightTouch = 1;
							pos.x = x - dimensions.x / 2;
							return pos;
						}

					}
					else if (delta.y != 0)
					{
						if (delta.y < 0) //moving up
						{
							upTouch = 1;
							pos.y = y + 1.f + dimensions.y / 2;
							return pos;
						}
						else
						{
							downTouch = 1;
							pos.y = y - dimensions.y / 2;
							return pos;
						}
					}

				}

			}

		}
	}
	return pos;

}

