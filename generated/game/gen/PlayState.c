/* PlayState.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

const char PlayState__imgTiles[] = "assets/tiles.png";
const char PlayState__dataMap[] = "assets/pathfinding_map.txt";
static const GameVT PlayState_gvt = {
	.FlxBasic_destroy = (void *)PlayState_destroy,
	.FlxBasic_preUpdate = (void *)FlxGroup_preUpdate,
	.FlxBasic_update = (void *)PlayState_update,
	.FlxBasic_postUpdate = (void *)FlxBasic_postUpdate,
	.FlxBasic_draw = (void *)PlayState_draw,
	.FlxBasic_drawDebug = (void *)FlxBasic_drawDebug,
	.FlxBasic_kill = (void *)FlxGroup_kill,
	.FlxState_create = (void *)PlayState_create,
};
static const As3GcRef PlayState_gcRefs[] = {
	{(uint16_t)offsetof(PlayState, cameras), 0},
	{(uint16_t)offsetof(PlayState, members), 0},
	{(uint16_t)offsetof(PlayState, _sortIndex), 0},
	{(uint16_t)offsetof(PlayState, _map), 0},
	{(uint16_t)offsetof(PlayState, _goal), 0},
	{(uint16_t)offsetof(PlayState, _unit), 0},
	{(uint16_t)offsetof(PlayState, _btnFindPath), 0},
	{(uint16_t)offsetof(PlayState, _btnStopUnit), 0},
	{(uint16_t)offsetof(PlayState, _btnResetUnit), 0},
	{(uint16_t)offsetof(PlayState, _btnQuit), 0},
	{(uint16_t)offsetof(PlayState, _legends), 0},
};
const As3Class PlayState_class = {
	"PlayState", &FlxState_class, (void *(*)(void))PlayState_new,
	.gvt = &PlayState_gvt,
	.gcRefs = PlayState_gcRefs,
	.gcRefCount = 11,
};

PlayState *PlayState_new(void)
{
	PlayState *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PlayState_class;
	self->length = NAN;
	self->TILE_WIDTH = 12;
	self->TILE_HEIGHT = 12;
	self->ACTION_GO = 1;
	self->ACTION_IDLE = 0;
	PlayState_ctor(self);
	return self;
}

void PlayState_ctor(PlayState *self)
{
	SUPER(FlxState_ctor((FlxState *)self));
}

void PlayState_create(PlayState *self)
{
	const char *_t1;
	AS3_SELF(self);
	FlxG_set_framerate(50);
	FlxG_set_flashFramerate(50);
	/* Load _datamap to _map and add to PlayState */
	AS3_STORE_FIELD(FlxTilemap *, self, self->_map, FlxTilemap_new());
	_t1 = as3_obj_str(Embed_bytes(PlayState__dataMap)), FlxTilemap_loadMap((FlxTilemap *)self->_map, _t1, PlayState__imgTiles, AS3_UINT(self->TILE_WIDTH), AS3_UINT(self->TILE_HEIGHT), 0, 1, 1, 1);
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_map);
	/* Set goal coordinate and add goal to PlayState */
	AS3_STORE_FIELD(FlxSprite *, self, self->_goal, FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new((AS3_NN(FlxTilemap *, self->_map)->width - self->TILE_WIDTH), (AS3_NN(FlxTilemap *, self->_map)->height - self->TILE_HEIGHT), NULL)), AS3_UINT(self->TILE_WIDTH), AS3_UINT(self->TILE_HEIGHT), 0xffffff00u, false, NULL));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_goal);
	/* Set unit smaller than tile so when following path not collide with map and add unit to PlayState */
	AS3_STORE_FIELD(FlxSprite *, self, self->_unit, FlxSprite_makeGraphic((FlxSprite *)(FlxSprite_new(0, 0, NULL)), (uint32_t)(((int64_t)self->TILE_WIDTH - 2)), (uint32_t)(((int64_t)self->TILE_HEIGHT - 2)), 0xffff0000u, false, NULL));
	self->_action = self->ACTION_IDLE;
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_unit);
	/* Add button move to goal to PlayState */
	AS3_STORE_FIELD(FlxButton *, self, self->_btnFindPath, FlxButton_new(320, 10, "Move To Goal", any_fn(self, (void *)PlayState_moveToGoal)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_btnFindPath);
	/* Add button stop unit to PlayState */
	AS3_STORE_FIELD(FlxButton *, self, self->_btnStopUnit, FlxButton_new(320, 30, "Stop Unit", any_fn(self, (void *)PlayState_stopUnit)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_btnStopUnit);
	/* Add button reset unit to PlayState */
	AS3_STORE_FIELD(FlxButton *, self, self->_btnResetUnit, FlxButton_new(320, 50, "Reset Unit", any_fn(self, (void *)PlayState_resetUnit)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_btnResetUnit);
	/* Add button quit to PlayState */
	AS3_STORE_FIELD(FlxButton *, self, self->_btnQuit, FlxButton_new(320, 70, "Quit", any_fn(self, (void *)PlayState_backToMenu)));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_btnQuit);
	/* Add label for legend */
	AS3_STORE_FIELD(FlxText *, self, self->_legends, FlxText_new(320, 90, 100, NativeText_lang("PlayState.create#5", "Click in map to\nplace or\nremove tile\n\nLegends:\nRed:Unit\nYellow:Goal\nBlue:Wall\nWhite:Path"), true));
	FlxGroup_add((FlxGroup *)self, (FlxBasic *)self->_legends);
}

void PlayState_draw(PlayState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_draw((FlxGroup *)self));
	/* To draw path */
	if (AS3_NN(FlxSprite *, self->_unit)->path != NULL) {
		FlxPath_drawDebug((FlxPath *)(AS3_NN(FlxSprite *, self->_unit)->path), NULL);
	}
}

void PlayState_destroy(PlayState *self)
{
	AS3_SELF(self);
	SUPER(FlxGroup_destroy((FlxGroup *)self));
	AS3_STORE_FIELD(FlxTilemap *, self, self->_map, NULL);
	AS3_STORE_FIELD(FlxSprite *, self, self->_goal, NULL);
	AS3_STORE_FIELD(FlxSprite *, self, self->_unit, NULL);
	AS3_STORE_FIELD(FlxButton *, self, self->_btnFindPath, NULL);
	AS3_STORE_FIELD(FlxButton *, self, self->_btnStopUnit, NULL);
	AS3_STORE_FIELD(FlxButton *, self, self->_btnResetUnit, NULL);
	AS3_STORE_FIELD(FlxButton *, self, self->_btnQuit, NULL);
	AS3_STORE_FIELD(FlxText *, self, self->_legends, NULL);
}

void PlayState_update(PlayState *self)
{
	int32_t mx = 0;
	int32_t my = 0;
	uint32_t _t1;
	uint32_t _t2;
	uint32_t _t3;
	AS3_SELF(self);
	SUPER(FlxGroup_update((FlxGroup *)self));
	/* Set unit to collide with map */
	FlxG_collide((FlxBasic *)self->_unit, (FlxBasic *)self->_map, any_obj(NULL));
	/* Check mouse pressed and unit action */
	if (Mouse_justPressed((Mouse *)FlxG_mouse) && (self->_action == self->ACTION_IDLE)) {
		/* Get data map coordinate */
		mx = AS3_INT(((Number)(AS3_NN(Mouse *, FlxG_mouse)->screenX) / self->TILE_WIDTH));
		my = AS3_INT(((Number)(AS3_NN(Mouse *, FlxG_mouse)->screenY) / self->TILE_HEIGHT));
		/* Change tile toogle */
		_t1 = AS3_UINT(mx), _t2 = AS3_UINT(my), _t3 = (uint32_t)(((int64_t)1 - (FlxTilemap_getTile((FlxTilemap *)self->_map, AS3_UINT(mx), AS3_UINT(my))))), FlxTilemap_setTile((FlxTilemap *)self->_map, _t1, _t2, _t3, true);
	}
	/* Check if reach goal */
	if (self->_action == self->ACTION_GO) {
		if (AS3_NN(FlxSprite *, self->_unit)->pathSpeed == 0) {
			PlayState_stopUnit((PlayState *)self);
		}
	}
}

void PlayState_moveToGoal(PlayState *self)
{
	FlxPath *path = NULL;
	FlxPoint *_t1;
	AS3_SELF(self);
	if (self->_action == self->ACTION_IDLE) {
		/* Find path to goal from unit to goal */
		path = (_t1 = FlxPoint_new((AS3_NN(FlxSprite *, self->_unit)->x + ((Number)(AS3_NN(FlxSprite *, self->_unit)->width) / 2)), (AS3_NN(FlxSprite *, self->_unit)->y + ((Number)(AS3_NN(FlxSprite *, self->_unit)->height) / 2))), FlxTilemap_findPath((FlxTilemap *)self->_map, _t1, FlxPoint_new((AS3_NN(FlxSprite *, self->_goal)->x + ((Number)(AS3_NN(FlxSprite *, self->_goal)->width) / 2)), (AS3_NN(FlxSprite *, self->_goal)->y + ((Number)(AS3_NN(FlxSprite *, self->_goal)->height) / 2))), true, false));
		/* Tell unit to follow path */
		FlxObject_followPath((FlxObject *)self->_unit, path, 100, FlxObject_PATH_FORWARD, false);
		self->_action = self->ACTION_GO;
	}
}

void PlayState_stopUnit(PlayState *self)
{
	FlxPoint *_t1;
	AS3_SELF(self);
	/* Stop unit and destroy unit path */
	self->_action = self->ACTION_IDLE;
	FlxObject_stopFollowingPath((FlxObject *)self->_unit, true);
	_t1 = AS3_NN(FlxSprite *, self->_unit)->velocity, AS3_NN(FlxPoint *, _t1)->x = (AS3_NN(FlxPoint *, AS3_NN(FlxSprite *, self->_unit)->velocity)->y = 0);
}

void PlayState_resetUnit(PlayState *self)
{
	AS3_SELF(self);
	/* Reset _unit position */
	AS3_NN(FlxSprite *, self->_unit)->x = 0;
	AS3_NN(FlxSprite *, self->_unit)->y = 0;
	/* Stop unit */
	if (self->_action == self->ACTION_GO) {
		PlayState_stopUnit((PlayState *)self);
	}
}

void PlayState_backToMenu(PlayState *self)
{
	AS3_SELF(self);
	/* Back to MenuState */
	FlxG_switchState((FlxState *)MenuState_new());
}

void PlayState_static_init(void)
{
}
