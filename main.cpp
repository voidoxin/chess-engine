#include <iostream>
#include <cstdint>
#include "include/board/board.h"
#include "include/move_generator/attack_tables.h"
#include "include/move_generator/move_generator.h"
#include <chrono>
using namespace std;
int main()
{
    auto start=chrono::high_resolution_clock::now();
    LUT_gen LUT;//a init all precomputed tables and masks
    Board board;//init the board by adding pieces to their start place
    MoveGen Gen;//an object used to control move generator 
    moveList depth1;
    Gen.CapMoveGen(depth1);
    Gen.QuMoveGen(depth1);
    board.print_board();
    auto end=chrono::high_resolution_clock::now();
    auto dur=end-start;
    cout<<"ms:"<<chrono::duration_cast<chrono::milliseconds>(dur).count()<<endl;
    cout<<"nano:"<<chrono::duration_cast<chrono::nanoseconds>(dur).count()<<endl;   
    for(int i=0;i<depth1.count;i++)//debugging
    {
        cout<<i<<"::"<<depth1.moves[i]<<endl;
    }
    cout<<Board_variables::occupied;
        return 0;
}