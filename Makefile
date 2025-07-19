CXX = g++-14
CXXFLAGS = -std=c++20 -Wall -Werror=vla -MMD

TEXT_EXEC = chess_text
FULL_EXEC = chess_full

COMMON_OBJECTS = \
  main.o \
  board.o \
  cell.o \
  piece.o \
  king.o \
  queen.o \
  rook.o \
  bishop.o \
  knight.o \
  pawn.o \
  textdisplay.o \
  subject.o

GRAPHICS_OBJECTS = graphicsdisplay.o window.o

DEPENDS = ${COMMON_OBJECTS:.o=.d} ${GRAPHICS_OBJECTS:.o=.d}

# Build text-only version
# use "make chess_text" to build
${TEXT_EXEC}: ${COMMON_OBJECTS}
	${CXX} ${CXXFLAGS} ${COMMON_OBJECTS} -o ${TEXT_EXEC}

# Build full (text + graphics) version
# use "make chess_full" to build
${FULL_EXEC}: ${COMMON_OBJECTS} ${GRAPHICS_OBJECTS}
	${CXX} ${CXXFLAGS} ${COMMON_OBJECTS} ${GRAPHICS_OBJECTS} -o ${FULL_EXEC} -lX11

-include ${DEPENDS}

.PHONY: clean

clean:
	rm -f ${COMMON_OBJECTS} ${GRAPHICS_OBJECTS} ${TEXT_EXEC} ${FULL_EXEC} ${DEPENDS}
