#include <iostream>
#include <string>
using namespace std;

short readrandnumber(short from, short to)
{
    short randnum = rand() % (to - from + 1) + from;
    return randnum;
}

short readnumberuser(string message)
{
    short number;

    cout << message;
    cin >> number;

    while (number < 0)
    {
        cout << message << endl;
        cin >> number;
    }

    return number;
}

short checkchoice(short user)
{
    short stone = 1, paper = 2, scissor = 3;

    for (short i = 1; i <= 3; i++)
    {
        if (user == i)
            return i;
    }
}

string choiceuser(short user)
{
    if (user == 1)
        return " stone";
    else if (user == 2)
        return "paper";
    else if (user == 3)
        return "scissor";
}

string checkwinner(short user, short computer)
{
    if (user == 1 && computer == 1 ||
        user == 2 && computer == 2 ||
        user == 3 && computer == 3)
    {
        return "No winner";
    }
    else if (user == 1 && computer == 2)
    {
        return "computer";
    }
    else if (user == 2 && computer == 1)
    {
        return "player";
    }
    else if (user == 3 && computer == 1)
    {
        return "computer";
    }
    else if (user == 1 && computer == 3)
    {
        return "player";
    }
    else if (user == 2 && computer == 3)
    {
        return "computer";
    }
    else if (user == 3 && computer == 2)
    {
        return "player";
    }
}

void checkcolor(short user, short computer)
{
    if (user == 1 && computer == 1 ||
        user == 2 && computer == 2 ||
        user == 3 && computer == 3)
    {
        system("color F6");
    }
    else if (user == 1 && computer == 2)
    {
        system("color F4");
    }
    else if (user == 2 && computer == 1)
    {
        system("color F2");
    }
    else if (user == 3 && computer == 1)
    {
        system("color F4");
    }
    else if (user == 1 && computer == 3)
    {
        system("color F2");
    }
    else if (user == 2 && computer == 3)
    {
        system("color F4");
    }
    else if (user == 3 && computer == 2)
    {
        system("color F2");
    }
}

void checktime(short user, short computer, short& game, short& com, short& time)
{
    if (user == 1 && computer == 1 ||
        user == 2 && computer == 2 ||
        user == 3 && computer == 3)
    {
        ++time;
    }
    else if (user == 1 && computer == 2)
    {
        ++com;
    }
    else if (user == 2 && computer == 1)
    {
        ++game;
    }
    else if (user == 3 && computer == 1)
    {
        ++com;
    }
    else if (user == 1 && computer == 3)
    {
        ++game;
    }
    else if (user == 2 && computer == 3)
    {
        ++com;
    }
    else if (user == 3 && computer == 2)
    {
        ++game;
    }
}

void table(short Round, short game, short com, short time)
{
    cout << "\t\t\t_________________________________\n";
    cout << "\t\t\t\t+++ G a m e  O  v e r +++\n";
    cout << "\t\t\t_________________________________\n";

    cout << "\t\t\t______________[Game  Result]____________\n";

    cout << "\t\t\tGame  Round \t: " << Round << endl;
    cout << "\t\t\tplayerl  won times : " << game << endl;
    cout << "\t\t\tcomputer  won times : " << com << endl;
    cout << "\t\t\tDraw times \t: " << time << endl;

    if (game > com)
    {
        cout << "\t\t\tfinal  winner \t: " << " playerl " << endl;
        cout << "\t\t\t_______________________________\n";
    }
    else if (game < com)
    {
        cout << "\t\t\tfinal  winner \t: " << " computer " << endl;
        cout << "\t\t\t_______________________________\n";
    }
}

bool gameresult()
{
    system("color F0");

    cout << "Do you  want  to play agani? y/n?\n";

    string check;
    cin >> check;

    if (check == "Y" || check == "y")
        return true;
    else if (check == "N" || check == "n")
        return false;
}

void showresult()
{
    do
    {
        short game = 0, time = 0, com = 0;

        short countround = readnumberuser(
            "How"
            " many Rounds 1  to  10 ?"
        );

        for (short i = 1; i <= countround; i++)
        {
            cout << "Rounds [" << i << "] begins :" << endl;

            short choiceuser1 = readnumberuser(
                "you"
                " choice : stone[1], paper[2], scissor[3]\n"
            );

            short choicecomputer = readrandnumber(1, 3);

            checkcolor(choiceuser1, choicecomputer);

            cout << "________Round[" << i << "]________\n";

            string choicetext = choiceuser(
                checkchoice(choiceuser1)
            );

            string choicecomp = choiceuser(
                checkchoice(choicecomputer)
            );

            cout << "playerl choice :" << choicetext << endl;

            cout << "computer choice"
                " :" << choicecomp << endl;

            cout << "winner : ["
                << checkwinner(choiceuser1, choicecomputer)
                << "]" << endl;

            cout << "_____________________________\n";

            checktime(choiceuser1, choicecomputer, game, com, time);
        }

        table(countround, game, com, time);

    } while (gameresult());
}

int main()
{
    srand((unsigned)time(NULL));

    showresult();

    return 0;
}