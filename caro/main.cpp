#include <iostream>
#include <string>
#include <vector>

struct Player
{
    std::string m_name;
    char m_playSign;
    int m_point;
    int m_streak;
};

struct Board
{
    int numOfRows;
    int numOfCols;
    int winCondition;

    std::vector<std::vector<char>> m_board;

    //constructor
    Board(int n_row, int n_col, int n_cond):
        numOfRows(n_row),
        numOfCols(n_col),
        winCondition(n_cond),
        m_board(n_row, std::vector<char>(n_col, '.')) {}

    void createBoard()  
    {
        for (int i = 0; i < numOfRows; i++)
        {
            for (int j = 0; j < numOfCols; j++)
                m_board[i][j] = '.';
        }
    }

    void addSpace(int n)
    {
        for (int i = 0; i < n; i ++)
            std::cout << ' ';
    }

    void print(Player player1, Player player2)
    {
        std::cout << "==========================================================\n";
        std::cout << '\n';
        std::cout << "PROGRESS UPDATE\n";
        std::cout << "Player 1: " << player1.m_name << "    |    " << "Points: " << player1.m_point << "    |    " << "Streaks: " << player1.m_streak;
        std::cout << "\nPlayer 2: " << player2.m_name << "    |    " << "Points: " << player2.m_point << "    |    " << "Streaks: " << player2.m_streak;
        std::cout << '\n';
        std::cout << "\n---------------------------------------------------------\n";
        addSpace(10);
        for (int i = 0; i < numOfCols; i++)
            std::cout << i << ' ';
        std::cout << '\n';

        for (int i = 0; i < numOfRows; i++) 
        {
            addSpace(8);
            std::cout << i << ' ';
            for (int j = 0; j < numOfCols; j++) 
            {
                std::cout << m_board[i][j];
                if (j < numOfCols - 1)
                    std::cout << "|";
            }

            std::cout << std::endl;

            if (i < numOfRows - 1) 
            {
                addSpace(10);
                for (int j = 0; j < numOfCols * 2 - 1; j++)
                {
                    std::cout << "-";
                }

                std::cout << std::endl;
            }
        }

        std::cout << '\n';
    }

    void move(int _row, int _col, char _playChar)
    {
        m_board[_row][_col] = _playChar;
    }

    int getGameStatus(char playerSign)
    {
        // TODO
        // return 0 if game not finished
        // return 1 if game has winner
        // return 2 if game is draw


        for (int _row = 0; _row <= (numOfRows - winCondition); _row++)
            for (int _col = 0; _col <= (numOfCols - winCondition); _col++)
            {
                int _endCol = _col + winCondition - 1;
                int _endRow = _row + winCondition - 1;

                // kiem tra duong ngang, doc
                for (int i = _row; i <= _endRow; i++)
                {
                    bool checkCol = true;
                    bool checkRow = true;
                    for (int j = _col; j <= _endCol; j++)
                    {
                        if (m_board[i][j] != playerSign)
                            checkRow = false;
                        if (m_board[j][i] != playerSign)
                            checkCol = false;
                    }
                    if (checkRow == true || checkCol == true)
                        return 1;
                }

                // kiem tra duong cheo
                bool checkDiag1 = true;
                bool checkDiag2 = true;
                for (int count = 0; count < winCondition; count++)
                {
                    if (m_board[_row + count][_col + count] != playerSign)
                        checkDiag1 = false;
                    if (m_board[_endRow - count][_col + count] != playerSign)
                        checkDiag2 = false;
                }
                if (checkDiag1 == true || checkDiag2 == true)
                    return 1;
            }

        // truong hop chua ket thuc game
        return 0;
    }
    
    bool isFull() 
    {
        for (int i = 0; i < numOfRows; i++)
            for (int j = 0; j < numOfCols; j++)
                if (m_board[i][j] == '.')
                    return false;
        return true;
    }
};

int main()
{
    // input
        int rows, cols, cond;
        std::string previousWinner;
        char sign1, sign2;

        /*
        //test
        rows = 6;
        cols = 6;
        cond = 5;
        Player player1 = Player();
        Player player2 = Player();
        player1.m_name = "player 1";
        player1.m_playSign = 'x';
        player2.m_name = "player 2";    
        player2.m_playSign = '0';
        */

        std::cout << "==========================================================\n";
        std::cout << "Welcome to Console Tic-Tac-Toe !\n";
        std::cout << "\n";

        std::cout << "Enter mumber of rows: ";
        std::cin >> rows;
        std::cout << "Enter mumber of columns: ";
        std::cin >> cols;

        std::cout << "Enter number of consecutive marks needed to win: ";
        std::cin >> cond;
        std::cin.ignore();
        Board playBoard(rows, cols, cond);
        playBoard.createBoard();
        playBoard.winCondition = cond;

        Player player1 = Player();
        std::cout << "\nEnter player 1 name: ";
        std::getline(std::cin, player1.m_name, '\n');
        std::cout << player1.m_name << ", choose your symbol: ";
        std::cin >> sign1;
        player1.m_playSign = sign1;
        std::cin.ignore();
        
        Player player2 = Player();
        std::cout << "\nEnter player 2 name: ";
        std::getline(std::cin, player2.m_name, '\n');
        std::cout << player2.m_name << ", choose your symbol: ";
        std::cin >> sign2;
        player2.m_playSign = sign2;


    std::string choice;
    while (true)
    {

        Board playBoard(rows, cols, cond);
        playBoard.createBoard();

        int x, y;
        int currentPlayer = 1;

        
        while (true)
        {
            // in bang choi

            playBoard.print(player1, player2);

            // nhap toa do nguoi choi

            if (currentPlayer == 1)
            {
                std::cout << player1.m_name << ", it's your turn!\n";
                while (true)
                {
                    std::cout << "Enter your move (row, column): \n";
                    std::cin >> x >> y;
                    if (x < 0 || y < 0 || x >= rows || y > cols)
                        std::cout << "[Error] Value not in range, please try again.\n";
                    else
                        if (playBoard.m_board[x][y] == '.')
                            break;
                        else
                            std::cout << "[Error] Invalid input. Please choose an empty spot.\n";
                }
            }
            else if (currentPlayer == 2)
            {
                std::cout << player2.m_name << ", it's your turn!\n";
                while (true)
                {
                    std::cout << "Enter your move (row, column): \n";
                    std::cin >> x >> y;
                    if (x < 0 || y < 0 || x >= rows || y > cols)
                        std::cout << "[Error] Value not in range, please try again.\n";
                    else
                        if (playBoard.m_board[x][y] == '.')
                            break;
                        else
                            std::cout << "[Error] Invalid input. Please choose an empty spot.\n";
                }
            }
            
            // cap nhat bang choi

            if (currentPlayer == 1)
            {
                playBoard.move(x, y, player1.m_playSign);
                currentPlayer = 2;
            }
            else if (currentPlayer == 2)
            {
                playBoard.move(x, y, player2.m_playSign);
                currentPlayer = 1;
            }


            // kiem tra trang thai choi
            // neu trang thai ket thuc thi het game
            
            int player1Status = playBoard.getGameStatus(player1.m_playSign);
            int player2Status = playBoard.getGameStatus(player2.m_playSign);
            if (player1Status == 1)
            {
                playBoard.print(player1, player2);
                std::cout << "Game over! The winner is " << player1.m_name << "\n";
                player1.m_point += 1;
                if (previousWinner == "Player 1")
                    player1.m_streak += 1;
                previousWinner = "Player 1";
                break;
            }
            else if (player2Status == 1)
            {
                playBoard.print(player1, player2);
                std::cout << "Game over! The winner is " << player2.m_name << "\n";
                player2.m_point += 1;
                if (previousWinner == "Player 2")
                    player2.m_streak += 1;
                previousWinner = "Player 2";
                break;
            }
            else if (player1Status == 0 || player1Status == 0)
                if (playBoard.isFull())
                {
                    playBoard.print(player1, player2);
                    std::cout << "Game over! No winner in this match";
                    break;
                }
            
        }
        


        std::cout << "Play again? (y/n): \n";
        while (true)
        {
            std::getline(std::cin, choice, '\n');
            if (choice == "y" || choice == "n")
                break;
        }
        if (choice == "n")
                break;
    }
}