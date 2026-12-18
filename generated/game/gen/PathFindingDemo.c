/* PathFindingDemo.as (translated by as2c: do not edit, fix the tool) */
#include "../game.h"

static const GameVT PathFindingDemo_gvt = {
	.DisplayObject_contentRect = (void *)Sprite_contentRect,
	.DisplayObject_contentBox = (void *)DisplayObject_contentBox,
	.DisplayObject_renderContent = (void *)Sprite_renderContent,
	.DisplayObject_sigOf = (void *)Sprite_sigOf,
	.EventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.EventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.EventDispatcher_eventParent = (void *)DisplayObject_eventParent,
	.DisplayObject_addBounds = (void *)DisplayObjectContainer_addBounds,
	.DisplayObject_get_width = (void *)DisplayObject_get_width,
	.DisplayObject_set_width = (void *)DisplayObject_set_width,
	.DisplayObject_get_height = (void *)DisplayObject_get_height,
	.DisplayObject_set_height = (void *)DisplayObject_set_height,
	.DisplayObject_contentHitTest = (void *)Sprite_contentHitTest,
	.DisplayObject_hitTestLocal = (void *)DisplayObjectContainer_hitTestLocal,
	.DisplayObject_hitTestPoint = (void *)DisplayObjectContainer_hitTestPoint,
	.DisplayObject_renderTree = (void *)DisplayObjectContainer_renderTree,
	.DisplayObject_contentCacheKey = (void *)Sprite_contentCacheKey,
	.DisplayObject_pixelContent = (void *)Sprite_pixelContent,
	.DisplayObject_contentRecordable = (void *)Sprite_contentRecordable,
	.DisplayObject_drawContent = (void *)Sprite_drawContent,
	.EventDispatcher_holdsMethodsWeakly = (void *)EventDispatcher_holdsMethodsWeakly,
	.IEventDispatcher_addEventListener = (void *)DisplayObject_addEventListener,
	.IEventDispatcher_removeEventListener = (void *)DisplayObject_removeEventListener,
	.IEventDispatcher_dispatchEvent = (void *)EventDispatcher_dispatchEvent,
	.IEventDispatcher_hasEventListener = (void *)EventDispatcher_hasEventListener,
	.IEventDispatcher_willTrigger = (void *)EventDispatcher_willTrigger,
};
static const As3GcRef PathFindingDemo_gcRefs[] = {
	{(uint16_t)offsetof(PathFindingDemo, _listeners), 1},
	{(uint16_t)offsetof(PathFindingDemo, _dispatchTarget), 1},
	{(uint16_t)offsetof(PathFindingDemo, name), 0},
	{(uint16_t)offsetof(PathFindingDemo, _mask), 0},
	{(uint16_t)offsetof(PathFindingDemo, _maskOwner), 0},
	{(uint16_t)offsetof(PathFindingDemo, _parent), 0},
	{(uint16_t)offsetof(PathFindingDemo, loadedBy), 0},
	{(uint16_t)offsetof(PathFindingDemo, blendMode), 0},
	{(uint16_t)offsetof(PathFindingDemo, filters), 0},
	{(uint16_t)offsetof(PathFindingDemo, scrollRect), 0},
	{(uint16_t)offsetof(PathFindingDemo, opaqueBackground), 1},
	{(uint16_t)offsetof(PathFindingDemo, accessibilityProperties), 1},
	{(uint16_t)offsetof(PathFindingDemo, scale9Grid), 0},
	{(uint16_t)offsetof(PathFindingDemo, _clipBd), 0},
	{(uint16_t)offsetof(PathFindingDemo, _filterBd), 0},
	{(uint16_t)offsetof(PathFindingDemo, _cacheBd), 0},
	{(uint16_t)offsetof(PathFindingDemo, _ct), 0},
	{(uint16_t)offsetof(PathFindingDemo, focusRect), 1},
	{(uint16_t)offsetof(PathFindingDemo, contextMenu), 1},
	{(uint16_t)offsetof(PathFindingDemo, _children), 0},
	{(uint16_t)offsetof(PathFindingDemo, hitArea), 0},
	{(uint16_t)offsetof(PathFindingDemo, soundTransform), 1},
	{(uint16_t)offsetof(PathFindingDemo, _graphics), 0},
	{(uint16_t)offsetof(PathFindingDemo, _state), 0},
	{(uint16_t)offsetof(PathFindingDemo, _mouse), 0},
	{(uint16_t)offsetof(PathFindingDemo, _iState), 0},
	{(uint16_t)offsetof(PathFindingDemo, _requestedState), 0},
	{(uint16_t)offsetof(PathFindingDemo, _focus), 0},
	{(uint16_t)offsetof(PathFindingDemo, _soundTray), 0},
	{(uint16_t)offsetof(PathFindingDemo, _soundTrayBars), 0},
	{(uint16_t)offsetof(PathFindingDemo, _debugger), 0},
	{(uint16_t)offsetof(PathFindingDemo, _replay), 0},
	{(uint16_t)offsetof(PathFindingDemo, _replayCancelKeys), 0},
	{(uint16_t)offsetof(PathFindingDemo, _replayCallback), 1},
};
const As3Class PathFindingDemo_class = {
	"PathFindingDemo", &FlxGame_class, (void *(*)(void))PathFindingDemo_new,
	.gvt = &PathFindingDemo_gvt,
	.gcRefs = PathFindingDemo_gcRefs,
	.gcRefCount = 34,
};

PathFindingDemo *PathFindingDemo_new(void)
{
	if (!PathFindingDemo_inited)
		PathFindingDemo_static_init();
	PathFindingDemo *self = as3_alloc_class_obj(sizeof *self);
	self->klass = &PathFindingDemo_class;
	EventDispatcher_fields((EventDispatcher *)self);
	DisplayObject_fields((DisplayObject *)self);
	InteractiveObject_fields((InteractiveObject *)self);
	DisplayObjectContainer_fields((DisplayObjectContainer *)self);
	Sprite_fields((Sprite *)self);
	self->_soundTrayTimer = NAN;
	AS3_STORE_WB_ANY(self->_replayCallback, ANY_NULL);
	PathFindingDemo_ctor(self);
	return self;
}

void PathFindingDemo_ctor(PathFindingDemo *self)
{
	SUPER(FlxGame_ctor((FlxGame *)self, 400, 300, &MenuState_class, 1, 20, 20, false));
}

bool PathFindingDemo_inited;
void PathFindingDemo_static_init(void)
{
	if (PathFindingDemo_inited)
		return;
	PathFindingDemo_inited = true;
	FlxGame_static_init();
}
