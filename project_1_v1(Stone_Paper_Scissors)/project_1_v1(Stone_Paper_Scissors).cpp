#include <iostream>
#include <cstdlib>
using namespace std;

enum engamechoice
{
    stone = 1,
    paper = 2,
    scissors = 3
};

enum enwinner
{
    playerl = 1,
    computer = 2,
    draw = 3
};

struct stroundinfo
{
    short roundnumber = 0;
    engamechoice playerlchoice;
    engamechoice computerchoice;
    enwinner winner;
    string winnername;
};

struct stgameresults
{
    short gamerounds = 0;
    short playerlwintimes = 0;
    short computer2wintimes = 0;
    short drawtimes = 0;
    enwinner gamewinner;
    string winnername = "";
};

int randomnumber(int from, int to)
{
    int randnum = rand() % (to - from + 1) + from;
    return randnum;
}

string winnername(enwinner winner)
{
    string arrwinnername[3] = { "playerl", "computer", "no winner" };
    return arrwinnername[winner - 1];
}

enwinner whowontheround(stroundinfo roundinfo)
{
    if (roundinfo.playerlchoice == roundinfo.computerchoice)
    {
        return enwinner::draw;
    }

    switch (roundinfo.playerlchoice)
    {
    case engamechoice::stone:
        if (roundinfo.computerchoice == engamechoice::paper)
        {
            return enwinner::computer;
        }
        break;

    case engamechoice::paper:
        if (roundinfo.computerchoice == engamechoice::scissors)
        {
            return enwinner::computer;
        }
        break;

    case engamechoice::scissors:
        if (roundinfo.computerchoice == engamechoice::stone)
        {
            return enwinner::computer;
        }
        break;
    }

    return enwinner::playerl;
}

string choicename(engamechoice choice)
{
    string arrgamechoices[3] = { "stone", "paper", "scissors" };
    return arrgamechoices[choice - 1];
}

void setwinnerscreencolor(enwinner winner)
{
    switch (winner)
    {
    case enwinner::playerl:
        system("color 2F");
        break;

    case enwinner::computer:
        system("color 4F");
        cout << "\a";
        break;

    default:
        system("color 6F");
        break;
    }
}

void printroundresults(stroundinfo roundinfo)
{
    cout << "\n____________Round [" << roundinfo.roundnumber << "]____________\n\n";

    cout << "playerl  choice : " << choicename(roundinfo.playerlchoice) << endl;
    cout << "computer  choice  :  " << choicename(roundinfo.computerchoice) << endl;
    cout << "Round  winner   :  [ " << roundinfo.winnername << endl;

    cout << "______________________________\n" << endl;

    setwinnerscreencolor(roundinfo.winner);
}

enwinner whowonthegame(short playerlwintime, short computerwintime)
{
    if (playerlwintime > computerwintime)
        return enwinner::playerl;

    else if (playerlwintime < computerwintime)
        return enwinner::computer;

    else
        return enwinner::draw;
}

stgameresults fillgameresults(
    int gamerounds,
    short playerlwintimes,
    short computerwintimes,
    short drawtimes)
{
    stgameresults gameresults;

    gameresults.gamerounds = gamerounds;
    gameresults.playerlwintimes = playerlwintimes;
    gameresults.computer2wintimes = computerwintimes;
    gameresults.drawtimes = drawtimes;

    gameresults.gamewinner = whowonthegame(
        playerlwintimes,
        computerwintimes
    );

    gameresults.winnername = winnername(gameresults.gamewinner);

    return gameresults;
}

engamechoice readplayerlchoice()
{
    short choice = 1;

    do
    {
        cout << "\nyou"
            " choice : stone[1], paper[2], scissor[3]\n";

        cin >> choice;

    } while (choice < 1 || choice > 3);

    return (engamechoice)choice;
}

engamechoice getcomputerchoice()
{
    return (engamechoice)randomnumber(1, 3);
}

stgameresults playgame(short HowManyRounds)
{
    stroundinfo roundinfo;

    short playerlwintimes = 0, computerwintimes = 0, drawtimes = 0;

    for (short gameround = 1; gameround <= HowManyRounds; gameround++)
    {
        cout << "\n Round"
            " [" << gameround << "]begins : \n";

        roundinfo.roundnumber = gameround;
        roundinfo.playerlchoice = readplayerlchoice();
        roundinfo.computerchoice = getcomputerchoice();
        roundinfo.winner = whowontheround(roundinfo);
        roundinfo.winnername = winnername(roundinfo.winner);

        if (roundinfo.winner == enwinner::playerl)
            playerlwintimes++;

        else if (roundinfo.winner == enwinner::computer)
            computerwintimes++;

        else
            drawtimes++;

        printroundresults(roundinfo);
    }

    return fillgameresults(
        HowManyRounds,
        playerlwintimes,
        computerwintimes,
        drawtimes
    );
}

string tabs(short numberoftabs)
{
    string t = "";

    for (int i = 1; i < numberoftabs; i++)
    {
        t = t + "\t";
        cout << t;
    }

    return t;
}

void showgameoverscreen()
{
    cout << tabs(2) << "___________________________\n\n";
    cout << tabs(2) << "               +++Game  Over +++\n";
    cout << tabs(2) << "___________________________\n\n";
}

void showfinalgameresults(stgameresults gameresults)
{
    cout << tabs(2) << "______________[Game Results ]_____________\n\n";

    cout << tabs(2) << "Game  Round     :" << gameresults.gamerounds << endl;

    cout << tabs(2) << "playerl won  times  :       "
        << gameresults.playerlwintimes << endl;

    cout << tabs(2) << "computer  won times      :    "
        << gameresults.computer2wintimes << endl;

    cout << tabs(2) << "Draw  times    : "
        << gameresults.drawtimes << endl;

    cout << tabs(2) << "Final Winner   : "
        << gameresults.winnername << endl;

    cout << tabs(2) << "__________________________"
        "__\n\n";

    setwinnerscreencolor(gameresults.gamewinner);
}

short readhowmanyround()
{
    short choice = 1;

    do
    {
        cout << "How"
            " many Rounds 1  to  10 ?\n\n";

        cin >> choice;

    } while (choice < 1 || choice > 10);

    return choice;
}

void resetscreen()
{
    system("cls");
    system("color 0F");
}

void startgame()
{
    char playagain = 'Y';

    do
    {
        resetscreen();

        stgameresults gameresults = playgame(readhowmanyround());

        showgameoverscreen();
        showfinalgameresults(gameresults);

        cout << tabs(3) << "Do you  want  to play agani? y/n?\n";
        cin >> playagain;

    } while (playagain == 'Y' || playagain == 'y');
}

int main(int argc, char* argv[])
{
    srand((unsigned)time(NULL));

    startgame();

    return 0;
}