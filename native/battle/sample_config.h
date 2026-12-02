#pragma once
#include "menu_texts.h"
// Address of the game's original Options-menu string block, passed in session.guard by the
// launcher after it verified the block (any supported text language) by size and SHA-256.
inline uintptr_t kTextBase=0;
// The language block this session verified; nullptr until run() matches one.
inline const MenuTextBlock* kMenuText=nullptr;
