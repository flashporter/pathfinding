/* Path Finding Demo: the lower screen and the 3D depth.
   The upper screen shows the maze alone, 1:1, around the unit; the buttons and the legend are on the lower one, next to a
   map of the whole maze: a tap on it is the click on that tile.
   ADAPTATION: Flash has no second screen and no stereo picture. */
#include "platform/flash/port_hooks.h"

enum { CELL = 9, TILE = 12 };

/* the map is a floor behind the screen, the goal lies on it, the unit is just above it */
/* as2c-base: fde51fde833c */
bool PortHooks_layer(void *object, float *depth)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL) { /* the title screen: "click to test" is the lower screen's button */
		return !as3_is(object, &FlxText_class) || FlxText_get_size(object) >= 32;
	}
	if (as3_is(object, &FlxButton_class) || object == (void *)s->_legends) {
		return false;
	}
	if (as3_is(object, &FlxTilemap_class)) {
		*depth = 0.5f;
	} else if (object == (void *)s->_goal) {
		*depth = 0.35f;
	} else if (object == (void *)s->_unit) {
		*depth = 0.15f;
	}
	return true;
}

/* the maze as a picture, drawn again when a tile has changed */
static BitmapData *maze(FlxTilemap *map)
{
	static BitmapData *pic;
	static uint32_t was;
	uint32_t w = map->widthInTiles, h = map->heightInTiles, sum = w;
	for (uint32_t i = 0; i < w * h; i++) {
		sum = sum * 31 + (FlxTilemap_getTile(map, i % w, i / w) > 0);
	}
	if (pic != NULL && sum == was) {
		return pic;
	}
	was = sum;
	if (pic == NULL) {
		pic = BitmapData_new((int)w * CELL, (int)h * CELL, false, 0xFF000000u);
	}
	BitmapData_fillRect(pic, Rectangle_new(0, 0, pic->width, pic->height), 0xFF000000u);
	for (uint32_t y = 0; y < h; y++)
		for (uint32_t x = 0; x < w; x++)
			if (FlxTilemap_getTile(map, x, y) > 0) {
				BitmapData_fillRect(pic, Rectangle_new(x * CELL, y * CELL, CELL, CELL), 0xFF9AD0D4u);
			}
	return pic;
}

static void mark(BitmapData *dst, int x, int y, const char *text, uint32_t color)
{
	PortHooks_rect(dst, x, y + 3, 8, 8, color);
	PortHooks_text(dst, x + 12, y, 60, text, 8, 0xFFFFFFFFu, "left", NULL);
}

/* as2c-base: 93c8e46e27f1 */
bool PortHooks_drawBottom(BitmapData *dst)
{
	PlayState *s = PORT_STATE(PlayState);
	if (s == NULL || s->_map == NULL || s->_unit == NULL) {
		PortHooks_view(0, 0, 0, 0);
		PortHooks_start(dst, "Path Finding Demo", "A: move to the goal\nB: stop      Y: reset\nSELECT: quit\n\nTap the map to place and remove walls.");
		return true;
	}
	PortHooks_view(0, 0, s->_map->width, s->_map->height);
	PortHooks_rect(dst, 0, 0, 320, 240, 0xFF000000u);
	const int x0 = 5, y0 = 7;
	BitmapData *pic = maze(s->_map);
	PortHooks_rect(dst, x0 - 2, y0 - 2, pic->width + 4, pic->height + 4, 0xFF747474u);
	PortHooks_picture(dst, pic, x0, y0, 1, 1);
	const Number k = (Number)CELL / TILE;
	PortHooks_rect(dst, x0 + (int)(s->_goal->x * k), y0 + (int)(s->_goal->y * k), CELL, CELL, 0xFFFFFF00u);
	PortHooks_rect(dst, x0 + (int)(s->_unit->x * k), y0 + (int)(s->_unit->y * k), CELL - 1, CELL - 1, 0xFFFF3030u);
	PortHooks_touchStage(x0, y0, pic->width, pic->height, 0, 0, s->_map->width, s->_map->height);
	const int bx = 246, bw = 70;
	bool goes = s->_action == 1; /* ACTION_GO */
	PortHooks_button(dst, bx, 6, bw, 36, "Move To Goal", "Move", goes);
	PortHooks_button(dst, bx, 47, bw, 36, "Stop Unit", "Stop", false);
	PortHooks_button(dst, bx, 88, bw, 36, "Reset Unit", "Reset", false);
	PortHooks_button(dst, bx, 129, bw, 36, "Quit", NULL, false);
	mark(dst, bx, 172, "Unit", 0xFFFF3030u);
	mark(dst, bx, 186, "Goal", 0xFFFFFF00u);
	mark(dst, bx, 200, "Wall", 0xFF9AD0D4u);
	PortHooks_text(dst, bx, 218, bw + 4, goes ? "moving..." : "tap the map", 8, 0xFFA2A2A2u, "left", NULL);
	return true;
}
