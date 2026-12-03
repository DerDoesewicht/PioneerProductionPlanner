#pragma once
namespace SFPBuildProjectPolicy
{
inline bool CanCount(bool captureInProgress, bool existedAtStart, bool explicitlyIncludeExisting)
{
    return !captureInProgress && (!existedAtStart || explicitlyIncludeExisting);
}
}
