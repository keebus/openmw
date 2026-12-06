#ifndef OPENMW_COMPONENTS_SETTINGS_CATEGORIES_GENERAL_H
#define OPENMW_COMPONENTS_SETTINGS_CATEGORIES_GENERAL_H

#include <components/settings/sanitizerimpl.hpp>
#include <components/settings/settingvalue.hpp>

#include <osg/Math>
#include <osg/Vec2f>
#include <osg/Vec3f>

#include <cmath>
#include <cstdint>
#include <string>
#include <string_view>

namespace Settings
{
    struct GeneralCategory : WithIndex
    {
        using WithIndex::WithIndex;

        SettingValue<int> mAnisotropy{ mIndex, "General", "anisotropy", makeClampSanitizerInt(0, 16) };
        SettingValue<std::string> mScreenshotFormat{ mIndex, "General", "screenshot format",
            makeEnumSanitizerString({ "jpg", "png", "tga" }) };
        SettingValue<std::string> mTextureMagFilter{ mIndex, "General", "texture mag filter",
            makeEnumSanitizerString({ "nearest", "linear" }) };
        SettingValue<std::string> mTextureMinFilter{ mIndex, "General", "texture min filter",
            makeEnumSanitizerString({ "nearest", "linear" }) };
        SettingValue<std::string> mTextureMipmap{ mIndex, "General", "texture mipmap",
            makeEnumSanitizerString({ "none", "nearest", "linear" }) };
        bool usesNearestMipmappedFiltering() const
        {
            return mTextureMagFilter.get() == "nearest" && mTextureMinFilter.get() == "nearest"
                && mTextureMipmap.get() == "nearest";
        }

        SettingValue<float> mTextureTargetTexelSize{ mIndex, "General", "texture target texel size",
            makeClampSanitizerFloat(1.f, 4.f) };
        SettingValue<float> mTextureMipmapBias{ mIndex, "General", "texture mipmap bias",
            makeClampSanitizerFloat(-4.f, 4.f) };
        float getTextureMipmapBias() const
        {
            // Each mip level doubles the projected texel size. The sampler already measures
            // the texture footprint per rendered pixel, so scale it in log2 space.
            return std::log2(mTextureTargetTexelSize.get()) + mTextureMipmapBias.get();
        }

        SettingValue<bool> mNotifyOnSavedScreenshot{ mIndex, "General", "notify on saved screenshot" };
        SettingValue<std::vector<std::string>> mPreferredLocales{ mIndex, "General", "preferred locales" };
        SettingValue<bool> mGmstOverridesL10n{ mIndex, "General", "gmst overrides l10n" };
        SettingValue<std::size_t> mLogBufferSize{ mIndex, "General", "log buffer size" };
        SettingValue<std::size_t> mConsoleHistoryBufferSize{ mIndex, "General", "console history buffer size" };
        SettingValue<std::vector<std::string>> mIgnoredDataNames{ mIndex, "General", "ignored data names" };
    };
}

#endif
