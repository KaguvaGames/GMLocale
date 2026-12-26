// GMLocale: numbers from CLDR patterns. Decimal, percent, money, compact ("1.2K"), scientific; parsing back.
// A double becomes its shortest decimal digits first (as ICU and JavaScript do), then it is rounded in decimal, half away from
// zero (2.5 -> 3, -2.5 -> -3), so 1.005 with two decimals is 1.01 and the system formatters are set to round the same way.
#include "lc_core.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace gmlc
{

// ------------------------------------------------------------------------------------------------------------------ digits

void shortestDigits(double v, std::string& digits, int& pointPos)
{
    v = std::fabs(v);
    if (v == 0 || !std::isfinite(v))
    {
        digits = "0";
        pointPos = 1;
        return;
    }
    char buf[64];
    for (int prec = 1; prec <= 17; prec++)
    {
        snprintf(buf, sizeof buf, "%.*e", prec - 1, v);
        if (strtod(buf, nullptr) == v || prec == 17)
            break;
    }
    // buf = "d.ddddde+XX"
    std::string s(buf);
    size_t e = s.find('e');
    int exp = atoi(s.c_str() + e + 1);
    std::string d;
    for (size_t k = 0; k < e; k++)
        if (s[k] >= '0' && s[k] <= '9')
            d += s[k];
    while (d.size() > 1 && d.back() == '0')
        d.pop_back();
    digits = d;
    pointPos = exp + 1;
}

namespace
{
// A decimal number as digits with the position of the point: "12345", 3 = 123.45
struct Dec
{
    std::string d = "0";
    int point = 1;
    bool neg = false;
    bool isZero() const
    {
        for (char c : d)
            if (c != '0')
                return false;
        return true;
    }
};

Dec toDec(double v)
{
    Dec r;
    r.neg = std::signbit(v);
    shortestDigits(v, r.d, r.point);
    return r;
}

void trim(Dec& x)
{
    // leading zeros of the integer part, trailing zeros are kept by the caller as needed
    while (x.d.size() > 1 && x.d[0] == '0' && x.point > 1)
    {
        x.d.erase(0, 1);
        x.point--;
    }
}

// Keeps `keep` digits from the start (half away from zero)
void roundAt(Dec& x, int keep)
{
    if (keep >= (int)x.d.size())
        return;
    if (keep < 0)
    {
        x.d = "0";
        x.point = 1;
        return;
    }
    bool up = x.d[(size_t)keep] >= '5';
    x.d.resize((size_t)keep);
    if (up)
    {
        int k = keep - 1;
        while (k >= 0 && x.d[(size_t)k] == '9')
        {
            x.d[(size_t)k] = '0';
            k--;
        }
        if (k < 0)
        {
            x.d.insert(x.d.begin(), '1');
            x.point++;
        }
        else
            x.d[(size_t)k]++;
    }
    if (x.d.empty())
    {
        x.d = "0";
        x.point = 1;
    }
}

void roundFrac(Dec& x, int maxFrac) { roundAt(x, x.point + maxFrac); }
void roundSig(Dec& x, int sig)
{
    trim(x);
    // the first non-zero digit
    size_t first = x.d.find_first_not_of('0');
    if (first == std::string::npos)
        return;
    roundAt(x, (int)first + sig);
}

// Integer and fraction digit strings (fraction at least minFrac long, trailing zeros beyond it removed)
void parts(const Dec& x, int minInt, int minFrac, std::string& ip, std::string& fp)
{
    ip.clear();
    fp.clear();
    for (int k = 0; k < x.point; k++)
        ip += k < (int)x.d.size() ? x.d[(size_t)k] : '0';
    for (int k = std::max(0, x.point); k < (int)x.d.size(); k++)
        fp += x.d[(size_t)k];
    if (x.point < 0)
        fp = std::string((size_t)-x.point, '0') + fp;
    while (ip.size() > 1 && ip[0] == '0')
        ip.erase(0, 1);
    if (ip.empty())
        ip = "0";
    while ((int)ip.size() < minInt)
        ip = "0" + ip;
    if (minInt == 0 && ip == "0")
        ip.clear();
    while ((int)fp.size() > minFrac && !fp.empty() && fp.back() == '0')
        fp.pop_back();
    while ((int)fp.size() < minFrac)
        fp += '0';
}

struct Pattern
{
    std::string posPrefix, posSuffix, negPrefix, negSuffix;
    bool hasNeg = false;
    int minInt = 1, minFrac = 0, maxFrac = 3;
    int group1 = 0, group2 = 0; // primary, secondary group sizes (0: no grouping)
    bool sci = false;
    int minExp = 1;
};

// Splits one sub-pattern into prefix, number, suffix (quotes removed from the affixes; the special characters kept as markers)
void splitSub(std::string_view sub, std::string& pre, std::string& num, std::string& suf)
{
    pre.clear();
    num.clear();
    suf.clear();
    int stage = 0;
    bool quoted = false;
    for (size_t k = 0; k < sub.size(); k++)
    {
        char c = sub[k];
        if (c == '\'')
        {
            if (k + 1 < sub.size() && sub[k + 1] == '\'')
            {
                (stage == 0 ? pre : suf) += '\'';
                k++;
                continue;
            }
            quoted = !quoted;
            continue;
        }
        bool numChar = !quoted && (c == '#' || c == '0' || c == ',' || c == '.' || c == '@' || (c >= '1' && c <= '9') ||
                                   (stage == 1 && (c == 'E' || c == '+')));
        if (stage == 0 && numChar && c != 'E' && c != '+')
            stage = 1;
        else if (stage == 1 && !numChar)
            stage = 2;
        if (quoted && stage != 1)
        {
            // a quoted special character stays literal: mark it so substitution leaves it alone
            std::string& t = stage == 0 ? pre : suf;
            if (c == '%' || c == '-' || c == '+')
                t += '\x01';
            t += c;
            continue;
        }
        (stage == 0 ? pre : stage == 1 ? num : suf) += c;
    }
}

Pattern parsePattern(std::string_view text)
{
    Pattern p;
    // split at the ';' that isn't quoted
    size_t semi = std::string_view::npos;
    bool q = false;
    for (size_t k = 0; k < text.size(); k++)
    {
        if (text[k] == '\'')
            q = !q;
        else if (text[k] == ';' && !q)
        {
            semi = k;
            break;
        }
    }
    std::string num, num2;
    splitSub(text.substr(0, semi), p.posPrefix, num, p.posSuffix);
    if (semi != std::string_view::npos)
    {
        p.hasNeg = true;
        splitSub(text.substr(semi + 1), p.negPrefix, num2, p.negSuffix);
    }
    size_t e = num.find('E');
    if (e != std::string::npos)
    {
        p.sci = true;
        std::string ex = num.substr(e + 1);
        if (!ex.empty() && ex[0] == '+')
            ex.erase(0, 1);
        p.minExp = (int)ex.size();
        num.resize(e);
    }
    size_t dot = num.find('.');
    std::string ip = dot == std::string::npos ? num : num.substr(0, dot);
    std::string fp = dot == std::string::npos ? "" : num.substr(dot + 1);
    p.minInt = 0;
    for (char c : ip)
        if (c == '0')
            p.minInt++;
    p.minFrac = 0;
    p.maxFrac = 0;
    for (char c : fp)
    {
        if (c == '0')
            p.minFrac++;
        if (c == '0' || c == '#')
            p.maxFrac++;
    }
    size_t last = ip.rfind(',');
    if (last != std::string::npos)
    {
        p.group1 = (int)(ip.size() - last - 1);
        size_t prev = ip.rfind(',', last - 1);
        p.group2 = prev != std::string::npos && last > 0 ? (int)(last - prev - 1) : p.group1;
    }
    return p;
}

std::string group(const std::string& ip, int g1, int g2, int minGroup, const std::string& sep)
{
    if (g1 <= 0 || (int)ip.size() < g1 + minGroup)
        return ip;
    std::string out;
    int n = (int)ip.size();
    std::vector<int> cuts; // positions (from the left) where a separator goes before
    int pos = n - g1;
    while (pos > 0)
    {
        cuts.push_back(pos);
        pos -= g2 > 0 ? g2 : g1;
    }
    size_t c = cuts.size();
    for (int k = 0; k < n; k++)
    {
        if (c > 0 && k == cuts[c - 1])
        {
            out += sep;
            c--;
        }
        out += ip[(size_t)k];
    }
    return out;
}

bool isSymbolChar(char32_t c)
{
    if (c >= 0x20A0 && c <= 0x20CF)
        return true; // currency signs
    switch (c)
    {
    case '$': case 0xA2: case 0xA3: case 0xA4: case 0xA5: case 0x58F: case 0x60B: case 0x9F2: case 0x9F3: case 0xAF1:
    case 0xBF9: case 0xE3F: case 0x17DB: case 0xFDFC: case 0xFE69: case 0xFF04: case 0xFFE0: case 0xFFE1: case 0xFFE5:
    case 0xFFE6: case 0x20BA: case 0x20BD: case 0x20B9:
        return true;
    default:
        return false;
    }
}

bool isLetterish(char32_t c)
{
    if (c < 0x80)
        return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
    if (isSymbolChar(c))
        return false;
    if (c == 0xA0 || c == 0x202F || c == 0x200E || c == 0x200F || c == 0x061C || c == 0x2009)
        return false;
    return c >= 0xC0; // letters of other scripts ("zł", "лв", "₹" handled above)
}

std::string expandAffix(const std::string& affix, const Symbols& s, const std::string& cur, bool negative, bool plus)
{
    std::string r;
    for (size_t k = 0; k < affix.size(); k++)
    {
        char c = affix[k];
        if (c == '\x01')
        {
            if (k + 1 < affix.size())
                r += affix[++k];
            continue;
        }
        if (c == '-')
            r += plus ? s.plus : s.minus;
        else if (c == '+')
            r += s.plus;
        else if (c == '%')
            r += s.percent;
        else if ((unsigned char)c == 0xE2 && k + 2 < affix.size() && (unsigned char)affix[k + 1] == 0x80 &&
                 (unsigned char)affix[k + 2] == 0xB0)
        {
            r += s.perMille; // ‰
            k += 2;
        }
        else if ((unsigned char)c == 0xC2 && k + 1 < affix.size() && (unsigned char)affix[k + 1] == 0xA4)
        {
            // ¤ (one or more): the currency text given by the caller
            k += 1;
            while (k + 2 < affix.size() && (unsigned char)affix[k + 1] == 0xC2 && (unsigned char)affix[k + 2] == 0xA4)
                k += 2;
            r += cur;
        }
        else
            r += c;
    }
    (void)negative;
    return r;
}

std::string keyNs(const Loc& l, const char* prefix, bool latin)
{
    std::string ns = latin ? "latn" : l.numbering;
    std::string k = std::string(prefix) + ns;
    if (l.get(k).empty())
        k = std::string(prefix) + "latn";
    return k;
}
} // namespace

Symbols symbols(const Loc& l, bool latin)
{
    Symbols s;
    auto v = l.list(keyNs(l, "sym.", latin));
    auto at = [&](size_t i, const char* def) { return i < v.size() && !v[i].empty() ? std::string(v[i]) : std::string(def); };
    s.decimal = at(0, ".");
    s.group = at(1, ",");
    s.percent = at(2, "%");
    s.plus = at(3, "+");
    s.minus = at(4, "-");
    s.exponential = at(5, "E");
    s.perMille = at(6, "\xE2\x80\xB0");
    s.infinity = at(7, "\xE2\x88\x9E");
    s.nan = at(8, "NaN");
    s.approx = at(9, "~");
    s.timeSep = at(10, ":");
    return s;
}

std::string localDigits(const Loc& l, std::string_view ascii)
{
    if (l.digits == U"0123456789")
        return std::string(ascii);
    std::string r;
    for (char c : ascii)
    {
        if (c >= '0' && c <= '9')
            appendU8(r, l.digits[(size_t)(c - '0')]);
        else
            r += c;
    }
    return r;
}

std::string currencySymbol(const Loc& l, std::string_view code, int display)
{
    std::string c(code);
    for (char& ch : c)
        ch = (char)toupper((unsigned char)ch);
    if (display == CurCode || display == CurName)
        return c;
    auto v = l.list("c." + c);
    if (v.empty())
        return c;
    if (display == CurNarrow && v.size() > 1)
        return std::string(v[1]);
    return std::string(v[0]);
}

NumOpts parseNumOpts(int style, std::string_view text)
{
    NumOpts o;
    o.style = style;
    for (const auto& item : split(text, ';'))
    {
        size_t eq = item.find('=');
        if (eq == std::string::npos)
            continue;
        std::string k = lower(item.substr(0, eq)), v = item.substr(eq + 1);
        int n = atoi(v.c_str());
        if (k == "min")
            o.minFrac = n;
        else if (k == "max")
            o.maxFrac = n;
        else if (k == "int")
            o.minInt = n;
        else if (k == "sig")
            o.maxSig = n;
        else if (k == "group")
            o.grouping = n != 0 || v == "true";
        else if (k == "cur")
            o.currency = v;
        else if (k == "disp")
        {
            std::string lv = lower(v);
            o.curDisplay = lv == "narrow" ? CurNarrow : lv == "code" ? CurCode : lv == "name" ? CurName : CurSymbol;
        }
        else if (k == "acc")
            o.accounting = n != 0 || v == "true";
        else if (k == "sign")
        {
            std::string lv = lower(v);
            o.sign = lv == "always" ? SignAlways : lv == "never" ? SignNever : lv == "exceptzero" ? SignExceptZero : SignAuto;
        }
        else if (k == "latin")
            o.latin = n != 0 || v == "true";
        else if (k == "compact")
            o.style = lower(v) == "long" ? StyleCompactLong : StyleCompactShort;
    }
    return o;
}

std::string formatNumber(const Loc& l, double value, const NumOpts& oIn)
{
    NumOpts o = oIn;
    Symbols s = symbols(l, o.latin);
    bool negative = std::signbit(value) && !std::isnan(value);
    if (std::isnan(value))
        return s.nan;

    std::string patText;
    std::string cur;
    int defMin = 0, defMax = 3;
    Dec x;
    int compactExp = 0;
    std::string compactPattern;
    if (o.style == StylePercent)
        patText = std::string(l.get(keyNs(l, "pct.", o.latin)));
    else if (o.style == StyleCurrency)
    {
        patText = std::string(l.get(keyNs(l, o.accounting ? "acc." : "cur.", o.latin)));
        int dig, cash, rnd;
        currencyDigits(o.currency, dig, cash, rnd);
        defMin = defMax = dig;
        cur = currencySymbol(l, o.currency, o.curDisplay);
    }
    else if (o.style == StyleScientific)
        patText = "#E0";
    else
        patText = std::string(l.get(keyNs(l, "dec.", o.latin)));
    if (patText.empty())
        patText = "#,##0.###";
    Pattern p = parsePattern(patText);
    if (o.style == StylePercent)
    {
        defMin = p.minFrac;
        defMax = p.maxFrac;
    }
    else if (o.style == StyleDecimal)
    {
        defMin = p.minFrac;
        defMax = p.maxFrac;
    }

    std::string body;
    if (std::isinf(value))
        body = s.infinity;
    else
    {
        x = toDec(value);
        if (o.style == StylePercent)
            x.point += 2;
        int minFrac = o.minFrac >= 0 ? o.minFrac : defMin;
        int maxFrac = o.maxFrac >= 0 ? o.maxFrac : std::max(defMax, minFrac);
        if (o.minFrac >= 0 && o.maxFrac < 0)
            maxFrac = std::max(defMax, minFrac);
        if (o.maxFrac >= 0 && o.minFrac < 0)
            minFrac = std::min(defMin, maxFrac);
        if (maxFrac < minFrac)
            maxFrac = minFrac;

        if (o.style == StyleCompactShort || o.style == StyleCompactLong)
        {
            // magnitude of the number as it will be shown; rounding may carry it up (999,950 -> 1M), so try twice
            const char* key = o.style == StyleCompactLong ? "cl." : "cs.";
            auto table = l.list(keyNs(l, key, o.latin));
            for (int pass = 0; pass < 2; pass++)
            {
                Dec t = x;
                trim(t);
                int mag = t.isZero() ? 0 : t.point - 1;
                compactPattern.clear();
                compactExp = 0;
                if (mag >= 3)
                {
                    int useMag = std::min(mag, 14);
                    // the pattern of this magnitude; its zeros say how many digits stay before the point
                    std::string pat;
                    for (const auto& entry : table)
                    {
                        size_t dot = entry.find('.');
                        size_t eq = entry.find('=');
                        if (dot == std::string_view::npos || eq == std::string_view::npos)
                            continue;
                        if (atoi(std::string(entry.substr(0, dot)).c_str()) == useMag && entry.substr(dot + 1, eq - dot - 1) == "other")
                            pat = std::string(entry.substr(eq + 1));
                    }
                    int zeros = 0;
                    for (char c : pat)
                        if (c == '0')
                            zeros++;
                    if (!pat.empty() && pat != "0")
                    {
                        compactExp = useMag - zeros + 1;
                        compactPattern = pat;
                    }
                }
                Dec y = x;
                y.point -= compactExp;
                Dec yt = y;
                trim(yt);
                int intDigits = yt.isZero() ? 1 : std::max(1, yt.point);
                if (o.maxSig > 0)
                    roundSig(y, o.maxSig);
                else if (o.minFrac >= 0 || o.maxFrac >= 0)
                    roundFrac(y, maxFrac);
                else if (intDigits >= 2)
                    roundFrac(y, 0);
                else
                    roundSig(y, 2);
                Dec yr = y;
                trim(yr);
                int newMag = (yr.isZero() ? 0 : yr.point - 1) + compactExp;
                if (pass == 0 && newMag > mag && compactPattern.size() + 1 > 0 && newMag != mag)
                {
                    // 999,950 rounds to "1000K": take the next magnitude's pattern
                    Dec bump;
                    bump.d = "1";
                    bump.point = newMag + 1;
                    bump.neg = x.neg;
                    x = bump;
                    continue;
                }
                x = y;
                break;
            }
            if (o.minFrac < 0)
                minFrac = 0;
        }
        else if (o.maxSig > 0)
            roundSig(x, o.maxSig);
        else if (o.style == StyleScientific)
        {
            trim(x);
            int e = x.isZero() ? 0 : (int)x.d.find_first_not_of('0') - 0;
            (void)e;
        }
        else
            roundFrac(x, maxFrac);

        if (o.style == StyleScientific)
        {
            Dec t = x;
            trim(t);
            size_t first = t.d.find_first_not_of('0');
            int exp10 = 0;
            if (first != std::string::npos)
            {
                exp10 = t.point - 1 - (int)first;
                t.point -= exp10;
            }
            roundFrac(t, o.maxFrac >= 0 ? o.maxFrac : 3);
            Dec tt = t;
            trim(tt);
            if (tt.point > 1)
            {
                t.point--;
                exp10++;
            }
            std::string ip, fp;
            parts(t, 1, o.minFrac >= 0 ? o.minFrac : 0, ip, fp);
            body = ip + (fp.empty() ? "" : "." + fp);
            std::string es = std::to_string(std::abs(exp10));
            body = (o.latin ? body : localDigits(l, body));
            body = replaceAll(body, ".", "\x02");
            body = replaceAll(body, "\x02", s.decimal);
            body += s.exponential + (exp10 < 0 ? s.minus : "") + (o.latin ? es : localDigits(l, es));
            negative = negative && !t.isZero();
        }
        else
        {
            std::string ip, fp;
            int minInt = o.minInt >= 0 ? o.minInt : 1;
            parts(x, minInt, minFrac, ip, fp);
            int minGroup = atoi(std::string(l.get("mgd")).c_str());
            if (minGroup < 1)
                minGroup = 1;
            if (o.style == StyleCompactShort || o.style == StyleCompactLong)
                minGroup = std::max(minGroup, 2); // as ICU and browsers: compact numbers group from five digits (ja: 1234)
            if (o.grouping)
                ip = group(ip, p.group1, p.group2, minGroup, "\x03");
            std::string digits = ip + (fp.empty() ? "" : "\x02" + fp);
            if (!o.latin)
                digits = localDigits(l, digits);
            digits = replaceAll(digits, "\x03", s.group);
            digits = replaceAll(digits, "\x02", s.decimal);
            body = digits;
            if (x.isZero())
                negative = negative && o.sign == SignNever ? false : negative && false;
        }
    }

    // compact: put the number into the magnitude's pattern for its plural form
    if (!compactPattern.empty())
    {
        Dec yt = x;
        std::string ip, fp;
        parts(yt, 1, 0, ip, fp);
        std::string plain = ip + (fp.empty() ? "" : "." + fp);
        int cat = plural(l.tag, plain, false, compactExp);
        const char* key = o.style == StyleCompactLong ? "cl." : "cs.";
        auto table = l.list(keyNs(l, key, o.latin));
        Dec t = x;
        t.point += compactExp;
        trim(t);
        int mag = std::min(t.point - 1, 14);
        std::string pat, other;
        for (const auto& entry : table)
        {
            size_t dot = entry.find('.');
            size_t eq = entry.find('=');
            if (dot == std::string_view::npos || eq == std::string_view::npos)
                continue;
            if (atoi(std::string(entry.substr(0, dot)).c_str()) != mag)
                continue;
            std::string_view c = entry.substr(dot + 1, eq - dot - 1);
            if (c == pluralName(cat))
                pat = std::string(entry.substr(eq + 1));
            if (c == "other")
                other = std::string(entry.substr(eq + 1));
        }
        if (pat.empty())
            pat = other;
        // the run of zeros is where the number goes; quotes and the rest stay
        size_t z0 = pat.find('0');
        size_t z1 = pat.find_first_not_of('0', z0);
        if (z0 != std::string::npos)
        {
            std::string pre = pat.substr(0, z0), suf = z1 == std::string::npos ? "" : pat.substr(z1);
            pre = replaceAll(pre, "'", "");
            suf = replaceAll(suf, "'", "");
            body = pre + body + suf;
        }
    }

    // sign and affixes
    bool zero = !std::isinf(value) && x.isZero();
    bool showMinus = negative && !zero && o.sign != SignNever;
    bool showPlus = !negative && ((o.sign == SignAlways) || (o.sign == SignExceptZero && !zero));
    if (o.sign == SignAlways && zero && negative)
        showPlus = false, showMinus = true;
    std::string pre, suf;
    if (showMinus)
    {
        if (p.hasNeg)
        {
            pre = expandAffix(p.negPrefix, s, cur, true, false);
            suf = expandAffix(p.negSuffix, s, cur, true, false);
        }
        else
        {
            pre = expandAffix("-" + p.posPrefix, s, cur, true, false);
            suf = expandAffix(p.posSuffix, s, cur, true, false);
        }
    }
    else if (showPlus)
    {
        if (p.hasNeg && p.negPrefix.find('-') != std::string::npos)
        {
            pre = expandAffix(p.negPrefix, s, cur, false, true);
            suf = expandAffix(p.negSuffix, s, cur, false, true);
        }
        else
        {
            pre = expandAffix("+" + p.posPrefix, s, cur, false, true);
            suf = expandAffix(p.posSuffix, s, cur, false, true);
        }
    }
    else
    {
        pre = expandAffix(p.posPrefix, s, cur, false, false);
        suf = expandAffix(p.posSuffix, s, cur, false, false);
    }
    // a currency written with letters next to the number gets a space (CLDR's currency spacing / alphaNextToNumber)
    if (o.style == StyleCurrency && !cur.empty())
    {
        std::u32string c32 = toU32(cur);
        std::string aPat(l.get(keyNs(l, "cura.", o.latin)));
        bool curBefore = p.posPrefix.find("\xC2\xA4") != std::string::npos;
        char32_t near = curBefore ? c32.back() : c32.front();
        if (isLetterish(near))
        {
            std::u32string pre32 = toU32(pre), suf32 = toU32(suf);
            if (curBefore && !pre.empty() && pre.size() >= cur.size() && pre.compare(pre.size() - cur.size(), cur.size(), cur) == 0)
                pre += "\xC2\xA0";
            else if (!curBefore && suf.size() >= cur.size() && suf.compare(0, cur.size(), cur) == 0)
                suf = "\xC2\xA0" + suf;
            (void)pre32;
            (void)suf32;
            (void)aPat;
        }
    }
    return pre + body + suf;
}

bool parseNumber(const Loc& l, std::string_view text, double& out)
{
    Symbols s = symbols(l, false);
    Symbols sl = symbols(l, true);
    std::u32string t = toU32(text);
    std::u32string dec = toU32(s.decimal), grp = toU32(s.group);
    std::u32string decL = toU32(sl.decimal), grpL = toU32(sl.group);
    auto digitOf = [&](char32_t c) -> int
    {
        if (c >= '0' && c <= '9')
            return (int)(c - '0');
        for (int k = 0; k < 10; k++)
            if (l.digits[(size_t)k] == c)
                return k;
        // other known zero digits: Arabic-Indic, extended, Devanagari, Bengali, fullwidth, Thai
        static const char32_t zeros[] = {0x660, 0x6F0, 0x966, 0x9E6, 0xFF10, 0xE50, 0x1040, 0xF20, 0x7C0};
        for (char32_t z : zeros)
            if (c >= z && c <= z + 9)
                return (int)(c - z);
        return -1;
    };
    auto at = [&](size_t i, const std::u32string& w) { return !w.empty() && t.compare(i, w.size(), w) == 0; };
    std::string ascii;
    bool neg = false, any = false, seenDec = false;
    double scale = 1;
    int expSign = 0;
    std::string expDigits;
    bool inExp = false;
    for (size_t i = 0; i < t.size(); i++)
    {
        char32_t c = t[i];
        int d = digitOf(c);
        if (d >= 0)
        {
            if (inExp)
                expDigits += (char)('0' + d);
            else
            {
                ascii += (char)('0' + d);
                any = true;
            }
            continue;
        }
        if (!seenDec && !inExp && (at(i, dec) || (dec != decL && at(i, decL) && decL != grp)))
        {
            // a group separator that looks like the decimal one ("." in de) is a group when three digits follow and more come
            ascii += '.';
            seenDec = true;
            i += (at(i, dec) ? dec.size() : decL.size()) - 1;
            continue;
        }
        if (!inExp && (at(i, grp) || at(i, grpL) || c == 0xA0 || c == 0x202F || c == ' ' || c == '\'' || c == 0x2019))
        {
            if (at(i, grp))
                i += grp.size() - 1;
            continue;
        }
        if (c == '-' || c == 0x2212 || c == 0x2013 || c == '(')
        {
            if (inExp && expDigits.empty())
                expSign = -1;
            else
                neg = true;
            continue;
        }
        if (c == '%' || c == 0x66A || c == 0xFF05)
        {
            scale = 0.01;
            continue;
        }
        if (c == 0x2030 || c == 0x609)
        {
            scale = 0.001;
            continue;
        }
        if (any && !inExp && (c == 'E' || c == 'e' || at(i, toU32(s.exponential))))
        {
            inExp = true;
            if (c != 'E' && c != 'e')
                i += toU32(s.exponential).size() - 1;
            continue;
        }
        if (c == 0x221E)
        {
            out = neg ? -INFINITY : INFINITY;
            return true;
        }
        // anything else (currency signs, letters, bidi marks, "+") is skipped
    }
    if (!any)
        return false;
    double v = strtod(ascii.c_str(), nullptr);
    if (!expDigits.empty())
        v *= std::pow(10.0, (expSign < 0 ? -1 : 1) * atoi(expDigits.c_str()));
    v *= scale;
    out = neg ? -v : v;
    return true;
}

} // namespace gmlc
