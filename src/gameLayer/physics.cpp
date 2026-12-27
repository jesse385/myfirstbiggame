#include "physics.h"

Json formatToJson()
{
	
	return Json();
}

bool PhysicalEntity::loadFromJson(Json j)
{
	if (!j.contains("posX") || !j["posX"].is_number()) return false;
	transform.pos.x = j["posX"];

	if (!j.contains("posY") || !j["posY"].is_number()) return false;
	transform.pos.y = j["posY"];

	if (j.contains("velX"))
	{
		if (j["velX"].is_number())
		{
			velocity.x = j["velX"];
		}
		else
		{
			velocity.x = 0.0f;
		}
	}

	if (j.contains("velY"))
	{
		if (j["velY"].is_number())
		{
			velocity.y = j["velY"];
		}
		else
		{
			velocity.y = 0.0f;
		}
	}

	lastPos = transform.pos;

	return true;
}
