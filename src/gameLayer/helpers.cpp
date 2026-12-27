#include "helpers.h"

Rectangle getTextureAtlas(int x, int y, int cellSizePixelsX, int cellSizePixelsY, bool flipX)
{
	float sizeX = cellSizePixelsX;
	if (flipX) { sizeX *= -1; }
	return shrinkUV(Rectangle{ (float)x * cellSizePixelsX, (float)y * cellSizePixelsY, (float)sizeX, (float)cellSizePixelsY });

}

Rectangle getRectangleForEntity(Transform2D transform, float textureW, float textureH)
{
	Transform2D result = transform;
	result.w = textureW;
	result.h = textureH;

	result.pos.y -= (result.h - transform.h) / 2;
	
	return result.getAABB();
}

Rectangle flipTextureAtlasX(Rectangle r)
{
	r.width = -r.width;
	return r;
}

Rectangle shrinkUV(Rectangle in) //fix texture atlas glitch
{
	float shrink = 0.1;
	in.width -= shrink;
	in.height -= shrink;
	in.x += shrink / 2.f;
	in.y += shrink / 2.f;

	return in;
}

