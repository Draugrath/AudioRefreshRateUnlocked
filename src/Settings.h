#pragma once

#include "PCH.h"

class Settings
{
public:
	static Settings& GetSingleton()
	{
		static Settings instance;
		return instance;
	}

	static constexpr const char* kPath = "Data/SKSE/Plugins/AudioRefreshRateUnlocked.ini";

	void Load()
	{
		std::ifstream file(kPath);
		std::string   line;
		while (std::getline(file, line)) {
			const auto equals = line.find('=');
			if (line.empty() || line[0] == '#' || line[0] == ';' || line[0] == '[' || equals == std::string::npos) {
				continue;
			}
			const auto key = Trim(line.substr(0, equals));
			const auto value = Trim(line.substr(equals + 1));
			if (key == "bEnabled") {
				enabled = value == "true" || value == "1";
			} else if (key == "iMinUpdateGap") {
				minUpdateGap = std::clamp(static_cast<int>(std::strtol(value.c_str(), nullptr, 0)), 0, 66);
			} else if (key == "iAudioThreadSleep") {
				audioThreadSleep = std::clamp(static_cast<int>(std::strtol(value.c_str(), nullptr, 0)), 1, 33);
			}
		}
		logger::info("Settings: enabled {}, min update gap {} ms, audio thread sleep {} ms", enabled, minUpdateGap, audioThreadSleep);
	}

	bool enabled{ true };
	int  minUpdateGap{ 0 };
	int  audioThreadSleep{ 10 };

private:
	static std::string Trim(std::string a_text)
	{
		const auto first = a_text.find_first_not_of(" \t\r");
		if (first == std::string::npos) {
			return {};
		}
		const auto last = a_text.find_last_not_of(" \t\r");
		return a_text.substr(first, last - first + 1);
	}
};
