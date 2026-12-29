#pragma once

#include <glib.h>
#include <string>
#include <string_view>

namespace app {
  inline constexpr std::string_view attachmentProxy = "https://media.discordapp.net/attachments/";
  inline constexpr std::string_view attachmentCdn = "https://cdn.discordapp.com/attachments/";

  // Only these attachment formats use resized previews and direct original downloads.
  inline std::string_view previewImageMime(std::string_view url) {
    if (!url.starts_with(attachmentProxy) && !url.starts_with(attachmentCdn))
      return {};
    const auto path = url.substr(0, url.find_first_of("?#"));
    const auto dot = path.rfind('.');
    if (dot == path.npos)
      return {};
    const std::string extension(path.substr(dot));
    if (!g_ascii_strcasecmp(extension.c_str(), ".png"))
      return "image/png";
    if (!g_ascii_strcasecmp(extension.c_str(), ".jpg") || !g_ascii_strcasecmp(extension.c_str(), ".jpeg"))
      return "image/jpeg";
    return {};
  }
} // namespace app
