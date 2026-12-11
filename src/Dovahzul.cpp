#include "Dovahzul.h"

#ifndef WIN32_LEAN_AND_MEAN
#	define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#	define NOMINMAX
#endif
#include <Windows.h>

namespace Dovahzul
{
	namespace
	{
		constexpr std::uint32_t kPlayer = 1u << 0;
		constexpr std::uint32_t kRemote = 1u << 1;

		using FlagsFn = std::uint32_t (*)(std::uint32_t);

		// Resolved once: SKSE loads every plugin before the first actor updates, so a missing export stays missing.
		FlagsFn Resolve()
		{
			static const FlagsFn fn = [] {
				const auto mod = ::GetModuleHandleW(L"SkyrimPlatformImpl.dll");
				const auto f = mod ? reinterpret_cast<FlagsFn>(::GetProcAddress(mod, "Dovahzul_GetActorFlags")) : nullptr;
				logger::info("Dovahzul: actor flags {}", f ? "from SkyrimPlatformImpl.dll" : "not found (single player)");
				return f;
			}();
			return fn;
		}

		std::uint32_t Flags(const RE::Actor* a_actor)
		{
			if (!a_actor) {
				return kPlayer | kRemote;
			}
			std::uint32_t flags = a_actor->IsPlayerRef() ? kPlayer : 0u;
			if (const auto fn = Resolve()) {
				flags |= fn(a_actor->GetFormID());
			}
			return flags;
		}
	}

	bool IsPlayer(const RE::Actor* a_actor) { return (Flags(a_actor) & kPlayer) != 0; }
	bool IsRemote(const RE::Actor* a_actor) { return (Flags(a_actor) & kRemote) != 0; }
	bool IsOurs(const RE::Actor* a_actor) { return Flags(a_actor) == 0; }
}
