#include "pch.h"
#include "SettingsViewModel.h"
#if __has_include("SettingsViewModel.g.cpp")
#include "SettingsViewModel.g.cpp"
#endif
#include "Utils.h"
#include "island.h"
#include "Localization.h"

using namespace Service::Utils;
using namespace Service::Island;
using namespace Service;

namespace winrt::App6::implementation
{
	SettingsViewModel::SettingsViewModel() : INIT_NOTIFYING_PROPERTY(OverlayOpacity, 100)
	{

		CloseBehaviors.Append(ResourceGetString(L"ViewPageSettingsCloseButtonBehaviorExit"));
		CloseBehaviors.Append(ResourceGetString(L"ViewPageSettingsCloseButtonBehaviorCloseWindow"));

        for (const auto& it: Localization::Languages)
        {
			Languages.Append(ResourceGetString(it.first.data()));
        }

		AppThemes.Append(ResourceGetString(L"ViewPageSettingsAppThemeCoreWindowThemeSystem"));
		AppThemes.Append(ResourceGetString(L"ViewPageSettingsAppThemeCoreWindowThemeLight"));
		AppThemes.Append(ResourceGetString(L"ViewPageSettingsAppThemeCoreWindowThemeDark"));

	}

	bool SettingsViewModel::IslandRestrictionsOverride()
	{
		return pappsettings->islandrestrictionsoverride();
	}

	void SettingsViewModel::IslandRestrictionsOverride(bool value)
	{
		pappsettings->set_islandrestrictionsoverride(value);

		if (!value && pisland->targetframerate() > 120)
		{
			pisland->set_targetframerate(120);
			pmap->TargetFrameRate = 120;
		}
	}

	bool SettingsViewModel::FrameRateLimitOverride()
	{
		return pappsettings->frameratelimitoverride();
	}

	void SettingsViewModel::FrameRateLimitOverride(bool value)
	{
		pappsettings->set_frameratelimitoverride(value);

		if (!value && pisland->targetframerate() > 120 )
		{
			pisland->set_targetframerate(120);
			pmap->TargetFrameRate = 120;
		}
	}

	uint32_t SettingsViewModel::FrameRateLimitValue()
	{
		return pappsettings->frameratelimitvalue();
	}

	void SettingsViewModel::FrameRateLimitValue(uint32_t value)
	{
		pappsettings->set_frameratelimitvalue(value);
		if (pappsettings->frameratelimitvalue() < pisland->targetframerate())
		{
			pisland->set_targetframerate(value);
			pmap->TargetFrameRate = value;
		}
	}

}
