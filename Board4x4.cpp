#include "Board4x4.h"
#include <cstdlib>

std::vector<bgf::Move<char>> Board4x4::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> valid_moves;

    int dx[]= {-1, 0, 1, 0};
    int dy[]= {0, 1, 0, -1};

    for (int i= 0; i< rows; ++i) {
        for (int j= 0; j< columns; ++j) {
            if (board[i][j]== symbol) {
                for (int k= 0; k< 4; ++k) {
                    int new_x= i+ dx[k];
                    int new_y= j+ dy[k];
                    if (in_bounds(new_x, new_y) && board[new_x][new_y]== '.') {
                        valid_moves.push_back(bgf::Move<char>(new_x, new_y, symbol, i, j));
                    }
                }
            }
        }
    }   
    return valid_moves;
}

bool Board4x4::update_board(const bgf::Move<char>& move){

    if (!move.has_origin()) {
        return false;
    }

    int from_x= move.get_from_x().value();
    int from_y= move.get_from_y().value();

    int to_x= move.get_x();
    int to_y= move.get_y();

    char symbol= move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y) || board[to_x][to_y]!= '.' || board[from_x][from_y]!= symbol) {
        return false;
    }

    int distance= std::abs(to_x- from_x)+ std::abs(to_y- from_y);
    if (distance!= 1) {
        return false;
    }

    board[to_x][to_y]= symbol;
    board[from_x][from_y]= '.';

    ++n_moves;

    return true;
}

bool Board4x4::is_win(const bgf::Player<char>& player) const{
    char symbol= player.get_symbol();

    for (int i= 0; i< rows; ++i){
        for (int j= 0; j<= columns- 3; ++j) {
            if (board[i][j]== symbol && board[i][j+1]== symbol && board[i][j+2]== symbol){
                return true;
            }
        }
    }

    for (int i= 0; i<= rows- 3; ++i) {
        for (int j= 0; j< columns; ++j) {
            if (board[i][j]== symbol && board[i+1][j]== symbol && board[i+2][j]== symbol){
                return true;
            }
        }
    }

    for (int i= 0; i<= rows- 3; ++i) {
        for (int j= 0; j<= columns- 3; ++j) {
            if (board[i][j]== symbol && board[i+1][j+1]== symbol && board[i+2][j+2]== symbol){
                return true;
            }
        }
    }

    for (int i= 0; i<= rows- 3; ++i) {
        for (int j= 2; j< columns; ++j) {
            if (board[i][j]== symbol && board[i+1][j-1]== symbol && board[i+2][j-2]== symbol){
                return true;
            }
        }
    }

    return false;
}

bool Board4x4::is_draw(const bgf::Player<char>& player) const{
    
    if (is_win(player)) {
        return false;
    }

    return get_valid_moves(player.get_symbol()).empty();
}

int Board4x4::evaluate_position(char symbol) const{
    int score= 0;
    char opponent_symbol= (symbol== 'X')? 'O': 'X';

    for (int i= 0; i< rows; ++i){
        for (int j= 0; j<= columns- 3; ++j) {
            int own_count= 0;
            int opponent_count= 0;
            for (int k= 0; k< 3; ++k) {
                if (board[i][j+k]== symbol) own_count++;
                else if (board[i][j+k]== opponent_symbol) opponent_count++;
            }
            if (opponent_count== 0){
                if (own_count==1) score+= 1;
                else if (own_count==2) score+= 10;
                else if (own_count==3) score+= 1000;
            }
            if (own_count== 0){
                if (opponent_count==1) score-= 1;
                else if (opponent_count==2) score-= 10;
                else if (opponent_count==3) score-= 1000;
            }
        }
    }
    for (int i= 0; i<= rows- 3; ++i) {
        for (int j= 0; j< columns; ++j) {
            int own_count= 0;
            int opponent_count= 0;
            for (int k= 0; k< 3; ++k) {
                if (board[i+k][j]== symbol) own_count++;
                else if (board[i+k][j]== opponent_symbol) opponent_count++;
            }
            if (opponent_count== 0){
                if (own_count==1) score+= 1;
                else if (own_count==2) score+= 10;
                else if (own_count==3) score+= 1000;
            }
            if (own_count== 0){
                if (opponent_count==1) score-= 1;
                else if (opponent_count==2) score-= 10;
                else if (opponent_count==3) score-= 1000;
            }
        }
    }
    for (int i= 0; i<= rows- 3; ++i) {
        for (int j= 0; j<= columns- 3; ++j) {
            int own_count= 0;
            int opponent_count= 0;
            for (int k= 0; k< 3; ++k) {
                if (board[i+k][j+k]== symbol) own_count++;
                else if (board[i+k][j+k]== opponent_symbol) opponent_count++;
            }
            if (opponent_count== 0){
                if (own_count==1) score+= 1;
                else if (own_count==2) score+= 10;
                else if (own_count==3) score+= 1000;
            }
            if (own_count== 0){
                if (opponent_count==1) score-= 1;
                else if (opponent_count==2) score-= 10;
                else if (opponent_count==3) score-= 1000;
            }
        }
    }
    for (int i= 0; i<= rows- 3; ++i) {
        for (int j= 2; j< columns; ++j) {
            int own_count= 0;
            int opponent_count= 0;
            for (int k= 0; k< 3; ++k) {
                if (board[i+k][j-k]== symbol) own_count++;
                else if (board[i+k][j-k]== opponent_symbol) opponent_count++;
            }
            if (opponent_count== 0){
                if (own_count==1) score+= 1;
                else if (own_count==2) score+= 10;
                else if (own_count==3) score+= 1000;
            }
            if (own_count== 0){
                if (opponent_count==1) score-= 1;
                else if (opponent_count==2) score-= 10;
                else if (opponent_count==3) score-= 1000;
            }
        }
    }
    return score;
}

std::optional<bgf::Move<char>> Board4x4SmartPlayer::choose_move(){
    const Board4x4* current_board = dynamic_cast<const Board4x4*>(this->get_board_ptr());
    if (!current_board){ 
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> valid_moves = current_board->get_valid_moves(this->symbol);
    if (valid_moves.empty()) return std::nullopt;

    for (const auto& move : valid_moves) {
        Board4x4 temp_board = *current_board;
        if (temp_board.update_board(move) && temp_board.is_win(*this)) {
            return move;
        }
    }

    char opponent_symbol = (this->symbol == 'X') ? 'O' : 'X';

    for(const auto& move : valid_moves) {
        Board4x4 temp_board = *current_board;
        if (!temp_board.update_board(move)){
            continue;
        }

         std::vector<bgf::Move<char>> opponent_moves= temp_board.get_valid_moves(opponent_symbol);

        bool opponent_can_win = false;
        for (const auto& opponent_move : opponent_moves){
            Board4x4 opponent_board= temp_board;
            if (opponent_board.update_board(opponent_move) && opponent_board.is_win(bgf::Player<char>("Opponent", opponent_symbol, bgf::PlayerType::HUMAN))) {
                opponent_can_win = true;
                break;
            }
        }
        if (!opponent_can_win){
            return move;
        }
    }

    int best_score = -100000;
    bgf::Move<char> best_move = valid_moves[0];

    for (const auto& move: valid_moves){
        Board4x4 temp_board= *current_board;
        if (!temp_board.update_board(move)){
            continue;
        }
        int ai_score = temp_board.evaluate_position(this->symbol);
        if (ai_score> best_score){
            best_score= ai_score;
            best_move= move;
        }
    }
    return best_move;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Board4x4ConsoleUI::setup_players(){
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string player1_name= prompt_player_name("Player 1");
    PlayerType player1_type= prompt_player_type("Player 1");
    
    std::string player2_name= prompt_player_name("Player 2");
    PlayerType player2_type= prompt_player_type("Player 2");

    if (player1_type== PlayerType::RANDOM) {
        players[0]= std::make_shared<bgf::RandomPlayer<char>>(player1_name, 'X');
    }
    else if (player1_type== PlayerType::AI) {
        players[0]= std::make_shared<Board4x4SmartPlayer>(player1_name, 'X');
    }
    else {
        players[0]= std::make_shared<bgf::Player<char>>(player1_name, 'X', PlayerType::HUMAN);
    }

    if (player2_type== PlayerType::RANDOM) {
        players[1]= std::make_shared<bgf::RandomPlayer<char>>(player2_name, 'O');
    }
    else if (player2_type== PlayerType::AI) {
        players[1]= std::make_shared<Board4x4SmartPlayer>(player2_name, 'O');
    }
    else {
        players[1]= std::make_shared<bgf::Player<char>>(player2_name, 'O', PlayerType::HUMAN);
    }
    return players;
}

std::optional<bgf::Move<char>> Board4x4ConsoleUI::get_human_move(const bgf::Player<char>& player){

    int from_x, from_y, to_x, to_y;

    std::cout<< player.get_name()<<" ("<< player.get_symbol()<< "), enter the position of the piece to move (from_x from_y): ";
    std::cin >> from_x >> from_y;

    if(!std::cin){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    if( from_x< 0 || from_x>= 4 || from_y< 0 || from_y>= 4 ){
        return std::nullopt;
    }

    const bgf::Board<char>* current_board= player.get_board_ptr();
    if( !current_board || current_board->get_cell(from_x, from_y)!= player.get_symbol()){
        return std::nullopt;
    }


    std::cout<< "Enter the position to move to (to_x to_y): ";
    std::cin >> to_x >> to_y;

    if(!std::cin){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    if(to_x< 0 || to_x>= 4 || to_y< 0 || to_y>= 4){
        return std::nullopt;
    }

    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}