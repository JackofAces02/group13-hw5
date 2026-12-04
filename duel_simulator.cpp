#include <iostream>
#include <cassert>

using namespace std;

// --------- //
// CONSTANTS //
// --------- //

const int Total_duels = 10000;
const int Aaron_hit_percentage = 33;
const int Bob_hit_percentage = 50;
const int Charlie_hit_percentage = 100;

// ------------------ //
// Contract by Design //
// ------------------ //

// Contract: at_least_two_alive //
// @pre: A_alive, B_alive, and C_alive are valid booleans
// @post: Return true if at least 2 of the 3 are alive

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

// Contract: Aaron_shoots_1 (Strategy 1)
// @pre: A_alive is true; and at least one of B_alive and C_alive is true
// @post: If Charlie is alive, Aaron shoots at Charlie; else if Bob is alive, Aaron shoots at Bob. Target becomes false on a hit; no dead target is revived.

void Aaron_shoots_1(bool B_alive, bool C_alive);

// Contract: Bob_shoots
// @pre: B_alive is true; and at least one of A_alive and C_alive is true
// @post: If Charlie is alive, Bob shoots at Charlie; else if Aaron is alive, Bob shoots at Aaron. Target becomes false on a hit; no dead target is revived.

void Bob_shoots(bool A_alive, bool C_alive);

// Contract: Charlie_shoots (Shoot at most accurate living shooter)
// @pre  C_alive is true; at least one of A_alive or B_alive is true.
// @post If Bob is alive, Charlie shoots at Bob; else if Aaron is alive, Charlie shoots at Aaron. Target becomes false on a hit; no dead target is revived.

void Charlie_shoots(bool A_alive, bool B_alive);

// Contract: Aaron_shoots_2 (Strategy 2)
// @pre: A_alive is true; at least one of B_alive or C_alive is true.
// @post: If both B_alive and C_alive are true, intentionally misses (neither changes). Otherwise shoots at Charlie if alive, else Bob if alive. No dead target is revived.

void Aaron_shoots_2(bool B_alive, bool C_alive);

// Contract: roll_hit //
// @pre: 0 <= hit_percentage <= 100
// @post: Returns true with probability hit_chance_pct / 100.

bool roll_hit(int hit_chance_percentage);

// Contract: simulate_duel //
// @pre: use_strategy_2 is a valid boolean; Total_duels > 0.
// @post: Simulates one duel in order until one survivor remains. Returns 1 if Aaron wins, 2 if Bob wins, 3 if Charlie wins.
// @inv  At least one contestant remains alive at termination.

int simulate_duel(bool use_strategy_2);

// Contract: run_strategy_simulation //
// @pre: num_duels > 0; use_strategy_2 is a valid boolean //
// @post: Runs num_duels duels, counts wins for Aaron, Bob, and Charlie, and prints results. Sets aaron_wins to Aaron's total wins.
// @inv  aaron_wins + bob_wins + charlie_wins == num_duels.

void run_strategy_simulation(int num_duels, bool use_strategy_2, int aaron_wins);

// -------------- //
// 5 Test Drivers //
// -------------- //

void test_at_least_two_alive(void);
void test_Aaron_shoots1(void);
void test_Bob_shoots(void);
void test_Charlie_shoots(void);
void test_Aaron_shoots2(void);

// ------ //
// main() //
// ------ //

int main() {
  assert(Total_duels > 0);
  assert(Aaron_hit_percentage >= 0 && Aaron_hit_percentage <= 100);
  assert(Bob_hit_percentage >= 0 && Bob_hit_percentage <= 100);
  assert(Charlie_hit_percentage >= 0 && Charlie_hit_percentage <= 100);

  cout << "*** Welcome to Group 13's Duel Simulator ***" << endl;

  test_at_least_two_alive();
  test_Aaron_shoots1();
  test_Bob_shoots();
  test_Charlie_shoots();
  test_Aaron_shoots2();

  int strategy1_wins = 0;
  int strategy2_wins = 0;
}
