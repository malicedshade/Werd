/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};

// GUESS TESTS

TEST(WerdTest, smoke_test) {
  Werd game("Secret");
  ASSERT_EQ( true, game.guess("Secret") );
}

TEST(WerdTest, empty_test) {
  Werd game("");
  ASSERT_EQ( true, game.guess("") );
}

TEST(WerdTest, empty_wrong_test) {
  Werd game("");
  ASSERT_EQ( false, game.guess("a") );
}

TEST(WerdTest, close_wrong_guess) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("Tecret") );
}

TEST(WerdTest, lowercase_sensitive) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("secret") );
}

TEST(WerdTest, uppercase_sensitive) {
  Werd game("Secret");
  ASSERT_EQ( false, game.guess("SECRET") );
}

TEST(WerdTest, no_try) {
  Werd game("Secret");
  ASSERT_EQ( 0,  game.guesses());
}

TEST(WerdTest, bad_first_try) {
  Werd game("Secret");
  game.guess("TEST");
  ASSERT_EQ( 1,  game.guesses());
}

TEST(WerdTest, first_try) {
  Werd game("Secret");
  game.guess("Secret");
  ASSERT_EQ( 1,  game.guesses());
}

TEST(WerdTest, limit_tries) {
  Werd game("Secret");
  game.guess("1");
  game.guess("2");
  game.guess("3");
  game.guess("4");
  game.guess("5");
  game.guess("6");
  ASSERT_EQ( 6,  game.guesses());
}

TEST(WerdTest, overlimit_tries) {
  Werd game("Secret");
  game.guess("1");
  game.guess("2");
  game.guess("3");
  game.guess("4");
  game.guess("5");
  game.guess("6");
  game.guess("7");
  game.guess("8");
  game.guess("9");
  game.guess("10");
  ASSERT_EQ( 6,  game.guesses());
}

TEST(WerdTest, len_match_limit_tries) {
  Werd game("Secret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  ASSERT_EQ( 6,  game.guesses());
}

TEST(WerdTest, len_match_limit_overtries) {
  Werd game("Secret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  game.guess("Tecret");
  ASSERT_EQ( 6,  game.guesses());
}

// DISTANCE TESTS

TEST(WerdTest, empty_distance) {
  Werd game("");

  ASSERT_EQ( 0,  game.distance("Secret"));
}

TEST(WerdTest, empty_correct_distance) {
  Werd game("");

  ASSERT_EQ( 0,  game.distance(""));
}

TEST(WerdTest, correct_distance) {
  Werd game("Secret");

  ASSERT_EQ( 0,  game.distance("Secret"));
}

TEST(WerdTest, single_distance) {
  Werd game("Secret");

  ASSERT_EQ( 1,  game.distance("Tecret"));
}

TEST(WerdTest, single_distance_lc) {
  Werd game("Secret");

  ASSERT_EQ( 1,  game.distance("tecret"));
}

TEST(WerdTest, single_distance_up) {
  Werd game("Secret");

  ASSERT_EQ( 1,  game.distance("SEcret"));
}

TEST(WerdTest, bad_len_distance_lt) {
  Werd game("Secret");

  ASSERT_EQ( 6,  game.distance("a"));
}

TEST(WerdTest, bad_len_distance_gt) {
  Werd game("Secret");

  ASSERT_EQ( 6,  game.distance("aaaaaaaaaa"));
}

TEST(WerdTest, bad_len_distance_eq) {
  Werd game("Secret");

  ASSERT_EQ( 6,  game.distance("123456"));
}
