#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "include/lyrics.h"

using namespace std;
using namespace testing;

TEST(FakeTest, PleaseDeleteOnceYouWriteSome) {
  // If no tests exist, GoogleTest fails to compile with a fairly confusing
  // message. We have this empty test that does nothing to allow an empty
  // autograder submission to compile and regularly fail. Once you write your
  // own tests for the project, you can delete this one.
  EXPECT_THAT(1, Eq(1));
}

TEST(CleanToken, numbersAndalpha) {
  string input = "He=G00d";

  EXPECT_THAT(cleanToken(input), "he=g00d");
}

TEST(CleanToken, trailingPunctFrontEnd) {
  string input = ".....ifyouSAYSO,,,,,";

  EXPECT_THAT(cleanToken(input), "ifyousayso");
}

TEST(CleanToken, trailingPunctStart) {
  string input = ".....okay...here,it,goes";

  EXPECT_THAT(cleanToken(input), "okay...here,it,goes");
}

TEST(CleanToken, trailingPunctEnd) {
  string input = "I...well...think....um.....";

  EXPECT_THAT(cleanToken(input), "i...well...think....um");
}

/////////////////gatherTokens Tests///////////////////

TEST(GatherTokens, leadingSpace) {
  string input = "          indents Begin Paragraphs";
  set<string> expected = {"indents", "begin", "paragraphs"};

  EXPECT_THAT(gatherTokens(input), ContainerEq(expected));
}

TEST(GatherTokens, trailingSpace) {
  string input = "so much -so little equals=   so       so         ";
  set<string> expected = {"so", "much", "little", "equals"};

  EXPECT_THAT(gatherTokens(input), ContainerEq(expected));
}

TEST(GatherTokens, spacesBetween) {
  string input =
      "if that     double or      nothing. divide simply    DIVIDE   ";
  set<string> expected = {"if",      "that",   "double", "or",
                          "nothing", "simply", "divide"};

  EXPECT_THAT(gatherTokens(input), ContainerEq(expected));
}

/////////////////buildIndices Tests///////////////////

TEST(BuildIndices, noFileFound) {
  string filename = "afterThreeDays.txt";
  map<string, set<string>> studentInvertedIndex;
  map<string, string> studentArtistIndex;

  map<string, set<string>> expectedInvertedIndex = {};
  map<string, string> expectedArtistIndex = {};

  int studentNumProcesed =
      buildIndices(filename, studentInvertedIndex, studentArtistIndex);

  string invertedIndexTestFeedback =
      "buildIndex(\"" + filename + "\", ...) inverted index incorrect\n";
  EXPECT_THAT(studentInvertedIndex, ContainerEq(expectedInvertedIndex))
      << invertedIndexTestFeedback;

  string artistIndexTestFeedback =
      "buildIndices(\"" + filename + "\", ...) artist index incorrect\n";
  EXPECT_THAT(studentArtistIndex, ContainerEq(expectedArtistIndex))
      << artistIndexTestFeedback;

  string retTestFeedback =
      "buildIndex(\"" + filename + "\", ...) return value incorrect\n";
  EXPECT_THAT(studentNumProcesed, Eq(0)) << retTestFeedback;
}

TEST(BuildIndices, tinyText) {
  string filename = "data/tiny.txt";
  map<string, set<string>> expectedInvertedIndex = {
      {"jingle", {"Jingle bells"}},
      {"the", {"Jingle bells", "Carol of the bells"}},
      {"bells", {"Jingle bells", "Brother John", "Carol of the bells"}},
      {"way", {"Jingle bells"}},
      {"all", {"Jingle bells", "Brother John"}},
      {"are", {"Brother John"}},
      {"you", {"Brother John", "Baa baa Black Sheep"}},
      {"sleeping", {"Brother John"}},
      {"morning", {"Brother John"}},
      {"ringing", {"Brother John"}},
      {"have", {"Baa baa Black Sheep"}},
      {"any", {"Baa baa Black Sheep"}},
      {"wool", {"Baa baa Black Sheep"}},
      {"yes", {"Baa baa Black Sheep"}},
      {"sir", {"Baa baa Black Sheep"}},
      {"three", {"Baa baa Black Sheep"}},
      {"bags", {"Baa baa Black Sheep"}},
      {"full", {"Baa baa Black Sheep"}},
      {"hark", {"Carol of the bells"}},
      {"how", {"Carol of the bells"}},
      {"sweet", {"Carol of the bells"}},
      {"silver", {"Carol of the bells"}}

  };

  map<string, string> expectedArtistIndex = {
      {"Jingle bells", "James Pierpont"},
      {"Brother John", "Unknown"},
      {"Baa baa Black Sheep", "Unknown"},
      {"Carol of the bells", "Mykola Leontovych"}};

  map<string, set<string>> studentInvertedIndex;
  map<string, string> studentArtistIndex;
  int studentNumProcesed =
      buildIndices(filename, studentInvertedIndex, studentArtistIndex);

  string invertedIndexTestFeedback =
      "buildIndex(\"" + filename + "\", ...) inverted index incorrect\n";
  EXPECT_THAT(studentInvertedIndex, ContainerEq(expectedInvertedIndex))
      << invertedIndexTestFeedback;

  string artistIndexTestFeedback =
      "buildIndices(\"" + filename + "\", ...) artist index incorrect\n";
  EXPECT_THAT(studentArtistIndex, ContainerEq(expectedArtistIndex))
      << artistIndexTestFeedback;

  string retTestFeedback =
      "buildIndex(\"" + filename + "\", ...) return value incorrect\n";
  EXPECT_THAT(studentNumProcesed, Eq(4)) << retTestFeedback;
}

////////find matches query theheheheh////////////
map<string, set<string>> INDEX = {
    {"hot", {"Cocoa", "Topic"}},
    {"beach", {"Michigan", "Movie", "Ball"}},
    {"swimsuits", {"Clothing"}},
    {"together", {"School", "Movie"}},
    {"old", {"Topic", "Clothing", "Young"}},
    {"family", {"Topic", "Movie", "Function", "Night"}},
    {"friends", {"Forever", "Hangout"}},
    {"lunch", {"Time", "Table", "Menu"}},
    {"surfboard", {"Lessons"}},
    {"tan", {"Time", "Young", "Bed"}},
};

TEST(FindQueryMatches, notFoundQueries) {
  set<string> expected;

  expected = {"Forever", "Hangout"};
  EXPECT_THAT(findQueryMatches(INDEX, "cold +lunch friends"),
              ContainerEq(expected));

  expected = {"Clothing"};
  EXPECT_THAT(findQueryMatches(INDEX, "swimsuits +blue -beach"), ContainerEq(expected));

  expected = {"Bed", "Movie", "School", "Time", "Young" };
  EXPECT_THAT(findQueryMatches(INDEX, "together -blanket tan"), ContainerEq(expected));

  expected = {"Clothing", "Young"};
  EXPECT_THAT(findQueryMatches(INDEX, "old house -family"),
              ContainerEq(expected));
}