#include "board.h"
#include <iostream>

// === Constructor / Destructor ===
Board::Board() : kingWhite{nullptr}, kingBlack{nullptr}, moveCounter{0} {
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

            rowcells.emplace_back(myCell);
        }
        cells.emplace_back(std::move(rowCells));
    }
}

Board::~Board() { /* ... */ }

// === Copy Constructor ===
Board::Board(const Board &other)
    : kingWhite{nullptr}, kingBlack{nullptr}, moveCounter{other.moveCounter} {
    
    // Create new displays
    td = std::make_unique<TextDisplay>();
    gd = std::make_unique<GraphicsDisplay>();

    // Initialize 8x8 Grid with empty positions
    for (int i = 0; i < GRID_LENGTH; ++i) {
        std::vector<Cell> row;
        for (int j = 0; j < GRID_LENGTH; ++j) {
            Cell cell{Position{i, j}};

            // Attach observers to each cell
            cell.attach(td.get());
            cell.attach(gd.get());

            row.emplace_back(std::move(cell));
        }
        cells.emplace_back(std::move(row));
    }

    // Clone pieces onto board
    for (int i = 0; i < GRID_LENGTH; ++i) {
        for (int j = 0; j < GRID_LENGTH; ++j) {
            Piece *p = other.getPiece(Position{i, j});
            if (!p) continue;

            std::unique_ptr<Piece> clonedPiece = p->clone(); // TODO: Implement Piece::clone
            Colour c = clonedPiece->getColour();
            PieceType type = clonedPiece->getType();

            // Add to this board's activePieces
            activePieces.emplace_back(std::move(clonedPiece));
            Piece *rawPtr = activePieces.back().get();

            // Set piece into the cell
            cells[i][j].setPiece(rawPtr);

            // Track the kings
            if (type == PieceType::King) {
                if (c == Colour::White) kingWhite = &cells[i][j];
                else kingBlack = &cells[i][j];
            }
        }
    }
}

// === Getters/Setters ===
int Board::getMoveCounter() const {
    return moveCounter;
}

// === Core Logic ===
bool Board::isCheck(Colour c) const { /* ... */ }
bool Board::isCheckmate(Colour c) const { /* ... */ }
bool Board::isStalemate(Colour c) const { /* ... */ }

void Board::applyMove(Move m)
{
    // The cell the piece that is going to move
    Cell &mycell = cells.at(m.from.row).at(m.from.col - 97);

    // Vector of legal moves
    std::vector<LegalMove> mylegalmoves = mycell.getPiece()->getLegalMoves(m.from, *this);

    // find the legal move matching with Move m
    auto it = mylegalmoves.begin();
    for (; it != mylegalmoves.end(); ++it)
    {
        if ((*it).to == m.to)
        {
            break;
        }
    }

    if (it != mylegalmoves.end())
    {
        // moving the piece from one cell to another
        Cell &newcell = cells.at(m.to.row).at(m.to.col - 97);
        newcell.setPiece(mycell.getPiece());
        mycell.setPiece(nullptr);

        // handling en passant
        if ((*it).isEnPassant)
        {
            if (newcell.getPiece()->getColour() == Colour::White)
            {
                // make sure piece is stack allocated, otherwise have to delete
                cells.at(m.to.row - 1).at(m.to.col - 97).setPiece(nullptr);
            }
            else
            {
                cells.at(m.to.row + 1).at(m.to.col - 97).setPiece(nullptr);
            }
        }

        // handling castling
        else if ((*it).isCastling)
        {
        }

        // handling promotion
        else if ((*it).isPromotion)
        {
            if (m.promote_to == PieceType::Bishop)
            {
                // is piece field in cell heap allocated or stack allocated?
                // newcell.setPiece();
            }
        }
    }
}

// Places new piece onto Position pos
void Board::setPiece(PieceType pieceType, Colour c, Position pos) {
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

    if (pieceType == PieceType::King)
        if (c == Colour::White) kingWhite = &cells[pos.row][pos.col];
        else kingBlack = &cells[pos.row][pos.col];
}

// Places existing piece from a Position onto another
void Board::setPiece(Piece *piece, Position from, Position to) {
    // Remove piece from the original cell
    cells[from.row][from.col].removePiece();

    // Place piece in the new cell
    cells[to.row][to.col].setPiece(piece);

    // If the piece moved was a king, update the king pointer
    if (piece->getType() == PieceType::King) {
        if (piece->getColour() == Colour::White) kingWhite = &cells[to.row][to.col];
        else kingBlack = &cells[to.row][to.col];
    }
}

void Board::removePiece(Position pos) {
    cells[pos.row][pos.col].clearPiece();
}

Piece *Board::getPiece(Position pos) const {
    return cells[pos.row][pos.col].getPiece();
}

void Board::clearBoard() {
    for (int i = 0; i < GRID_LENGTH; ++i) {
        for (int j = 0; j < GRID_LENGTH; ++j) {
            removePiece(Position{i, j});
        }
    }
    activePieces.clear();
    kingWhite = nullptr;
    kingBlack = nullptr;
}

bool Board::isValidSetup() const
{ /* ... */}

void Board::resetToStandardSetup()
{
    // clearBoard();

    // Set major pieces for both sides
    for (int i = 0; i < 8; ++i)
    {
        char col = 'a' + i;

        // Pawns
        setPiece(PieceType::Pawn, Colour::White, Position{2, col});
        setPiece(PieceType::Pawn, Colour::Black, Position{7, col});
    }

    // White major pieces
    setPiece(PieceType::Rook, Colour::White, Position{1, 'a'});
    setPiece(PieceType::Knight, Colour::White, Position{1, 'b'});
    setPiece(PieceType::Bishop, Colour::White, Position{1, 'c'});
    setPiece(PieceType::Queen, Colour::White, Position{1, 'd'});
    setPiece(PieceType::King, Colour::White, Position{1, 'e'});
    setPiece(PieceType::Bishop, Colour::White, Position{1, 'f'});
    setPiece(PieceType::Knight, Colour::White, Position{1, 'g'});
    setPiece(PieceType::Rook, Colour::White, Position{1, 'h'});

    // Black major pieces
    setPiece(PieceType::Rook, Colour::Black, Position{8, 'a'});
    setPiece(PieceType::Knight, Colour::Black, Position{8, 'b'});
    setPiece(PieceType::Bishop, Colour::Black, Position{8, 'c'});
    setPiece(PieceType::Queen, Colour::Black, Position{8, 'd'});
    setPiece(PieceType::King, Colour::Black, Position{8, 'e'});
    setPiece(PieceType::Bishop, Colour::Black, Position{8, 'f'});
    setPiece(PieceType::Knight, Colour::Black, Position{8, 'g'});
    setPiece(PieceType::Rook, Colour::Black, Position{8, 'h'});
}

// === Display Utilities ===
std::ostream &operator<<(std::ostream &out, const Board &b)
{
    // Delegate to td->print or overload << on TextDisplay
    return out;
}