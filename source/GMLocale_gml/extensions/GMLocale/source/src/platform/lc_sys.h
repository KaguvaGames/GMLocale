// GMLocale: the system side (ICU on Windows / Linux / Android, Foundation on Apple platforms; the browser's Intl lives in the
// HTML5 JavaScript). Each function returns false when the system can't do it here, and the caller then uses the CLDR data.
#pragma once

#include "lc_core.h"

#include <string>
#include <vector>

namespace gmlc
{
namespace sys
{
std::string backendName(); // "" when there is no system formatter at all
bool has(const std::string& feature); // number, compact, currency, date, relative, list, collation, display_name

std::vector<std::string> preferredLanguages(); // BCP 47 tags, best first
std::string deviceLocale();
std::string deviceRegion();

bool formatNumber(const std::string& tag, double v, const NumOpts& o, std::string& out);
bool parseNumber(const std::string& tag, const std::string& text, double& out);
bool formatDate(const std::string& tag, const Civil& c, int dateStyle, int timeStyle, std::string& out);
bool formatSkeleton(const std::string& tag, const Civil& c, const std::string& skeleton, std::string& out);
bool formatRelative(const std::string& tag, double value, int unit, int width, bool words, std::string& out);
bool formatList(const std::string& tag, const std::vector<std::string>& items, int type, std::string& out);
bool compare(const std::string& tag, const std::string& a, const std::string& b, int strength, bool numeric, int& out);
bool displayName(const std::string& tag, const std::string& inTag, std::string& out);
} // namespace sys
} // namespace gmlc
