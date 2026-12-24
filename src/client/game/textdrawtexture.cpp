#include "game/textdraw.h"
#include "game/game.h"
#include "game/util.h"
#include "d3dhook/IDirect3DDevice9Hook.h"
#include "game/custommodels.h"
#include "text_util.h"
#include "NetworkTypes.h"
// The texture-slot helpers are compiled with CTextDraw in textdraw.cpp, as in
// samp.dll, where calls to them keep caller-saved registers live. This unit
// still contributes its own copy of the RakNet header constants to .data.
