#pragma once

// Dovahzul multiplayer: which actors this client may touch. Skyrim Platform (SkyrimPlatformImpl.dll) exports
// Dovahzul_GetActorFlags; without it (single player) only the local player counts as a player.
namespace Dovahzul
{
	// A player's body: ours or another player's copy. No IK legs, never moved.
	bool IsPlayer(const RE::Actor* a_actor);
	// A body another machine simulates (another client hosts it, or it is a player's copy): its position comes over
	// the network, so no jump, route, climb, hang or pose starts on it here.
	bool IsRemote(const RE::Actor* a_actor);
	// An NPC or creature this client simulates: the only actors FluidMotionSpiders moves (wall crawling).
	bool IsOurs(const RE::Actor* a_actor);
}
