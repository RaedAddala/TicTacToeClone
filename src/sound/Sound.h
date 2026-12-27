#pragma once
#include <stdbool.h>
#include "core/App.h"

void SoundPlay(Cue cue); // stays silent when the computer cannot play sound
bool SoundIsOpen(void);
void SoundClose(void); // lets the computer sleep; the next SoundPlay opens it again
