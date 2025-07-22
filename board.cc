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
    gd = std::make_unique<GraphicsDisplay>();

    // Initialize the 8x8 grid of Cells
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        std::vector<Cell> rowCells;
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Cell myCell{Position{i, j}};

            // Attach observers to each cell
            myCell.attach(td.get());
            myCell.attach(gd.get());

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
    gd = std::make_unique<GraphicsDisplay>();

    // Initialize 8x8 Grid with empty positions
    for (int i = 0; i < GRID_LENGTH; ++i)
    {
        std::vector<Cell> row;
        for (int j = 0; j < GRID_LENGTH; ++j)
        {
            Cell cell{Position{i, j}};

            // Attach observers to each cell
            cell.attach(td.get());
            cell.attach(gd.get());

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

// === Getters/Setters ===
int Board::getMoveCounter() const
{
    return moveCounter;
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
            std::vector<LegalMove> mylegalmoves = currPiece->getLegalMoves((*colit).getPosition(), *this);
            for (auto it = mylegalmoves.begin(); it != mylegalmoves.end(); ++it)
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
    for (auto &row : cells) {
        for (auto &cell : row) {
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
    for (auto &row : cells) {
        for (auto &cell : row) {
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

bool Board::applyMove(Move m)
{
    Cell &mycell = cells.at(m.from.row).at(m.from.col);
    // check if mycell is not an empty cell
    if (mycell.getPiece() == nullptr)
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
        removePiece(m.to);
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

        // handle if the moved piece is king
        if (mycell.getPiece()->getType() == PieceType::King)
        {
            // if castle left
            if (m.to.col < m.from.col)
            {
                movePiece({m.from.row, 0}, {m.from.row, 3});
            }

            // if castle right
            else if (m.to.col > m.from.col)
            {
                movePiece({m.from.row, 7}, {m.from.row, 5});
            }
        }

        // handle if the moved piece is rook
        else if (mycell.getPiece()->getType() == PieceType::Rook)
        {
            // if castle left
            if (m.from.col == 0)
            {
                movePiece({m.from.row, 4}, {m.from.row, 2});
            }

            // if castle right
            else if (m.from.col == 7)
            {
                movePiece({m.from.row, 4}, {m.from.row, 6});
            }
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
            removePiece({m.to.row + 1, m.to.col});
        }

        // handle if colour is black
        else
        {
            removePiece({m.to.row - 1, m.to.col});
        }
    }

    // handle activity Promotion and Capture
    else if ((*it).activity == Activity::Promotion || (*it).activity == Activity::CapturePromotion)
    {
        // if activity is capture and promotion
        if ((*it).activity == Activity::CapturePromotion)
        {
            removePiece(m.to);
        }

        removePiece(m.from);
        // if the promoted piece is one of the dead pieces
        auto deadit = deadPieces.begin();
        for (; deadit != deadPieces.end(); ++deadit)
        {
            if ((*deadit)->getColour() == colour && (*deadit)->getType() == m.promote_to)
            {
                setPiece(*deadit, m.to);
                deadPieces.erase(deadit);
                return;
            }
        }

        // if the promoted piece is none of the dead pieces
        createPiece(m.promote_to, colour, m.to);
    }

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
    if (!movingPiece)
        return;
    removePiece(from);
    setPiece(movingPiece, to);

    // update king's position
    // (case 1: white king)
    if (movingPiece->getColour() == Colour::White)
    {
        kingWhite = &(cells.at(to.row).at(to.col));
    }

    // (case 2: black king)
    else
    {
        kingBlack = &(cells.at(to.row).at(to.col));
    }
}

Piece *Board::removePiece(Position pos)
{
    Piece *removed = cells[pos.row][pos.col].getPiece();
    deadPieces.emplace_back(removed);
    cells[pos.row][pos.col].clearPiece();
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

// === Display Utilities ===
std::ostream &operator<<(std::ostream &out, const Board &b)
{
    // Delegate to td->print or overload << on TextDisplay
    return out;
}