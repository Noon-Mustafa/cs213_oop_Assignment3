#include"Numerical_Game.h"
#include <vector>
#include<array>
#include<memory>
#include<optional>
#include<string>

bool NumericalBoard::is_total15(int a, int b, int c)const{
    if(a+b+c==15) return true;
    else return false;
}

NumericalBoard::NumericalBoard()
:bgf::Board<int>(3,3,BLANK){

}

bool NumericalBoard::is_validnumber(int num, int turnindex) const{
    if(num<1 || num>9){
        return false;
    }
    for (int i=0; i<usednumbers.size(); i++ ){
        if(num==usednumbers[i]) return false;
    }
    if (turnindex%2==0 && num%2==0) {
        return false;
    }
    else if (turnindex%2!=0 && num%2!=0){
        return false;
}
return true;
}

bool NumericalBoard::update_board(const bgf::Move<int>&move){
    int x= move.get_x();
    int y= move.get_y();
    int sym=move.get_symbol();

    if(!in_bounds(x,y) || board[x][y] != BLANK){
        return false;
    }
    
    if(!is_validnumber(sym,n_moves)){
        return false;
    }

    usednumbers.push_back(sym);

    board[x][y] =sym;
    ++ n_moves;
    return true;

}

bool NumericalBoard::is_win(const bgf::Player<int>&player)const{
    
    for(int i=0; i<3; i++){

        if((board[i][0]!=BLANK && board[i][1]!=BLANK && board[i][2]!=BLANK 
            &&is_total15(board[i][0],board[i][1],board[i][2])) ||

            (board[0][i]!=BLANK && board[1][i]!=BLANK && board[2][i]!=BLANK 
            &&is_total15(board[0][i],board[1][i],board[2][i]))||

            (board[0][0]!=BLANK && board[1][1]!=BLANK && board[2][2]!=BLANK 
            &&is_total15(board[0][0],board[1][1],board[2][2])) ||

            (board[0][2]!=BLANK && board[1][1]!=BLANK && board[2][0]!=BLANK 
            &&is_total15(board[0][2],board[1][1],board[2][0])) )

        {
            return true;
        }
    }
    return false;
   
}

bool NumericalBoard::is_draw(const bgf::Player<int>&player)const{
    return n_moves==9 && !is_win(player);
}

std::vector <bgf::Move<int>>NumericalBoard::get_valid_moves(int symbol) const {
    std::vector <bgf::Move<int>> moves;
    (void) symbol;
    moves.reserve(9-n_moves);
    for(int i=0; i<rows; i++){
        for(int j=0; j<columns; j++){
            if(board[i][j]==BLANK){
                for (int num=1;num<=9;num++){
                    if(is_validnumber(num,n_moves)){
                        moves.emplace_back(i,j,num);
                    }
                }
            }
        }
    }
    return moves;

}

NumericalConsoleUI::NumericalConsoleUI()
:bgf::ConsoleUI<int>(3){

}

std::array<std::shared_ptr<bgf::Player<int>>,2>NumericalConsoleUI:: setup_players(){
    auto create_player= [this] (const std::string& label , int symbol) -> std::shared_ptr<bgf::Player<int>>{
        std::string name=prompt_player_name(label);
        bgf::PlayerType type=prompt_player_type(label);

        switch(type){
            case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name,symbol);
            case bgf::PlayerType::AI:
            std::cout<<"Smart Ai is not implemented yet, using Random Player instead\n ";
            return  std::make_shared<bgf::RandomPlayer<int>>(name,symbol);
            case bgf::PlayerType::HUMAN:
            default:
            return std::make_shared<bgf::Player<int>>(name,symbol,bgf::PlayerType::HUMAN);
        }
    };
    return{
        create_player("Player odd", 1),
        create_player("Player even",2)
    };

}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>&player){
    int x,y,num;
    std::cout<<"\n"<<player.get_name()<<" ("<<player.get_symbol()<<"), enter x and y and number";
    std::cin>>x>>y>>num;
    return bgf::Move<int>(x, y, num);

}





