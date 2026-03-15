#include <vector>
#include <raylib.h>
#include <random>
using namespace std;

class Position
{
public:
  int row;
  int column;
  Position(int row, int column) : row(row), column(column) {}
};

// all diff colors
const Color darkGrey = {26, 31, 40, 255};
const Color green = {47, 230, 23, 255};
const Color red = {232, 18, 18, 255};
const Color orange = {226, 116, 17, 255};
const Color yellow = {237, 234, 4, 255};
const Color purple = {166, 0, 247, 255};
const Color cyan = {21, 204, 209, 255};
const Color blue = {13, 64, 216, 255};
const Color lightBlue = {59, 85, 162, 255};
const Color darkBlue = {44, 44, 127, 255};

vector<Color> GetCellColors()
{
  return {darkGrey, green, red, orange, yellow, purple, cyan, blue};//returns all colors(0 is empty)
}

class Block
{
  private:
  int sizeofcell;//square size
  int brstate;
  vector<Color> colors;
  int rowShift;
  int colShift;
public:
  Block()
  {
    sizeofcell = 30;//size in px
    brstate = 0;
    colors = GetCellColors();
    rowShift = 0;
    colShift = 0;
    id = 0;//to pick a color
  }

  const vector<Position> &GetCurrentShape() const
  {
    return cells[brstate];//current rotate state
  }

  void Draw(int changeinx, int changeiny, int alpha = 255)//alpha is for ghost piece
  {
    vector<Position> tiles = GetCellPositions();
    Color drawColor = colors[id];//get a color
    drawColor.a = alpha;

    for (Position item : tiles)//draw a sqaure with 1px gap
    {
      DrawRectangle(item.column * sizeofcell + changeinx,
                    item.row * sizeofcell + changeiny,
                    sizeofcell - 1, sizeofcell - 1, drawColor);
    }
  }

  int GetrowShift() const { return rowShift; }//getter for rowdiff
  int GetcolShift() const { return colShift; }//getter for coldiff

  void Move(int rows, int columns)
  {
    rowShift += rows;
    colShift += columns;
  }

  vector<Position> GetCellPositions()//current cell cordinates
  {
    vector<Position> tiles = cells[brstate];

    vector<Position> movedTiles;
    
    for (Position item : tiles)
    {
      movedTiles.push_back(Position(item.row + rowShift, item.column + colShift));
    }
    return movedTiles;
  }

  void Rotate()//cw
  {
    brstate++;

    if (brstate == (int)cells.size())//restart rotation
    {
      brstate = 0;
    }
  }

  void PreviousRotation()//if collides  or goes out of screen
  {
    brstate--;
    if (brstate == -1)
    {
      brstate = cells.size() - 1;
    }
  }

  int id;
  vector<vector<Position>> cells;
};

/// Block subclasses with direct initializer-list assignment (no push_back)

class IBlock : public Block {
public:
    IBlock() {
        id = 3;
        cells = {
            { Position(1, 0), Position(1, 1), Position(1, 2), Position(1, 3) },
            { Position(0, 2), Position(1, 2), Position(2, 2), Position(3, 2) },
            { Position(2, 0), Position(2, 1), Position(2, 2), Position(2, 3) },
            { Position(0, 1), Position(1, 1), Position(2, 1), Position(3, 1) }
        };
        Move(-1, 3);
    }
};

class JBlock : public Block {
public:
    JBlock() {
        id = 2;
        cells = {
            { Position(0, 0), Position(1, 0), Position(1, 1), Position(1, 2) },
            { Position(0, 1), Position(0, 2), Position(1, 1), Position(2, 1) },
            { Position(1, 0), Position(1, 1), Position(1, 2), Position(2, 2) },
            { Position(0, 1), Position(1, 1), Position(2, 0), Position(2, 1) }
        };
        Move(0, 3);
    }
};

class LBlock : public Block {
public:
    LBlock() {
        id = 1;
        cells = {
            { Position(0, 2), Position(1, 0), Position(1, 1), Position(1, 2) },
            { Position(0, 1), Position(1, 1), Position(2, 1), Position(2, 2) },
            { Position(1, 0), Position(1, 1), Position(1, 2), Position(2, 0) },
            { Position(0, 0), Position(0, 1), Position(1, 1), Position(2, 1) }
        };
        Move(0, 3);
    }
};

class OBlock : public Block {
public:
    OBlock() {
        id = 4;
        cells = {
            { Position(0, 0), Position(0, 1), Position(1, 0), Position(1, 1) }
        };
        Move(0, 4);
    }
};

class SBlock : public Block {
public:
    SBlock() {
        id = 5;
        cells = {
            { Position(0, 1), Position(0, 2), Position(1, 0), Position(1, 1) },
            { Position(0, 1), Position(1, 1), Position(1, 2), Position(2, 2) },
            { Position(1, 1), Position(1, 2), Position(2, 0), Position(2, 1) },
            { Position(0, 0), Position(1, 0), Position(1, 1), Position(2, 1) }
        };
        Move(0, 3);
    }
};

class TBlock : public Block {
public:
    TBlock() {
        id = 6;
        cells = {
            { Position(0, 1), Position(1, 0), Position(1, 1), Position(1, 2) },
            { Position(0, 1), Position(1, 1), Position(1, 2), Position(2, 1) },
            { Position(1, 0), Position(1, 1), Position(1, 2), Position(2, 1) },
            { Position(0, 1), Position(1, 0), Position(1, 1), Position(2, 1) }
        };
        Move(0, 3);
    }
};

class ZBlock : public Block {
public:
    ZBlock() {
        id = 7;
        cells = {
            { Position(0, 0), Position(0, 1), Position(1, 1), Position(1, 2) },
            { Position(0, 2), Position(1, 1), Position(1, 2), Position(2, 1) },
            { Position(1, 0), Position(1, 1), Position(2, 1), Position(2, 2) },
            { Position(0, 1), Position(1, 0), Position(1, 1), Position(2, 0) }
        };
        Move(0, 3);
    }
};


class Grid
{
  private:
  bool rowcompletion(int row)// to check if row complete
  {
    for (int column = 0; column < colnum; column++)
    {
      if (grid[row][column] == 0)
        return false;
    }
    return true;
  }

  void ClearRow(int row)//set row zero
  {
    for (int column = 0; column < colnum; column++)
    {
      grid[row][column] = 0;
    }
  }

  void MoveRowDown(int row, int rownum)//move it down how many were cleared
  {
    for (int column = 0; column < colnum; column++)
    {
      grid[row + rownum][column] = grid[row][column];
      grid[row][column] = 0;
    }
  }

  int rownum;
  int colnum;
  int sizeofcell;
  int grid[20][10];//2d array
  vector<Color> colors;
public:
  Grid()
  {
    rownum = 20;//gridrows
    colnum = 10;//grid cols
    sizeofcell = 30;
    Initialize();//all cells zero
    colors = GetCellColors();
  }

  void Initialize()// put zero
  {
    for (int row = 0; row < rownum; row++)
    {
      for (int column = 0; column < colnum; column++)
      {
        grid[row][column] = 0;
      }
    }
  }

  void Draw()//draw the grid
  {
    for (int row = 0; row < rownum; row++)
    {
      for (int column = 0; column < colnum; column++)
      {
        int valueofcell = grid[row][column];
        DrawRectangle(column * sizeofcell + 11, row * sizeofcell + 11,
                      sizeofcell - 1, sizeofcell - 1, colors[valueofcell]);
      }
    }
  }

  bool cellout(int row, int column)//check for not going outside
  {
    return row < 0 || row >= rownum || column < 0 || column >= colnum;
  }

  bool cellempty(int row, int column)
  {
    return grid[row][column] == 0;
  }

  void SetCell(int row, int column, int value)//used to finally lock the block
  {
    grid[row][column] = value;
  }

  int ClearFullRows()//after completing rows
  {
    int completed = 0;
    for (int row = rownum - 1; row >= 0; row--)
    {
      if (rowcompletion(row))
      {
        ClearRow(row);//row ura do
        completed++;
      }
      else if (completed > 0)
      {
        MoveRowDown(row, completed);//shift down
      }
    }
    return completed;
  }
};

class Game
{
  private:
  Grid grid;
  vector<Block> blocks;
  Block currentBlock;//falling block
  Block nextBlock;
  Block ghostBlock;
public:
  Game()
  {
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = generaterandomblock();
    nextBlock = generaterandomblock();
    gameOver = false;
    score = 0;
    TLines = 0;
    level = 1;
    NewGhostPos();
  }

  Block generaterandomblock()
  {
    if (blocks.empty())
    {
      blocks = GetAllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
  }

  vector<Block> GetAllBlocks()
  {
    return {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
  }

  void Draw()
  {
    grid.Draw();
    ghostBlock.Draw(11, 11, 100); // the shadow will always be first
    currentBlock.Draw(11, 11);

  
    const int panelX = 320, panelY = 385;
    const int pwitdth = 170, pheight = 180;
    const int sizeofcell = 30;

    const vector<Position> &shape = nextBlock.GetCurrentShape();//next shape cordinates
    int minrow = shape[0].row, maxrow = shape[0].row;
    int mincol = shape[0].column, maxcol = shape[0].column;
    for (int i = 1; i < (int)shape.size(); i++)
    {
      if (shape[i].row < minrow)
        minrow = shape[i].row;
      if (shape[i].row > maxrow)
        maxrow = shape[i].row;
      if (shape[i].column < mincol)
        mincol = shape[i].column;
      if (shape[i].column > maxcol)
        maxcol = shape[i].column;
    }

    int bwidth = (maxcol - mincol + 1) * sizeofcell;
    int bheight = (maxrow - minrow + 1) * sizeofcell;
    int changeinx = panelX + (pwitdth - bwidth) / 2 - mincol * sizeofcell;
    int changeiny = panelY + (pheight - bheight) / 2 - minrow * sizeofcell;
    changeinx -= nextBlock.GetcolShift() * sizeofcell;
    changeiny -= nextBlock.GetrowShift() * sizeofcell;
    nextBlock.Draw(changeinx, changeiny);
  }

  void CheckForInput(int keyPressed)
{
    if (gameOver && keyPressed != 0) // game over
    {
        gameOver = false;
        Reset();
    }

    if (keyPressed == KEY_LEFT)
    {
        MoveBlockLeft();
        NewGhostPos(); // shadow changes as well
    }
    else if (keyPressed == KEY_RIGHT)
    {
        MoveBlockRight();
        NewGhostPos();
    }
    else if (keyPressed == KEY_DOWN)
    {
        MoveBlockDown();
        NewGhostPos();
    }
    else if (keyPressed == KEY_UP)
    {
        RotateBlock();
        NewGhostPos();
    }
}


  void MoveBlockLeft()
  {
    if (!gameOver)//all these work as long as game isnt over
    {
      currentBlock.Move(0, -1);//one col left
      if (blockout() || !BlockFits())//if it leaves undo
      {
        currentBlock.Move(0, 1);
      }
    }
  }

  void MoveBlockRight()
  {
    if (!gameOver)
    {
      currentBlock.Move(0, 1);
      if (blockout() || !BlockFits())//same logic
      {
        currentBlock.Move(0, -1);
      }
    }
  }

  void MoveBlockDown()
  {
    if (!gameOver)
    {
      currentBlock.Move(1, 0);
      if (blockout() || !BlockFits())
      {
        currentBlock.Move(-1, 0);
        LockBlock();//lock and the next block would appear
      }
    }
  }

  bool blockout()
  {
    return blockout(currentBlock);
  }

  bool BlockFits()
  {
    return BlockFits(currentBlock);
  }

  bool blockout(Block &block)
  {
    vector<Position> tiles = block.GetCellPositions();//get curret position
    for (Position item : tiles)
    {
      if (grid.cellout(item.row, item.column))//if its outside 
        return true;
    }
    return false;//in bound
  }

  bool BlockFits(Block &block)
  {
    vector<Position> tiles = block.GetCellPositions();
    for (Position item : tiles)
    {
      if (!grid.cellempty(item.row, item.column))//check if block overlap
        return false;
    }
    return true;
  }

  void RotateBlock()
  {
    if (!gameOver)
    {
      currentBlock.Rotate();
      if (blockout() || !BlockFits())//if goes out of bounds undo
      {
        currentBlock.PreviousRotation();
      }
    }
  }

  void LockBlock()
  {
    vector<Position> tiles = currentBlock.GetCellPositions();
    for (Position item : tiles)//lock every tile(ie square means 4 tiles)
    {
      grid.SetCell(item.row, item.column, currentBlock.id);
    }
    currentBlock = nextBlock;
    if (!BlockFits())//if collision occurs u have game over hehe
    {
      gameOver = true;
    }
    nextBlock = generaterandomblock();// generate a new block
    int rowsCleared = grid.ClearFullRows();

    UpdateScore(rowsCleared, 1);//u clear a line u get points

    NewGhostPos();
  }

  void Reset()
  {
    grid.Initialize();       // clear the playfield
    blocks = GetAllBlocks(); // refill the “bag”
    currentBlock = generaterandomblock();
    nextBlock = generaterandomblock();
    gameOver = false;
    score = 0;        
    TLines = 0;  
    level = 1;        // back to level 1

    NewGhostPos(); // make new sh
  }

  void UpdateScore(int LCleared, int blocklock)
  {
    score += LCleared * 100;//line clear gets you 100 points each:)
    score += blocklock;
    TLines += LCleared;
    level = (TLines / 2) % 8 + 1;// level increases after every 2 lines
  }

double ChangeSpeed() const//change game speed
{
    double interval = 1.0;
    for (int i = 1; i < level; ++i)
        interval *= 0.3;//not by 10 percent it was too slow
    return interval;
}

  void NewGhostPos()
  {
    ghostBlock = currentBlock;//copy
    while (true)
    {
      ghostBlock.Move(1, 0);
      if (blockout(ghostBlock) || !BlockFits(ghostBlock))
      {
        ghostBlock.Move(-1, 0);//move to the bottom then break
        break;
      }
    }
  }

  bool gameOver;//check for game end
  int score;
  int TLines;//lines that were cleared
  int level;
};

static double lastdroptime = 0;//time of last drop

bool HasHappened(double interval)
{
  double currentTime = GetTime();
  if (currentTime - lastdroptime >= interval)
  {
    lastdroptime = currentTime;//reset the timer
    return true;
  }
  return false;
}
