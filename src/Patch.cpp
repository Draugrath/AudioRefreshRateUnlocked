#include "PCH.h"
#include "Patch.h"
#include "Settings.h"

namespace Patch
{
	namespace
	{
		constexpr std::array<int, 19> kPattern{ 0xFF, 0x15, -1, -1, -1, -1, 0x8B, 0xD0, 0x33, 0xF6, 0x2B, 0x93, 0x1C, 0x01, 0x00, 0x00, 0x83, 0xFA, 0x42 };
		constexpr std::size_t         kGapByte = 18;
	}

	bool InstallUpdateGap()
	{
		const auto text = REL::Module::get().segment(REL::Segment::textx);
		const auto* const begin = reinterpret_cast<const std::uint8_t*>(text.pointer());
		const std::size_t size = text.size();
		std::uintptr_t    found = 0;
		int               count = 0;
		for (std::size_t i = 0; i + kPattern.size() <= size; ++i) {
			bool match = true;
			for (std::size_t k = 0; k < kPattern.size() && match; ++k) {
				match = kPattern[k] < 0 || begin[i + k] == kPattern[k];
			}
			if (match) {
				found = reinterpret_cast<std::uintptr_t>(begin + i);
				++count;
			}
		}
		if (count != 1) {
			logger::error("Update gap: code found {} times (1 expected), nothing changed", count);
			return false;
		}
		const auto gap = static_cast<std::uint8_t>(Settings::GetSingleton().minUpdateGap);
		REL::safe_write(found + kGapByte, &gap, 1);
		logger::info("Update gap: 66 ms -> {} ms at {:X} (offset {:X})", gap, found + kGapByte, found + kGapByte - REL::Module::get().base());
		return true;
	}

	void SetAudioThreadSleep()
	{
		auto* const ini = RE::INISettingCollection::GetSingleton();
		auto* const setting = ini ? ini->GetSetting("uAudioThreadSleepTimeGameMode:Audio") : nullptr;
		if (!setting) {
			logger::error("Audio thread sleep: setting not found, left as is");
			return;
		}
		const auto before = setting->data.u;
		setting->data.u = static_cast<std::uint32_t>(Settings::GetSingleton().audioThreadSleep);
		logger::info("Audio thread sleep: {} ms -> {} ms", before, setting->data.u);
	}
}
