// Copyright 2019 Google LLC & Bastiaan Konings
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "arabictext.hpp"

#include <algorithm>

#include "localization.hpp"

namespace blunted {

namespace {

// Presentation forms (Arabic Presentation Forms-B) per standard letter.
// A letter "joins to the following letter" exactly when it has an initial
// (and medial) form; letters with only isolated/final forms join backwards
// only. Zero means the form does not exist.
struct LetterForms {
  uint32_t codepoint;
  uint32_t isolated;
  uint32_t finalForm;
  uint32_t initialForm;
  uint32_t medialForm;
};

constexpr LetterForms kLetterForms[] = {
    {0x0621, 0xFE80, 0, 0, 0},          // ء hamza (never joins)
    {0x0622, 0xFE81, 0xFE82, 0, 0},     // آ alef madda
    {0x0623, 0xFE83, 0xFE84, 0, 0},     // أ alef hamza above
    {0x0624, 0xFE85, 0xFE86, 0, 0},     // ؤ waw hamza
    {0x0625, 0xFE87, 0xFE88, 0, 0},     // إ alef hamza below
    {0x0626, 0xFE89, 0xFE8A, 0xFE8B, 0xFE8C},  // ئ yeh hamza
    {0x0627, 0xFE8D, 0xFE8E, 0, 0},     // ا alef
    {0x0628, 0xFE8F, 0xFE90, 0xFE91, 0xFE92},  // ب beh
    {0x0629, 0xFE93, 0xFE94, 0, 0},     // ة teh marbuta
    {0x062A, 0xFE95, 0xFE96, 0xFE97, 0xFE98},  // ت teh
    {0x062B, 0xFE99, 0xFE9A, 0xFE9B, 0xFE9C},  // ث theh
    {0x062C, 0xFE9D, 0xFE9E, 0xFE9F, 0xFEA0},  // ج jeem
    {0x062D, 0xFEA1, 0xFEA2, 0xFEA3, 0xFEA4},  // ح hah
    {0x062E, 0xFEA5, 0xFEA6, 0xFEA7, 0xFEA8},  // خ khah
    {0x062F, 0xFEA9, 0xFEAA, 0, 0},     // د dal
    {0x0630, 0xFEAB, 0xFEAC, 0, 0},     // ذ thal
    {0x0631, 0xFEAD, 0xFEAE, 0, 0},     // ر reh
    {0x0632, 0xFEAF, 0xFEB0, 0, 0},     // ز zain
    {0x0633, 0xFEB1, 0xFEB2, 0xFEB3, 0xFEB4},  // س seen
    {0x0634, 0xFEB5, 0xFEB6, 0xFEB7, 0xFEB8},  // ش sheen
    {0x0635, 0xFEB9, 0xFEBA, 0xFEBB, 0xFEBC},  // ص sad
    {0x0636, 0xFEBD, 0xFEBE, 0xFEBF, 0xFEC0},  // ض dad
    {0x0637, 0xFEC1, 0xFEC2, 0xFEC3, 0xFEC4},  // ط tah
    {0x0638, 0xFEC5, 0xFEC6, 0xFEC7, 0xFEC8},  // ظ zah
    {0x0639, 0xFEC9, 0xFECA, 0xFECB, 0xFECC},  // ع ain
    {0x063A, 0xFECD, 0xFECE, 0xFECF, 0xFED0},  // غ ghain
    {0x0641, 0xFED1, 0xFED2, 0xFED3, 0xFED4},  // ف feh
    {0x0642, 0xFED5, 0xFED6, 0xFED7, 0xFED8},  // ق qaf
    {0x0643, 0xFED9, 0xFEDA, 0xFEDB, 0xFEDC},  // ك kaf
    {0x0644, 0xFEDD, 0xFEDE, 0xFEDF, 0xFEE0},  // ل lam
    {0x0645, 0xFEE1, 0xFEE2, 0xFEE3, 0xFEE4},  // م meem
    {0x0646, 0xFEE5, 0xFEE6, 0xFEE7, 0xFEE8},  // ن noon
    {0x0647, 0xFEE9, 0xFEEA, 0xFEEB, 0xFEEC},  // ه heh
    {0x0648, 0xFEED, 0xFEEE, 0, 0},     // و waw
    {0x0649, 0xFEEF, 0xFEF0, 0, 0},     // ى alef maksura
    {0x064A, 0xFEF1, 0xFEF2, 0xFEF3, 0xFEF4},  // ي yeh
    {0x0671, 0xFB50, 0xFB51, 0, 0},        // ٱ alef wasla
    {0x0679, 0xFB66, 0xFB67, 0xFB68, 0xFB69},  // ټ tteh
    {0x067A, 0xFB5E, 0xFB5F, 0xFB60, 0xFB61},  // ټ tteheh
    {0x067B, 0xFB52, 0xFB53, 0xFB54, 0xFB55},  // ٻ beeh
    {0x067E, 0xFB56, 0xFB57, 0xFB58, 0xFB59},  // پ peh
    {0x067F, 0xFB62, 0xFB63, 0xFB64, 0xFB65},  // ٹ teheh
    {0x0680, 0xFB5A, 0xFB5B, 0xFB5C, 0xFB5D},  // ٿ beheh
    {0x0683, 0xFB76, 0xFB77, 0xFB78, 0xFB79},  // ڃ nyeh
    {0x0684, 0xFB72, 0xFB73, 0xFB74, 0xFB75},  // ڄ dyeh
    {0x0686, 0xFB7A, 0xFB7B, 0xFB7C, 0xFB7D},  // چ tcheh
    {0x0687, 0xFB7E, 0xFB7F, 0xFB80, 0xFB81},  // ڇ tcheheh
    {0x0688, 0xFB88, 0xFB89, 0, 0},        // ڈ ddal
    {0x068C, 0xFB84, 0xFB85, 0, 0},        // ڌ dahal
    {0x068D, 0xFB82, 0xFB83, 0, 0},        // ڍ ddahal
    {0x068E, 0xFB86, 0xFB87, 0, 0},        // ڎ dul
    {0x0691, 0xFB8C, 0xFB8D, 0, 0},        // ڑ rreh
    {0x0698, 0xFB8A, 0xFB8B, 0, 0},        // ژ jeh
    {0x06A4, 0xFB6A, 0xFB6B, 0xFB6C, 0xFB6D},  // ڤ veh
    {0x06A6, 0xFB6E, 0xFB6F, 0xFB70, 0xFB71},  // ڦ peheh
    {0x06A9, 0xFB8E, 0xFB8F, 0xFB90, 0xFB91},  // ک keheh
    {0x06AD, 0xFBD3, 0xFBD4, 0xFBD5, 0xFBD6},  // ڭ ng
    {0x06AF, 0xFB92, 0xFB93, 0xFB94, 0xFB95},  // گ gaf
    {0x06B1, 0xFB9A, 0xFB9B, 0xFB9C, 0xFB9D},  // ڱ ngoeh
    {0x06B3, 0xFB96, 0xFB97, 0xFB98, 0xFB99},  // ڳ gueh
    {0x06BA, 0xFB9E, 0xFB9F, 0, 0},        // ڹ noon ghunna
    {0x06BB, 0xFBA0, 0xFBA1, 0xFBA2, 0xFBA3},  // ڻ rnoon
    {0x06BE, 0xFBAA, 0xFBAB, 0xFBAC, 0xFBAD},  // ھ heh doachashmee
    {0x06C0, 0xFBA4, 0xFBA5, 0, 0},        // ۀ heh with yeh above
    {0x06C1, 0xFBA6, 0xFBA7, 0xFBA8, 0xFBA9},  // ہ heh goal
    {0x06C5, 0xFBE0, 0xFBE1, 0, 0},        // ڕ kirghiz oe
    {0x06C6, 0xFBD9, 0xFBDA, 0, 0},        // ږ oe
    {0x06C7, 0xFBDD, 0xFBD8, 0, 0},        // ۋ u
    {0x06C8, 0xFBDB, 0xFBDC, 0, 0},        // ڹ yu
    {0x06C9, 0xFBE2, 0xFBE3, 0, 0},        // ڙ kirghiz yu
    {0x06CB, 0xFBDE, 0xFBDF, 0, 0},        // ڤ ve (as in قازاق)
    {0x06CC, 0xFBFC, 0xFBFD, 0xFBFE, 0xFBFF},  // ی farsi yeh
    {0x06D0, 0xFBE4, 0xFBE5, 0xFBE6, 0xFBE7},  // ې e
    {0x06D2, 0xFBB0, 0xFBB1, 0, 0},        // ۓ yeh barree
};

const LetterForms* FindForms(uint32_t codepoint) {
  for (const LetterForms& forms : kLetterForms) {
    if (forms.codepoint == codepoint)
      return &forms;
  }
  return nullptr;
}

bool IsTransparentMark(uint32_t cp) {
  return (cp >= 0x064B && cp <= 0x0652) || cp == 0x0670 || (cp >= 0x06D6 && cp <= 0x06DC) ||
         (cp >= 0x06DF && cp <= 0x06E4) || cp == 0x06E7 || cp == 0x06E8 ||
         (cp >= 0x06EA && cp <= 0x06ED);
}

bool IsArabicScript(uint32_t cp) {
  return (cp >= 0x0600 && cp <= 0x06FF) || (cp >= 0x0750 && cp <= 0x077F) ||
         (cp >= 0x08A0 && cp <= 0x08FF) || (cp >= 0xFB50 && cp <= 0xFDFF) ||
         (cp >= 0xFE70 && cp <= 0xFEFF);
}

// A logical "item": one base codepoint plus any following transparent marks.
struct Item {
  uint32_t base = 0;
  std::vector<uint32_t> marks;
};

// Lam-alef ligatures: second codepoint -> {isolated, final} ligature.
uint32_t LamAlefLigature(uint32_t second, bool joinsPrevious, bool* ok) {
  *ok = true;
  switch (second) {
    case 0x0627: return joinsPrevious ? 0xFEFC : 0xFEFB;  // لا
    case 0x0622: return joinsPrevious ? 0xFEF6 : 0xFEF5;  // لآ
    case 0x0623: return joinsPrevious ? 0xFEF8 : 0xFEF7;  // لأ
    case 0x0625: return joinsPrevious ? 0xFEFA : 0xFEF9;  // لإ
    default: *ok = false; return 0;
  }
}

enum class BidiClass { kRightToLeft, kLeftToRight, kEuropeanNumber, kArabicNumber, kNeutral };

BidiClass Classify(uint32_t cp) {
  if (IsArabicScript(cp) || (cp >= 0x0590 && cp <= 0x05FF)) {
    if (cp >= 0x0660 && cp <= 0x0669)
      return BidiClass::kArabicNumber;
    if (cp >= 0x06F0 && cp <= 0x06F9)
      return BidiClass::kArabicNumber;
    return BidiClass::kRightToLeft;
  }
  if (cp >= '0' && cp <= '9')
    return BidiClass::kEuropeanNumber;
  if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z') || (cp >= 0x00C0 && cp <= 0x02AF) ||
      (cp >= 0x0370 && cp <= 0x04FF) || (cp >= 0x1E00 && cp <= 0x1EFF))
    return BidiClass::kLeftToRight;
  return BidiClass::kNeutral;
}

// Simplified UAX #9 reordering (rules for embedding levels + L2) over an
// already-shaped codepoint sequence, in place.
void ApplyBidiReorder(std::vector<uint32_t>* codepoints) {
  const size_t count = codepoints->size();
  if (count == 0)
    return;

  std::vector<BidiClass> classes(count);
  for (size_t i = 0; i < count; ++i)
    classes[i] = Classify((*codepoints)[i]);

  int baseLevel = 0;
  for (BidiClass cls : classes) {
    if (cls == BidiClass::kRightToLeft) {
      baseLevel = 1;
      break;
    }
    if (cls == BidiClass::kLeftToRight)
      break;
  }

  auto levelFor = [&](BidiClass cls, int resolvedNeutralSide) {
    switch (cls) {
      case BidiClass::kRightToLeft: return 1;
      case BidiClass::kLeftToRight: return baseLevel == 0 ? 0 : 2;
      case BidiClass::kEuropeanNumber: return baseLevel == 0 ? 0 : 2;
      case BidiClass::kArabicNumber: return baseLevel == 0 ? 1 : 2;
      case BidiClass::kNeutral:
        // resolvedNeutralSide: 1 = treat as R, 0 = treat as L.
        return resolvedNeutralSide == 1 ? 1 : (baseLevel == 0 ? 0 : 2);
    }
    return baseLevel;
  };

  // Neutral resolution (simplified N1/N2): a neutral run takes the side of
  // its neighbours when they agree (numbers count as R in an RTL paragraph,
  // as L in an LTR one), otherwise it takes the paragraph side.
  std::vector<int> levels(count, baseLevel);
  for (size_t i = 0; i < count; /* advanced below */) {
    if (classes[i] != BidiClass::kNeutral) {
      levels[i] = levelFor(classes[i], baseLevel);
      ++i;
      continue;
    }
    size_t runEnd = i;
    while (runEnd < count && classes[runEnd] == BidiClass::kNeutral)
      ++runEnd;
    auto sideOf = [&](BidiClass cls) {
      if (cls == BidiClass::kRightToLeft)
        return 1;
      if (cls == BidiClass::kArabicNumber)
        return baseLevel == 1 ? 1 : 1;
      if (cls == BidiClass::kEuropeanNumber)
        return baseLevel == 1 ? 1 : 0;
      return 0;  // LTR or paragraph boundary
    };
    const int before = i > 0 ? sideOf(classes[i - 1]) : baseLevel;
    const int after = runEnd < count ? sideOf(classes[runEnd]) : baseLevel;
    const int side = (before == after) ? before : baseLevel;
    for (size_t k = i; k < runEnd; ++k)
      levels[k] = levelFor(BidiClass::kNeutral, side);
    i = runEnd;
  }

  // Marks keep the level of their base letter so reversal stays local.
  for (size_t i = 0; i < count; ++i) {
    if (IsTransparentMark((*codepoints)[i]) && i > 0)
      levels[i] = levels[i - 1];
  }

  int maxLevel = 0;
  int lowestOdd = count;
  for (int level : levels) {
    maxLevel = std::max(maxLevel, level);
    if (level % 2 == 1)
      lowestOdd = std::min(lowestOdd, level);
  }
  if (lowestOdd == static_cast<int>(count))
    return;  // no RTL runs

  // L2: from the highest level down to the lowest odd level, reverse every
  // maximal contiguous sequence whose levels are at least the current one.
  for (int level = maxLevel; level >= lowestOdd; --level) {
    size_t i = 0;
    while (i < count) {
      if (levels[i] < level) {
        ++i;
        continue;
      }
      size_t runEnd = i;
      while (runEnd < count && levels[runEnd] >= level)
        ++runEnd;
      std::reverse(codepoints->begin() + static_cast<long>(i),
                   codepoints->begin() + static_cast<long>(runEnd));
      std::reverse(levels.begin() + static_cast<long>(i),
                   levels.begin() + static_cast<long>(runEnd));
      i = runEnd;
    }
  }
}

}  // namespace

std::vector<uint32_t> DecodeUtf8(const std::string& utf8Text) {
  std::vector<uint32_t> result;
  result.reserve(utf8Text.size());
  size_t i = 0;
  while (i < utf8Text.size()) {
    const auto byte = static_cast<unsigned char>(utf8Text[i]);
    if (byte < 0x80) {
      result.push_back(byte);
      ++i;
    } else if ((byte & 0xE0) == 0xC0 && i + 1 < utf8Text.size()) {
      result.push_back(((byte & 0x1F) << 6) |
                       (static_cast<unsigned char>(utf8Text[i + 1]) & 0x3F));
      i += 2;
    } else if ((byte & 0xF0) == 0xE0 && i + 2 < utf8Text.size()) {
      result.push_back(((byte & 0x0F) << 12) |
                       ((static_cast<unsigned char>(utf8Text[i + 1]) & 0x3F) << 6) |
                       (static_cast<unsigned char>(utf8Text[i + 2]) & 0x3F));
      i += 3;
    } else if ((byte & 0xF8) == 0xF0 && i + 3 < utf8Text.size()) {
      result.push_back(((byte & 0x07) << 18) |
                       ((static_cast<unsigned char>(utf8Text[i + 1]) & 0x3F) << 12) |
                       ((static_cast<unsigned char>(utf8Text[i + 2]) & 0x3F) << 6) |
                       (static_cast<unsigned char>(utf8Text[i + 3]) & 0x3F));
      i += 4;
    } else {
      result.push_back(byte);  // invalid byte: pass through as its own value
      ++i;
    }
  }
  return result;
}

std::string EncodeUtf8(const std::vector<uint32_t>& codepoints) {
  std::string result;
  result.reserve(codepoints.size() * 2);
  for (uint32_t cp : codepoints) {
    if (cp < 0x80) {
      result += static_cast<char>(cp);
    } else if (cp < 0x800) {
      result += static_cast<char>(0xC0 | (cp >> 6));
      result += static_cast<char>(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
      result += static_cast<char>(0xE0 | (cp >> 12));
      result += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
      result += static_cast<char>(0x80 | (cp & 0x3F));
    } else {
      result += static_cast<char>(0xF0 | (cp >> 18));
      result += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
      result += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
      result += static_cast<char>(0x80 | (cp & 0x3F));
    }
  }
  return result;
}

bool ContainsArabicText(const std::string& utf8Text) {
  for (uint32_t cp : DecodeUtf8(utf8Text)) {
    if ((cp >= 0x0600 && cp <= 0x06FF) || (cp >= 0x0750 && cp <= 0x077F) ||
        (cp >= 0x08A0 && cp <= 0x08FF) || (cp >= 0xFB50 && cp <= 0xFDFF) ||
        (cp >= 0xFE70 && cp <= 0xFEFF))
      return true;
  }
  return false;
}

std::string ShapeArabicForDisplay(const std::string& logicalUtf8) {
  if (!ContainsArabicText(logicalUtf8))
    return logicalUtf8;

  const std::vector<uint32_t> logical = DecodeUtf8(logicalUtf8);

  // Group marks onto their base letter.
  std::vector<Item> items;
  for (uint32_t cp : logical) {
    if (IsTransparentMark(cp) && !items.empty()) {
      items.back().marks.push_back(cp);
    } else {
      items.push_back(Item{cp, {}});
    }
  }

  auto joinsForward = [&](const Item& item) {
    const LetterForms* forms = FindForms(item.base);
    return forms != nullptr && forms->initialForm != 0;
  };
  auto joinsBackward = [&](const Item& item) {
    const LetterForms* forms = FindForms(item.base);
    return forms != nullptr && forms->finalForm != 0;
  };

  // Merge lam-alef ligatures, then pick presentation forms.
  std::vector<uint32_t> shaped;
  shaped.reserve(items.size());
  for (size_t i = 0; i < items.size(); ++i) {
    const Item& item = items[i];
    const LetterForms* forms = FindForms(item.base);
    if (forms == nullptr) {
      shaped.push_back(item.base);
      shaped.insert(shaped.end(), item.marks.begin(), item.marks.end());
      continue;
    }

    const bool joinsPrevious =
        i > 0 && joinsForward(items[i - 1]) && joinsBackward(item);
    bool joinsNext = false;
    if (i + 1 < items.size()) {
      joinsNext = joinsForward(item) && joinsBackward(items[i + 1]);
      if (joinsNext && item.base == 0x0644) {
        bool ok = false;
        const uint32_t ligature =
            LamAlefLigature(items[i + 1].base, joinsPrevious, &ok);
        if (ok) {
          shaped.push_back(ligature);
          shaped.insert(shaped.end(), item.marks.begin(), item.marks.end());
          shaped.insert(shaped.end(), items[i + 1].marks.begin(),
                        items[i + 1].marks.end());
          ++i;  // the alef is consumed by the ligature
          continue;
        }
        // Not an alef: the lam still joins the next letter normally.
      }
    }

    uint32_t glyph = forms->isolated;
    if (joinsPrevious && joinsNext && forms->medialForm != 0)
      glyph = forms->medialForm;
    else if (joinsPrevious && forms->finalForm != 0)
      glyph = forms->finalForm;
    else if (joinsNext && forms->initialForm != 0)
      glyph = forms->initialForm;
    shaped.push_back(glyph);
    shaped.insert(shaped.end(), item.marks.begin(), item.marks.end());
  }

  ApplyBidiReorder(&shaped);
  return EncodeUtf8(shaped);
}

std::string PrepareTextForDisplay(const std::string& logicalUtf8) {
  if (!Localization::GetInstance().IsRTL())
    return logicalUtf8;
  return ShapeArabicForDisplay(logicalUtf8);
}

}  // namespace blunted
