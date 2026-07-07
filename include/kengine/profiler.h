#pragma once

#ifdef TRACY_ENABLE

#include <tracy/TracyC.h>

#else

#define TracyCFrameMark
#define TracyCZone(ctx, x)
#define TracyCZoneEnd(ctx)
#define TracyCZoneName(ctx, txt, size)
#define TracyCZoneColor(ctx, color)

#endif