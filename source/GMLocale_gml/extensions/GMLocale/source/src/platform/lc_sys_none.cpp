// GMLocale: no system side (a platform with neither ICU nor Foundation; the web build uses lc_sys_web.cpp).
#if !defined(__EMSCRIPTEN__) && !(defined(_WIN32) || defined(__linux__) || defined(__APPLE__))

#include "lc_sys.h"

namespace gmlc
{
namespace sys
{
std::string backendName() { return ""; }
bool has(const std::string&) { return false; }
std::vector<std::string> preferredLanguages() { return {"en-US"}; }
std::string deviceLocale() { return "en-US"; }
std::string deviceRegion() { return ""; }
bool formatNumber(const std::string&, double, const NumOpts&, std::string&) { return false; }
bool parseNumber(const std::string&, const std::string&, double&) { return false; }
bool formatDate(const std::string&, const Civil&, int, int, std::string&) { return false; }
bool formatSkeleton(const std::string&, const Civil&, const std::string&, std::string&) { return false; }
bool formatRelative(const std::string&, double, int, int, bool, std::string&) { return false; }
bool formatList(const std::string&, const std::vector<std::string>&, int, std::string&) { return false; }
bool compare(const std::string&, const std::string&, const std::string&, int, bool, int&) { return false; }
bool displayName(const std::string&, const std::string&, std::string&) { return false; }
} // namespace sys
} // namespace gmlc

#endif
