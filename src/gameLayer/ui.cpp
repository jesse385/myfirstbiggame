#include "assetManager.h"
#include "ui.h"
#include "gamePlay.h"


Rectangle placeRectangleTopRightCorner(Rectangle r, float w)
{
	r.x = w - r.width;
	r.y = 0;
	return r;
}

Rectangle placeRectangleTopLeftCorner(Rectangle r, float w)
{
	r.x = 0;
	r.y = 0;
	return r;
}

Rectangle placeRectangleBottomRightCorner(Rectangle r, float w, float h)
{
	r.x = w - r.width;
	r.y = h - r.height;
	return r;
}

Rectangle placeRectangleBottomLeftCorner(Rectangle r, float w, float h)
{
	r.x = 0;
	r.y = h - r.height;
	return r;
}

Rectangle placeRectangleCenter(Rectangle r, float w, float h)
{
	r.x = (w - r.width) / 2.0f;
	r.y = (h - r.height) / 2.0f;
	return r;
}

Rectangle placeRectangleCenterTop(Rectangle r, float w)
{
	r.x = (w - r.width) / 2.0f;
	r.y = 0;
	return r;
}

Rectangle placeRectangleCenterBottom(Rectangle r, float w, float h)
{
	r.x = (w - r.width) / 2.0f;
	r.y = h - r.height;
	return r;
}

Rectangle placeRectangleCenterLeft(Rectangle r, float h)
{
	r.x = 0;
	r.y = (h - r.height) / 2.0f;
	return r;
}

Rectangle placeRectangleCenterRight(Rectangle r, float w, float h)
{
	r.x = w - r.width;
	r.y = (h - r.height) / 2.0f;
	return r;
}

Rectangle enlargeRectanglePixels(Rectangle r, float pixelsX, float pixelsY)
{
	r.width += pixelsX;
	r.height += pixelsY;

	r.x -= pixelsX / 2.f;
	r.y -= pixelsY / 2.f;


	return r;
}

Rectangle shrinkRectanglePercentage(Rectangle r, float percentageX, float percentageY)
{
	float shrinkX = r.width * percentageX;
	float shrinkY = r.height * percentageY;

	r.width -= shrinkX;
	r.height -= shrinkY;

	r.x += shrinkX / 2.f;
	r.y += shrinkY / 2.f;
	return r;
}


void setPlayerHeartUIAnimation(AssetManager& assetManager, GamePlay& gamePlay)
{
	float heartLife = gamePlay.player.life;
	float w = GetScreenWidth();
	float h = GetScreenHeight();

	Rectangle heartRectangle;

	heartRectangle.height = h * 0.05;
	heartRectangle.width = heartRectangle.height * 5;

	heartRectangle = placeRectangleTopRightCorner(heartRectangle, w);
	//heartRectangle.x = w - heartRectangle.width;
	//heartRectangle.y = 0;

	//test drawing area
	//DrawRectangle(heartRectangle.x, heartRectangle.y, heartRectangle.width, heartRectangle.height,
	//	{ 230, 41, 55, 155 });


	for (int i = 0; i < 5; i++)
	{
		const int heartCount = 5;
		const float hpPerHeart = gamePlay.player.getMaxLife() / static_cast<float>(heartCount);

		float heartWidth = static_cast<float>(assetManager.hearts.width) / 3.0f;
		float heartHeight = static_cast<float>(assetManager.hearts.height);

		for (int i = 0; i < heartCount; i++)
		{
			Rectangle oneHeartRectangle = heartRectangle;
			oneHeartRectangle.width = heartRectangle.height;
			oneHeartRectangle.x += oneHeartRectangle.width * i;

			float remaining = heartLife - (i * hpPerHeart);

			int frame = 2;
			if (remaining >= hpPerHeart)
			{
				frame = 0;
			}
			else if (remaining > 0.0f)
			{
				frame = 1;
			}

			Rectangle sourceRec = { frame * heartWidth,
			0.0f,
			heartWidth,
			heartHeight
			};

			DrawTexturePro(
				assetManager.hearts,
				sourceRec,
				oneHeartRectangle,
				{ 0.0f, 0.0f },
				0.0f,
				WHITE
			);
		}

	}


}

void UIEngine::updateAndRender()
{

	float w = GetScreenWidth();
	float h = GetScreenHeight();

	Rectangle oneButtonRectangle;
	oneButtonRectangle.width = w * 0.8f;
	oneButtonRectangle.height = h / (widgets.size() + 1);

	oneButtonRectangle.height = std::min(oneButtonRectangle.height, oneButtonRectangle.width / 8.f);

	oneButtonRectangle = placeRectangleCenterTop(oneButtonRectangle, w);
	oneButtonRectangle.y += oneButtonRectangle.height / 2.f;

	int fontSize = (int)(oneButtonRectangle.height * 0.5f);

	for (auto& w : widgets)
	{

		Rectangle smallerRect = shrinkRectanglePercentage(oneButtonRectangle, 0.01, 0.1);
		//DrawRectangle(smallerRect.x, smallerRect.y, smallerRect.width, smallerRect.height,
		//	{ 90,90,110,205 });

		w.isBeingClicked = false;
		w.isHovered = false;
		w.isReleased = false;

		if (CheckCollisionPointRec(GetMousePosition(), smallerRect))
		{
			w.isHovered = true;
			if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
			{
				w.isBeingClicked = true;
			}
			if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
			{
				w.isReleased = true;
			}
		}


		switch (w.type)
		{
		case button:
		{
			const float clickOffset = 0.05;
			Color defaultColor = { 90,90,110,205 };
			Color clickColor = { 120,120,135, 205 };
			
			if (w.isBeingClicked)
			{
				DrawRectangle(smallerRect.x, smallerRect.y, smallerRect.width, smallerRect.height,
					clickColor);

			}
			else
				if (w.isHovered)
				{
					DrawRectangle(smallerRect.x, smallerRect.y, smallerRect.width, smallerRect.height,
						clickColor);

				}
				else
				{
					DrawRectangle(smallerRect.x, smallerRect.y, smallerRect.width, smallerRect.height,
						defaultColor);

				}
			
			if (w.isBeingClicked)
			{
				drawText(smallerRect, w, fontSize, smallerRect.height * clickOffset);
			}
			else
			{
				drawText(smallerRect,w,fontSize);
			}

			break;
		}
		case title:
		{
			drawText(smallerRect,w,fontSize);
			break;
		}
		}


		oneButtonRectangle.y += oneButtonRectangle.height;

	}
	
	//check if widgets didnt change, if they did we want to ignore all inputs for one frame so user doesn't accidently click unwanted button
	bool disableInputThisFrame = false;
	if (widgets.size() != lastFrameWidgets.size())
	{
		disableInputThisFrame = true;
	}
	else
	{
		for (int i = 0; i < widgets.size(); i++)
		{
			if (widgets[i].type != lastFrameWidgets[i].type)
			{
				disableInputThisFrame = true;
				break;
			}
		}
	}

	lastFrameWidgets = widgets;

	if (disableInputThisFrame)
	{
		for (auto& w : lastFrameWidgets)
		{
			w.isHovered = false;
			w.isReleased = false;
			w.isBeingClicked = false;
		}
	}

	widgets.clear();

}

void UIEngine::drawText(Rectangle smallerRect, const Widget& w, int fontSize, float yOffset)
{
	int textWidth = MeasureText(w.text.c_str(), fontSize);
	int textHeight = fontSize;

	float textX = smallerRect.x + (smallerRect.width - textWidth) / 2.0f;
	float textY = smallerRect.y + (smallerRect.height - textHeight) / 2.0f;

	Color shadowColor = { 0,0,0,200 };
	DrawText(w.text.c_str(), textX - fontSize * 0.08, textY + fontSize * 0.08 + yOffset, fontSize, shadowColor);

	DrawText(w.text.c_str(), textX, textY + yOffset, fontSize, WHITE);
}
