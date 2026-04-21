#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <windows.h> // For Beep()
using namespace std;

// Function declarations
void simulateToss();
void displayScoreboard(string team);
void rotateStrike();                  // Function to swap striker and non-striker
void playBall();
void playOver();
void playBellSound();                 // Function to play a bell sound (e.g., for a boundary)
bool validateTeamName(string teamName);
void getBattingOrFieldingChoice();
void resetMatchStats();               // Function to reset match statistics for the next innings
void determineWinner();
void assignPlayers(string teamName); // Function to assign players to the batting team
void updateNextBatter();
int getValidOvers();
int getValidChoice(int min, int max, string prompt);
int getValidRun();

// Global variables
int totalRuns = 0, totalWickets = 0, ballsLeft, overs, ballsPerOver = 6;
int fours = 0, sixes = 0, extras = 0;
int strikerIndex = 0, nonStrikerIndex = 1;
string battingTeam, fieldingTeam, teamA, teamB;
string players[11];
int playerRuns[11] = { 0 };  // Runs scored by each player
int playerBallsFaced[11] = { 0 };  // Balls faced by each player
int teamAScore = 0, teamBScore = 0, targetSetByFirstTeam = 0; // Store scores and target

// Player lists for each team
string indiaPlayers[11] = { "Rohit Sharma", "Virat Kohli", "Shubman Gill", "KL Rahul", "Hardik Pandya", "Ravindra Jadeja", "Jasprit Bumrah", "Mohammed Shami", "Rishabh Pant", "Axar Patel", "Shardul Thakur" };
string pakistanPlayers[11] = { "Babar Azam", "Fakhar Zaman", "Mohammad Rizwan", "Imam-ul-Haq", "Shaheen Afridi", "Shadab Khan", "Haris Rauf", "Imad Wasim", "Mohammad Nawaz", "Hasan Ali", "Sarfaraz Ahmed" };
string australiaPlayers[11] = { "David Warner", "Steve Smith", "Marnus Labuschagne", "Travis Head", "Glenn Maxwell", "Pat Cummins", "Mitchell Starc", "Josh Hazlewood", "Alex Carey", "Cameron Green", "Marcus Stoinis" };
string englandPlayers[11] = { "Jos Buttler", "Ben Stokes", "Joe Root", "Jonny Bairstow", "Moeen Ali", "Chris Woakes", "Mark Wood", "Jofra Archer", "Jason Roy", "Harry Brook", "Dawid Malan" };

int main() {
    cout << "--------------Cricket Match----------------\n";

    // Get team names from the user and validate them
    cout << "Enter the name of Team A: ";
    cin >> teamA;
    while (!validateTeamName(teamA)) {
        cout << "Invalid team name! Please enter a valid team name: ";
        cin >> teamA;
    }

    cout << "Enter the name of Team B: ";
    cin >> teamB;
    while (!validateTeamName(teamB)) {
        cout << "Invalid team name! Please enter a valid team name: ";
        cin >> teamB;
    }

    // Simulate Toss to decide who bats first
    simulateToss();

    // Get valid overs input
    overs = getValidOvers();
    ballsLeft = overs * ballsPerOver;

    // First innings: Batting team will bat until either all balls are played or 10 wickets fall
    cout << "\n**** First Innings ****\n";
    while (ballsLeft > 0 && totalWickets < 10) {
        playOver();
    }
    displayScoreboard(battingTeam);
    teamAScore = totalRuns;  // Store score of team A
    targetSetByFirstTeam = teamAScore + 1;  // Target for team B to chase

    // Reset stats for second innings
    resetMatchStats();
    swap(battingTeam, fieldingTeam);

    // Assign players for the second team
    assignPlayers(battingTeam);

    // Second innings: Batting and scoring for team B
    cout << "\n**** Second Innings ****\n";
    while (ballsLeft > 0 && totalWickets < 10) {
        playOver();
    }
    displayScoreboard(battingTeam);
    teamBScore = totalRuns;  // Store score of team B

    // Determine the winner based on scores
    determineWinner();
    return 0;
}

// Function to validate team names (allowed teams)
bool validateTeamName(string teamName) {
    return teamName == "Australia" || teamName == "australia" ||
        teamName == "Pakistan" || teamName == "pakistan" ||
        teamName == "India" || teamName == "india" ||
        teamName == "England" || teamName == "england";
}

// Function to assign players based on the team name
void assignPlayers(string teamName) {
    if (teamName == "India" || teamName == "india") {
        copy(begin(indiaPlayers), end(indiaPlayers), begin(players));
    }
    else if (teamName == "Pakistan" || teamName == "pakistan") {
        copy(begin(pakistanPlayers), end(pakistanPlayers), begin(players));
    }
    else if (teamName == "Australia" || teamName == "australia") {
        copy(begin(australiaPlayers), end(australiaPlayers), begin(players));
    }
    else if (teamName == "England" || teamName == "england") {
        copy(begin(englandPlayers), end(englandPlayers), begin(players));
    }
}

// Function to simulate the toss and decide which team bats first
void simulateToss() {
    cout << "Simulating toss...\n";
    srand(time(0));// Seed for random number generation
    int tossResult = rand() % 2;// Random result (0 or 1)
    cout << ((tossResult == 0) ? teamA : teamB) << " wins the toss!\n";
    battingTeam = (tossResult == 0) ? teamA : teamB;
    fieldingTeam = (battingTeam == teamA) ? teamB : teamA;
    getBattingOrFieldingChoice();// Ask the team whether to bat or field


    // Assign players for the first innings
    assignPlayers(battingTeam);
}

// Function to prompt the user to choose between batting or fielding
void getBattingOrFieldingChoice() {
    int choice = getValidChoice(1, 2, "Choose to bat or field (1 for Bat, 2 for Field): ");
    if (choice == 2) swap(battingTeam, fieldingTeam);
}

// Function to get a valid choice (bat or field) from the user
int getValidChoice(int min, int max, string prompt) {
    int choice;
    cout << prompt;
    cin >> choice;
    while (choice < min || choice > max) {
        cout << "Invalid choice. Please choose a number between " << min << " and " << max << ".\n";
        cout << prompt;
        cin >> choice;
    }
    return choice;
}

// Function to get a valid number of overs (1-50)
int getValidOvers() {
    int overs;
    cout << "Enter the number of overs (1-50): ";
    cin >> overs;
    while (overs < 1 || overs > 50) {
        cout << "Invalid overs input. Please enter a number between 1 and 50: ";
        cin >> overs;
    }
    return overs;
}

// Function to get a valid number of runs (0-6)
int getValidRun() {
    int runs;
    cout << "Enter runs (0-6): ";
    cin >> runs;
    while (runs < 0 || runs > 6) {
        cout << "Invalid choice! Please enter a number between 0 and 6: ";
        cin >> runs;
    }
    return runs;
}

// Function to reset match statistics after each innings
void resetMatchStats() {
    totalRuns = 0;
    totalWickets = 0;
    ballsLeft = overs * ballsPerOver;
    strikerIndex = 0;
    nonStrikerIndex = 1;
    fill(begin(playerRuns), end(playerRuns), 0);
    fill(begin(playerBallsFaced), end(playerBallsFaced), 0);
}

// Function to display the scoreboard for a team
void displayScoreboard(string team) {
    cout << "\n--------- Scoreboard for " << team << " ---------\n";
    cout << "Total Runs: " << totalRuns << " (Extras: " << extras << ")    Wickets: " << totalWickets << "\n\n";
    cout << "Fours: " << fours << "     | Sixes: " << sixes << "\n\n";
    // Display each player's runs and strike rate
    for (int i = 0; i < 11; i++) {
        if (playerRuns[i] > 0 || i < totalWickets) {
            // Calculate strike rate for each player
            double strikeRate = (playerBallsFaced[i] > 0) ? (static_cast<double>(playerRuns[i]) / playerBallsFaced[i]) * 100 : 0;
            cout << players[i] << ": " << playerRuns[i] << " runs (Strike Rate: " << strikeRate << ")\n";
        }
    }
    cout << "\n-------------------------------------------\n";
}

// Function to simulate a ball and its outcome (runs, wicket, wide, no ball)
void playBall() {
    int choice;
    cout << "\nBall outcome:\n1. Runs\n2. Wicket\n3. Wide\n4. No Ball\n";
    cin >> choice;

    switch (choice) {
    case 1: {
        int runs = getValidRun();
        totalRuns += runs;
        playerRuns[strikerIndex] += runs;
        playerBallsFaced[strikerIndex]++;  // Increment balls faced by striker
        if (runs == 4) { fours++; playBellSound(); }
        if (runs == 6) { sixes++; playBellSound(); }
        if (runs % 2 != 0) rotateStrike();// If runs are odd, rotate strike
        ballsLeft--;
        break;
    }
    case 2:
        cout << "Wicket! " << players[strikerIndex] << " is out.\n";
        playBellSound();
        totalWickets++;
        updateNextBatter();// Update striker for the next batter
        ballsLeft--;
        break;
    case 3:
    case 4:
        extras++;
        totalRuns++;
        cout << ((choice == 3) ? "Wide Ball!" : "No Ball!") << " Extra run awarded.\n";
        break;
    default:
        cout << "Invalid choice!\n";
    }
}

// Function to play a bell sound (for boundaries or wickets)
void playBellSound() {
    for (int i = 0; i < 2; i++) Beep(1000, 200);
}

// Function to simulate an over
void playOver() {
    for (int i = 0; i < ballsPerOver && ballsLeft > 0 && totalWickets < 10; i++) {
        playBall();
    }
    rotateStrike();
}

// Function to rotate the strike after each ball
void rotateStrike() {
    swap(strikerIndex, nonStrikerIndex);
}

// Function to update the striker with the next batter after a wicket
void updateNextBatter() {
    if (totalWickets < 11) {
        strikerIndex = totalWickets; // Move the next batter to the striker's position
    }
    else {
        cout << "All players are out!\n";
    }
}

// Function to determine the winner based on scores
void determineWinner() {
    cout << "\n*** Match Result ***\n";
    cout << teamA << " scored: " << teamAScore << " runs.\n";
    cout << teamB << " scored: " << teamBScore << " runs.\n";


    if (teamAScore > teamBScore) {
        cout << teamA << " wins by " << teamAScore - teamBScore << " runs!\n"; // Team A wins by runs
    }
    else if (teamBScore > teamAScore) {
        cout << teamB << " wins by " << 10 - totalWickets << " wickets!\n"; // Team B wins by wickets
    }
    else {
        cout << "It's a tie!\n"; // If scores are equal
    }
}