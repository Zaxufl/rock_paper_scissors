#include <QDebug>
#include <QString>
#include <algorithm>
#include <iostream>
#include <random>
using namespace std;

string user_selecting_weapon(vector<string>);
int random_ai_weapon();
string who_win(string, string, unordered_map<string, string>);
bool play_again();

int main(int argc, char *argv[])
{
    vector<string> weapons{"rock", "paper", "scissors"};
    bool playing_game{true};

    while (playing_game) {
        string user_weapon{user_selecting_weapon(weapons)};

        string bot_weapon{weapons[random_ai_weapon()]};

        unordered_map<string, string> rules{{"rock", "scissors"},
                                            {"scissors", "paper"},
                                            {"paper", "rock"}};

        string winner{who_win(user_weapon, bot_weapon, rules)};

        qInfo() << "Your weapon: " << user_weapon;
        qInfo() << "Oponent weapon: " << bot_weapon;

        qInfo() << winner << '\n';

        playing_game = play_again();
    }

    return 0;
}

string user_selecting_weapon(vector<string> weapons)
{
    cout << "Select your weapon: " << '\n';
    cout << '\t' << "Rock," << '\n';
    cout << '\t' << "Paper," << '\n';
    cout << '\t' << "Scissors" << '\n';

    string user_weapon;

    while (true) {
        cin >> user_weapon;

        auto check{ranges::find(weapons, user_weapon)};

        if (check != weapons.end()) {
            break;
        } else {
            qInfo() << "There is no weapon like that!";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    for (char &c : user_weapon) {
        c = tolower(c);
    }

    return user_weapon;
}

int random_ai_weapon()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distr(0, 2);

    return distr(gen);
}

string who_win(string user, string bot, unordered_map<string, string> rules)
{
    if (user == rules[bot]) {
        return "You lose!";
    } else if (rules[user] == bot) {
        return "You win!";
    }

    return "Draw!";
}

bool play_again()
{
    qInfo() << "Do you want play again?";
    qInfo() << '\t' << "Y - yes";
    qInfo() << '\t' << "N - no";

    char decision;

    bool is_continued{true};

    while (true) {
        cin >> decision;

        if (decision == 'n' || decision == 'N') {
            qInfo() << "Sayonara!";
            is_continued = false;
            break;
        } else if (decision == 'y' || decision == 'Y') {
            break;
        } else {
            qInfo() << "Wrong key, try again";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    return is_continued;
}
