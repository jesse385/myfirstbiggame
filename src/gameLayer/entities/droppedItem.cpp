#include "droppedItem.h"
#include <assetManager.h>
#include "helpers.h"
#include <randomStuff.h>
#include <entityIdHolder.h>

void DroppedItem::render(AssetManager& assetManager)
{

	auto aabb = getRectangleForEntity(physics.transform, 1, 1);

	if (isBlock)
	{
		Rectangle src = getTextureAtlas(itemType, 4, 32, 32);
		DrawTexturePro(assetManager.textures, src, aabb, { 0,0 }, 0.0f, WHITE);
		return;
	}

	DrawTexturePro(
		assetManager.items,
		getTextureAtlas(itemType, 0, 32, 32),
		aabb,
		{ 0,0 },
		0.0f,
		WHITE
	);

}

bool DroppedItem::update(float deltaTime, EntityUpdateData entityUpdateData)
{
	for (auto& e : entityUpdateData.entityHolder.entities)
	{
		if (e.first != entityUpdateData.ownId)
		{

			if (e.second->getEntityType() == EntityType::EntityType_DroppedItem)
			{
				DroppedItem* other = reinterpret_cast<DroppedItem*>(e.second.get());
				if (itemType == other->itemType)
				{
					if (Vector2Distance(GetPosition(), other->GetPosition()) < 0.7)
					{
						other->itemCounter += itemCounter; //donate other items
						return 0;
					}
				}
			}
		}

	}
	return true;
}