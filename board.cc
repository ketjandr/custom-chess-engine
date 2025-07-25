#include "board.h"
#include "king.h"
#include "queen.h"
#include "bishop.h"
#include "pawn.h"
#include "rook.h"
#include "knight.h"
#include <iostream>

// === Constructor / Destructor ===
Board::Board() : kingWhite{nullptr}, kingBlack{nullptr}, moveCounter{0}
{
    // Create display observers
    td = std::make_unique<TextDisplay>();
    // gd = std::make_unique<GraphicsDisplay>();

    // Initialize the 8x8 grid of Cells
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        std::vector<Cell> rowCells;
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Cell myCell{Position{i, j}};
            rowCells.emplace_back(myCell);
        }
        cells.emplace_back(std::move(rowCells));
    }
}

Board::~Board() { /* ... */ }

// === Copy Constructor ===
Board::Board(const Board &other)
    : kingWhite{nullptr}, kingBlack{nullptr}, moveCounter{other.moveCounter}
{
    // Create new displays
    td = std::make_unique<TextDisplay>();
    // gd = std::make_unique<GraphicsDisplay>();

    // Initialize 8x8 Grid with empty positions
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        std::vector<Cell> row;
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Cell cell{Position{i, j}};
            row.emplace_back(std::move(cell));
        }
        cells.emplace_back(std::move(row));
    }

    // Clone pieces onto board
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Piece *p = other.getPiece(Position{i, j});
            if (!p)
                continue;

            std::unique_ptr<Piece> clonedPiece = p->clone(); // TODO: Implement Piece::clone
            Colour c = clonedPiece->getColour();
            PieceType type = clonedPiece->getType();

            // Add to this board's activePieces
            activePieces.emplace_back(std::move(clonedPiece));
            Piece *rawPtr = activePieces.back().get();

            // Set piece into the cell
            cells[i][j].setPiece(rawPtr);

            // Track the kings
            if (type == PieceType::King)
            {
                if (c == Colour::White)
                    kingWhite = &cells[i][j];
                else
                    kingBlack = &cells[i][j];
            }
        }
    }
}

// === Copy Assignment Operator ===
Board &Board::operator=(const Board &other)
{
    if (this == &other)
        return *this; // Handle self-assignment

    // Clear current state
    cells.clear();
    activePieces.clear();
    kingWhite = nullptr;
    kingBlack = nullptr;
    moveCounter = other.moveCounter;

    // Save whether displays are enabled
    bool hasText = (td != nullptr);
    bool hasGraphics = (gd != nullptr);

    // Rebuild the 8x8 grid and attach observers
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        std::vector<Cell> row;
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Cell cell{Position{i, j}};
            if (hasText) cell.attach(td.get());
            if (hasGraphics) cell.attach(gd.get());
            row.emplace_back(cell);
        }
        cells.emplace_back(std::move(row));
    }

    // Copy pieces from other
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Piece *p = other.getPiece(Position{i, j});
            if (!p) {
                cells[i][j].clearPiece();
                continue;
            }

            std::unique_ptr<Piece> clonedPiece = p->clone();
            Colour c = clonedPiece->getColour();
            PieceType type = clonedPiece->getType();

            activePieces.emplace_back(std::move(clonedPiece));
            Piece *rawPtr = activePieces.back().get();

            cells[i][j].setPiece(rawPtr);

            if (type == PieceType::King)
            {
                if (c == Colour::White)
                    kingWhite = &cells[i][j];
                else
                    kingBlack = &cells[i][j];
            }
        }
    }

    return *this;
}

// === Getters/Setters ===
int Board::getMoveCounter() const
{
    return moveCounter;
}

void Board::setMoveCounter(int mc)
{
    moveCounter = mc;
}

// === Core Logic ===
bool Board::isCheck(Colour c) const
{
    Cell *king = kingWhite;
    // set the variable to obtain the king's position
    if (c == Colour::Black)
    {
        king = kingBlack;
    }

    // loop through all cells in the board
    for (auto rowit = cells.begin(); rowit != cells.end(); ++rowit)
    {
        for (auto colit = (*rowit).begin(); colit != (*rowit).end(); ++colit)
        {
            Piece *currPiece = (*colit).getPiece();

            // make sure cell not empty and ignore friendly pieces
            if (currPiece == nullptr || currPiece->getColour() == c)
            {
                continue;
            }

            // if cell not empty
            std::vector<LegalMove> myMoves = currPiece->getAllMoves((*colit).getPosition(), *this);
            for (auto it = myMoves.begin(); it != myMoves.end(); ++it)
            {
                if (((*it).activity == Activity::Capture || (*it).activity == Activity::CapturePromotion) &&
                    ((*it).to == king->getPosition()))
                {
                    return true;
                }
            }
        }
    }

    return false;
}

bool Board::isCheckmate(Colour c) const
{
    // check if king is currently in check (condition for checkmate)
    if (!isCheck(c))
    {
        return false;
    }

    // Check if there exists a legal move
    for (auto &row : cells)
    {
        for (auto &cell : row)
        {
            Piece *currPiece = cell.getPiece();
            // If cell is empty or currPiece belongs to the opponent, continue
            if (!currPiece || currPiece->getColour() != c)
                continue;

            std::vector<LegalMove> legalMoves = currPiece->getLegalMoves(cell.getPosition(), *this);
            // If there exists a legal move to do, then king isn't in checkmate
            if (!legalMoves.empty())
                return false;
        }
    }

    // return
    return true;
}

bool Board::isStalemate(Colour c) const
{
    // check if king is currently NOT in check (condition for stalemate)
    if (isCheck(c))
    {
        return false;
    }

    // Check if there exists a legal move
    for (auto &row : cells)
    {
        for (auto &cell : row)
        {
            Piece *currPiece = cell.getPiece();
            // If cell is empty or currPiece belongs to the opponent, continue
            if (!currPiece || currPiece->getColour() != c)
                continue;

            std::vector<LegalMove> legalMoves = currPiece->getLegalMoves(cell.getPosition(), *this);
            // If there exists a legal move to do, then king isn't in stalemate
            if (!legalMoves.empty())
                return false;
        }
    }

    // return
    return true;
}

bool Board::applyMove(Move m, Colour whoseMove)
{
    // Defensive bounds check
    if (m.from.row < 0 || m.from.row >= GRID_LENGTH || m.from.col < 0 || m.from.col >= GRID_LENGTH ||
        m.to.row < 0 || m.to.row >= GRID_LENGTH || m.to.col < 0 || m.to.col >= GRID_LENGTH)
    {
        return false;
    }

    Cell &mycell = cells.at(m.from.row).at(m.from.col);
    // check if mycell is not an empty cell and not moving opposing piece
    if (mycell.getPiece() == nullptr || mycell.getPiece()->getColour() != whoseMove)
    {
        return false;
    }

    // local variables
    std::vector<LegalMove> mylegalmoves = mycell.getPiece()->getLegalMoves(m.from, *this);
    Colour colour = mycell.getPiece()->getColour();

    // loop through all the legal moves to find the matching destination
    auto it = mylegalmoves.begin();
    for (; it != mylegalmoves.end(); ++it)
    {
        if ((*it).to == m.to)
        {
            break;
        }
    }

    // if matching destination does not exist
    if (it == mylegalmoves.end())
    {
        return false;
    }

    // handle activity capture
    if ((*it).activity == Activity::Capture)
    {
        Piece *capturedPiece = removePiece(m.to);
        if (capturedPiece)
        {
            if (capturedPiece->getColour() == Colour::White)
                capturedWhitePieces.emplace_back(capturedPiece);
            else
                capturedBlackPieces.emplace_back(capturedPiece);
        }
        movePiece(m.from, m.to);
    }

    // handle activity Nothing
    else if ((*it).activity == Activity::Nothing)
    {
        movePiece(m.from, m.to);
    }

    // handle activity Castling
    else if ((*it).activity == Activity::Castling)
    {
        // move the intended piece
        movePiece(m.from, m.to);

        // if castle left
        if (m.to.col < m.from.col)
        {
            // Move the rook to the appropriate square (long castles)
            movePiece({m.from.row, 0}, {m.from.row, 3});
        }

        // if castle right
        else if (m.to.col > m.from.col)
        {
            // Move the rook to the appropriate square (short castles)
            movePiece({m.from.row, 7}, {m.from.row, 5});
        }
    }

    // handle activity En Passant
    else if ((*it).activity == Activity::EnPassant)
    {
        // move the intended piece
        movePiece(m.from, m.to);

        // handle if colour is white
        if (colour == Colour::White)
        {
            Piece *capturedPiece = removePiece({m.to.row + 1, m.to.col});
            if (capturedPiece)
                capturedBlackPieces.emplace_back(capturedPiece);
        }

        // handle if colour is black
        else
        {
            Piece *capturedPiece = removePiece({m.to.row - 1, m.to.col});
            if (capturedPiece)
                capturedWhitePieces.emplace_back(capturedPiece);
        }
    }

    // handle activity Promotion and Capture
    else if ((*it).activity == Activity::Promotion || (*it).activity == Activity::CapturePromotion)
    {
        // if activity is capture and promotion
        if ((*it).activity == Activity::CapturePromotion)
        {
            Piece *capturedPiece = removePiece(m.to);
            if (capturedPiece)
            {
                if (capturedPiece->getColour() == Colour::White)
                    capturedWhitePieces.emplace_back(capturedPiece);
                else
                    capturedBlackPieces.emplace_back(capturedPiece);
            }
        }

        createPiece(m.promote_to, getPiece(m.from)->getColour(), m.to); // Create promoted piece
        removePiece(m.from);                                            // Remove old pawn but don't store in capturedPieces array (because it's promoted)
    }
    ++moveCounter;
    return true;
}

// Places new piece onto Position pos
void Board::createPiece(PieceType pieceType, Colour c, Position pos)
{
    // Check if there's an existing King of Colour c, so that there are no duplicate Kings
    if (pieceType == PieceType::King)
        if (c == Colour::White && kingWhite)
        {
            std::cerr << "Invalid placement: White King already exists on the board." << std::endl;
            return;
        }
        else if (c == Colour::Black && kingBlack)
        {
            std::cerr << "Invalid placement: Black King already exists on the board." << std::endl;
            return;
        }

    std::unique_ptr<Piece> p;

    if (pieceType == PieceType::King)
        p = std::make_unique<King>(c);
    else if (pieceType == PieceType::Queen)
        p = std::make_unique<Queen>(c);
    else if (pieceType == PieceType::Rook)
        p = std::make_unique<Rook>(c);
    else if (pieceType == PieceType::Bishop)
        p = std::make_unique<Bishop>(c);
    else if (pieceType == PieceType::Knight)
        p = std::make_unique<Knight>(c);
    else if (pieceType == PieceType::Pawn)
        p = std::make_unique<Pawn>(c);
    else
        return;

    activePieces.emplace_back(std::move(p));
    Piece *rawPtr = activePieces.back().get();
    cells[pos.row][pos.col].setPiece(rawPtr);

    // If piece created is King, set new ptr
    if (pieceType == PieceType::King)
        if (c == Colour::White)
            kingWhite = &cells[pos.row][pos.col];
        else
            kingBlack = &cells[pos.row][pos.col];
}

// Places existing piece from a Position onto another
void Board::setPiece(Piece *piece, Position pos)
{
    // Place piece in the new cell
    cells[pos.row][pos.col].setPiece(piece);

    // If the piece moved was a king, update the king pointer
    if (piece->getType() == PieceType::King)
    {
        if (piece->getColour() == Colour::White)
            kingWhite = &cells[pos.row][pos.col];
        else
            kingBlack = &cells[pos.row][pos.col];
    }
}

// Moves a piece from a Position from to Position to
void Board::movePiece(Position from, Position to)
{
    Piece *movingPiece = getPiece(from);

    // if moving piece is empty
    if (!movingPiece)
        return;

    // updating the moveCounter for that piece
    movingPiece->incrementMoveCounter();

    // updating TwoStep_MoveCounter for that piece if it is a pawn
    if (movingPiece->getType() == PieceType::Pawn &&
        movingPiece->getMoveCounter() == 1 &&
        std::abs(from.row - to.row) == 2)
    {
        Pawn *p = dynamic_cast<Pawn *>(movingPiece);
        p->setTwoStep_MoveCounter(moveCounter + 1);
    }

    // Moving the Piece
    removePiece(from);
    setPiece(movingPiece, to);
}

Piece *Board::removePiece(Position pos)
{
    Piece *removed = cells[pos.row][pos.col].getPiece();
    cells[pos.row][pos.col].clearPiece();

    // Check if the piece is a King, if so set the King ptr to nullptr
    if (removed && removed->getType() == PieceType::King)
    {
        if (removed->getColour() == Colour::White)
            kingWhite = nullptr;
        else
            kingBlack = nullptr;
    }

    return removed;
}

Piece *Board::getPiece(Position pos) const
{
    return cells[pos.row][pos.col].getPiece();
}

void Board::clearBoard()
{
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            removePiece(Position{i, j});
        }
    }
    activePieces.clear();
    capturedWhitePieces.clear();
    capturedBlackPieces.clear();
    kingWhite = nullptr;
    kingBlack = nullptr;
}

bool Board::isValidSetup() const
{
    // Must have one white king and one black king
    if (!kingWhite || !kingBlack)
        return false;

    // Kings cannot be in check at setup
    if (isCheck(Colour::White) || isCheck(Colour::Black))
        return false;

    // No pawns on first (row 0) or last row (row 7)
    for (int col = 0; col < GRID_LENGTH; ++col)
    {
        Piece *firstRowPiece = cells[0][col].getPiece();
        Piece *lastRowPiece = cells[7][col].getPiece();
        if ((firstRowPiece && firstRowPiece->getType() == PieceType::Pawn) ||
            (lastRowPiece && lastRowPiece->getType() == PieceType::Pawn))
        {
            return false;
        }
    }

    return true;
}

void Board::resetToStandardSetup()
{
    clearBoard();

    // Place pawns
    for (int col = 0; col < GRID_LENGTH; ++col)
    {
        createPiece(PieceType::Pawn, Colour::Black, Position{1, col}); // Black pawns (rank 7)
        createPiece(PieceType::Pawn, Colour::White, Position{6, col}); // White pawns (rank 2)
    }

    // Black back rank (rank 8)
    createPiece(PieceType::Rook, Colour::Black, Position{0, 0});
    createPiece(PieceType::Knight, Colour::Black, Position{0, 1});
    createPiece(PieceType::Bishop, Colour::Black, Position{0, 2});
    createPiece(PieceType::Queen, Colour::Black, Position{0, 3});
    createPiece(PieceType::King, Colour::Black, Position{0, 4});
    createPiece(PieceType::Bishop, Colour::Black, Position{0, 5});
    createPiece(PieceType::Knight, Colour::Black, Position{0, 6});
    createPiece(PieceType::Rook, Colour::Black, Position{0, 7});

    // White back rank (rank 1)
    createPiece(PieceType::Rook, Colour::White, Position{7, 0});
    createPiece(PieceType::Knight, Colour::White, Position{7, 1});
    createPiece(PieceType::Bishop, Colour::White, Position{7, 2});
    createPiece(PieceType::Queen, Colour::White, Position{7, 3});
    createPiece(PieceType::King, Colour::White, Position{7, 4});
    createPiece(PieceType::Bishop, Colour::White, Position{7, 5});
    createPiece(PieceType::Knight, Colour::White, Position{7, 6});
    createPiece(PieceType::Rook, Colour::White, Position{7, 7});
}

// To obtain active pieces for a certain colour (NEW)
std::vector<Piece *> Board::getActivePieces(Colour c) const
{
    std::vector<Piece *> pieces;
    for (auto it = activePieces.begin(); it != activePieces.end(); ++it)
    {
        if ((**it).getColour() == c)
        {
            Piece *p = (*it).get();
            pieces.emplace_back(p);
        }
    }
    return pieces;
}

// === Display Utilities ===
std::ostream &operator<<(std::ostream &out, const Board &b)
{
    if (b.td)
        out << *(b.td);
    return out;
}

void Board::enableTextDisplay() {
    if (!td) return;
    for (auto &row : cells) {
        for (auto &cell : row) {
            cell.attach(td.get());
        }
    }
}

void Board::enableGraphics() {
    if (!gd) {
        gd = std::make_unique<GraphicsDisplay>();
        for (auto &row : cells) {
            for (auto &cell : row) {
                cell.attach(gd.get());
                gd->notify(cell);  // optional: refresh initial state
            }
        }
    }
}
