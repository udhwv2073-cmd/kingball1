// Arabic shaping + bidi tests. Inputs/expectations are built from
// codepoints (not literal Arabic in the source) so the file is encoding
// proof on every compiler. Expected orders were verified against the
// Unicode presentation-form tables and the UAX #9 L2 rule by hand.

#include <initializer_list>
#include <vector>

#include <gtest/gtest.h>

#include "utils/arabictext.hpp"
#include "utils/localization.hpp"

namespace {

std::string Cps(std::initializer_list<uint32_t> codepoints) {
  return blunted::EncodeUtf8(
      std::vector<uint32_t>(codepoints.begin(), codepoints.end()));
}

std::vector<uint32_t> ShapedCps(const std::string& logical) {
  return blunted::DecodeUtf8(blunted::ShapeArabicForDisplay(logical));
}

}  // namespace

TEST(ArabicTextTest, ContainsArabic) {
  EXPECT_TRUE(blunted::ContainsArabicText(Cps({0x0645, 0x0635, 0x0631})));  // مصر
  EXPECT_FALSE(blunted::ContainsArabicText("Egypt"));
  EXPECT_FALSE(blunted::ContainsArabicText(""));
}

TEST(ArabicTextTest, NonArabicTextUnchanged) {
  EXPECT_EQ(blunted::ShapeArabicForDisplay("ABC 123"), "ABC 123");
  EXPECT_EQ(blunted::ShapeArabicForDisplay(""), "");
}

TEST(ArabicTextTest, BehAlefBehJoinsAndReverses) {
  // باب: initial beh, final alef, isolated beh (alef never joins forwards);
  // visual order is the reverse of the logical shaped sequence.
  const std::vector<uint32_t> expected = {0xFE8F, 0xFE8E, 0xFE91};
  EXPECT_EQ(ShapedCps(Cps({0x0628, 0x0627, 0x0628})), expected);
}

TEST(ArabicTextTest, LamAlefLigature) {
  // لا is a single glyph.
  EXPECT_EQ(ShapedCps(Cps({0x0644, 0x0627})), std::vector<uint32_t>({0xFEFB}));
  // السلام: alef isolated (never joins forwards), lam initial (joins the
  // following seen), seen medial, lam-alef final ligature, meem isolated.
  const std::vector<uint32_t> expected = {0xFEE1, 0xFEFC, 0xFEB4, 0xFEDF, 0xFE8D};
  EXPECT_EQ(ShapedCps(Cps({0x0627, 0x0644, 0x0633, 0x0644, 0x0627, 0x0645})), expected);
}

TEST(ArabicTextTest, NumbersStayLeftToRightInRtlText) {
  // "123cba" style: digits logical 1,2,3 at the end of an RTL sentence must
  // appear on the left in 1,2,3 order.
  const std::string logical = Cps({0x0627, 0x0644, 0x0633, 0x0644, 0x0627, 0x0645, 0x0020,
                                   0x0031, 0x0032, 0x0033});  // السلام 123
  const std::vector<uint32_t> shaped = ShapedCps(logical);
  ASSERT_GE(shaped.size(), 4u);
  EXPECT_EQ(shaped[0], 0x0031u);
  EXPECT_EQ(shaped[1], 0x0032u);
  EXPECT_EQ(shaped[2], 0x0033u);
  EXPECT_EQ(shaped[3], 0x0020u);
}

TEST(ArabicTextTest, GatedByActiveLocale) {
  const std::string arabic = Cps({0x0628, 0x0627, 0x0628});
  ASSERT_TRUE(Localization::GetInstance().Load("en"));
  EXPECT_EQ(blunted::PrepareTextForDisplay(arabic), arabic);

  ASSERT_TRUE(Localization::GetInstance().Load("ar"));
  EXPECT_TRUE(Localization::GetInstance().IsRTL());
  EXPECT_EQ(blunted::DecodeUtf8(blunted::PrepareTextForDisplay(arabic)),
            std::vector<uint32_t>({0xFE8F, 0xFE8E, 0xFE91}));
  // Latin without Arabic passes through even in the Arabic locale.
  EXPECT_EQ(blunted::PrepareTextForDisplay("Team"), "Team");
}

TEST(ArabicTextTest, RtlLanguageRegistry) {
  EXPECT_TRUE(Localization::IsLanguageRTL("ar"));
  EXPECT_TRUE(Localization::IsLanguageRTL("fa"));
  EXPECT_FALSE(Localization::IsLanguageRTL("en"));
  EXPECT_FALSE(Localization::IsLanguageRTL("es"));
  // Display name must be the Arabic word itself (alef lam ain reh beh yeh
  // teh-marbuta), independent of source-file encoding.
  EXPECT_EQ(Localization::GetLanguageDisplayName("ar"),
            Cps({0x0627, 0x0644, 0x0639, 0x0631, 0x0628, 0x064A, 0x0629}));
}
