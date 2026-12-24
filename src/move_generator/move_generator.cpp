/*
    this file to generate Pseudo legal only moves on normal mode (quiet)or capture mode or check escaping mode 
*/
#include "../../include/move_generator/move_generator.h"
#include "../../include/move_generator/attack_tables.h"
using BitBoard=uint64_t;
using namespace Board_variables;
using namespace masks;
/*
flags in moves array in decimal
0:quiet move
1:Pawn double jump 
2:king-side castle
3:queen-side castle
4:captures
5:En-passant capture
8:promotion to knight
9:promotion to bishop
10:promotion to rook
11:promotion to queen
12:promotion to knight with capture
13:promotion to bishop with capture
14:promotion to rook with capture
15:promotion to queen with capture
*/
inline void MoveGen::addMove(int from,int to,int flag,moveList &depth)
{
    depth.moves[depth.count]=to|(from<<6)|(flag<<12);
    depth.count++;
}
inline int MoveGen::bishopIndexCalc(const int square)
{
    return (((occupied & AttackTables::bishopBlindAttacks[square])*magicUtils::bishop_magicN[square])>>magicUtils::bishop_shift_number[square]);//index formula by magic numbers
}
inline int MoveGen::rookIndexCalc(const int square)
{
    return (((occupied & AttackTables::rookBlindAttacks[square])*magicUtils::rook_magicN[square])>>magicUtils::rook_shift_number[square]);
}
inline BitBoard MoveGen::PieceAttacked(BitBoard& pieceSquares,int& color)
{
    BitBoard pieceSq=pieceSquares;
    int AttackedSq;
    BitBoard value=0ULL;
    while(pieceSq)
    {
        if(!color)
        {
            AttackedSq=__builtin_ctzll(pieceSq);
            value|=AttackTables::knightAttacks[AttackedSq]&board_table[static_cast<int>(pieces::Black_knights)];
            value|=AttackTables::bishopAttacks[AttackedSq][bishopIndexCalc(AttackedSq)]&(board_table[static_cast<int>(pieces::Black_bishops)]|board_table[static_cast<int>(pieces::Black_queen)]);
            value|=AttackTables::rookAttacks[AttackedSq][rookIndexCalc(AttackedSq)]&(board_table[static_cast<int>(pieces::Black_rooks)]|board_table[static_cast<int>(pieces::Black_queen)]);
            value|=AttackTables::pawnAttacks[color][AttackedSq]&board_table[static_cast<int>(pieces::Black_pawns)];
            value|=AttackTables::kingAttacks[AttackedSq] & board_table[static_cast<int>(pieces::Black_king)];
            pieceSq&=(pieceSq-1);
        }else
        {
            AttackedSq=__builtin_ctzll(pieceSq);
            value|=AttackTables::knightAttacks[AttackedSq]&board_table[static_cast<int>(pieces::White_knights)];
            value|=AttackTables::bishopAttacks[AttackedSq][bishopIndexCalc(AttackedSq)]&(board_table[static_cast<int>(pieces::White_bishops)]|board_table[static_cast<int>(pieces::White_queen)]);
            value|=AttackTables::rookAttacks[AttackedSq][rookIndexCalc(AttackedSq)]&(board_table[static_cast<int>(pieces::White_rooks)]|board_table[static_cast<int>(pieces::White_queen)]);
            value|=AttackTables::pawnAttacks[color][AttackedSq]&board_table[static_cast<int>(pieces::White_pawns)];
            value|=AttackTables::kingAttacks[AttackedSq] & board_table[static_cast<int>(pieces::White_king)];
            pieceSq&=(pieceSq-1);
        }
    }
    return value;
}
inline void MoveGen::knightCapGen(const BitBoard& knightSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard tempAttackTable;
    BitBoard knightSq=knightSquares;
    int square;
    int attackSquare;
    while(knightSq)
    {
        square=__builtin_ctzll(knightSq);
        tempAttackTable=AttackTables::knightAttacks[square]& enemy_pieces;
        while(tempAttackTable)
        {
            attackSquare=__builtin_ctzll(tempAttackTable);
            addMove(square,attackSquare,4,depth);//add capture move to moves list 4 flag is capture
            tempAttackTable&= (tempAttackTable-1);//remove square after add it to move list
        }
        knightSq&= (knightSq-1);
    }
}
inline void MoveGen::knightQuGen(const BitBoard& knightSquare,moveList &depth)
{
    BitBoard tempAttackTable;
    BitBoard knightSq=knightSquare;
    int square;
    int attackSquare;
    while(knightSq)
    {
        square=__builtin_ctzll(knightSq);
        tempAttackTable=AttackTables::knightAttacks[square]& ~occupied;
        while(tempAttackTable)
        {
            attackSquare=__builtin_ctzll(tempAttackTable);
            addMove(square,attackSquare,0,depth);//add quiet move to move list 0 flag is quiet 
            tempAttackTable&= (tempAttackTable-1);//remove square after add it to move list
        }
        knightSq&= (knightSq-1);
    }
}
inline void MoveGen::kingCapGen(const BitBoard& kingSquares,const BitBoard& enemy_pieces,moveList &depth)    
{
    BitBoard tempAttackTable;
    BitBoard kingSq=kingSquares;
    int square;
    int attackSquare;
    square=__builtin_ctzll(kingSq);
    tempAttackTable=AttackTables::kingAttacks[square]& enemy_pieces;
    while(tempAttackTable)
    {
            attackSquare=__builtin_ctzll(tempAttackTable);
            addMove(square,attackSquare,4,depth);//add capture move to moves list 4 flag is capture
            tempAttackTable&= (tempAttackTable-1);//remove square after add it to move list
    }
}
inline void MoveGen::kingQuGen(const BitBoard& kingSquares,moveList &depth)
{
    BitBoard tempAttackTable;
    BitBoard kingSq=kingSquares;
    int square;//king square
    int attackSquare;
    square=__builtin_ctzll(kingSq);
    tempAttackTable=AttackTables::kingAttacks[square]& ~occupied;
    //normal quiet move
    while(tempAttackTable)
    {
            attackSquare=__builtin_ctzll(tempAttackTable);
            addMove(square,attackSquare,0,depth);//add quiet move to moves list 0 flag is quiet
            tempAttackTable&= (tempAttackTable-1);//remove square after add it to move list
    }
}
inline void MoveGen::WhitekingCastleGen(moveList &depth)
{
    BitBoard kingSide=squareMask[E1] | squareMask[F1] | squareMask[G1];
    BitBoard queenSide=squareMask[E1] | squareMask[D1] | squareMask[C1];
    if((castlingRights & 1) && !(occupied & (squareMask[G1]|squareMask[F1])) && !PieceAttacked(kingSide,side_to_move))
    {
        addMove(E1,G1,2,depth);
    }
    if(castlingRights & 2 && !(occupied & (squareMask[B1]|squareMask[C1]|squareMask[D1])) && !PieceAttacked(queenSide,side_to_move))
    {
        addMove(E1,C1,3,depth);
    }
}
inline void MoveGen::BlackkingCastleGen(moveList &depth)
{
    BitBoard kingSide=squareMask[E8] | squareMask[F8] | squareMask[G8];
    BitBoard queenSide=squareMask[E8] | squareMask[D8] | squareMask[C8];
    if(castlingRights & 4 && !(occupied &occupied & (squareMask[G8]|squareMask[F8])) && !PieceAttacked(kingSide,side_to_move))
    {
        addMove(E8,G8,2,depth);
    }
    if(castlingRights & 8 && !(occupied & (squareMask[B8]|squareMask[C8]|squareMask[D8])) && !PieceAttacked(queenSide,side_to_move))
    {
        addMove(E8,C8,3,depth);
    }
}
inline void MoveGen::WhitePawnQuGen(moveList &depth)
{
    BitBoard OneStep=((board_table[static_cast<int>(pieces::White_pawns)]& ~rank7)<<8)& ~occupied;
    BitBoard doubleStep=((OneStep & rank3)<<8)& ~occupied;
    int attackSq;//square the pawn will be moved to
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq-8,attackSq,0,depth);
        OneStep&= (OneStep-1);
    }
    while(doubleStep)
    {
        attackSq=__builtin_ctzll(doubleStep);
        addMove(attackSq-16,attackSq,1,depth);
        doubleStep&= (doubleStep-1);
    }
    OneStep=((board_table[static_cast<int>(pieces::White_pawns)]& rank7)<<8)& ~occupied;
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq-8,attackSq,11,depth);//promotion to queen
        addMove(attackSq-8,attackSq,10,depth);//promotion to rook
        addMove(attackSq-8,attackSq,8,depth);//promotion to knight
        addMove(attackSq-8,attackSq,9,depth);//promotion to bishop
        OneStep&=(OneStep-1);
    }
}
inline void MoveGen::BlackPawnQuGen(moveList &depth)
{
    BitBoard OneStep=((board_table[static_cast<int>(pieces::Black_pawns)]& ~rank2)>>8)& ~occupied;
    BitBoard doubleStep=((OneStep & rank6)>>8)& ~occupied;
    int attackSq;
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq+8,attackSq,0,depth);
        OneStep&= (OneStep-1);
    }
    while(doubleStep)
    {
        attackSq=__builtin_ctzll(doubleStep);
        addMove(attackSq+16,attackSq,1,depth);
        doubleStep&= (doubleStep-1);
    }
    OneStep=((board_table[static_cast<int>(pieces::Black_pawns)]& rank2)>>8)& ~occupied;
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq+8,attackSq,11,depth);//promotion to queen
        addMove(attackSq+8,attackSq,10,depth);//promotion to rook
        addMove(attackSq+8,attackSq,8,depth);//promotion to knight
        addMove(attackSq+8,attackSq,9,depth);//promotion to bishop
        OneStep&=(OneStep-1);
    }
}
inline void MoveGen::WhitePawnCapGen(moveList &depth)
{   
    BitBoard PawnSq=board_table[static_cast<int>(pieces::White_pawns)] & ~rank7;//BitBoard of all white pawns on the board
    int PawnSquare;//the square of one pawn
    BitBoard attack_squares;
    int TheAttackSquare;
    BitBoard SqCanCap;
    BitBoard PawnsCanCap;
    while(PawnSq)//normal capture move
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[0][PawnSquare] & BlackPieces;
        while(attack_squares)
        {
            addMove(PawnSquare,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&= (PawnSq-1);
    }
    if(enPassantSq!=-1)//capture en passant
    {
        SqCanCap=AttackTables::pawnAttacks[1][enPassantSq];//i used the enemy pawn attacks in enPassant square to know square should pawn be to capture en passant
        PawnsCanCap=SqCanCap & board_table[static_cast<int>(pieces::White_pawns)];
        while(PawnsCanCap)
        {
            addMove(__builtin_ctzll(PawnsCanCap),enPassantSq,5,depth);
            PawnsCanCap&=(PawnsCanCap-1);
        }
    }
    PawnSq=board_table[static_cast<int>(pieces::White_pawns)] & rank7;
    while(PawnSq)//promotion with capture
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[0][PawnSquare]& BlackPieces;
        while(attack_squares)
        {
            TheAttackSquare=__builtin_ctzll(attack_squares);
            addMove(PawnSquare,TheAttackSquare,12,depth);
            addMove(PawnSquare,TheAttackSquare,13,depth);
            addMove(PawnSquare,TheAttackSquare,14,depth);
            addMove(PawnSquare,TheAttackSquare,15,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&=(PawnSq-1);
    }
}
inline void MoveGen::BlackPawnCapGen(moveList &depth)
{   
    BitBoard PawnSq=board_table[static_cast<int>(pieces::Black_pawns)] & ~rank2;//BitBoard of all white pawns on the board
    int PawnSquare;//the square of one pawn
    BitBoard attack_squares;
    int TheAttackSquare;
    BitBoard SqCanCap;
    BitBoard PawnsCanCap;
    while(PawnSq)//normal capture move
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[1][PawnSquare] & WhitePieces;
        while(attack_squares)
        {
            addMove(PawnSquare,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&= (PawnSq-1);
    }
    if(enPassantSq!=-1)//capture en passant
    {
        SqCanCap=AttackTables::pawnAttacks[0][enPassantSq];//i used the enemy pawn attacks in enPassant square to know square should pawn be to capture en passant
        PawnsCanCap=SqCanCap & board_table[static_cast<int>(pieces::Black_pawns)];
        while(PawnsCanCap)
        {
            addMove(__builtin_ctzll(PawnsCanCap),enPassantSq,5,depth);
            PawnsCanCap&=(PawnsCanCap-1);
        }
    }
    PawnSq=board_table[static_cast<int>(pieces::Black_pawns)] & rank2;
    while(PawnSq)//promotion with capture
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[1][PawnSquare]& WhitePieces;
        while(attack_squares)
        {
            TheAttackSquare=__builtin_ctzll(attack_squares);
            addMove(PawnSquare,TheAttackSquare,15,depth);
            addMove(PawnSquare,TheAttackSquare,14,depth);
            addMove(PawnSquare,TheAttackSquare,13,depth);
            addMove(PawnSquare,TheAttackSquare,12,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&=(PawnSq-1);
    }
}
inline void MoveGen::queenCapGen(const BitBoard& QueenSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard queenSquares=QueenSquares;
    BitBoard attack_squares;
    int queenSq;
    while(queenSquares)
    {
        queenSq=__builtin_ctzll(queenSquares);
        attack_squares=LUT_gen::queenAttacks(queenSq)& enemy_pieces;
        while(attack_squares)
        {
            addMove(queenSq,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        queenSquares&=(queenSquares-1);
    }
}
inline void MoveGen::queenQuGen(const BitBoard& QueenSquares,moveList &depth)
{
    BitBoard queenSquares=QueenSquares;
    BitBoard attack_squares;
    int queenSq;
    while(queenSquares)
    {
        queenSq=__builtin_ctzll(queenSquares);
        attack_squares=LUT_gen::queenAttacks(queenSq)& ~occupied;
        while(attack_squares)
        {
            addMove(queenSq,__builtin_ctzll(attack_squares),0,depth);
            attack_squares&=(attack_squares-1);
        }
        queenSquares&=(queenSquares-1);
    }
}
inline void MoveGen::bishopCapGen(const BitBoard& bishopSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard bishop_squares=bishopSquares;
    BitBoard attack_squares;
    int bishopSq;
    while(bishop_squares)
    {
        bishopSq=__builtin_ctzll(bishop_squares);
        attack_squares=AttackTables::bishopAttacks[bishopSq][bishopIndexCalc(bishopSq)]& enemy_pieces;
        while(attack_squares)
        {
            addMove(bishopSq,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        bishop_squares&=(bishop_squares-1);
    }
}
inline void MoveGen::bishopQuGen(const BitBoard& bishopSquares,moveList &depth)
{
    BitBoard bishop_squares=bishopSquares;
    BitBoard attack_squares;
    int bishopSq;
    while(bishop_squares)
    {
        bishopSq=__builtin_ctzll(bishop_squares);
        attack_squares=AttackTables::bishopAttacks[bishopSq][bishopIndexCalc(bishopSq)]& ~occupied;
        while(attack_squares)
        {
            addMove(bishopSq,__builtin_ctzll(attack_squares),0,depth);
            attack_squares&=(attack_squares-1);
        }
        bishop_squares&=(bishop_squares-1);
    }
}
inline void MoveGen::rookCapGen(const BitBoard& rookSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard rook_squares=rookSquares;
    int rookSq;
    BitBoard attack_squares;
    while(rook_squares)
    {
        rookSq=__builtin_ctzll(rook_squares);
        attack_squares=AttackTables::rookAttacks[rookSq][rookIndexCalc(rookSq)]& enemy_pieces;
        while(attack_squares)
        {
            addMove(rookSq,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        rook_squares&=(rook_squares-1);
    }
}
inline void MoveGen::rookQuGen(const BitBoard& rookSquares,moveList &depth)
{
    BitBoard rook_squares=rookSquares;
    int rookSq;
    BitBoard attack_squares;
    while(rook_squares)
    {
        rookSq=__builtin_ctzll(rook_squares);
        attack_squares=AttackTables::rookAttacks[rookSq][rookIndexCalc(rookSq)]& ~occupied;
        while(attack_squares)
        {
            addMove(rookSq,__builtin_ctzll(attack_squares),0,depth);
            attack_squares&=(attack_squares-1);
        }
        rook_squares&=(rook_squares-1);
    }
}
void MoveGen::QuMoveGen(moveList &depth)
{
    if(side_to_move)
    {
        knightQuGen(board_table[static_cast<int>(pieces::Black_knights)],depth);
        kingQuGen(board_table[static_cast<int>(pieces::Black_king)],depth);
        BlackkingCastleGen(depth);
        BlackPawnQuGen(depth);
        queenQuGen(board_table[static_cast<int>(pieces::Black_queen)],depth);
        bishopQuGen(board_table[static_cast<int>(pieces::Black_bishops)],depth);
        rookQuGen(board_table[static_cast<int>(pieces::Black_rooks)],depth);
        return;
    }
        knightQuGen(board_table[static_cast<int>(pieces::White_knights)],depth);
        kingQuGen(board_table[static_cast<int>(pieces::White_king)],depth);
        WhitekingCastleGen(depth);
        WhitePawnQuGen(depth);
        queenQuGen(board_table[static_cast<int>(pieces::White_queen)],depth);
        bishopQuGen(board_table[static_cast<int>(pieces::White_bishops)],depth);
        rookQuGen(board_table[static_cast<int>(pieces::White_rooks)],depth);
}
void MoveGen::CapMoveGen(moveList &depth)
{
    if(side_to_move)
    {
        knightCapGen(board_table[static_cast<int>(pieces::Black_knights)],WhitePieces,depth);
        kingCapGen(board_table[static_cast<int>(pieces::Black_king)],WhitePieces,depth);
        BlackPawnCapGen(depth);
        queenCapGen(board_table[static_cast<int>(pieces::Black_queen)],WhitePieces,depth);
        bishopCapGen(board_table[static_cast<int>(pieces::Black_bishops)],WhitePieces,depth);
        rookCapGen(board_table[static_cast<int>(pieces::Black_rooks)],WhitePieces,depth);
        return;
    }
        knightCapGen(board_table[static_cast<int>(pieces::White_knights)],BlackPieces,depth);
        kingCapGen(board_table[static_cast<int>(pieces::White_king)],BlackPieces,depth);
        WhitePawnCapGen(depth);
        queenCapGen(board_table[static_cast<int>(pieces::White_queen)],BlackPieces,depth);
        bishopCapGen(board_table[static_cast<int>(pieces::White_bishops)],BlackPieces,depth);
        rookCapGen(board_table[static_cast<int>(pieces::White_rooks)],BlackPieces,depth);
}
inline void MoveGen::kingCapCheckMoveGen(const int& kingSquare,const BitBoard& dangerSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard escapeSquares=AttackTables::kingAttacks[kingSquare]& (dangerSquares|enemy_pieces);
    while(escapeSquares)
    {
        addMove(kingSquare,__builtin_ctzll(escapeSquares),4,depth);
        escapeSquares&=(escapeSquares-1);
    }
}
inline void MoveGen::kingQuCheckMoveGen(const int& kingSquare,moveList &depth)
{
    BitBoard escapeSquares=AttackTables::kingAttacks[kingSquare]& ~occupied;
    while(escapeSquares)
    {
        addMove(kingSquare,__builtin_ctzll(escapeSquares),0,depth);
        escapeSquares&=(escapeSquares-1);
    }
}
inline void MoveGen::knightCapCheckMoveGen(BitBoard knightSquares,const BitBoard& dangerSquare,const BitBoard& blockSquares,moveList &depth)
{
    int knightSq;//square number of one knight 
    BitBoard SquaresCanMove;
    BitBoard SquaresCanGo=dangerSquare|((WhitePieces&blockSquares));
    while(knightSquares)
    {
        knightSq=__builtin_ctzll(knightSquares);
        SquaresCanMove=SquaresCanGo & AttackTables::knightAttacks[knightSq];
        while(SquaresCanMove)
        {
            addMove(knightSq,__builtin_ctzll(SquaresCanMove),4,depth);
            SquaresCanMove&=(SquaresCanMove-1);
        }
        knightSquares&=(knightSquares-1);
    }
}
inline void MoveGen::knightQuCheckMoveGen(BitBoard knightSquares,const BitBoard& blockSquares,moveList &depth)
{
    int knightSq;//square number of one knight 
    BitBoard SquaresCanMove;
    while(knightSquares)
    {
        knightSq=__builtin_ctzll(knightSquares);
        SquaresCanMove=blockSquares & AttackTables::knightAttacks[knightSq];
        while(SquaresCanMove)
        {
            addMove(knightSq,__builtin_ctzll(SquaresCanMove),0,depth);
            SquaresCanMove&=(SquaresCanMove-1);
        }
        knightSquares&=(knightSquares-1);
    }
}
inline void MoveGen::BlackPawnCapCheckGen(const BitBoard& dangerSquare,const BitBoard& blockSquares,moveList &depth)
{
    BitBoard PawnSq=board_table[static_cast<int>(pieces::Black_pawns)] & ~rank2;//BitBoard of all white pawns on the board
    int PawnSquare;//the square of one pawn
    BitBoard attack_squares;
    int TheAttackSquare;
    BitBoard SqCanCap;
    BitBoard PawnsCanCap;
    BitBoard SquaresCanGo=dangerSquare|((WhitePieces&blockSquares));
    while(PawnSq)//normal capture move
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[1][PawnSquare] & SquaresCanGo;
        while(attack_squares)
        {
            addMove(PawnSquare,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&= (PawnSq-1);
    }
    if(enPassantSq!=-1 && (squareMask[enPassantSq+8]==dangerSquare || (squareMask[enPassantSq]&blockSquares) ) )//capture en passant
    {
        SqCanCap=AttackTables::pawnAttacks[0][enPassantSq];
        //i used the enemy pawn attacks in enPassant square to know square should pawn be to capture en passant
        PawnsCanCap=SqCanCap & board_table[static_cast<int>(pieces::Black_pawns)];
        while(PawnsCanCap)
        {
            addMove(__builtin_ctzll(PawnsCanCap),enPassantSq,5,depth);
            PawnsCanCap&=(PawnsCanCap-1);
        }
    }//not sure about that todo later
    PawnSq=board_table[static_cast<int>(pieces::Black_pawns)] & rank2;
    while(PawnSq)//promotion with capture
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[1][PawnSquare]& SquaresCanGo;
        while(attack_squares)
        {
            TheAttackSquare=__builtin_ctzll(attack_squares);
            addMove(PawnSquare,TheAttackSquare,12,depth);
            addMove(PawnSquare,TheAttackSquare,13,depth);
            addMove(PawnSquare,TheAttackSquare,14,depth);
            addMove(PawnSquare,TheAttackSquare,15,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&=(PawnSq-1);
    }
}
inline void MoveGen::BlackPawnQuCheckGen(const BitBoard& blockSquares,moveList &depth)//same mechanism as BlackPawnQuGen
{
    BitBoard OneStep=((board_table[static_cast<int>(pieces::Black_pawns)]& ~rank2)>>8)&  ~occupied;
    BitBoard doubleStep=((OneStep & rank6)>>8)& (blockSquares& ~occupied);
    OneStep&=blockSquares;
    int attackSq;
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq+8,attackSq,0,depth);
        OneStep&= (OneStep-1);
    }
    while(doubleStep)
    {
        attackSq=__builtin_ctzll(doubleStep);
        addMove(attackSq+16,attackSq,1,depth);
        doubleStep&= (doubleStep-1);
    }
    OneStep=((board_table[static_cast<int>(pieces::Black_pawns)]& rank2)>>8)& (blockSquares& ~occupied);
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq+8,attackSq,11,depth);//promotion to queen
        addMove(attackSq+8,attackSq,10,depth);//promotion to rook
        addMove(attackSq+8,attackSq,8,depth);//promotion to knight
        addMove(attackSq+8,attackSq,9,depth);//promotion to bishop
        OneStep&=(OneStep-1);
    }   
}
inline void MoveGen::WhitePawnCapCheckGen(const BitBoard& dangerSquare,const BitBoard& blockSquares,moveList &depth)
{
    BitBoard PawnSq=board_table[static_cast<int>(pieces::White_pawns)] & ~rank7;//BitBoard of all white pawns on the board
    int PawnSquare;//the square of one pawn
    BitBoard attack_squares;
    int TheAttackSquare;
    BitBoard SqCanCap;
    BitBoard PawnsCanCap;
    BitBoard SquaresCanGo=dangerSquare|((BlackPieces&blockSquares));
    while(PawnSq)//normal capture move
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[0][PawnSquare] & SquaresCanGo;
        while(attack_squares)
        {
            addMove(PawnSquare,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&= (PawnSq-1);
    }
    if(enPassantSq!=-1 && (squareMask[enPassantSq-8]==dangerSquare || (squareMask[enPassantSq] & blockSquares) ) )//capture en passant
    {
        SqCanCap=AttackTables::pawnAttacks[1][enPassantSq];//i used the enemy pawn attacks in enPassant square to know square should pawn be to capture en passant
        PawnsCanCap=SqCanCap & board_table[static_cast<int>(pieces::White_pawns)];
        while(PawnsCanCap)
        {
            addMove(__builtin_ctzll(PawnsCanCap),enPassantSq,5,depth);
            PawnsCanCap&=(PawnsCanCap-1);
        }
    }
    PawnSq=board_table[static_cast<int>(pieces::White_pawns)] & rank7;
    while(PawnSq)//promotion with capture
    {
        PawnSquare=__builtin_ctzll(PawnSq);
        attack_squares=AttackTables::pawnAttacks[0][PawnSquare]& SquaresCanGo;
        while(attack_squares)
        {
            TheAttackSquare=__builtin_ctzll(attack_squares);
            addMove(PawnSquare,TheAttackSquare,15,depth);
            addMove(PawnSquare,TheAttackSquare,14,depth);
            addMove(PawnSquare,TheAttackSquare,13,depth);
            addMove(PawnSquare,TheAttackSquare,12,depth);
            attack_squares&=(attack_squares-1);
        }
        PawnSq&=(PawnSq-1);
    }
}
inline void MoveGen::WhitePawnQuCheckGen(const BitBoard& blockSquares,moveList &depth)
{
     BitBoard OneStep=((board_table[static_cast<int>(pieces::White_pawns)]& ~rank7)<<8)& ~occupied;
    BitBoard doubleStep=((OneStep & rank3)<<8)& (blockSquares& ~occupied);
    OneStep&=blockSquares;
    int attackSq;//square the pawn will be moved to
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq-8,attackSq,0,depth);
        OneStep&= (OneStep-1);
    }
    while(doubleStep)
    {
        attackSq=__builtin_ctzll(doubleStep);
        addMove(attackSq-16,attackSq,1,depth);
        doubleStep&= (doubleStep-1);
    }
    OneStep=((board_table[static_cast<int>(pieces::White_pawns)]& rank7)<<8)& (blockSquares& ~occupied);
    while(OneStep)
    {
        attackSq=__builtin_ctzll(OneStep);
        addMove(attackSq-8,attackSq,11,depth);//promotion to queen
        addMove(attackSq-8,attackSq,10,depth);//promotion to rook
        addMove(attackSq-8,attackSq,8,depth);//promotion to knight
        addMove(attackSq-8,attackSq,9,depth);//promotion to bishop
        OneStep&=(OneStep-1);
    }
}
inline void MoveGen::queenCapCheckGen(BitBoard queenSquares,const BitBoard& dangerSquare,const BitBoard& blockSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard attack_squares;
    int queenSq;
    while(queenSquares)
    {
        queenSq=__builtin_ctzll(queenSquares);
        attack_squares=LUT_gen::queenAttacks(queenSq)& (dangerSquare|(enemy_pieces&blockSquares));
        while(attack_squares)
        {
            addMove(queenSq,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        queenSquares&=(queenSquares-1);
    }   
}
inline void MoveGen::queenQuCheckGen(BitBoard queenSquares,const BitBoard& blockSquares,moveList &depth)
{
    BitBoard attack_squares;
    int queenSq;
    while(queenSquares)
    {
        queenSq=__builtin_ctzll(queenSquares);
        attack_squares=LUT_gen::queenAttacks(queenSq)& (blockSquares & ~occupied);
        while(attack_squares)
        {
            addMove(queenSq,__builtin_ctzll(attack_squares),0,depth);
            attack_squares&=(attack_squares-1);
        }
        queenSquares&=(queenSquares-1);
    }   
}
inline void MoveGen::bishopCapCheckGen(BitBoard bishop_squares,const BitBoard& dangerSquare,const BitBoard& blockSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    BitBoard attack_squares;
    int bishopSq;
    while(bishop_squares)
    {
        bishopSq=__builtin_ctzll(bishop_squares);
        attack_squares=AttackTables::bishopAttacks[bishopSq][bishopIndexCalc(bishopSq)]& (dangerSquare|(blockSquares&enemy_pieces));
        while(attack_squares)
        {
            addMove(bishopSq,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        bishop_squares&=(bishop_squares-1);
    }
}
inline void MoveGen::bishopQuCheckGen(BitBoard bishop_squares,const BitBoard& blockSquares,moveList &depth)
{
    BitBoard attack_squares;
    int bishopSq;
    while(bishop_squares)
    {
        bishopSq=__builtin_ctzll(bishop_squares);
        attack_squares=AttackTables::bishopAttacks[bishopSq][bishopIndexCalc(bishopSq)]& (blockSquares & ~occupied);
        while(attack_squares)
        {
            addMove(bishopSq,__builtin_ctzll(attack_squares),0,depth);
            attack_squares&=(attack_squares-1);
        }
        bishop_squares&=(bishop_squares-1);
    }
}
inline void MoveGen::rookCapCheckGen(BitBoard rook_squares,const BitBoard& dangerSquare,const BitBoard& blockSquares,const BitBoard& enemy_pieces,moveList &depth)
{
    int rookSq;
    BitBoard attack_squares;
    while(rook_squares)
    {
        rookSq=__builtin_ctzll(rook_squares);
        attack_squares=AttackTables::rookAttacks[rookSq][rookIndexCalc(rookSq)]& (dangerSquare|(blockSquares&enemy_pieces));
        while(attack_squares)
        {
            addMove(rookSq,__builtin_ctzll(attack_squares),4,depth);
            attack_squares&=(attack_squares-1);
        }
        rook_squares&=(rook_squares-1);
    }
}
inline void MoveGen::rookQuCheckGen(BitBoard rook_squares,const BitBoard& blockSquares,moveList &depth)
{
    int rookSq;
    BitBoard attack_squares;
    while(rook_squares)
    {
        rookSq=__builtin_ctzll(rook_squares);
        attack_squares=AttackTables::rookAttacks[rookSq][rookIndexCalc(rookSq)]& blockSquares & ~occupied;
        while(attack_squares)
        {
            addMove(rookSq,__builtin_ctzll(attack_squares),0,depth);
            attack_squares&=(attack_squares-1);
        }
        rook_squares&=(rook_squares-1);
    }
}
void MoveGen::CapCheckMoveGen(moveList &depth)
{
    int kingSquare;
    BitBoard dangerSquare;
    int checkN;
    BitBoard blockSquares;
    if(side_to_move)
    {
        kingSquare=__builtin_ctzll(board_table[static_cast<int>(pieces::Black_king)]);
        dangerSquare=PieceAttacked(squareMask[kingSquare],side_to_move);
        checkN=__builtin_popcountll(dangerSquare);//number of checks on the king 
        kingCapCheckMoveGen(kingSquare,dangerSquare,WhitePieces,depth);
        if(checkN==1)//if the check is not double and the danger piece is not a knight 
        {
            blockSquares=(LUT_gen::getBetweenSquares(kingSquare,__builtin_ctzll(dangerSquare)))*!(MailBox[__builtin_ctzll(dangerSquare)]==pieces::White_knights);
            //!(MailBox[__builtin_ctzll(dangerSquare)]==pieces::Black_knights) is 0 only if the danger piece is knight 
            //so blockSquares are 0 if the piece is knight
            knightCapCheckMoveGen(board_table[static_cast<int>(pieces::Black_knights)],dangerSquare,blockSquares,depth);
            BlackPawnCapCheckGen(dangerSquare,blockSquares,depth);
            queenCapCheckGen(board_table[static_cast<int>(pieces::Black_queen)],dangerSquare,blockSquares,WhitePieces,depth);
            bishopCapCheckGen(board_table[static_cast<int>(pieces::Black_bishops)],dangerSquare,blockSquares,WhitePieces,depth);
            rookCapCheckGen(board_table[static_cast<int>(pieces::Black_rooks)],dangerSquare,blockSquares,WhitePieces,depth);
        }
        //if double check all ready king check moves are created there is no other moves
    }else
    {
        kingSquare=__builtin_ctzll(board_table[static_cast<int>(pieces::White_king)]);
        dangerSquare=PieceAttacked(squareMask[kingSquare],side_to_move);
        checkN=__builtin_popcountll(dangerSquare);
        kingCapCheckMoveGen(kingSquare,dangerSquare,BlackPieces,depth);
        if(checkN==1)
        {
            blockSquares=(LUT_gen::getBetweenSquares(kingSquare,__builtin_ctzll(dangerSquare)))*!(MailBox[__builtin_ctzll(dangerSquare)]==pieces::Black_knights);
            knightCapCheckMoveGen(board_table[static_cast<int>(pieces::White_knights)],dangerSquare,blockSquares,depth);
            WhitePawnCapCheckGen(dangerSquare,blockSquares,depth);
            queenCapCheckGen(board_table[static_cast<int>(pieces::White_queen)],dangerSquare,blockSquares,BlackPieces,depth);
            bishopCapCheckGen(board_table[static_cast<int>(pieces::White_bishops)],dangerSquare,blockSquares,BlackPieces,depth);
            rookCapCheckGen(board_table[static_cast<int>(pieces::White_rooks)],dangerSquare,blockSquares,BlackPieces,depth);
        }
    }
}
void MoveGen::QuCheckMoveGen(moveList &depth)
{
    int kingSquare;
    BitBoard dangerSquare;
    int checkN;
    BitBoard blockSquares;
    if(side_to_move)
    {
        kingSquare=__builtin_ctzll(board_table[static_cast<int>(pieces::Black_king)]);
        dangerSquare=PieceAttacked(squareMask[kingSquare],side_to_move);
        checkN=__builtin_popcountll(dangerSquare);//number of checks on the king 
        kingQuCheckMoveGen(kingSquare,depth);//because it should be done in normal check or double check
        if(checkN==1)//if the check is not double and the danger piece is not a knight 
        {
            blockSquares=(LUT_gen::getBetweenSquares(kingSquare,__builtin_ctzll(dangerSquare)))*!(MailBox[__builtin_ctzll(dangerSquare)]==pieces::White_knights);
            //!(MailBox[__builtin_ctzll(dangerSquare)]==pieces::Black_knights) is 0 only if the danger piece is knight 
            //so blockSquares are 0 if the piece is knight
            knightQuCheckMoveGen(board_table[static_cast<int>(pieces::Black_knights)],blockSquares,depth);
            BlackPawnQuCheckGen(blockSquares,depth);
            queenQuCheckGen(board_table[static_cast<int>(pieces::Black_queen)],blockSquares,depth);
            bishopQuCheckGen(board_table[static_cast<int>(pieces::Black_bishops)],blockSquares,depth);
            rookQuCheckGen(board_table[static_cast<int>(pieces::Black_rooks)],blockSquares,depth);
        }
        //if double check all ready king check moves are created there is no other moves
    }else
    {
        kingSquare=__builtin_ctzll(board_table[static_cast<int>(pieces::White_king)]);
        dangerSquare=PieceAttacked(squareMask[kingSquare],side_to_move);
        checkN=__builtin_popcountll(dangerSquare);
        kingQuCheckMoveGen(kingSquare,depth);
        if(checkN==1)
        {
            blockSquares=(LUT_gen::getBetweenSquares(kingSquare,__builtin_ctzll(dangerSquare)))*!(MailBox[__builtin_ctzll(dangerSquare)]==pieces::Black_knights);
            knightQuCheckMoveGen(board_table[static_cast<int>(pieces::White_knights)],blockSquares,depth);
            WhitePawnQuCheckGen(blockSquares,depth);
            queenQuCheckGen(board_table[static_cast<int>(pieces::White_queen)],blockSquares,depth);
            bishopQuCheckGen(board_table[static_cast<int>(pieces::White_bishops)],blockSquares,depth);
            rookQuCheckGen(board_table[static_cast<int>(pieces::White_rooks)],blockSquares,depth);
        }
    }    
}