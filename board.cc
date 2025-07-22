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
void Board::createPiece(PieceType pieceType, Colour c, Position pos) {

    // Check if there's an existing King of Colour c, so that there are no duplicate Kings
    if (pieceType == PieceType::King)
        if (c == Colour::White && kingWhite) {
            std::cerr << "Invalid placement: White King already exists on the board." << std::endl;
            return;
        } else if (c == Colour::Black && kingBlack) {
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
        if (c == Colour::White) kingWhite = &cells[pos.row][pos.col];
        else kingBlack = &cells[pos.row][pos.col];
}

// Places existing piece from a Position onto another
void Board::setPiece(Piece *piece, Position pos) {
    // Place piece in the new cell
    cells[pos.row][pos.col].setPiece(piece);

    // If the piece moved was a king, update the king pointer
    if (piece->getType() == PieceType::King) {
        if (piece->getColour() == Colour::White) kingWhite = &cells[pos.row][pos.col];
        else kingBlack = &cells[pos.row][pos.col];
    }
}

// Moves a piece from a Position from to Position to
void Board::movePiece(Position from, Position to) {
    Piece *movingPiece = getPiece(from);
    if (!movingPiece) return;
    removePiece(from);
    setPiece(movingPiece, to);
}

Piece* Board::removePiece(Position pos) {
    Piece *removed = cells[pos.row][pos.col].getPiece();
    cells[pos.row][pos.col].clearPiece();
    return removed;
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

bool Board::isValidSetup() const {
    // Must have one white king and one black king
    if (!kingWhite || !kingBlack) return false;

    // Kings cannot be in check at setup
    if (isCheck(Colour::White) || isCheck(Colour::Black)) return false;

    // No pawns on first (row 0) or last row (row 7)
    for (int col = 0; col < GRID_LENGTH; ++col) {
        Piece *firstRowPiece = cells[0][col].getPiece();
        Piece *lastRowPiece = cells[7][col].getPiece();
        if ((firstRowPiece && firstRowPiece->getType() == PieceType::Pawn) ||
            (lastRowPiece && lastRowPiece->getType() == PieceType::Pawn)) {
            return false;
        }
    }

    return true;
}

void Board::resetToStandardSetup() {
    clearBoard();

    // Place pawns
    for (int col = 0; col < GRID_LENGTH; ++col) {
        createPiece(PieceType::Pawn, Colour::Black, Position{1, col}); // Black pawns (rank 7)
        createPiece(PieceType::Pawn, Colour::White, Position{6, col}); // White pawns (rank 2)
    }

    // Black back rank (rank 8)
    createPiece(PieceType::Rook,   Colour::Black, Position{0, 0});
    createPiece(PieceType::Knight, Colour::Black, Position{0, 1});
    createPiece(PieceType::Bishop, Colour::Black, Position{0, 2});
    createPiece(PieceType::Queen,  Colour::Black, Position{0, 3});
    createPiece(PieceType::King,   Colour::Black, Position{0, 4});
    createPiece(PieceType::Bishop, Colour::Black, Position{0, 5});
    createPiece(PieceType::Knight, Colour::Black, Position{0, 6});
    createPiece(PieceType::Rook,   Colour::Black, Position{0, 7});

    // White back rank (rank 1)
    createPiece(PieceType::Rook,   Colour::White, Position{7, 0});
    createPiece(PieceType::Knight, Colour::White, Position{7, 1});
    createPiece(PieceType::Bishop, Colour::White, Position{7, 2});
    createPiece(PieceType::Queen,  Colour::White, Position{7, 3});
    createPiece(PieceType::King,   Colour::White, Position{7, 4});
    createPiece(PieceType::Bishop, Colour::White, Position{7, 5});
    createPiece(PieceType::Knight, Colour::White, Position{7, 6});
    createPiece(PieceType::Rook,   Colour::White, Position{7, 7});
}

// === Display Utilities ===
std::ostream &operator<<(std::ostream &out, const Board &b)
{
    // Delegate to td->print or overload << on TextDisplay
    return out;
}