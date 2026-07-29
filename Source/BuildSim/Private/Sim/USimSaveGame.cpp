#include "Sim/USimSaveGame.h"

USimSaveGame::USimSaveGame()
{
	// Slot name is supplied by the console command (sim.save <slot>), not here,
	// since USaveGame no longer exposes a default SaveSlotName in 5.8.
}
