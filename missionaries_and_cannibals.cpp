#include <iostream>
#include <limits>
#include <string>

using namespace std;

class GameState 
{
public:
    int left_m = 3, left_c = 3;
    int right_m = 0, right_c = 0;
    bool boat_on_left = true;

    void reset() 
    {
        left_m = left_c = 3;
        right_m = right_c = 0;
        boat_on_left = true;
    }

    bool is_valid() const 
    {
        if (left_m < 0 || left_c < 0 || right_m < 0 || right_c < 0)
            return false;
        if ((left_m > 0 && left_m < left_c) || (right_m > 0 && right_m < right_c))
            return false;
        return true;
    }

    bool is_win() const 
    {
        return right_m == 3 && right_c == 3;
    }

    void display() const 
    {
        cout << "\n------------------------------\n";
        cout << "Left Side:  " << left_m << " missionaries, " << left_c << " cannibals\n";
        cout << "Right Side: " << right_m << " missionaries, " << right_c << " cannibals\n";
        cout << "Boat is on the " << (boat_on_left ? "LEFT" : "RIGHT") << " side.\n";
        cout << "------------------------------\n";
    }

    bool move_people(int m, int c) 
    {
        if (m == 0 && c == 0) return false;

        if (boat_on_left) 
        {
            left_m -= m;
            left_c -= c;
            right_m += m;
            right_c += c;
        }
        else 
        {

            left_m += m;
            left_c += c;
            right_m -= m;
            right_c -= c;
        }

        boat_on_left = !boat_on_left;

        return is_valid();
    }
};

void clear_input_buffer() 
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool get_move_input(int& m, int& c) 
{
    cout << "Enter number of missionaries to move (0-2): ";
    if (!(cin >> m)) 
    {
        cout << "Invalid input. Please enter a number.\n";
        clear_input_buffer();
        return false;
    }

    cout << "Enter number of cannibals to move (0-2): ";
    if (!(cin >> c)) 
    {
        cout << "Invalid input. Please enter a number.\n";
        clear_input_buffer();
        return false;
    }

    if (m < 0 || c < 0 || m > 2 || c > 2 || m + c == 0 || m + c > 2) 
    {
        cout << " Invalid move: boat must carry 1 or 2 people.\n";
        return false;
    }

    return true;
}

void display_welcome() 
{
    cout << " Missionaries and Cannibals Game \n";
    cout << "------------------------------------\n";
    cout << "Goal: Safely get all missionaries and cannibals to the RIGHT side.\n";
    cout << "Rules:\n";
    cout << "- Boat can carry 1 or 2 people at a time.\n";
    cout << "- Missionaries must NEVER be outnumbered by cannibals on any side.\n";
    cout << "- The boat cannot move empty.\n";
    cout << "Let's begin!\n";
}

bool ask_play_again() 
{
    string response;
    cout << "\n Do you want to play again? (y/n): ";
    cin >> response;
    return (response == "y" || response == "Y");
}

int main() 
{
    bool play_again = true;

    while (play_again) 
    {
        GameState game;
        int move_count = 0;

                display_welcome();

        while (true) 
        {
            game.display();
            cout << "Move #" << (move_count + 1) << endl;

            if (game.is_win()) 
            {
                cout << " Congratulations! You solved the puzzle in " << move_count << " moves!\n";
                break;
            }

            int m, c;
            if (!get_move_input(m, c))
                continue;

            GameState temp = game;
            if (!temp.move_people(m, c)) 
            {
                if (!temp.is_valid()) 
                {
                    cout << "\n Oops! Cannibals outnumbered missionaries. They got eaten!\n";
                    cout << " Game Over. You lost after " << (move_count + 1) << " moves.\n";
                    break;
                } 
                else 
                {
                    cout << " Invalid move! That action is not allowed.\n";
                    continue;
                }
            }

            game = temp;
            move_count++;
        }

        play_again = ask_play_again();
        clear_input_buffer();
    }

    cout << "\nThanks for playing. Goodbye!\n";
    return 0;
}
