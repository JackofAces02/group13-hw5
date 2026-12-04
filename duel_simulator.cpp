#include <iostream>
#include <cassert>
#include <iomanip>

using namespace std;

// --------- //
// CONSTANTS //
// --------- //

const int total_duels = 10000;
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

void Aaron_shoots_1(bool& B_alive, bool& C_alive);

// Contract: Bob_shoots
// @pre: B_alive is true; and at least one of A_alive and C_alive is true
// @post: If Charlie is alive, Bob shoots at Charlie; else if Aaron is alive, Bob shoots at Aaron. Target becomes false on a hit; no dead target is revived.

void Bob_shoots(bool& A_alive, bool& C_alive);

// Contract: Charlie_shoots (Shoot at most accurate living shooter)
// @pre  C_alive is true; at least one of A_alive or B_alive is true.
// @post If Bob is alive, Charlie shoots at Bob; else if Aaron is alive, Charlie shoots at Aaron. Target becomes false on a hit; no dead target is revived.

void Charlie_shoots(bool& A_alive, bool& B_alive);

// Contract: Aaron_shoots_2 (Strategy 2)
// @pre: A_alive is true; at least one of B_alive or C_alive is true.
// @post: If both B_alive and C_alive are true, intentionally misses (neither changes). Otherwise shoots at Charlie if alive, else Bob if alive. No dead target is revived.

void Aaron_shoots_2(bool& B_alive, bool& C_alive);

// Contract: roll_hit //
// @pre: 0 <= hit_percentage <= 100
// @post: Returns true with probability hit_chance_pct / 100.

bool roll_hit(int hit_chance_percentage);

// Contract: simulate_duel //
// @pre: use_strategy_2 is a valid boolean; total_duels > 0.
// @post: Simulates one duel in order until one survivor remains. Returns 1 if Aaron wins, 2 if Bob wins, 3 if Charlie wins.
// @inv  At least one contestant remains alive at termination.

int simulate_duel(bool use_strategy_2);

// Contract: run_strategy_simulation //
// @pre: num_duels > 0; use_strategy_2 is a valid boolean //
// @post: Runs num_duels duels, counts wins for Aaron, Bob, and Charlie, and prints results. Sets aaron_wins to Aaron's total wins.
// @inv  aaron_wins + bob_wins + charlie_wins == num_duels.

void run_strategy_simulation(int num_duels, bool use_strategy_2, int& aaron_wins);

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
  assert(total_duels > 0);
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

  cout << "Starting Strategy 1 simulation (" << total_duels << " runs)...\n";
  run_strategy_simulation(total_duels, false, strategy1_wins);

  cout << "Starting Strategy 2 simulation (" << total_duels << " runs)...\n";
  run_strategy_simulation(total_duels, true, strategy2_wins);
  
  cout << "Strategy Comparison for Aaron:\n";
  if (strategy2_wins > strategy1_wins) {
      cout << "Strategy 2 is better than Strategy 1.\n";
  } else if (strategy1_wins > strategy2_wins) {
      cout << "Strategy 1 is better than Strategy 2.\n";
  } else {
      cout << "Strategy 1 and Strategy 2 perform equally.\n";
  }

  return 0;
}

// ----------------------------- //
// Core Function Implementations //
// ----------------------------- //

bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
    int alive_count = (A_alive ? 1 : 0) + (B_alive ? 1 : 0) + (C_alive ? 1 : 0);
    bool result = (alive_count >= 2);

    // Postcondition check
    assert(result == (alive_count >= 2));
    return result;
}

void Aaron_shoots1(bool& B_alive, bool& C_alive) {
    // Precondition: at least one target is alive
    assert(B_alive || C_alive);

    bool prev_B = B_alive;
    bool prev_C = C_alive;

    if (C_alive) {
        cout << "\t\tAaron is shooting at Charlie\n";
        if (roll_hit(Aaron_hit_percentage)) {
            C_alive = false;
            cout << "\t\tCharlie is dead.\n";
        } else {
            cout << "\t\tAaron misses.\n";
        }
    } else {
        cout << "\t\tAaron is shooting at Bob\n";
        if (roll_hit(Aaron_hit_percentage)) {
            B_alive = false;
            cout << "\t\tBob is dead.\n";
        } else {
            cout << "\t\tAaron misses.\n";
        }
    }

    // Postcondition / Invariant: dead targets stay dead; at most one hit
    assert(B_alive <= prev_B);
    assert(C_alive <= prev_C);
}

void Bob_shoots(bool& A_alive, bool& C_alive) {
    // Precondition: at least one target is alive
    assert(A_alive || C_alive);

    bool prev_A = A_alive;
    bool prev_C = C_alive;

    if (C_alive) {
        cout << "\t\tBob is shooting at Charlie\n";
        if (roll_hit(Bob_hit_percentage)) {
            C_alive = false;
            cout << "\t\tCharlie is dead.\n";
        } else {
            cout << "\t\tBob misses.\n";
        }
    } else {
        cout << "\t\tBob is shooting at Aaron\n";
        if (roll_hit(Bob_hit_percentage)) {
            A_alive = false;
            cout << "\t\tAaron is dead.\n";
        } else {
            cout << "\t\tBob misses.\n";
        }
    }

    // Postcondition / Invariant
    assert(A_alive <= prev_A);
    assert(C_alive <= prev_C);
}

void Charlie_shoots(bool& A_alive, bool& B_alive) {
    // Precondition: at least one target is alive
    assert(A_alive || B_alive);

    bool prev_A = A_alive;
    bool prev_B = B_alive;

    if (B_alive) {
        cout << "\t\tCharlie is shooting at Bob\n";
        if (roll_hit(Charlie_hit_percentage)) {
            B_alive = false;
            cout << "\t\tBob is dead.\n";
        } else {
            cout << "\t\tCharlie misses.\n";
        }
    } else {
        cout << "\t\tCharlie is shooting at Aaron\n";
        if (roll_hit(Charlie_hit_percentage)) {
            A_alive = false;
            cout << "\t\tAaron is dead.\n";
        } else {
            cout << "\t\tCharlie misses.\n";
        }
    }

    // Postcondition / Invariant
    assert(A_alive <= prev_A);
    assert(B_alive <= prev_B);
}

void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    // Precondition: at least one target is alive
    assert(B_alive || C_alive);

    bool prev_B = B_alive;
    bool prev_C = C_alive;

    // Strategy 2: intentionally miss when both Bob and Charlie are alive
    if (B_alive && C_alive) {
        cout << "\t\tAaron intentionally misses his first shot\n";
        cout << "\t\tBoth Bob and Charlie are alive.\n";
    } else if (C_alive) {
        cout << "\t\tAaron is shooting at Charlie\n";
        if (roll_hit(Aaron_hit_percentage)) {
            C_alive = false;
            cout << "\t\tCharlie is dead.\n";
        } else {
            cout << "\t\tAaron misses.\n";
        }
    } else {
        cout << "\t\tAaron is shooting at Bob\n";
        if (roll_hit(Aaron_hit_percentage)) {
            B_alive = false;
            cout << "\t\tBob is dead.\n";
        } else {
            cout << "\t\tAaron misses.\n";
        }
    }

    // Postcondition / Invariant
    assert(B_alive <= prev_B);
    assert(C_alive <= prev_C);
}

// ------------------ //
// Simulation Helpers //
// ------------------ //
bool roll_hit(int hit_chance_pct) {
    assert(hit_chance_pct >= 0 && hit_chance_pct <= 100);
    int roll = rand() % 100;
    return (roll < hit_chance_pct);
}

int simulate_duel(bool use_strategy_2) {
    bool a_alive = true;
    bool b_alive = true;
    bool c_alive = true;

    while (at_least_two_alive(a_alive, b_alive, c_alive)) {
        if (a_alive && at_least_two_alive(a_alive, b_alive, c_alive)) {
            if (use_strategy_2) {
                Aaron_shoots2(b_alive, c_alive);
            } else {
                Aaron_shoots1(b_alive, c_alive);
            }
        }
        if (b_alive && at_least_two_alive(a_alive, b_alive, c_alive)) {
            Bob_shoots(a_alive, c_alive);
        }
        if (c_alive && at_least_two_alive(a_alive, b_alive, c_alive)) {
            Charlie_shoots(a_alive, b_alive);
        }
    }

    // Invariant postcondition: exactly one winner remains
    int alive_total = (a_alive ? 1 : 0) + (b_alive ? 1 : 0) + (c_alive ? 1 : 0);
    assert(alive_total == 1);

    if (a_alive) return 1;
    if (b_alive) return 2;
    return 3;
}

void run_strategy_simulation(int num_duels, bool use_strategy_2, int& aaron_wins) {
    assert(num_duels > 0);

    aaron_wins = 0;
    int bob_wins = 0;
    int charlie_wins = 0;

    // Mute shot-by-shot cout output during the 10,000-duel loop
    cout.setstate(ios_base::failbit);

    for (int i = 0; i < num_duels; ++i) {
        int winner = simulate_duel(use_strategy_2);
        if (winner == 1) {
            ++aaron_wins;
        } else if (winner == 2) {
            ++bob_wins;
        } else if (winner == 3) {
            ++charlie_wins;
        } else {
            cout.clear();
            assert(false && "Invalid duel winner code");
        }
    }

    // Restore cout before printing the final summary
    cout.clear();

    // Contract invariant: every duel has a single winner
    assert(aaron_wins + bob_wins + charlie_wins == num_duels);

    double aaron_pct = (static_cast<double>(aaron_wins) / num_duels) * 100.0;
    double bob_pct = (static_cast<double>(bob_wins) / num_duels) * 100.0;
    double charlie_pct = (static_cast<double>(charlie_wins) / num_duels) * 100.0;

    cout << fixed << setprecision(2);
    cout << "Aaron won " << aaron_wins << "/" << num_duels
         << " duels or " << aaron_pct << "%\n";
    cout << "Bob won " << bob_wins << "/" << num_duels
         << " duels or " << bob_pct << "%\n";
    cout << "Charlie won " << charlie_wins << "/" << num_duels
         << " duels or " << charlie_pct << "%\n\n";
}

// ---------------------- //
// Five Unit Test Drivers //
// ---------------------- //
void test_at_least_two_alive(void) {
    cout << "Unit Testing 1: Function at_least_two_alive()\n";

    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(true, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(true == at_least_two_alive(false, true, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(true == at_least_two_alive(true, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(true == at_least_two_alive(true, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(false == at_least_two_alive(false, false, true));
    cout << "\tCase passed ...\n";

    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(false == at_least_two_alive(false, true, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(true, false, false));
    cout << "\tCase passed ...\n";

    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(false == at_least_two_alive(false, false, false));
    cout << "\tCase passed ...\n\n";
}

void test_Aaron_shoots1(void) {
    cout << "Unit Testing 2: Function Aaron_shoots1(Bob_alive, Charlie_alive)\n";

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    bool b_alive = true;
    bool c_alive = true;
    Aaron_shoots1(b_alive, c_alive);
    assert(b_alive == true); // Aaron targets Charlie first
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    b_alive = false;
    c_alive = true;
    Aaron_shoots1(b_alive, c_alive);
    assert(b_alive == false);
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    b_alive = true;
    c_alive = false;
    Aaron_shoots1(b_alive, c_alive);
    assert(c_alive == false);
    cout << "\tCase passed ...\n\n";
}

void test_Bob_shoots(void) {
    cout << "Unit Testing 3: Function Bob_shoots(Aaron_alive, Charlie_alive)\n";

    cout << "\tCase 1: Aaron alive, Charlie alive\n";
    bool a_alive = true;
    bool c_alive = true;
    Bob_shoots(a_alive, c_alive);
    assert(a_alive == true); // Bob targets Charlie first
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Charlie alive\n";
    a_alive = false;
    c_alive = true;
    Bob_shoots(a_alive, c_alive);
    assert(a_alive == false);
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Charlie dead\n";
    a_alive = true;
    c_alive = false;
    Bob_shoots(a_alive, c_alive);
    assert(c_alive == false);
    cout << "\tCase passed ...\n\n";
}

void test_Charlie_shoots(void) {
    cout << "Unit Testing 4: Function Charlie_shoots(Aaron_alive, Bob_alive)\n";

    cout << "\tCase 1: Aaron alive, Bob alive\n";
    bool a_alive = true;
    bool b_alive = true;
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive == true && b_alive == false); // Charlie never misses; hits Bob first
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive\n";
    a_alive = false;
    b_alive = true;
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive == false && b_alive == false);
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead\n";
    a_alive = true;
    b_alive = false;
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive == false && b_alive == false);
    cout << "\tCase passed ...\n\n";
}

void test_Aaron_shoots2(void) {
    cout << "Unit Testing 5: Function Aaron_shoots2(Bob_alive, Charlie_alive)\n";

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    bool b_alive = true;
    bool c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive == true && c_alive == true); // Intentional miss
    cout << "\tCase passed ...\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    b_alive = false;
    c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive == false);
    cout << "\tCase passed ...\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    b_alive = true;
    c_alive = false;
    Aaron_shoots2(b_alive, c_alive);
    assert(c_alive == false);
    cout << "\tCase passed ...\n\n";
}
