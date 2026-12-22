#pragma once
#include "../board/board.h"
#include <vector>
using BitBoard = uint64_t;
inline BitBoard squareMask[64];//a global variable car it used in all the files and classes
namespace masks{
        inline BitBoard fileA=0ULL;    
        inline BitBoard fileH=0ULL;    
        inline BitBoard fileB=0ULL;    
        inline BitBoard fileG=0ULL;    
        inline BitBoard rank1=0ULL;
        inline BitBoard rank2=0ULL;
        inline BitBoard rank3=0ULL;
        inline BitBoard rank6=0ULL;
        inline BitBoard rank7=0ULL;
        inline BitBoard rank8=0ULL;
        inline BitBoard castlingMask[64];
        inline BitBoard betweenSquares[240]={};//between Table that stores precomputed squares between two squares in the board 
}
struct magicUtils {
    static int bishop_shift_number[64];//shift numbers to generate index for bishop
    static int rook_shift_number[64];//shift numbers for rook
    static const BitBoard bishop_magicN[64];//ready bishop magic numbers for every square
    static const BitBoard rook_magicN[64];//ready rook magic numbers for every square
};
struct AttackTables {//LUT attack tables storage 
    static BitBoard kingAttacks[64];
    static BitBoard knightAttacks[64];
    static BitBoard pawnAttacks[2][64];//0 is white 1 is black 
    //i can use it like this pawnAttacks[side_to_move][square]
    static BitBoard bishopAttacks[64][512];
    static BitBoard rookAttacks[64][4096];
    static BitBoard bishopBlindAttacks[64];
    static BitBoard rookBlindAttacks[64];
};
class LUT_gen {
    private:
        // helpers and Masks generator
        int N;//number of squares slider can move 'a helper variable  in shiftGens'
        void initSqMask ();
        void masksGen();//init files and ranks
        static int x88Square(int& square);//small helper function 
        static BitBoard rotate(BitBoard& betweenMask,int& start);
        void BetweenTableGen();//init the betweenSquares table
        void bishopMaskGen();//init bishopBlindAttacks[]
        std::vector<BitBoard> occupancyGen(BitBoard bishopMask);//return a vector by all possible occupancy on the situation(square)
        BitBoard bishopAttacksGen(int sq,BitBoard occupancy);//generate attack bitboard with square and occupancy for bishop
        void bishopShiftGen(int N,int sq);//generate shift numbers for bishop
        void rookShiftGen(int N,int sq);//generate shift numbers for rook
        void rookMaskGen ();//init rookBlindAttacks[]
        BitBoard rookAttackGen(int square,BitBoard occupancy);//create attack bitboard with square and occupancy for rook
        //pieces gen 
        void kingGen();
        void knightGen();
        void pawnGen();
        void bishopGen();
        void rookGen();
    public:
        LUT_gen();
        static BitBoard queenAttacks(int square);//return squares queen can attack in the square by occupancy
        static BitBoard getBetweenSquares(int square1,int square2);//return squares between two pieces 
};