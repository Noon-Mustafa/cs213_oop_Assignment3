#include"Diamond.h"
#include<iostream>
#include<cmath>

bool DiamondBoard::insideDiamond(int row, int col)const{
    if (abs(row-3)+abs(col-3)<=3){
        return true;
    }else{
        return false;
    }
}

DiamondBoard::DiamondBoard()
:bgf::Board<char>(7,7,BLANK){
 for(int row =0; row<7; row++){
    for(int col=0; col<7; col++){
        if(!insideDiamond(row,col)){
            board[row][col]=BLOCKED;
        }
    } 
 }
}

bool DiamondBoard::update_board(const bgf::Move<char>&move){
    int x=move.get_x();
    int y=move.get_y();
    char sym=move.get_symbol();
    if(!in_bounds(x,y) || board[x][y]!=BLANK || !insideDiamond(x,y)){
        return false;
    }
    board[x][y]=sym;
    n_moves++;
    return true;
}   

std::vector<DiamondBoard::Line>DiamondBoard::collectLines(char sym, int line_length)const{
    std::vector<Line>lines;//for valid lines
    int directions[4][2]={
        {0,1},{1,0},{1,1},{1,-1}
    };

    for(int row=0; row<7; row++){
        for(int col=0; col<7; col++){
           for(int d=0; d<4 ;d++){
            bool valid=true;
            int dr=directions[d][0];
            int dc=directions[d][1];
            std::vector<std::pair<int ,int >> cells;
                        for(int step=0; step<line_length; step++){
                            int newrow= row+step*dr;
                            int newcol=col+step*dc;

                            if(!in_bounds(newrow,newcol) || !insideDiamond(newrow,newcol) || board[newrow][newcol]!=sym){
                                valid=false;
                                break;
                            }else{
                                cells.push_back({newrow,newcol});
                            }


            }
            if(valid){
                Line line;
                line.dir=d;
                line.cells=cells;
                lines.push_back(line);
            }
           }
        }
    }
    return lines;
}


bool DiamondBoard:: is_win(const bgf::Player<char>&player) const{
    char s=player.get_symbol();
    std::vector<Line> lines3 =collectLines(s,3);
    std::vector<Line> lines4 =collectLines(s,4);
    for(int l3=0;l3<lines3.size();l3++){
        for(int l4=0;l4<lines4.size();l4++){
            if(lines3[l3].dir!=lines4[l4].dir)
             return true;
                
        }
    }
    return false;
}   


 bool DiamondBoard::is_draw(const bgf::Player<char>&player) const{
   return  n_moves==25 && !is_win(player);
 }

std::vector<bgf::Move<char>>DiamondBoard::get_valid_moves(char symbol) const {
    std::vector <bgf::Move<char>> moves;
    moves.reserve(25-n_moves);
    for(int i=0;i<rows;i++){
        for(int j=0;j<columns;j++){
            if( insideDiamond(i,j)&& board[i][j]==BLANK ){
                moves.emplace_back(i,j,symbol);
            }
        }
    }
    return moves;
}

//smart ai
bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || !insideDiamond(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

//smart ai
DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char DiamondMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return 0;

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best = std::max(best, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best = std::min(best, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim = board->clone();
    if (!sim) return std::nullopt;

    auto candidates = sim->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim->update_board(move);
        int score = minimax(*sim, 1, false);
        sim->undo_move(move);
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI()
:bgf::ConsoleUI<char>(5) {

}

std::array<std::shared_ptr<bgf::Player<char>>,2>DiamondConsoleUI::setup_players(){
    auto create_player=[this](const std::string& label , char symbol) -> std::shared_ptr<bgf::Player<char>>{
        std::string name=prompt_player_name(label);
        bgf::PlayerType type=prompt_player_type(label);

        switch(type){
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name,symbol);
            case bgf::PlayerType::AI:
                 return std::make_shared<DiamondMinimaxPlayer>(name, symbol);

            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);

        }
    };
    return{
        create_player("Player X",'X'),
        create_player("Player O" ,'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>&player){
    int x,y;
     std::cout<<"\n"<<player.get_name()<<" ("<<player.get_symbol()<<"), enter x and y ";
    while(!(std::cin>>x>>y) || x<0 || x>6 || y<0 || y>6 ){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout<<"Invalid input, please enter two numbers between 0 and 6";
    }
    return bgf::Move<char>(x, y,player.get_symbol());
}

 