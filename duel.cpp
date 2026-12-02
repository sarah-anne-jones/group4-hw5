#include <iostream>
#include <cstdlib>
#include <cassert>
#include <ctime>
#include <iomanip>

using namespace std;

// Four required constants
const int NUM_DUELS = 10000;
const int AARON_HIT_ODDS = 3;
const int BOB_HIT_ODDS = 2;
const double PERCENT = 100.0;

bool verbose = true;

// Function prototypes
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive);

void Aaron_shoots1(bool& B_alive, bool& C_alive);
void Bob_shoots(bool& A_alive, bool& C_alive);
void Charlie_shoots(bool& A_alive, bool& B_alive);
void Aaron_shoots2(bool& B_alive, bool& C_alive);

// Unit test prototypes
void test_at_least_two_alive();
void test_Aaron_shoots1();
void test_Bob_shoots();
void test_Charlie_shoots();
void test_Aaron_shoots2();

// Simulation prototypes
int simulate_strategy1();
int simulate_strategy2();
int run_simulation(int strategy);

// Function 1: Check if at least two contestants are alive
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive)
{
    return (A_alive + B_alive + C_alive) >= 2;
}

// Function 2: Aaron follows Strategy 1
void Aaron_shoots1(bool& B_alive, bool& C_alive)
{
    if (C_alive)
    {
        if (verbose)
            cout << "Aaron is shooting at Charlie\n";

        if (rand() % AARON_HIT_ODDS == 0)
        {
            C_alive = false;

            if (verbose)
                cout << "Charlie is dead.\n";
        }
        else if (verbose)
            cout << "Aaron misses.\n";
    }
    else if (B_alive)
    {
        if (verbose)
            cout << "Aaron is shooting at Bob\n";

        if (rand() % AARON_HIT_ODDS == 0)
        {
            B_alive = false;

            if (verbose)
                cout << "Bob is dead.\n";
        }
        else if (verbose)
            cout << "Aaron misses.\n";
    }
}

// Function 3: Bob shoots the most accurate opponent alive
void Bob_shoots(bool& A_alive, bool& C_alive)
{
    if (C_alive)
    {
        if (verbose)
            cout << "Bob is shooting at Charlie\n";

        if (rand() % BOB_HIT_ODDS == 0)
        {
            C_alive = false;

            if (verbose)
                cout << "Charlie is dead.\n";
        }
        else if (verbose)
            cout << "Bob misses.\n";
    }
    else if (A_alive)
    {
        if (verbose)
            cout << "Bob is shooting at Aaron\n";

        if (rand() % BOB_HIT_ODDS == 0)
        {
            A_alive = false;

            if (verbose)
                cout << "Aaron is dead.\n";
        }
        else if (verbose)
            cout << "Bob misses.\n";
    }
}

// Function 4: Charlie always hits his target
void Charlie_shoots(bool& A_alive, bool& B_alive)
{
    if (B_alive)
    {
        if (verbose)
            cout << "Charlie is shooting at Bob\n";

        B_alive = false;

        if (verbose)
            cout << "Bob is dead.\n";
    }
    else if (A_alive)
    {
        if (verbose)
            cout << "Charlie is shooting at Aaron\n";

        A_alive = false;

        if (verbose)
            cout << "Aaron is dead.\n";
    }
}

// Function 5: Aaron follows Strategy 2
void Aaron_shoots2(bool& B_alive, bool& C_alive)
{
    if (B_alive && C_alive)
    {
        if (verbose)
        {
            cout << "Aaron intentionally misses his first shot\n";
            cout << "Both Bob and Charlie are alive.\n";
        }
    }
    else
    {
        Aaron_shoots1(B_alive, C_alive);
    }
}

// Unit Testing 1
void test_at_least_two_alive()
{
    cout << "\nUnit Testing 1: Function - at_least_two_alive()\n";

    cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(true, true, true));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive\n";
    assert(at_least_two_alive(false, true, true));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive\n";
    assert(at_least_two_alive(true, false, true));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead\n";
    assert(at_least_two_alive(true, true, false));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive\n";
    assert(!at_least_two_alive(false, false, true));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead\n";
    assert(!at_least_two_alive(false, true, false));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead\n";
    assert(!at_least_two_alive(true, false, false));
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead\n";
    assert(!at_least_two_alive(false, false, false));
    cout << "\t\tCase passed ...\n";
}

// Unit Testing 2
void test_Aaron_shoots1()
{
    cout << "\nUnit Testing 2: Function Aaron_shoots1()\n";

    bool B, C;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    B = true;
    C = true;
    Aaron_shoots1(B, C);
    assert(B == true);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    B = false;
    C = true;
    Aaron_shoots1(B, C);
    assert(B == false);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    B = true;
    C = false;
    Aaron_shoots1(B, C);
    assert(C == false);
    cout << "\t\tCase passed ...\n";
}

// Unit Testing 3
void test_Bob_shoots()
{
    cout << "\nUnit Testing 3: Function Bob_shoots()\n";

    bool A, C;

    cout << "\tCase 1: Aaron alive, Charlie alive\n";
    A = true;
    C = true;
    Bob_shoots(A, C);
    assert(A == true);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Charlie alive\n";
    A = false;
    C = true;
    Bob_shoots(A, C);
    assert(A == false);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Charlie dead\n";
    A = true;
    C = false;
    Bob_shoots(A, C);
    assert(C == false);
    cout << "\t\tCase passed ...\n";
}

// Unit Testing 4
void test_Charlie_shoots()
{
    cout << "\nUnit Testing 4: Function Charlie_shoots()\n";

    bool A, B;

    cout << "\tCase 1: Aaron alive, Bob alive\n";
    A = true;
    B = true;
    Charlie_shoots(A, B);
    assert(B == false);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 2: Aaron dead, Bob alive\n";
    A = false;
    B = true;
    Charlie_shoots(A, B);
    assert(B == false);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 3: Aaron alive, Bob dead\n";
    A = true;
    B = false;
    Charlie_shoots(A, B);
    assert(A == false);
    cout << "\t\tCase passed ...\n";
}

// Unit Testing 5
void test_Aaron_shoots2()
{
    cout << "\nUnit Testing 5: Function Aaron_shoots2()\n";

    bool B, C;

    cout << "\tCase 1: Bob alive, Charlie alive\n";
    B = true;
    C = true;
    Aaron_shoots2(B, C);
    assert(B == true && C == true);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 2: Bob dead, Charlie alive\n";
    B = false;
    C = true;
    Aaron_shoots2(B, C);
    assert(B == false);
    cout << "\t\tCase passed ...\n";

    cout << "\tCase 3: Bob alive, Charlie dead\n";
    B = true;
    C = false;
    Aaron_shoots2(B, C);
    assert(C == false);
    cout << "\t\tCase passed ...\n";
}

// Simulate Strategy 1
int simulate_strategy1()
{
    bool A = true;
    bool B = true;
    bool C = true;

    while (at_least_two_alive(A, B, C))
    {
        if (A)
            Aaron_shoots1(B, C);

        if (at_least_two_alive(A, B, C) && B)
            Bob_shoots(A, C);

        if (at_least_two_alive(A, B, C) && C)
            Charlie_shoots(A, B);
    }

    if (A) return 1;
    if (B) return 2;
    return 3;
}

// Simulate Strategy 2
int simulate_strategy2()
{
    bool A = true;
    bool B = true;
    bool C = true;
    bool first_shot = true;

    while (at_least_two_alive(A, B, C))
    {
        if (A)
        {
            if (first_shot)
            {
                Aaron_shoots2(B, C);
                first_shot = false;
            }
            else
            {
                Aaron_shoots1(B, C);
            }
        }

        if (at_least_two_alive(A, B, C) && B)
            Bob_shoots(A, C);

        if (at_least_two_alive(A, B, C) && C)
            Charlie_shoots(A, B);
    }

    if (A) return 1;
    if (B) return 2;
    return 3;
}

// Run simulations and display results
int run_simulation(int strategy)
{
    int Aaron_wins = 0;
    int Bob_wins = 0;
    int Charlie_wins = 0;

    verbose = false;

    for (int i = 0; i < NUM_DUELS; i++)
    {
        int winner;

        if (strategy == 1)
            winner = simulate_strategy1();
        else
            winner = simulate_strategy2();

        if (winner == 1)
            Aaron_wins++;
        else if (winner == 2)
            Bob_wins++;
        else
            Charlie_wins++;
    }

    cout << fixed << setprecision(2);

    cout << "\nAaron won " << Aaron_wins << "/" << NUM_DUELS
         << " duels or "
         << (PERCENT * Aaron_wins / NUM_DUELS) << "%\n";

    cout << "Bob won " << Bob_wins << "/" << NUM_DUELS
         << " duels or "
         << (PERCENT * Bob_wins / NUM_DUELS) << "%\n";

    cout << "Charlie won " << Charlie_wins << "/" << NUM_DUELS
         << " duels or "
         << (PERCENT * Charlie_wins / NUM_DUELS) << "%\n";

    verbose = true;

    return Aaron_wins;
}

// Main function
int main()
{
    srand(static_cast<unsigned int>(time(0)));

    cout << "*** Welcome to Xiao Qin's Duel Simulator ***\n";

    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    cout << "\nReady to test strategy 1 (run "
         << NUM_DUELS << " times):\n";

    int strategy1_wins = run_simulation(1);

    cout << "\nReady to test strategy 2 (run "
         << NUM_DUELS << " times):\n";

    int strategy2_wins = run_simulation(2);

    if (strategy2_wins > strategy1_wins)
        cout << "\nStrategy 2 is better than strategy 1.\n";
    else
        cout << "\nStrategy 1 won more duels in this simulation.\n";

    return 0;
}
