#include "io/IniDocument.h"

#include "io/FilePath.h"
#include "io/Ini.h"

#include <cctype>
#include <cstdio>

#ifdef KING_TEST_HARNESS
#include "test/harness/HarnessHooks.h"
#endif

namespace {

std::string Trim(const std::string& s) {
    const size_t a = s.find_first_not_of(" \t");
    if (a == std::string::npos) {
        return std::string();
    }
    const size_t b = s.find_last_not_of(" \t");
    return s.substr(a, b - a + 1);
}

bool SameName(const std::string& a, const char* b) {
    const std::string other = Trim(b);
    if (a.size() != other.size()) {
        return false;
    }
    for (size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<uint8>(a[i])) != std::tolower(static_cast<uint8>(other[i]))) {
            return false;
        }
    }
    return true;
}

const char* MapFile(const char* fileName) {
#ifdef KING_TEST_HARNESS
    return harness::MapConfigFile(fileName);
#else
    return fileName;
#endif
}

} // namespace

IniDocument::Line IniDocument::ParseLine(std::string text, std::string eol, bool first) {
    Line line;
    line.mText = std::move(text);
    line.mEol  = std::move(eol);
    size_t a   = 0;
    if (first && line.mText.compare(0, 3, "\xEF\xBB\xBF") == 0) {
        a = 3;
    }
    a = line.mText.find_first_not_of(" \t", a);
    if (a == std::string::npos) {
        return line;
    }
    if (line.mText[a] == '[') {
        const size_t b = line.mText.find(']', a);
        if (b != std::string::npos) {
            line.mIsSection = true;
            line.mName      = Trim(line.mText.substr(a + 1, b - a - 1));
        }
        return line;
    }
    if (line.mText[a] == ';' || line.mText[a] == '#') {
        return line;
    }
    const size_t eq = line.mText.find('=', a);
    if (eq != std::string::npos) {
        line.mName       = Trim(line.mText.substr(a, eq - a));
        line.mIsKey      = !line.mName.empty();
        line.mValueStart = eq + 1;
    }
    return line;
}

bool IniDocument::Load(const char* fileName) {
    mLines.clear();
    mEol    = "\r\n";
    FILE* f = FilePath::OpenFile(MapFile(fileName), "rb");
    if (!f) {
        return false;
    }
    std::string data;
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0) {
        data.append(buf, n);
    }
    fclose(f);

    bool eolFound = false;
    size_t pos    = 0;
    while (pos < data.size()) {
        const size_t end = data.find('\n', pos);
        const bool last  = end == std::string::npos;
        std::string text = data.substr(pos, last ? std::string::npos : end - pos);
        std::string eol  = last ? "" : "\n";
        if (!text.empty() && text.back() == '\r') {
            text.pop_back();
            eol = last ? "\r" : "\r\n";
        }
        if (!eolFound && !last) {
            mEol     = eol;
            eolFound = true;
        }
        mLines.push_back(ParseLine(std::move(text), std::move(eol), mLines.empty()));
        pos = last ? data.size() : end + 1;
    }
    return true;
}

bool IniDocument::Save(const char* fileName) const {
    std::string out;
    for (size_t i = 0; i < mLines.size(); ++i) {
        out += mLines[i].mText;
        // Строке без перевода строки он нужен, если за ней что-то есть
        out += mLines[i].mEol.empty() && i + 1 < mLines.size() ? mEol : mLines[i].mEol;
    }
    const char* const path     = MapFile(fileName);
    const std::string tempPath = std::string(path) + ".tmp";
    FILE* f                    = FilePath::OpenFile(tempPath.c_str(), "wb");
    if (!f) {
        return false;
    }
    const bool written = fwrite(out.data(), 1, out.size(), f) == out.size();
    const bool closed  = fclose(f) == 0;
    FilePath::ClearReadOnly(path);
    if (!written || !closed || !FilePath::RenameFile(tempPath.c_str(), path)) {
        FilePath::RemoveFile(tempPath.c_str());
        return false;
    }
    IniForgetFile(fileName);
    return true;
}

void IniDocument::FindSection(const char* section, size_t& head, size_t& end) const {
    head = mLines.size();
    for (size_t i = 0; i < mLines.size(); ++i) {
        if (mLines[i].mIsSection && SameName(mLines[i].mName, section)) {
            head = i;
            break;
        }
    }
    end = head;
    if (head < mLines.size()) {
        end = head + 1;
        while (end < mLines.size() && !mLines[end].mIsSection) {
            ++end;
        }
    }
}

bool IniDocument::FindValue(const char* section, const char* key, std::string& value) const {
    size_t head;
    size_t end;
    FindSection(section, head, end);
    for (size_t i = head + 1; i < end; ++i) {
        if (mLines[i].mIsKey && SameName(mLines[i].mName, key)) {
            value = mLines[i].mText.substr(mLines[i].mValueStart);
            return true;
        }
    }
    return false;
}

void IniDocument::SetValue(const char* section, const char* key, const std::string& value) {
    size_t head;
    size_t end;
    FindSection(section, head, end);
    if (head == mLines.size()) {
        if (!mLines.empty() && mLines.back().mEol.empty()) {
            mLines.back().mEol = mEol;
        }
        mLines.push_back(ParseLine("[" + Trim(section) + "]", mEol, mLines.empty()));
        mLines.push_back(ParseLine(Trim(key) + "=" + value, mEol, false));
        return;
    }
    size_t at = head + 1;
    for (size_t i = head + 1; i < end; ++i) {
        if (!mLines[i].mIsKey) {
            continue;
        }
        if (SameName(mLines[i].mName, key)) {
            mLines[i].mText.resize(mLines[i].mValueStart);
            mLines[i].mText += value;
            return;
        }
        at = i + 1;
    }
    // За последней строкой файла без перевода строки новая встанет с ним
    const bool atEnd = at == mLines.size();
    mLines.insert(mLines.begin() + at, ParseLine(Trim(key) + "=" + value, atEnd ? mLines[at - 1].mEol : mEol, false));
    if (atEnd) {
        mLines[at - 1].mEol = mEol;
    }
}
