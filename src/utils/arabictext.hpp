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

#ifndef _HPP_UTILS_ARABICTEXT
#define _HPP_UTILS_ARABICTEXT

#include <cstdint>
#include <string>
#include <vector>

// Arabic shaping + bidirectional reordering for SDL_ttf.
//
// SDL_ttf (FreeType) performs NO complex text layout: Arabic letters are
// always drawn in their isolated form, left-to-right, disconnected. This
// module converts a logical-order UTF-8 string into the visual-order string
// of Arabic Presentation Forms that SDL_ttf must render to display correct
// Arabic:
//   1. letters are replaced by their initial/medial/final/isolated glyphs
//      according to how they join their neighbours (lam-alef ligatures are
//      combined);
//   2. the shaped run is reordered with a simplified UAX #9 bidi pass so
//      Arabic reads right-to-left while embedded Latin/numbers stay intact.
//
// Known limitations (MVP): diacritics (tashkeel) are passed through after
// their base letter and may not overlay perfectly after reordering; the
// bidi pass is a subset of UAX #9 (no explicit embedding controls, no
// bracket pairing). Strings without Arabic codepoints are returned
// unchanged.

namespace blunted {

// True when the UTF-8 text contains at least one Arabic-script codepoint.
bool ContainsArabicText(const std::string& utf8Text);

// Decode UTF-8 into codepoints. Invalid bytes decode as their own value.
std::vector<uint32_t> DecodeUtf8(const std::string& utf8Text);

// Encode codepoints back to UTF-8.
std::string EncodeUtf8(const std::vector<uint32_t>& codepoints);

// Pure shaping+bidi conversion (no locale state). Returns the input
// unchanged when it contains no Arabic-script codepoint.
std::string ShapeArabicForDisplay(const std::string& logicalUtf8);

// Shaping+bidi conversion gated on the active locale: returns the input
// unchanged unless the current language is right-to-left. Builders of UI
// text should call this just before handing a string to SDL_ttf.
std::string PrepareTextForDisplay(const std::string& logicalUtf8);

}  // namespace blunted

#endif  // _HPP_UTILS_ARABICTEXT
