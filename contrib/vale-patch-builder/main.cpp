// SPDX-License-Identifier: GPL-2.0-only

// ValePatchBuilder - builds the "original (pre-5.4) Vale of Eternal Blossoms"
// client patch from a stock World of Warcraft 5.4.8 (18414) installation.
//
// The tool never ships Blizzard data. It reads the base 5.0 map tiles out of
// the user's own client archives and writes two new update archives:
//
//     Data\wow-update-base-<build>.MPQ
//     Data\<locale>\wow-update-<locale>-<build>.MPQ
//
// It also patches Map.dbc / Phase.dbc for the server.
//
// Build: see build.py. The server-side database changes live in
// sql/updates/world/2026_12_11_01_world.sql.

#ifdef _WIN32
#  define NOMINMAX
#  define WIN32_LEAN_AND_MEAN
#endif

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "StormLib.h"

#ifdef _WIN32
#  include <windows.h>
#  include <shlobj.h>
#  include <io.h>
#else
#  include <unistd.h>
#endif

namespace fs = std::filesystem;

// ---------------------------------------------------------------------------
// Configuration
// ---------------------------------------------------------------------------

static const int         MAP_ID_DEFAULT     = 2000;
static const int         PHASE_ID_DEFAULT   = 3402;
static const int         ROOT_MAP_ID        = 870;   // HawaiiMainLand
static const int         VALE_AREA_ID       = 5840;  // Vale of Eternal Blossoms

static const wchar_t*    BASE_MAP_DIR       = L"HawaiiMainLand";
static const wchar_t*    MAP_DIR            = L"ValeOriginal";
static const wchar_t*    MAP_DISPLAY_NAME   = L"Vale of Eternal Blossoms (Original)";
static const wchar_t*    PHASE_DISPLAY_NAME = L"Vale of Eternal Blossoms - Original Terrain";

// Tiles copied from 5.0: the Vale plus a one-tile margin so the swap does not
// show a seam at the zone border.
static const int TILE_X_MIN = 27, TILE_X_MAX = 32;   // inclusive
static const int TILE_Y_MIN = 28, TILE_Y_MAX = 32;   // inclusive

static const wchar_t* ADT_SUFFIXES[] = { L"", L"_obj0", L"_obj1", L"_tex0", L"_tex1" };

static const wchar_t* DBC_MAP_NAME   = L"DBFilesClient\\Map.dbc";
static const wchar_t* DBC_PHASE_NAME = L"DBFilesClient\\Phase.dbc";

static const wchar_t* BASE_WDT = L"World\\Maps\\HawaiiMainLand\\HawaiiMainLand.wdt";
static const wchar_t* BASE_WDL = L"World\\Maps\\HawaiiMainLand\\HawaiiMainLand.wdl";

static const wchar_t* OUT_WDT = L"World\\Maps\\ValeOriginal\\ValeOriginal.wdt";
static const wchar_t* OUT_WDL = L"World\\Maps\\ValeOriginal\\ValeOriginal.wdl";

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

#ifdef _WIN32
using NativeChar   = wchar_t;
using NativeString = std::wstring;
#else
using NativeChar   = char;
using NativeString = std::string;
#endif

static std::string utf8(const std::wstring& s)
{
#ifdef _WIN32
    if (s.empty())
        return std::string();
    int len = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string out((size_t)len, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), &out[0], len, nullptr, nullptr);
    return out;
#else
    // Archive paths are ASCII; this is only used for messages.
    std::string out;
    out.reserve(s.size());
    for (wchar_t c : s)
        out.push_back(c < 0x80 ? (char)c : '?');
    return out;
#endif
}

static std::string utf8(const fs::path& p) { return utf8(p.wstring()); }
static std::string utf8(const wchar_t* s) { return utf8(std::wstring(s)); }

static NativeString nativePath(const fs::path& p)
{
#ifdef _WIN32
    return p.wstring();
#else
    return p.string();
#endif
}

// Archive-internal names are always narrow ASCII in the client format.
static std::string name8(const std::wstring& s)
{
    std::string out;
    out.reserve(s.size());
    for (wchar_t c : s)
        out.push_back(c < 0x80 ? (char)c : '?');
    return out;
}

static std::string lowerAscii(std::string s)
{
    for (char& c : s)
        if (c >= 'A' && c <= 'Z')
            c = (char)(c - 'A' + 'a');
    return s;
}

static bool endsWith(const std::string& s, const std::string& suffix)
{
    return s.size() >= suffix.size() &&
           s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static std::wstring pad5(int value)
{
    wchar_t buf[16];
    std::swprintf(buf, sizeof(buf) / sizeof(buf[0]), L"%05d", value);
    return buf;
}

static std::wstring timestamp()
{
    std::time_t now = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &now);
#else
    localtime_r(&now, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y%m%d-%H%M%S", &tm);
    std::wstring out;
    for (const char* p = buf; *p; ++p)
        out.push_back((wchar_t)(unsigned char)*p);
    return out;
}

static std::wstring outAdtName(int x, int y, const wchar_t* suffix)
{
    return std::wstring(L"World\\Maps\\") + MAP_DIR + L"\\" + MAP_DIR + L"_" +
           std::to_wstring(x) + L"_" + std::to_wstring(y) + suffix + L".adt";
}

static std::wstring outMinimapName(int x, int y)
{
    return std::wstring(L"World\\Minimaps\\") + MAP_DIR + L"\\map" +
           std::to_wstring(x) + L"_" + std::to_wstring(y) + L".blp";
}

static std::wstring baseAdtName(int x, int y, const wchar_t* suffix)
{
    return std::wstring(L"World\\Maps\\") + BASE_MAP_DIR + L"\\" + BASE_MAP_DIR + L"_" +
           std::to_wstring(x) + L"_" + std::to_wstring(y) + suffix + L".adt";
}

static std::wstring baseMinimapName(int x, int y)
{
    return std::wstring(L"World\\Minimaps\\") + BASE_MAP_DIR + L"\\map" +
           std::to_wstring(x) + L"_" + std::to_wstring(y) + L".blp";
}

// ---------------------------------------------------------------------------
// File I/O
// ---------------------------------------------------------------------------

static std::vector<uint8_t> readAll(const fs::path& p)
{
    std::ifstream in(p, std::ios::binary);
    if (!in)
        throw std::runtime_error("cannot open " + utf8(p));
    in.seekg(0, std::ios::end);
    std::streamoff size = in.tellg();
    if (size < 0)
        throw std::runtime_error("cannot stat " + utf8(p));
    in.seekg(0, std::ios::beg);
    std::vector<uint8_t> data((size_t)size);
    if (size > 0 && !in.read((char*)data.data(), size))
        throw std::runtime_error("cannot read " + utf8(p));
    return data;
}

static void writeAll(const fs::path& p, const std::vector<uint8_t>& data)
{
    std::error_code ec;
    fs::create_directories(p.parent_path(), ec);
    std::ofstream out(p, std::ios::binary | std::ios::trunc);
    if (!out)
        throw std::runtime_error("cannot create " + utf8(p));
    if (!data.empty())
        out.write((const char*)data.data(), (std::streamsize)data.size());
    if (!out)
        throw std::runtime_error("cannot write " + utf8(p));
}

// ---------------------------------------------------------------------------
// MPQ access through StormLib
// ---------------------------------------------------------------------------

class Mpq
{
public:
    Mpq() = default;
    ~Mpq() { close(); }
    Mpq(const Mpq&) = delete;
    Mpq& operator=(const Mpq&) = delete;

    bool open(const fs::path& path)
    {
        close();
        if (!SFileOpenArchive(nativePath(path).c_str(), 0, MPQ_OPEN_READ_ONLY, &handle_))
        {
            handle_ = nullptr;
            return false;
        }
        return true;
    }

    void close()
    {
        if (handle_)
        {
            SFileCloseArchive(handle_);
            handle_ = nullptr;
        }
    }

    bool valid() const { return handle_ != nullptr; }
    HANDLE handle() const { return handle_; }

    bool has(const std::wstring& name) const
    {
        HANDLE file = nullptr;
        if (!SFileOpenFileEx(handle_, name8(name).c_str(), SFILE_OPEN_FROM_MPQ, &file))
            return false;
        SFileCloseFile(file);
        return true;
    }

    bool read(const std::wstring& name, std::vector<uint8_t>& out) const
    {
        HANDLE file = nullptr;
        if (!SFileOpenFileEx(handle_, name8(name).c_str(), SFILE_OPEN_FROM_MPQ, &file))
            return false;

        bool ok = false;
        DWORD sizeHigh = 0;
        DWORD sizeLow = SFileGetFileSize(file, &sizeHigh);
        uint64_t size = ((uint64_t)sizeHigh << 32) | sizeLow;

        out.clear();
        out.resize((size_t)size);
        size_t done = 0;
        while (done < out.size())
        {
            DWORD want = (DWORD)std::min<size_t>(out.size() - done, 0x40000000u);
            DWORD got = 0;
            if (!SFileReadFile(file, out.data() + done, want, &got, nullptr) || got == 0)
                break;
            done += got;
        }
        ok = (done == out.size());
        SFileCloseFile(file);
        return ok;
    }

    bool extract(const std::wstring& name, const fs::path& dest) const
    {
        return SFileExtractFile(handle_, name8(name).c_str(), nativePath(dest).c_str(), 0) != 0;
    }

private:
    HANDLE handle_ = nullptr;
};

class MpqWriter
{
public:
    MpqWriter() = default;
    ~MpqWriter() { close(); }

    bool create(const fs::path& path)
    {
        close();
        std::error_code ec;
        fs::create_directories(path.parent_path(), ec);
        fs::remove(path, ec);
        DWORD flags = MPQ_CREATE_ARCHIVE_V3;
        if (!SFileCreateArchive(nativePath(path).c_str(), flags, 2000, &handle_))
        {
            handle_ = nullptr;
            return false;
        }
        return true;
    }

    bool addFile(const fs::path& local, const std::wstring& archivedName)
    {
        return SFileAddFileEx(handle_, nativePath(local).c_str(),
                              name8(archivedName).c_str(),
                              MPQ_FILE_COMPRESS,
                              MPQ_COMPRESSION_ZLIB,
                              MPQ_COMPRESSION_ZLIB) != 0;
    }

    void close()
    {
        if (handle_)
        {
            SFileCloseArchive(handle_);
            handle_ = nullptr;
        }
    }

private:
    HANDLE handle_ = nullptr;
};

static std::string lastErrorText()
{
    DWORD code = GetLastError();
    char buf[64];
    std::snprintf(buf, sizeof(buf), " (error %lu)", (unsigned long)code);
    return buf;
}

// ---------------------------------------------------------------------------
// DBC files
// ---------------------------------------------------------------------------

struct Dbc
{
    uint32_t records = 0;
    uint32_t fields = 0;
    uint32_t recordSize = 0;
    std::vector<std::vector<uint32_t>> rows;
    std::vector<uint8_t> strings;
};

static uint32_t readU32(const uint8_t* p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

static void appendU32(std::vector<uint8_t>& out, uint32_t v)
{
    out.push_back((uint8_t)(v & 0xFF));
    out.push_back((uint8_t)((v >> 8) & 0xFF));
    out.push_back((uint8_t)((v >> 16) & 0xFF));
    out.push_back((uint8_t)((v >> 24) & 0xFF));
}

static Dbc parseDbc(const std::vector<uint8_t>& raw, const std::string& label)
{
    if (raw.size() < 20 || std::memcmp(raw.data(), "WDBC", 4) != 0)
        throw std::runtime_error(label + " is not a WDBC file");

    Dbc db;
    db.records       = readU32(raw.data() + 4);
    db.fields        = readU32(raw.data() + 8);
    db.recordSize    = readU32(raw.data() + 12);
    uint32_t strSize = readU32(raw.data() + 16);

    if (db.fields == 0 || db.recordSize != db.fields * 4)
        throw std::runtime_error(label + " has an unsupported record layout");
    if (20ull + (uint64_t)db.records * db.recordSize + strSize > raw.size())
        throw std::runtime_error(label + " is truncated");

    db.rows.reserve(db.records);
    const uint8_t* body = raw.data() + 20;
    for (uint32_t i = 0; i < db.records; ++i)
    {
        std::vector<uint32_t> row(db.fields);
        for (uint32_t f = 0; f < db.fields; ++f)
            row[f] = readU32(body + (size_t)i * db.recordSize + f * 4);
        db.rows.push_back(std::move(row));
    }

    size_t stringStart = 20 + (size_t)db.records * db.recordSize;
    db.strings.assign(raw.begin() + stringStart, raw.begin() + stringStart + strSize);
    return db;
}

static std::vector<uint8_t> buildDbc(Dbc db)
{
    std::sort(db.rows.begin(), db.rows.end(),
              [](const std::vector<uint32_t>& a, const std::vector<uint32_t>& b)
              { return a[0] < b[0]; });

    std::vector<uint8_t> out;
    out.reserve(20 + db.rows.size() * db.recordSize + db.strings.size());
    out.insert(out.end(), { 'W', 'D', 'B', 'C' });
    appendU32(out, (uint32_t)db.rows.size());
    appendU32(out, db.fields);
    appendU32(out, db.recordSize);
    appendU32(out, (uint32_t)db.strings.size());
    for (const auto& row : db.rows)
        for (uint32_t v : row)
            appendU32(out, v);
    out.insert(out.end(), db.strings.begin(), db.strings.end());
    return out;
}

static std::string dbcString(const Dbc& db, uint32_t offset)
{
    if (offset == 0 || offset >= db.strings.size())
        return std::string();
    size_t end = offset;
    while (end < db.strings.size() && db.strings[end] != 0)
        ++end;
    return std::string((const char*)db.strings.data() + offset, end - offset);
}

static uint32_t dbcIntern(Dbc& db, const std::wstring& text)
{
    std::string encoded = utf8(text);
    if (encoded.empty())
        encoded = " ";
    encoded.push_back('\0');

    // Reuse an existing string only on a string boundary.
    for (size_t pos = 0; pos + encoded.size() <= db.strings.size(); ++pos)
    {
        if (pos != 0 && db.strings[pos - 1] != 0)
            continue;
        if (std::memcmp(db.strings.data() + pos, encoded.data(), encoded.size()) == 0)
            return (uint32_t)pos;
    }

    uint32_t offset = (uint32_t)db.strings.size();
    db.strings.insert(db.strings.end(), encoded.begin(), encoded.end());
    return offset;
}

static void patchMapDbc(Dbc& db, int mapId)
{
    if (db.fields != 19 || db.recordSize != 76)
        throw std::runtime_error("Map.dbc has an unexpected format (expected 19 fields / 76-byte rows)");

    const std::vector<uint32_t>* templateRow = nullptr;
    for (const auto& row : db.rows)
        if (row[0] == 971)
            templateRow = &row;
    if (!templateRow)
        throw std::runtime_error("Map.dbc has no JadeForestAllianceHubPhase (971) row to use as a template");

    bool rootMapFound = false;
    for (const auto& row : db.rows)
        if (row[0] == ROOT_MAP_ID)
            rootMapFound = true;
    if (!rootMapFound)
        throw std::runtime_error("Map.dbc has no Pandaria row (870)");

    std::vector<uint32_t>* target = nullptr;
    for (auto& row : db.rows)
        if (row[0] == (uint32_t)mapId)
            target = &row;

    if (target)
    {
        std::string existingDir = dbcString(db, (*target)[1]);
        if (lowerAscii(existingDir) != lowerAscii(utf8(MAP_DIR)))
            throw std::runtime_error("Map.dbc already contains map id " + std::to_string(mapId) +
                                     " (" + existingDir + "); refusing to overwrite it");
    }
    else
    {
        db.rows.push_back(*templateRow);
        target = &db.rows.back();
    }

    (*target)[0]  = (uint32_t)mapId;
    (*target)[1]  = dbcIntern(db, MAP_DIR);
    (*target)[5]  = dbcIntern(db, MAP_DISPLAY_NAME);
    (*target)[18] = ROOT_MAP_ID;
}

static void patchPhaseDbc(Dbc& db, int phaseId)
{
    if (db.fields != 3 || db.recordSize != 12)
        throw std::runtime_error("Phase.dbc has an unexpected format (expected 3 fields / 12-byte rows)");

    std::vector<uint32_t>* target = nullptr;
    for (auto& row : db.rows)
        if (row[0] == (uint32_t)phaseId)
            target = &row;

    if (!target)
    {
        db.rows.push_back(std::vector<uint32_t>{ (uint32_t)phaseId, 0, 0 });
        target = &db.rows.back();
    }

    (*target)[0] = (uint32_t)phaseId;
    (*target)[1] = dbcIntern(db, PHASE_DISPLAY_NAME);
    (*target)[2] = 4; // phase flag used by the client for terrain swaps
}

// ---------------------------------------------------------------------------
// WDT
// ---------------------------------------------------------------------------

struct Chunk
{
    std::string tag;
    std::vector<uint8_t> data;
};

static std::vector<Chunk> readChunks(const std::vector<uint8_t>& raw)
{
    std::vector<Chunk> chunks;
    size_t pos = 0;
    while (pos + 8 <= raw.size())
    {
        Chunk c;
        c.tag.assign((const char*)raw.data() + pos, 4);
        uint32_t size = readU32(raw.data() + pos + 4);
        pos += 8;
        if (pos + size > raw.size())
            throw std::runtime_error("truncated WDT chunk");
        c.data.assign(raw.begin() + pos, raw.begin() + pos + size);
        chunks.push_back(std::move(c));
        pos += size;
    }
    return chunks;
}

static std::vector<uint8_t> makeWdt(const std::vector<uint8_t>& baseWdt)
{
    auto chunks = readChunks(baseWdt);

    const Chunk* version = nullptr;
    const Chunk* header = nullptr;
    for (const auto& c : chunks)
    {
        if (c.tag == "REVM") version = &c;
        if (c.tag == "DHPM") header = &c;
    }
    if (!version || version->data.size() < 4)
        throw std::runtime_error("base WDT has no MVER chunk");
    if (!header)
        throw std::runtime_error("base WDT has no MPHD chunk");

    std::vector<uint8_t> mainTable(4096 * 8, 0);
    for (int y = TILE_Y_MIN; y <= TILE_Y_MAX; ++y)
    {
        for (int x = TILE_X_MIN; x <= TILE_X_MAX; ++x)
        {
            size_t off = ((size_t)y * 64 + (size_t)x) * 8;
            mainTable[off + 0] = 1; // has ADT
            mainTable[off + 1] = 0;
            mainTable[off + 2] = 0;
            mainTable[off + 3] = 0;
            mainTable[off + 4] = 0;
            mainTable[off + 5] = 0;
            mainTable[off + 6] = 0;
            mainTable[off + 7] = 0;
        }
    }

    std::vector<uint8_t> out;
    auto addChunk = [&out](const std::string& tag, const std::vector<uint8_t>& data)
    {
        out.insert(out.end(), tag.begin(), tag.end());
        appendU32(out, (uint32_t)data.size());
        out.insert(out.end(), data.begin(), data.end());
    };

    addChunk("REVM", version->data);
    addChunk("DHPM", header->data);
    addChunk("NIAM", mainTable);
    return out;
}

// ---------------------------------------------------------------------------
// Client discovery
// ---------------------------------------------------------------------------

static bool looksLikeDataDir(const fs::path& dir)
{
    std::error_code ec;
    if (!fs::is_directory(dir, ec))
        return false;
    for (auto& entry : fs::directory_iterator(dir, ec))
    {
        if (!entry.is_regular_file())
            continue;
        if (lowerAscii(entry.path().filename().string()) == "expansion4.mpq")
            return true;
    }
    return false;
}

static fs::path findDataDir(const fs::path& hint)
{
    std::error_code ec;

    auto check = [](const fs::path& root) -> fs::path
    {
        if (looksLikeDataDir(root))
            return root;
        fs::path data = root / "Data";
        if (looksLikeDataDir(data))
            return data;
        return fs::path();
    };

    if (!hint.empty())
    {
        fs::path found = check(hint);
        if (!found.empty())
            return fs::absolute(found, ec).lexically_normal();
        throw std::runtime_error("'" + utf8(hint) + "' does not look like a WoW folder or Data folder");
    }

    std::vector<fs::path> candidates;
#ifdef _WIN32
    wchar_t exePath[MAX_PATH];
    DWORD len = GetModuleFileNameW(nullptr, exePath, MAX_PATH);
    if (len > 0 && len < MAX_PATH)
    {
        fs::path exeDir = fs::path(std::wstring(exePath, len)).parent_path();
        candidates.push_back(exeDir);
        candidates.push_back(exeDir.parent_path());
    }
#endif
    candidates.push_back(fs::current_path(ec));

    for (const auto& c : candidates)
    {
        if (c.empty())
            continue;
        fs::path found = check(c);
        if (!found.empty())
            return fs::absolute(found, ec).lexically_normal();
        fs::path parent = c.parent_path();
        if (!parent.empty() && parent != c)
        {
            found = check(parent);
            if (!found.empty())
                return fs::absolute(found, ec).lexically_normal();
        }
    }
    return fs::path();
}

static std::vector<std::string> findLocales(const fs::path& dataDir)
{
    std::vector<std::string> result;
    std::error_code ec;
    for (auto& entry : fs::directory_iterator(dataDir, ec))
    {
        if (!entry.is_directory())
            continue;
        std::string name = entry.path().filename().string();
        std::string expected = "locale-" + lowerAscii(name) + ".mpq";
        bool hasLocaleArchive = false;
        for (auto& file : fs::directory_iterator(entry.path(), ec))
        {
            if (file.is_regular_file() &&
                lowerAscii(file.path().filename().string()) == expected)
            {
                hasLocaleArchive = true;
                break;
            }
        }
        if (hasLocaleArchive)
            result.push_back(name);
    }
    std::sort(result.begin(), result.end());
    return result;
}

static std::string localeFromConfig(const fs::path& dataDir)
{
    std::vector<fs::path> configs = {
        dataDir.parent_path() / "WTF" / "Config.wtf",
        dataDir.parent_path() / "Config.wtf",
    };
    for (const auto& cfg : configs)
    {
        std::error_code ec;
        if (!fs::is_regular_file(cfg, ec))
            continue;
        std::ifstream in(cfg);
        std::string line;
        while (std::getline(in, line))
        {
            std::string lower = lowerAscii(line);
            size_t pos = lower.find("set locale");
            if (pos == std::string::npos)
                continue;
            size_t q1 = line.find('"', pos);
            size_t q2 = (q1 == std::string::npos) ? std::string::npos : line.find('"', q1 + 1);
            if (q1 != std::string::npos && q2 != std::string::npos)
                return line.substr(q1 + 1, q2 - q1 - 1);
        }
    }
    return std::string();
}

static std::string chooseLocale(const fs::path& dataDir, const std::string& requested)
{
    std::vector<std::string> locales = findLocales(dataDir);
    if (locales.empty())
        throw std::runtime_error("no locale folder (e.g. enUS) found in " + utf8(dataDir));

    auto equalsIgnoreCase = [](const std::string& a, const std::string& b)
    { return lowerAscii(a) == lowerAscii(b); };

    if (!requested.empty())
    {
        for (const auto& name : locales)
            if (equalsIgnoreCase(name, requested))
                return name;
        std::string list;
        for (const auto& name : locales)
            list += (list.empty() ? "" : ", ") + name;
        throw std::runtime_error("locale '" + requested + "' not found (available: " + list + ")");
    }
    if (locales.size() == 1)
        return locales[0];

    std::string fromConfig = localeFromConfig(dataDir);
    for (const auto& name : locales)
        if (!fromConfig.empty() && equalsIgnoreCase(name, fromConfig))
            return name;

    for (const auto& name : locales)
        if (equalsIgnoreCase(name, "enUS"))
            return name;

    std::string list;
    for (const auto& name : locales)
        list += (list.empty() ? "" : ", ") + name;
    throw std::runtime_error("multiple locales found (" + list + "); pass --locale <name>");
}

// ---------------------------------------------------------------------------
// Archive stacks
// ---------------------------------------------------------------------------

struct ArchiveRef
{
    fs::path path;
    int build = 0;
};

static int buildFromName(const std::string& fileName)
{
    std::string lower = lowerAscii(fileName);
    if (!endsWith(lower, ".mpq"))
        return -1;
    size_t dash = lower.rfind('-');
    if (dash == std::string::npos)
        return -1;
    std::string digits = lower.substr(dash + 1, lower.size() - 4 - (dash + 1));
    if (digits.empty())
        return -1;
    int value = 0;
    for (char c : digits)
    {
        if (c < '0' || c > '9')
            return -1;
        if (value > 100000000)
            return -1;
        value = value * 10 + (c - '0');
    }
    return value;
}

static std::vector<ArchiveRef> listArchives(const fs::path& dir, const std::string& prefix)
{
    std::vector<ArchiveRef> result;
    std::error_code ec;
    if (!fs::is_directory(dir, ec))
        return result;
    for (auto& entry : fs::directory_iterator(dir, ec))
    {
        if (!entry.is_regular_file())
            continue;
        std::string name = lowerAscii(entry.path().filename().string());
        if (!endsWith(name, ".mpq") || name.rfind(prefix, 0) != 0)
            continue;
        int build = buildFromName(name);
        if (build < 0)
            continue;
        result.push_back({ entry.path(), build });
    }
    std::sort(result.begin(), result.end(),
              [](const ArchiveRef& a, const ArchiveRef& b) { return a.build < b.build; });
    return result;
}

static std::vector<fs::path> listBaseArchives(const fs::path& dir)
{
    std::vector<fs::path> result;
    std::error_code ec;
    for (auto& entry : fs::directory_iterator(dir, ec))
    {
        if (!entry.is_regular_file())
            continue;
        std::string name = lowerAscii(entry.path().filename().string());
        if (!endsWith(name, ".mpq") || name.rfind("wow-update-", 0) == 0)
            continue;
        result.push_back(entry.path());
    }
    std::sort(result.begin(), result.end());
    return result;
}

static bool isValeRootArchive(const fs::path& path, int mapId)
{
    (void)mapId;
    Mpq mpq;
    if (!mpq.open(path))
        return false;
    return mpq.has(OUT_WDT);
}

static bool isValeLocaleArchive(const fs::path& path, int mapId)
{
    Mpq mpq;
    if (!mpq.open(path))
        return false;
    std::vector<uint8_t> data;
    if (!mpq.read(DBC_MAP_NAME, data))
        return false;
    try
    {
        Dbc db = parseDbc(data, "Map.dbc");
        for (const auto& row : db.rows)
            if (row[0] == (uint32_t)mapId)
                return true;
    }
    catch (...)
    {
    }
    return false;
}

static bool readPatched(const fs::path& baseArchive,
                        const std::vector<fs::path>& patchArchives,
                        const std::wstring& name,
                        std::vector<uint8_t>& out,
                        std::wstring* source)
{
    Mpq base;
    if (!base.open(baseArchive))
        return false;

    int applied = 0;
    for (const auto& patch : patchArchives)
    {
        if (SFileOpenPatchArchive(base.handle(), nativePath(patch).c_str(), "", 0))
            ++applied;
    }

    HANDLE file = nullptr;
    if (!SFileOpenFileEx(base.handle(), name8(name).c_str(), SFILE_OPEN_PATCHED_FILE, &file))
        return false;

    DWORD sizeHigh = 0;
    DWORD sizeLow = SFileGetFileSize(file, &sizeHigh);
    uint64_t size = ((uint64_t)sizeHigh << 32) | sizeLow;
    out.clear();
    out.resize((size_t)size);
    size_t done = 0;
    while (done < out.size())
    {
        DWORD want = (DWORD)std::min<size_t>(out.size() - done, 0x40000000u);
        DWORD got = 0;
        if (!SFileReadFile(file, out.data() + done, want, &got, nullptr) || got == 0)
            break;
        done += got;
    }
    SFileCloseFile(file);

    if (done != out.size())
        return false;
    if (source)
        *source = baseArchive.filename().wstring() + L" + " + std::to_wstring(applied) + L" update(s)";
    return true;
}

// ---------------------------------------------------------------------------
// Temporary staging files (written next to the output archive)
// ---------------------------------------------------------------------------

class ScopedFile
{
public:
    explicit ScopedFile(fs::path path) : path_(std::move(path)) {}
    ~ScopedFile()
    {
        std::error_code ec;
        fs::remove(path_, ec);
    }
    ScopedFile(const ScopedFile&) = delete;
    ScopedFile& operator=(const ScopedFile&) = delete;

    const fs::path& path() const { return path_; }

private:
    fs::path path_;
};

// ---------------------------------------------------------------------------
// Options and main build
// ---------------------------------------------------------------------------

struct Options
{
    fs::path client;
    std::string locale;
    int build = 0;
    int mapId = MAP_ID_DEFAULT;
    int phaseId = PHASE_ID_DEFAULT;
    fs::path out;
    fs::path serverDbc;
    bool dryRun = false;
    bool pause = false;
    bool help = false;
};

static void printUsage()
{
    std::cout <<
        "ValePatchBuilder - original (pre-5.4) Vale of Eternal Blossoms patch builder\n"
        "\n"
        "Usage:\n"
        "  ValePatchBuilder [WoW folder] [options]\n"
        "\n"
        "Options:\n"
        "  --client PATH      World of Warcraft folder (or its Data folder)\n"
        "  --locale NAME      locale folder, e.g. enUS (auto-detected)\n"
        "  --build N          update archive build number (default: highest + 1)\n"
        "  --out DIR          write the MPQs to DIR instead of the client\n"
        "  --map-id N         client map id to create (default: 2000)\n"
        "  --phase-id N       client/server phase id to use (default: 3402)\n"
        "  --server-dbc DIR   patch Map.dbc/Phase.dbc in a server data/dbc folder\n"
        "  --dry-run          read and validate, but write nothing\n"
        "  --pause            wait for Enter before closing\n"
        "  --help             show this help\n"
        "\n"
        "The tool only reads the user's own client files. It does not bundle any\n"
        "Blizzard data. Requires a 5.4.8 (18414) client.\n";
}

static bool parseArgs(int argc, wchar_t** argv, Options& opt)
{
    for (int i = 1; i < argc; ++i)
    {
        std::wstring arg = argv[i];
        auto needValue = [&](const wchar_t* name) -> std::wstring
        {
            if (i + 1 >= argc)
                throw std::runtime_error(std::string("missing value for ") + utf8(name));
            return argv[++i];
        };

        if (arg == L"--help" || arg == L"-h")
            opt.help = true;
        else if (arg == L"--client")
            opt.client = needValue(L"--client");
        else if (arg == L"--locale")
            opt.locale = utf8(needValue(L"--locale"));
        else if (arg == L"--build")
            opt.build = std::stoi(needValue(L"--build"));
        else if (arg == L"--out")
            opt.out = needValue(L"--out");
        else if (arg == L"--map-id")
            opt.mapId = std::stoi(needValue(L"--map-id"));
        else if (arg == L"--phase-id")
            opt.phaseId = std::stoi(needValue(L"--phase-id"));
        else if (arg == L"--server-dbc")
            opt.serverDbc = needValue(L"--server-dbc");
        else if (arg == L"--dry-run")
            opt.dryRun = true;
        else if (arg == L"--pause")
            opt.pause = true;
        else if (!arg.empty() && arg[0] == L'-')
            throw std::runtime_error("unknown option: " + utf8(arg));
        else if (opt.client.empty())
            opt.client = arg;
        else
            throw std::runtime_error("unexpected argument: " + utf8(arg));
    }
    return true;
}

static void patchServerDbcs(const fs::path& dir, int mapId, int phaseId, bool dryRun)
{
    if (!fs::is_directory(dir))
        throw std::runtime_error("server DBC folder does not exist: " + utf8(dir));

    fs::path mapFile = dir / "Map.dbc";
    fs::path phaseFile = dir / "Phase.dbc";

    struct Job
    {
        fs::path file;
        bool isMap;
    };
    for (const Job& job : { Job{ mapFile, true }, Job{ phaseFile, false } })
    {
        if (!fs::is_regular_file(job.file))
            throw std::runtime_error("missing " + utf8(job.file));
        std::vector<uint8_t> raw = readAll(job.file);
        Dbc db = parseDbc(raw, utf8(job.file.filename()));
        if (job.isMap)
            patchMapDbc(db, mapId);
        else
            patchPhaseDbc(db, phaseId);
        std::vector<uint8_t> patched = buildDbc(db);
        if (dryRun)
        {
            std::cout << "  Would update server DBC: " << utf8(job.file) << "\n";
            continue;
        }
        fs::path backup = job.file;
        backup += L".bak-" + timestamp();
        for (int suffix = 1; fs::exists(backup); ++suffix)
            backup = job.file.wstring() + L".bak-" + timestamp() + L"-" + std::to_wstring(suffix);
        fs::copy_file(job.file, backup, fs::copy_options::none);
        writeAll(job.file, patched);
        std::cout << "  Server DBC: " << utf8(job.file) << " (backup " << utf8(backup.filename()) << ")\n";
    }
}

static int run(const Options& opt)
{
    fs::path dataDir = findDataDir(opt.client);
    if (dataDir.empty())
        throw std::runtime_error("could not find the WoW Data folder; pass --client \"C:\\Path\\To\\World of Warcraft\"");

    std::string locale = chooseLocale(dataDir, opt.locale);
    std::wstring wlocale(locale.begin(), locale.end());
    fs::path localeDir = dataDir / locale;

    std::cout << "Client: " << utf8(dataDir) << "\n";
    std::cout << "Locale: " << locale << "\n";

    std::vector<ArchiveRef> rootUpdates = listArchives(dataDir, "wow-update-base-");
    std::vector<ArchiveRef> localeUpdates = listArchives(localeDir, "wow-update-" + lowerAscii(locale) + "-");
    std::vector<fs::path> rootBase = listBaseArchives(dataDir);

    // Detect and later remove patches produced by an earlier run.
    std::vector<int> oldValeBuilds;
    for (const auto& ref : rootUpdates)
        if (isValeRootArchive(ref.path, opt.mapId))
            oldValeBuilds.push_back(ref.build);
    for (const auto& ref : localeUpdates)
        if (isValeLocaleArchive(ref.path, opt.mapId))
            oldValeBuilds.push_back(ref.build);
    std::sort(oldValeBuilds.begin(), oldValeBuilds.end());
    oldValeBuilds.erase(std::unique(oldValeBuilds.begin(), oldValeBuilds.end()), oldValeBuilds.end());
    if (!oldValeBuilds.empty())
    {
        std::cout << "Existing Vale patch found: ";
        for (size_t i = 0; i < oldValeBuilds.size(); ++i)
            std::cout << (i ? ", " : "") << oldValeBuilds[i];
        std::cout << " (will be replaced)\n";
    }

    // Highest stock build, ignoring our own archives.
    int highestStock = 0;
    for (const auto& ref : rootUpdates)
        if (std::find(oldValeBuilds.begin(), oldValeBuilds.end(), ref.build) == oldValeBuilds.end())
            highestStock = std::max(highestStock, ref.build);
    for (const auto& ref : localeUpdates)
        if (std::find(oldValeBuilds.begin(), oldValeBuilds.end(), ref.build) == oldValeBuilds.end())
            highestStock = std::max(highestStock, ref.build);

    int build = opt.build;
    if (build <= 0)
        build = highestStock + 1;

    fs::path outBase = (opt.out.empty() ? dataDir : opt.out) /
                       (L"wow-update-base-" + pad5(build) + L".MPQ");
    fs::path outLocale = (opt.out.empty() ? localeDir : opt.out / locale) /
                         (L"wow-update-" + wlocale + L"-" + pad5(build) + L".MPQ");

    std::cout << "Build:  " << build << "\n";
    std::cout << "Output: " << utf8(outBase) << "\n";
    std::cout << "        " << utf8(outLocale) << "\n";

    // Locate the base 5.0 map data.
    fs::path baseArchive;
    std::vector<fs::path> baseCandidates;
    fs::path preferred = dataDir / "expansion4.MPQ";
    {
        std::error_code ec;
        if (fs::is_regular_file(preferred, ec))
            baseCandidates.push_back(preferred);
    }
    for (const auto& p : rootBase)
        if (p != preferred)
            baseCandidates.push_back(p);

    for (const auto& candidate : baseCandidates)
    {
        Mpq mpq;
        if (!mpq.open(candidate))
            continue;
        if (mpq.has(BASE_WDT) && mpq.has(baseAdtName(29, 29, L"_obj0")))
        {
            baseArchive = candidate;
            break;
        }
    }
    if (baseArchive.empty())
        throw std::runtime_error("could not find the base 5.0 Pandaria map files (World\\Maps\\HawaiiMainLand)");

    std::cout << "Base:   " << utf8(baseArchive.filename()) << "\n";

    // Find the base archive for each DBC, then apply the update patch chain
    // exactly like the client does (the wow-update archives hold delta patches).
    std::vector<fs::path> rootPatches;
    for (const auto& ref : rootUpdates)
        if (std::find(oldValeBuilds.begin(), oldValeBuilds.end(), ref.build) == oldValeBuilds.end())
            rootPatches.push_back(ref.path);

    std::vector<fs::path> localePatches;
    for (const auto& ref : localeUpdates)
        if (std::find(oldValeBuilds.begin(), oldValeBuilds.end(), ref.build) == oldValeBuilds.end())
            localePatches.push_back(ref.path);

    fs::path phaseBase;
    for (const auto& candidate : rootBase)
    {
        Mpq probe;
        if (probe.open(candidate) && probe.has(DBC_PHASE_NAME))
        {
            phaseBase = candidate;
            break;
        }
    }
    if (phaseBase.empty())
        throw std::runtime_error("could not find DBFilesClient\\Phase.dbc in the base client archives");

    fs::path mapBase;
    {
        std::error_code ec;
        std::string expected = "locale-" + lowerAscii(locale) + ".mpq";
        for (auto& entry : fs::directory_iterator(localeDir, ec))
        {
            if (entry.is_regular_file() &&
                lowerAscii(entry.path().filename().string()) == expected)
            {
                mapBase = entry.path();
                break;
            }
        }
    }
    if (mapBase.empty())
        throw std::runtime_error("could not find locale-" + locale + ".MPQ");

    std::vector<uint8_t> mapRaw;
    std::wstring mapSource;
    if (!readPatched(mapBase, localePatches, DBC_MAP_NAME, mapRaw, &mapSource))
        throw std::runtime_error("could not read DBFilesClient\\Map.dbc from the client archives");
    std::vector<uint8_t> phaseRaw;
    std::wstring phaseSource;
    if (!readPatched(phaseBase, rootPatches, DBC_PHASE_NAME, phaseRaw, &phaseSource))
        throw std::runtime_error("could not read DBFilesClient\\Phase.dbc from the client archives");

    Dbc mapDb = parseDbc(mapRaw, "Map.dbc");
    Dbc phaseDb = parseDbc(phaseRaw, "Phase.dbc");
    patchMapDbc(mapDb, opt.mapId);
    patchPhaseDbc(phaseDb, opt.phaseId);
    std::vector<uint8_t> mapBytes = buildDbc(mapDb);
    std::vector<uint8_t> phaseBytes = buildDbc(phaseDb);

    std::cout << "Map.dbc:   " << utf8(mapSource) << " -> " << mapDb.rows.size() << " rows\n";
    std::cout << "Phase.dbc: " << utf8(phaseSource) << " -> " << phaseDb.rows.size() << " rows\n";

    // Auxiliary output (server DBCs).
    fs::path auxDir = (opt.out.empty() ? fs::current_path() : opt.out) / "server-dbc";

    if (opt.dryRun)
    {
        int tiles = (TILE_X_MAX - TILE_X_MIN + 1) * (TILE_Y_MAX - TILE_Y_MIN + 1);
        std::cout << "Would build " << tiles << " map tiles.\n";
        if (!opt.serverDbc.empty())
            patchServerDbcs(opt.serverDbc, opt.mapId, opt.phaseId, true);
        else
            std::cout << "Would write server DBCs to: " << utf8(auxDir) << "\n";
        std::cout << "Dry run: nothing written.\n";
        return 0;
    }

    unsigned long tempCounter = 0;
    auto tempPath = [&](const wchar_t* suffix)
    {
        return outBase.parent_path() /
               (L".vale-tmp-" + std::to_wstring(tempCounter++) + suffix);
    };

    // --- root archive ------------------------------------------------------
    {
        Mpq base;
        if (!base.open(baseArchive))
            throw std::runtime_error("cannot open " + utf8(baseArchive) + lastErrorText());

        std::vector<uint8_t> baseWdt;
        if (!base.read(BASE_WDT, baseWdt))
            throw std::runtime_error("cannot read " + utf8(BASE_WDT) + " from " + utf8(baseArchive));
        std::vector<uint8_t> wdt = makeWdt(baseWdt);

        std::cout << "Writing " << utf8(outBase.filename()) << " ...\n";
        MpqWriter writer;
        if (!writer.create(outBase))
            throw std::runtime_error("cannot create " + utf8(outBase) + lastErrorText());

        auto addBytes = [&](const std::wstring& name, const std::vector<uint8_t>& data)
        {
            ScopedFile tmp(tempPath(L".bin"));
            writeAll(tmp.path(), data);
            if (!writer.addFile(tmp.path(), name))
                throw std::runtime_error("cannot add " + utf8(name) + " to the archive" + lastErrorText());
        };

        auto addFromBase = [&](const std::wstring& sourceName, const std::wstring& destName)
        {
            ScopedFile tmp(tempPath(L".adt"));
            if (!base.extract(sourceName, tmp.path()))
                throw std::runtime_error("cannot extract " + utf8(sourceName) + lastErrorText());
            if (!writer.addFile(tmp.path(), destName))
                throw std::runtime_error("cannot add " + utf8(destName) + " to the archive" + lastErrorText());
        };

        addBytes(OUT_WDT, wdt);
        addBytes(DBC_PHASE_NAME, phaseBytes);

        std::vector<uint8_t> wdl;
        if (base.read(BASE_WDL, wdl))
            addBytes(OUT_WDL, wdl);
        else
            std::cout << "  warning: no base WDL, skipping\n";

        int tiles = 0;
        for (int y = TILE_Y_MIN; y <= TILE_Y_MAX; ++y)
        {
            for (int x = TILE_X_MIN; x <= TILE_X_MAX; ++x)
            {
                for (const wchar_t* suffix : ADT_SUFFIXES)
                {
                    std::wstring source = baseAdtName(x, y, suffix);
                    if (!base.has(source))
                        throw std::runtime_error("the client is missing base map tile " + utf8(source));
                    addFromBase(source, outAdtName(x, y, suffix));
                }
                if (base.has(baseMinimapName(x, y)))
                    addFromBase(baseMinimapName(x, y), outMinimapName(x, y));
                else
                    std::cout << "  warning: no minimap tile for " << x << "," << y << "\n";
                ++tiles;
            }
        }
        std::cout << "  " << tiles << " tiles (" << (tiles * 5) << " ADT files)\n";

        writer.close();

        // Verify.
        Mpq check;
        if (!check.open(outBase))
            throw std::runtime_error("could not reopen the generated root archive");
        std::vector<uint8_t> got;
        if (!check.read(OUT_WDT, got) || got != wdt)
            throw std::runtime_error("verification of the generated WDT failed");
        if (!check.read(DBC_PHASE_NAME, got) || got != phaseBytes)
            throw std::runtime_error("verification of the generated Phase.dbc failed");
    }

    // --- locale archive ----------------------------------------------------
    {
        std::cout << "Writing " << utf8(outLocale.filename()) << " ...\n";
        MpqWriter writer;
        if (!writer.create(outLocale))
            throw std::runtime_error("cannot create " + utf8(outLocale) + lastErrorText());
        ScopedFile tmp(tempPath(L".dbc"));
        writeAll(tmp.path(), mapBytes);
        if (!writer.addFile(tmp.path(), DBC_MAP_NAME))
            throw std::runtime_error("cannot add Map.dbc to the archive" + lastErrorText());
        writer.close();

        Mpq check;
        if (!check.open(outLocale))
            throw std::runtime_error("could not reopen the generated locale archive");
        std::vector<uint8_t> got;
        if (!check.read(DBC_MAP_NAME, got) || got != mapBytes)
            throw std::runtime_error("verification of the generated Map.dbc failed");
    }

    // Remove stale copies of this patch only after both new files exist.
    for (int oldBuild : oldValeBuilds)
    {
        if (oldBuild == build)
            continue;
        std::error_code ec;
        fs::path oldBase = dataDir / (L"wow-update-base-" + pad5(oldBuild) + L".MPQ");
        fs::path oldLocale = localeDir / (L"wow-update-" + wlocale + L"-" + pad5(oldBuild) + L".MPQ");
        if (fs::remove(oldBase, ec))
            std::cout << "Removed old " << utf8(oldBase.filename()) << "\n";
        if (fs::remove(oldLocale, ec))
            std::cout << "Removed old " << utf8(oldLocale.filename()) << "\n";
    }

    // --- server helpers ----------------------------------------------------
    if (!opt.serverDbc.empty())
    {
        patchServerDbcs(opt.serverDbc, opt.mapId, opt.phaseId, false);
    }
    else
    {
        std::error_code ec;
        fs::create_directories(auxDir, ec);
        writeAll(auxDir / "Map.dbc", mapBytes);
        writeAll(auxDir / "Phase.dbc", phaseBytes);
        std::cout << "  Server DBCs: " << utf8(auxDir) << "\n";
    }

    std::cout << "\nDone. Close the game completely, restart it, then enter the Vale of\n"
                 "Eternal Blossoms (zone " << VALE_AREA_ID << ").\n"
                 "\n"
                 "Server side: copy server-dbc\\Map.dbc and Phase.dbc into the server's\n"
                 "data\\dbc folder (or re-run with --server-dbc <server\\data\\dbc>), then\n"
                 "apply sql/updates/world/2026_12_11_01_world.sql to the world database\n"
                 "and restart worldserver.\n"
                 "\n"
                 "To restore the 5.4 terrain, delete the two generated MPQ files.\n";
    return 0;
}

// ---------------------------------------------------------------------------
// Entry point
// ---------------------------------------------------------------------------

static Options g_options;

static fs::path pickFolder()
{
#ifdef _WIN32
    HMODULE shell = LoadLibraryW(L"shell32.dll");
    HMODULE ole = LoadLibraryW(L"ole32.dll");
    if (!shell)
        return fs::path();

    using BrowseFn = LPITEMIDLIST (WINAPI*)(LPBROWSEINFOW);
    using PathFn = BOOL (WINAPI*)(PCIDLIST_ABSOLUTE, LPWSTR);
    using FreeFn = void (WINAPI*)(LPVOID);

    auto browse = (BrowseFn)GetProcAddress(shell, "SHBrowseForFolderW");
    auto getPath = (PathFn)GetProcAddress(shell, "SHGetPathFromIDListW");
    auto freeMem = ole ? (FreeFn)GetProcAddress(ole, "CoTaskMemFree") : nullptr;
    if (!browse || !getPath)
        return fs::path();

    wchar_t path[MAX_PATH] = { 0 };
    BROWSEINFOW info = {};
    info.lpszTitle = L"Select your World of Warcraft folder";
    info.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE;
    LPITEMIDLIST idList = browse(&info);
    if (!idList)
        return fs::path();
    bool ok = getPath(idList, path) != FALSE;
    if (freeMem)
        freeMem(idList);
    if (ok)
        return fs::path(path);
#endif
    return fs::path();
}

static int finish(int code)
{
#ifdef _WIN32
    bool shouldPause = g_options.pause;
    if (!shouldPause)
    {
        HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
        using GetConsoleProcessListFn = DWORD (WINAPI*)(DWORD*, DWORD);
        auto getList = kernel ? (GetConsoleProcessListFn)GetProcAddress(kernel, "GetConsoleProcessList") : nullptr;
        DWORD processes[4] = { 0, 0, 0, 0 };
        DWORD count = getList ? getList(processes, 4) : 0;
        shouldPause = (count <= 1); // console was created for this process
    }
    if (shouldPause)
    {
        std::cout << "\nPress Enter to close...";
        std::cout.flush();
        std::cin.get();
    }
#endif
    return code;
}

static int realMain(int argc, wchar_t** argv)
{
#ifdef _WIN32
    HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
    using SetConsoleOutputCPFn = BOOL (WINAPI*)(UINT);
    if (kernel)
        if (auto setCp = (SetConsoleOutputCPFn)GetProcAddress(kernel, "SetConsoleOutputCP"))
            setCp(CP_UTF8);
#endif

    try
    {
        if (!parseArgs(argc, argv, g_options))
            return finish(1);
        if (g_options.help)
        {
            printUsage();
            return finish(0);
        }

        std::cout << "ValePatchBuilder\n----------------\n";

        // If no path was supplied and auto-detection fails, offer a folder picker.
        if (g_options.client.empty() && findDataDir(fs::path()).empty())
        {
            fs::path picked = pickFolder();
            if (!picked.empty())
                g_options.client = picked;
            else
            {
                std::cout << "Enter your World of Warcraft folder: ";
                std::cout.flush();
                std::string line;
                std::getline(std::cin, line);
                std::wstring wide(line.begin(), line.end());
                g_options.client = wide;
            }
        }

        return finish(run(g_options));
    }
    catch (const std::exception& ex)
    {
        std::cout << "\nERROR: " << ex.what() << "\n";
        return finish(1);
    }
}

#ifdef _WIN32
int wmain(int argc, wchar_t** argv)
{
    return realMain(argc, argv);
}
#else
int main(int argc, char** argv)
{
    std::vector<std::wstring> wideArgs;
    std::vector<wchar_t*> pointers;
    for (int i = 0; i < argc; ++i)
    {
        std::string arg = argv[i];
        wideArgs.emplace_back(arg.begin(), arg.end());
    }
    for (auto& arg : wideArgs)
        pointers.push_back(const_cast<wchar_t*>(arg.c_str()));
    return realMain(argc, pointers.data());
}
#endif
