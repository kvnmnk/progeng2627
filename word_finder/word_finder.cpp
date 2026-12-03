#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cmath>

// copies row number row_num of the grid into vout
void get_row(int row_num, const std::vector<std::string>& grid, std::vector<char>& vout){
    for(int i = 0; i < grid[row_num].size(); i++){
        vout.push_back(grid[row_num][i]);
    }
}

// copies column number col_num of the grid into vout
void get_col(int col_num, const std::vector<std::string>& grid, std::vector<char>& vout){
    for(int r = 0; r < grid.size(); r++){
        vout.push_back(grid[r][col_num]);
    }
}

void word_to_vector(const std::string& word, std::vector<char>& vout){
    for(int i = 0; i < word.size(); i++){
        vout.push_back(word[i]);
    }
}

int word_in_line(const std::vector<char>& word, const std::vector<char>& line){
    int word_size = word.size();
    int line_size = line.size();

    for(int start = 0; start + word_size <= line_size; start++){
        bool found = true;
        for(int i = 0; i < word_size; i++){
            if(line.at(start + i) != word.at(i)){
                found = false;
            }
        }
        if(found == true){
            return start;
        }
    }
    return -1;
}

// copies the word into solution, going left to right from (row, col)
void mark_right(std::vector<char>& solution, int rowlen, const std::vector<char>& word, int row, int col){
    for(int i = 0; i < word.size(); i++){
        solution.at(row * rowlen + col + i) = word.at(i);
    }
}

// copies the word into solution, going top to bottom from (row, col)
void mark_down(std::vector<char>& solution, int rowlen, const std::vector<char>& word, int row, int col){
    for(int i = 0; i < word.size(); i++){
        solution.at((row + i) * rowlen + col) = word.at(i);
    }
}

int main(){
    std::vector<std::string> grid;

    std::ifstream infile;
    infile.open("word_finder.txt");

    if(!infile.is_open()){
        std::cout << "error opening file" << std::endl;
        return 1;
    }

    std::string tmp;
    while(infile >> tmp){
        grid.push_back(tmp);
    }
    infile.close();


    int rowlen = grid[0].size();
    int numrows = grid.size();

    // solution: same size as the grid, every cell starts as '#'
    std::vector<char> solution;
    for(int i = 0; i < numrows * rowlen; i++){
        solution.push_back('#');
    }

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> not_found;

    for(int w = 0; w < words.size(); w++){
        std::vector<char> word;
        word_to_vector(words[w], word);

        bool found = false;

        for(int r = 0; r < numrows; r++){
            std::vector<char> row;
            get_row(r, grid, row);
            int pos = word_in_line(word, row);
            if(pos != -1){
                mark_right(solution, rowlen, word, r, pos);
                found = true;
            }
        }

        for(int c = 0; c < rowlen; c++){
            std::vector<char> col;
            get_col(c, grid, col);
            int pos = word_in_line(word, col);
            if(pos != -1){
                mark_down(solution, rowlen, word, pos, c);
                found = true;
            }
        }

        if(!found){
            not_found.push_back(words[w]);
        }
    }

    // print the solution as a rectangle
    for(int r = 0; r < numrows; r++){
        for(int c = 0; c < rowlen; c++){
            std::cout << solution.at(r * rowlen + c);
        }
        std::cout << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}