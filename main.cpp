#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iomanip>
#include <conio.h>

using namespace std;

template <class T>
class Queue
{
private:
    int size;
    int rear;
    int front;
    T *ptr;

public:
    Queue(int s)
    {
        size = s;
        rear = 0;
        front = 0;
        ptr = new T[size];
    }

    ~Queue()
    {
        delete[] ptr;
    }

    void EnQueue(T value)
    {
        if (IsFull())
        {
            resize();
        }
        ptr[front++] = value;
    }

    T DeQueue()
    {
        if (IsEmpty())
        {
            cout << "Queue is Empty" << endl;
            return T();
        }
        return ptr[rear++];
    }

    bool IsFull()
    {
        return (front == size);
    }

    bool IsEmpty()
    {
        return (rear == front);
    }

    int length()
    {
        return (front - rear);
    }

    T peek(int index)
    {
        if (index >= 0 && (rear + index) < front)
        {
            return ptr[rear + index];
        }
        return T();
    }

    void clear()
    {
        rear = 0;
        front = 0;
    }

    void resize()
    {
        int newSize = size * 2;
        T *newPtr = new T[newSize];

        int idx = 0;
        for (int i = rear; i < front; i++)
        {
            newPtr[idx++] = ptr[i];
        }

        delete[] ptr;
        ptr = newPtr;
        size = newSize;
        front = idx;
        rear = 0;
    }
};

struct Cell
{
    bool mine;
    bool revealed;
    int neighborMines;
    bool flagged;
    int row;
    int col;

    Cell()
    {
        mine = false;
        revealed = false;
        flagged = false;
        neighborMines = 0;
        row = 0;
        col = 0;
    }

    Cell(int r, int c)
    {
        mine = false;
        revealed = false;
        flagged = false;
        neighborMines = 0;
        row = r;
        col = c;
    }
};

class Grid
{
private:
    Queue<Queue<Cell> *> *gridQueue;
    int rows;
    int cols;
    int totalMines;
    int revealedCells;
    Cell getCellAt(int r, int c)
    {
        if (!isValid(r, c))
            return Cell();
        Queue<Queue<Cell> *> *tempGrid = new Queue<Queue<Cell> *>(rows);

        for (int i = 0; i < rows; i++)
        {
            tempGrid->EnQueue(gridQueue->peek(i));
        }

        Cell result;
        for (int i = 0; i < rows; i++)
        {
            Queue<Cell> *rowQueue = tempGrid->peek(i);

            if (i == r)
            {
                result = rowQueue->peek(c);
                break;
            }
        }

        delete tempGrid;
        return result;
    }

    void setCellAt(int r, int c, Cell newCell)
    {
        if (!isValid(r, c))
            return;

        Queue<Queue<Cell> *> *newGrid = new Queue<Queue<Cell> *>(rows);

        for (int i = 0; i < rows; i++)
        {
            Queue<Cell> *oldRow = gridQueue->peek(i);
            Queue<Cell> *newRow = new Queue<Cell>(cols);

            for (int j = 0; j < cols; j++)
            {
                Cell cell = oldRow->peek(j);
                if (i == r && j == c)
                {
                    newRow->EnQueue(newCell);
                }
                else
                {
                    newRow->EnQueue(cell);
                }
            }
            newGrid->EnQueue(newRow);
        }

        for (int i = 0; i < rows; i++)
        {
            Queue<Cell> *oldRow = gridQueue->DeQueue();
            delete oldRow;
        }
        delete gridQueue;
        gridQueue = newGrid;
    }

    bool isValid(int r, int c)
    {
        return (r >= 0 && r < rows && c >= 0 && c < cols);
    }

    Queue<Cell> *getNeighbors(int r, int c)
    {
        Queue<Cell> *neighbors = new Queue<Cell>(8);
        int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

        for (int i = 0; i < 8; i++)
        {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (isValid(nr, nc))
            {
                neighbors->EnQueue(getCellAt(nr, nc));
            }
        }
        return neighbors;
    }

    int countNeighborMines(int r, int c)
    {
        Queue<Cell> *neighbors = getNeighbors(r, c);
        int count = 0;

        while (!neighbors->IsEmpty())
        {
            Cell neighbor = neighbors->DeQueue();
            if (neighbor.mine)
                count++;
        }

        delete neighbors;
        return count;
    }

public:
    Grid(int r, int c, int mines)
    {
        rows = r;
        cols = c;
        totalMines = mines;
        revealedCells = 0;

        gridQueue = new Queue<Queue<Cell> *>(rows);
        initializeGrid();
        placeMines();
        calculateNeighborMines();
    }
    ~Grid()
    {
        for (int i = 0; i < rows; i++)
        {
            Queue<Cell> *row = gridQueue->DeQueue();
            delete row;
        }
        delete gridQueue;
    }
    void initializeGrid()
    {
        for (int i = 0; i < rows; i++)
        {
            Queue<Cell> *rowQueue = new Queue<Cell>(cols);
            for (int j = 0; j < cols; j++)
            {
                rowQueue->EnQueue(Cell(i, j));
            }
            gridQueue->EnQueue(rowQueue);
        }
    }

    void placeMines()
    {
        srand(time(0));
        int placedMines = 0;
        while (placedMines < totalMines)
        {
            int r = rand() % rows;
            int c = rand() % cols;

            Cell cell = getCellAt(r, c);
            if (!cell.mine)
            {
                cell.mine = true;
                setCellAt(r, c, cell);
                placedMines++;
            }
        }
    }

    void calculateNeighborMines()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                Cell cell = getCellAt(i, j);
                if (!cell.mine)
                {
                    cell.neighborMines = countNeighborMines(i, j);
                    setCellAt(i, j, cell);
                }
            }
        }
    }

    bool revealCell(int r, int c)
    {
        Cell cell = getCellAt(r, c);

        if (cell.revealed || cell.flagged)
        {
            return true;
        }

        if (cell.mine)
        {
            cell.revealed = true;
            setCellAt(r, c, cell);
            return false;
        }

        Queue<Cell> *bfsQueue = new Queue<Cell>(rows * cols);
        bfsQueue->EnQueue(cell);

        while (!bfsQueue->IsEmpty())
        {
            Cell current = bfsQueue->DeQueue();

            Cell actualCell = getCellAt(current.row, current.col);

            if (actualCell.revealed)
                continue;

            actualCell.revealed = true;
            setCellAt(actualCell.row, actualCell.col, actualCell);
            revealedCells++;

            if (actualCell.neighborMines == 0)
            {
                int dr[] = {-1, -1, -1, 0, 0, 1, 1, 1};
                int dc[] = {-1, 0, 1, -1, 1, -1, 0, 1};

                for (int i = 0; i < 8; i++)
                {
                    int nr = actualCell.row + dr[i];
                    int nc = actualCell.col + dc[i];

                    if (isValid(nr, nc))
                    {
                        Cell neighbor = getCellAt(nr, nc);
                        if (!neighbor.revealed && !neighbor.mine && !neighbor.flagged)
                        {
                            bfsQueue->EnQueue(neighbor);
                        }
                    }
                }
            }
        }
        delete bfsQueue;
        return true;
    }

    void toggleFlag(int r, int c)
    {
        Cell cell = getCellAt(r, c);
        if (!cell.revealed)
        {
            cell.flagged = !cell.flagged;
            setCellAt(r, c, cell);
        }
    }

    bool checkWin()
    {
        return (revealedCells == (rows * cols - totalMines));
    }

    int getRows() { return rows; }
    int getCols() { return cols; }
    int getTotalMines() { return totalMines; }
    int getRevealedCells() { return revealedCells; }

    Cell getCell(int r, int c)
    {
        return getCellAt(r, c);
    }

    void revealAll()
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                Cell cell = getCellAt(i, j);
                cell.revealed = true;
                setCellAt(i, j, cell);
            }
        }
    }
};

class GameEngine
{
private:
    Grid *grid;
    bool gameover;
    bool gamewon;
    int difficulty;
    int rows, cols, mines;
    int moveCount;
    void setDifficulty()
    {
        cout << endl;
        cout << "1. Easy(8*8,10 mines)" << endl;
        cout << "2. Medium(12*12,20 mines)" << endl;
        cout << "3. hard(16*16,40 mines)" << endl;
        cout << "4. Expert(20*20,70 mines)" << endl;
        cout << "5. Custom" << endl;
        cout << "   Enter Choice" << endl;
        cin >> difficulty;
        switch (difficulty)
        {
        case 1:
            rows = 8;
            cols = 8;
            mines = 10;
            break;
        case 2:
            rows = 12;
            cols = 12;
            mines = 20;
            break;
        case 3:
            rows = 16;
            cols = 16;
            mines = 40;
            break;
        case 4:
            rows = 20;
            cols = 20;
            mines = 70;
            break;
        case 5:
            cout << "Enter rows(5-25):";
            cin >> rows;
            if (rows < 5)
            {
                rows = 5;
            }
            if (rows > 25)
            {
                rows = 25;
            }
            cout << "Enter Columns(5-25):";
            cin >> cols;
            if (cols < 5)
            {
                cols = 5;
            }
            if (cols > 25)
            {
                cols = 25;
            }
            cout << "Enter number of mines:";
            cin >> mines;
            if (mines >= rows * cols)
            {
                mines = (rows * cols) / 4;
                cout << "Too many mines!Set to" << mines << endl;
            }
            break;
        default:
            rows = 8;
            cols = 8;
            mines = 10;
            break;
        }
    }

public:
    GameEngine() : grid(nullptr), gameover(false), gamewon(false), moveCount(0) {}

    void initialized()
    {
        setDifficulty();
        grid = new Grid(rows, cols, mines);
        gameover = false;
        gamewon = false;
        moveCount = 0;
    }

    void processMove(int row, int col, char action)
    {
        if (gameover)
            return;

        moveCount++;

        if (action == 'r' || action == 'R')
        {
            bool safe = grid->revealCell(row, col);
            if (!safe)
            {
                gameover = true;
                gamewon = false;
                grid->revealAll();
            }
            else if (grid->checkWin())
            {
                gameover = true;
                gamewon = true;
            }
        }
        else if (action == 'f' || action == 'F')
        {
            grid->toggleFlag(row, col);
        }
    }
    bool isGameOver()
    {
        return gameover;
    }
    bool isGameWon()
    {
        return gamewon;
    }
    Grid *getGrid()
    {
        return grid;
    }
    int getMoveCount()
    {
        return moveCount;
    }
};

class Display
{
private:
    void printHeader()
    {
        cout << endl
             << "+=============================================================+" << endl;
        cout << "|                    MineeSweeperGame                         |" << endl;
        cout << "|               Using Queue Data Structure                    |" << endl;
        cout << "+=============================================================+" << endl;
    }

    void PrintInstructions()
    {
        cout << endl
             << "______________________________________________________________" << endl;
        cout << "|  Instructions:                                              |" << endl;
        cout << "|  Enter Row and Column to select a Cell                      |" << endl;
        cout << "|  Reveal all safe cells to win                               |" << endl;
        cout << "|  Avoid the Mines                                            |" << endl;
        cout << "|                                                             |" << endl;
        cout << "|  Legend                                                     |" << endl;
        cout << "|  #=Hidden Cell,  F=Flagged Cell                             |" << endl;
        cout << "|  *=Mines   0-8=Number of Adjacent Mines                     |" << endl;
        cout << "|_____________________________________________________________|" << endl;
    }

    void clearScreen()
    {
        #ifdef _WIN32
                system("cls");
        #else
                system("clear");
        #endif
    }

public:
    void DisplayWelcome()
    {
        printHeader();
        PrintInstructions();
    }
    void DisplayGrid(Grid *grid, bool revealMines = false)
    {
        int rows = grid->getRows();
        int cols = grid->getCols();

        for (int j = 0; j < cols+3; j++)
        {
            cout << "___";
        }

        cout<<"\n |    ";
        for (int j = 0; j < cols; j++)
        {
            cout << setw(3) << j;
        }
        cout << " |" << endl;
        for (int j = 0; j < cols+3; j++)
        {
            cout << "___";
        }
        cout << endl;
        for (int i = 0; i < rows; i++)
        {
            cout << "| " << i << " |";
            if(i/10 == 0) cout<<" ";
            for (int j = 0; j < cols; j++)
            {
                Cell cell = grid->getCell(i, j);
                cout << setw(3);
                if (cell.flagged && !cell.revealed)
                {
                    cout << "F";
                }
                else if (!cell.revealed && !revealMines)
                {
                    cout << "#";
                }
                else if (cell.mine)
                {
                    cout << "*";
                }
                else if (cell.neighborMines == 0)
                {
                    cout << " ";
                }
                else
                {
                    cout << cell.neighborMines ;
                }
            }
            cout << " |" << endl;
        }
        cout << "___";
        for (int j = 0; j < cols+2; j++)
        {
            cout << "___";
        }
        cout << endl;
        cout << endl
             << "          Statistics          " << endl;
        cout << "\tTotalMines: " << grid->getTotalMines() << endl;
        cout << "\tRevealed: " << grid->getRevealedCells() << "/" << (rows * cols - grid->getTotalMines()) << endl;
    }
    void DisplayGameOver(bool won, int moves)
    {
        if (won)
        {
            cout << endl
                 << "======================================" << endl;
            cout << "||          Congragulations          ||" << endl;
            cout << "||              You Won              ||" << endl;
            cout << "||                                   ||" << endl;
            cout << "||      Total Moves:" << setw(4) << moves 
                                         << "             ||" << endl;
            cout << "=======================================" << endl;
        }
        else
        {
            cout << endl
                 << "==========================================" << endl;
            cout << "||               Game Over              ||" << endl;
            cout << "||            You hit a mine            ||" << endl;
            cout << "||                                      ||" << endl;
            cout << "||         Total Mines:" << setw(4) << moves 
                                             <<"             ||" << endl;
            cout << "==========================================" << endl;
        }
    }
};


void sleep(int m){
    for(int i=0; i< m*210000; i++){}
}
int main(){
    Display display;
    GameEngine engine;
    string WelcomeMessage = "Welcome to my Game, Have a fun and enjoy the game";
    cout<<"\t\t\t\t\t";
    for(int i=0; i< WelcomeMessage.length(); i++){
        sleep(150);
        cout<<WelcomeMessage[i];
    }
    system("cls");
    char ch;
do{
    display.DisplayWelcome();
    cout << "\nPress e to exit or any key to continue";
    ch = getch();
    if(ch == 'e') return 0;
    engine.initialized();
    
    while (!engine.isGameOver()) {
        display.DisplayGrid(engine.getGrid());
        
        int row, col;
        char action;
        
        cout << "\n Enter your move:\n";
        cout << "Row: ";
        cin >> row;
        cout << "Column: ";
        cin >> col;
        cout << "Action (R = Reveal, F = Flag): ";
        cin >> action;
        
        // Validate input
        if (row < 0 || row >= engine.getGrid()->getRows() || 
            col < 0 || col >= engine.getGrid()->getCols()) {
            cout << "\n Invalid coordinates! Try again.\n";
            cout << "Press Enter to continue...";
            cin.ignore();
            cin.get();
            continue;
        }
        
        engine.processMove(row, col, action);
    }
    
    // Display final grid
    display.DisplayGrid(engine.getGrid(), true);
    display.DisplayGameOver(engine.isGameWon(), engine.getMoveCount());
    
    cout << "\nThank you for playing! ........\n";
}while(ch != 'e');
    
    return 0;
}